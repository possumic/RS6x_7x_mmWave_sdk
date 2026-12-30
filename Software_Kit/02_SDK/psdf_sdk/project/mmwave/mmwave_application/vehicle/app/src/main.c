/*
 *  Copyright (c) 2022 Possumic <www.possumic.com>
 */
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#include "mmw_ctrl.h"
#include "mmw_alg_doa.h"
#include "cfar_casogo.h"
#include "doppler_ambiguous.h"
#include "mmw_temp_mgmt_api.h"

#include "mmw_hif.h"
#include "mmw_report.h"
#include "log.h"
#include "factory_test.h"
#include "radar_framework.h"
#include "radar_framework_hif_handler.h"

#if CONFIG_MMW_LOOP_TASK_MONITOR
#include "mmw.h"
#endif
#define GUI_TOOLS_CONFIG           1 //config param from GUI.

#define DEBUG_RESULT_PRINT         0
#define TEST_RPOC_TIME             1
#define DEBUG_TRACE_PRINT          0
#define DEBUG_MMW_DATA_PRINT       0
#define DEBUG_MMW_BFRAME_DISABLE   0

#define ALWAYS_PRINT(...)          printf(__VA_ARGS__)
#if (DEBUG_TRACE_PRINT)
#define VEHICLE_TRACE(...)         printf(__VA_ARGS__)
#else
#define VEHICLE_TRACE(...)
#endif
#if (TEST_RPOC_TIME)
#define TEST_SET_TIME_START(t)		((t) = csi_coret_get_value())
#define TEST_SET_TIME_ESCAPE(v, t)	((v) = time_diff(csi_coret_get_value(), (t)))
uint32_t time_start;
uint32_t max_rd_time;
uint32_t max_fast_time;
uint32_t max_slow_time;
uint32_t max_doa_time;
uint32_t cur_rd_time;
uint32_t cur_fast_time;
uint32_t cur_slow_time;
uint32_t cur_doa_time;
static void update_test_time(uint32_t frame_cnt);
#endif
void show_pattern_config(char *prefix, FRAME_PATTERN *pattern);
void show_current_pattern_cfg(void);
void show_cfar_result(char *prefix, mmwave_demo_obj_raw_t *result);

#if (CONFIG_SOC_SERIES_RS613X)
#error "This project not support for RS613x !!!"
#endif

/* App config macros */
#define MAX_POINT_NUM              256
#define RANGE_START_SKIP_NUM       3
#define RANGE_END_SKIP_NUM         5
#define CFG_RANGE_FFT_NUM          128
#define CFG_DOPPLER_FFT_NUM        128


#define DETECTION_RANGE_MAX        64.0f  //64m
#define FAST_FRAME_MAX_VELOC       19.2f  //+-19.2m/s, 3.84m/s
#define SLOW_FRAME_MAX_VELOC       16.0f  //+-16m/s, 3.2m/s
#define DETECTION_SNR_LINEAR_TH    5      //snr_dB = 20*log10(SNR_LINEAR_TH)

#define STATIC_CLUTTER_REMOVE      0  //clutter remove

doppler_ambiguous_t ambiguous_config;
mmwave_demo_obj_raw_t cfar_2d_result;
PointCloud_Polar *g_points_buf;
uint16_t *g_rd_data; /* rd_data[range][dop] */

typedef struct {
    uint8_t type;
    uint8_t len;
    uint8_t value[1];
} strMsgTlv;


static int vehicle_frame_config_phrase(strMsgTlv *msgTlv, uint8_t patternId);
static int vehicle_config_hif_handler(HIF_MsgHdr_t *msg);

RadarConfig_t s_radar_config = {0};

mmw_application_ops_t s_app_ops = {
    .mmw_hif_config_handler = vehicle_config_hif_handler,
};

void mmw_pointcloud_upload(MMW_FRAME_UPLOAD *frame_hdr, TL_HEADER *tl, uint8_t *payload, uint32_t payload_len);
void mmw_points_result_report(uint32_t frame_idx, PointCloud_Polar *points_data, uint32_t data_len)
{
	MMW_FRAME_UPLOAD frame_hdr;
	TL_HEADER tl;
	frame_hdr.frame_idx = frame_idx;
	frame_hdr.frame_len = (data_len + sizeof(TL_HEADER))>>2;
	frame_hdr.offset	= 0;
	tl.type    = MMW_TL_TYPE_POINTS;
	tl.flag    = MMW_TL_FLAG_POLAR;
	tl.length = data_len;
	mmw_pointcloud_upload(&frame_hdr, &tl, (uint8_t *)points_data, data_len);
}

#if (DEBUG_RESULT_PRINT)
#define PRINT_NUM_FIRST  1
#define PRINT_NUM_LAST   1
uint32_t fast_cfar_num;
#endif
void mmw_points_result_output(PointCloud_Polar *points, uint32_t points_num)
{
	uint32_t frame_cnt = mmw_ctrl_frame_cnt_get();
#if (DEBUG_RESULT_PRINT == 0)
	mmw_points_result_report(frame_cnt, points, points_num * sizeof(PointCloud_Polar));
#else

#if (TEST_RPOC_TIME)
	update_test_time(frame_cnt);
	ALWAYS_PRINT("Frame%d: point=%d cfar=f%d s%d, Time_us(rd=%d, fast=%d slow=%d, doa=%d)\n",
		frame_cnt, points_num, fast_cfar_num, cfar_2d_result.numDetObj,
		max_rd_time/112, cur_fast_time/112, cur_slow_time/112, cur_doa_time/112);
#else
	ALWAYS_PRINT("Frame%d: points=%d\n", frame_cnt, points_num);
#endif

	int print_num = MIN(PRINT_NUM_FIRST, points_num);
	for (int i = 0; i < print_num; i++) {
		ALWAYS_PRINT("P%d:r=%dcm, azim=%d elev=%d vel=%dcm/s pwr=%d\n", i,
			points[i].range, points[i].azim/100, points[i].elev/100,
			points[i].vel, points[i].snr/100);
	}
	if (points_num >= (PRINT_NUM_FIRST + PRINT_NUM_LAST)) {
		for (int i = points_num - PRINT_NUM_LAST; i < points_num; i++) {
			ALWAYS_PRINT("P%d:r=%dcm, azim=%d elev=%d vel=%dcm/s pwr=%d\n", i,
				points[i].range, points[i].azim/100, points[i].elev/100,
				points[i].vel, points[i].snr/100);
		}
	}
#endif
}

void shell_dop_cfar_param_cfg(uint16_t snrth, bool static_rm)
{
	cfar_2d_result.cfar_dop_snrth    = snrth;
	//static_clutter_remove = static_rm;
}

void shell_dop_cfar_param_get(uint16_t *snrth, bool *static_rm)
{
	*snrth = cfar_2d_result.cfar_dop_snrth;
	//*static_rm = static_clutter_remove;
}

void shell_range_cfar_param_cfg(uint16_t snrth)
{
	cfar_2d_result.cfar_range_snrth    = snrth;
}

void shell_range_cfar_param_get(uint16_t *snrth)
{
	*snrth = cfar_2d_result.cfar_range_snrth;
}

void mmw_create_rd_data(uint16_t *rd_data)  /* rd_data[range][dop] */
{
	uint16_t range_fft_num, doppler_fft_num;
	mmw_fft_num_get(&range_fft_num, &doppler_fft_num);
#if (DEBUG_DATA_PRINT)
	uint16_t *data_print = rd_data + doppler_fft_num*16;
#endif

	int ret = mmw_motion_cube_access_open();
	if (ret) {
		ALWAYS_PRINT("1. ERR: Open DataCube failed %d\n", ret);
		goto rd_out;
	}

	for (int range_idx = 0; range_idx < range_fft_num; ++range_idx) {
		uint32_t off_set;
		__mmw_fft_abs_doppler(rd_data,           0, doppler_fft_num, 0, 0, range_idx);
		off_set = doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 0, 1, range_idx);
		off_set += doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 0, 2, range_idx);
		off_set += doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 0, 3, range_idx);
		off_set += doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 1, 0, range_idx);
		off_set += doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 1, 1, range_idx);
		off_set += doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 1, 2, range_idx);
		off_set += doppler_fft_num;
		__mmw_fft_abs_doppler(&rd_data[off_set], 0, doppler_fft_num, 1, 3, range_idx);

		for (int i = 0; i < doppler_fft_num; ++i) {
			uint32_t mimo_sum = (uint32_t)rd_data[0];
			off_set = doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			off_set += doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			off_set += doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			off_set += doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			off_set += doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			off_set += doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			off_set += doppler_fft_num;
			mimo_sum += (uint32_t)rd_data[off_set];
			*rd_data++ = (uint16_t)(mimo_sum>>3);
		}
	}

#if (DEBUG_DATA_PRINT)
	for (int i = 0; i < (doppler_fft_num>>4); ++i) {
		ALWAYS_PRINT("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
			data_print[0], data_print[1], data_print[2], data_print[3],
			data_print[4], data_print[5], data_print[6], data_print[7],
			data_print[8], data_print[9], data_print[10], data_print[11],
			data_print[12], data_print[13], data_print[14], data_print[15]);
		data_print += 16;
	}
#endif

rd_out:
	mmw_motion_cube_access_close();
}

int16_t mmw_points_power_mimo_avrg(complex16_cube *mimo_data)
{
	int16_t tmp_buf[MMW_ANT_CHANNEL_NUM];
	complex16_logdB((int16_t *)&tmp_buf[0], (uint32_t *)mimo_data, MMW_ANT_CHANNEL_NUM, 1);
	int32_t result_tmp = tmp_buf[0];
	for (int i = 1; i < MMW_ANT_CHANNEL_NUM; ++i) {
		result_tmp += tmp_buf[i]; //S16Q8
	}
	return (int16_t)((result_tmp*100)>>(8 + 3));
}

uint32_t mmw_points_detection(uint16_t *fast_rd_data, PointCloud_Polar *points)
{
	int ret = 0;
	uint16_t range_fft_num, doppler_fft_num;
	uint32_t range_bin_size, range_mm;
	uint32_t point_num = 0;

	/*3. Do doppler ambiguous on slow frame and update cfar results */
	ret = mmw_motion_cube_access_open();
	if (ret) {
		ALWAYS_PRINT("2. ERR: Open DataCube failed %d\n", ret);
		goto det_out;
	}

	if (MMW_ERR_CODE_SUCCESS == mmw_frame_pattern_get(1, NULL)) {
		TEST_SET_TIME_START(time_start);
		mmw_slow_frame_process((CFAR_DATA_TYPE *)fast_rd_data,
				&cfar_2d_result, &ambiguous_config);
		TEST_SET_TIME_ESCAPE(cur_slow_time, time_start);
	#if (DEBUG_DATA_PRINT)
		show_cfar_result("slow-cfar", &cfar_2d_result);
	#endif
	}

	/*4. DoA on slow frame and output points */
	TEST_SET_TIME_START(time_start);
	mmw_fft_num_get(&range_fft_num, &doppler_fft_num);
	mmw_range_get(&range_mm, &range_bin_size);
	range_bin_size = range_mm/range_fft_num;
	doppler_fft_num = doppler_fft_num>>1;

	for (int i = 0; i < cfar_2d_result.numDetObj; ++i) {
		int angle_num;
		MmwAngleInfo_t angle[MMW_DBF_MAX_PEAK];
		complex16_cube ant_data[MMW_ANT_CHANNEL_NUM];
		uint32_t range_idx;
	#if (STATIC_CLUTTER_REMOVE)
		if (ABS(cfar_2d_result.real_vel[i]) <= ambiguous_config.fast_chirps_deltaVel) {
			continue ;
		}
	#endif
		/* DoA*/
		range_idx = cfar_2d_result.range_idx[i];
		__mmw_fft_ants(&ant_data[0], cfar_2d_result.dop_idx[i], range_idx);
		float veloc_idx = cfar_2d_result.real_vel[i] * ambiguous_config.slow_chirps_deltaVel_inv;
		angle_num = mmw_angle_estim_dop_decouple(&ant_data[0], &angle[0], veloc_idx);

		/* Save Points*/
		if (angle_num) {
			points[point_num].range = (range_idx * range_bin_size) / 10;  //cm
			points[point_num].azim  = (angle[0].azimuth*100)>>7;          //0.01degree
			points[point_num].elev  = (angle[0].elevation*100)>>7;        //0.01degree
			points[point_num].vel   = (int16_t)(cfar_2d_result.real_vel[i]*100);     //cm/s
			points[point_num].snr   = mmw_points_power_mimo_avrg(&ant_data[0]); //get power instead of snr
			if (++point_num >= MAX_POINT_NUM) {
				goto det_out;
			}
		}
	}

det_out:
	TEST_SET_TIME_ESCAPE(cur_doa_time, time_start);
	mmw_motion_cube_access_close();
	return point_num;
}

int mmw_ambiguous_config_update(void);
int mmw_callback_frameA_process(void *frame_idx, void *arg)
{
    int ret = 0;
    VEHICLE_TRACE("FrameA callback\n");
	bool b_frame_valid = (MMW_ERR_CODE_SUCCESS == mmw_frame_pattern_get(1, NULL));

	
	/* 1. Save rd_data of fast frame and Trigger slow frame to send*/
	TEST_SET_TIME_START(time_start);
	mmw_create_rd_data(g_rd_data);
	TEST_SET_TIME_ESCAPE(cur_rd_time, time_start);

#if (DEBUG_MMW_BFRAME_DISABLE == 0)
	if (b_frame_valid) {
		VEHICLE_TRACE("FrameB trigger\n");
		ret = mmw_frame_pattern_trigger(1);
		if (ret) {
			ALWAYS_PRINT("ERR: Trigger FrameB failed %d\n", ret);
		}
	}
#endif

#if (GUI_TOOLS_CONFIG)
	/* Update config from GUI tools when first frame */
	if (mmw_ctrl_frame_cnt_get() == 0) {
		ret = mmw_ambiguous_config_update();
		if (ret) {
			ALWAYS_PRINT("ERR: FrameA/B config invalid\n");
			return ret;
		}
	}
#endif

	/*2. Do 2d-cfar on rd_data of fast frame */
	TEST_SET_TIME_START(time_start);
	mmw_fast_frame_process((CFAR_DATA_TYPE *)g_rd_data,
			&cfar_2d_result, &ambiguous_config);
	TEST_SET_TIME_ESCAPE(cur_fast_time, time_start);
#if (DEBUG_MMW_DATA_PRINT)
	show_cfar_result("fast-cfar", &cfar_2d_result);
#endif
#if (DEBUG_RESULT_PRINT)
	fast_cfar_num = cfar_2d_result.numDetObj;
#endif

	if (b_frame_valid == 0) {
		uint32_t points_num = mmw_points_detection(g_rd_data, g_points_buf);
		mmw_points_result_output(g_points_buf, points_num);

	#if (CONFIG_MMW_WATCHDOG)
	    mmw_watchdog_feed();
	#endif
	#if (CONFIG_MMW_LOOP_TASK_MONITOR)
	    mmw_loop_task_time_reset(NULL);
	#endif
	}

	return ret;
}

#if (DEBUG_MMW_BFRAME_DISABLE == 0)
int mmw_callback_frameB_process(void *mmw_data, void *arg)
{
	uint32_t points_num;
	VEHICLE_TRACE("FrameB callback\n");

	/* 3. Points Detection process */
	points_num = mmw_points_detection(g_rd_data, g_points_buf);
	/* 4. Detection results output */
	mmw_points_result_output(g_points_buf, points_num);

#if (CONFIG_MMW_WATCHDOG)
    mmw_watchdog_feed();
#endif
#if (CONFIG_MMW_LOOP_TASK_MONITOR)
    mmw_loop_task_time_reset(NULL);
#endif
	return 0;
}
#endif

int mmw_vehicle_frame_init_config(void)
{
	int ret;
	FRAME_PATTERN frame_cfg  = {0};

	//Frame A/B common config
#if CONFIG_SOC_SERIES_RS624X
	frame_cfg.start_freq_MHz = 61000; //61GHz
#else
	frame_cfg.start_freq_MHz = 76800; //76.8GHz
#endif
	frame_cfg.mimo_mode      = MMW_MIMO_2T4R;
	frame_cfg.work_mode      = MMW_WORK_MODE_2DFFT;
	frame_cfg.acc_num        = 1;    //chirp num in every interval.
	frame_cfg.range_mm       = DETECTION_RANGE_MAX * 1000; //max=64m, resol=50cm
	frame_cfg.range_resol_mm = (frame_cfg.range_mm + CFG_RANGE_FFT_NUM - 1) / CFG_RANGE_FFT_NUM;

#if (DEBUG_MMW_BFRAME_DISABLE == 0)
	//FrameB config
	frame_cfg.velocity_mm       = SLOW_FRAME_MAX_VELOC * 1000;
	frame_cfg.velocity_resol_mm = (frame_cfg.velocity_mm*2 + CFG_DOPPLER_FFT_NUM - 1) / CFG_DOPPLER_FFT_NUM;

	ret = mmw_frame_pattern_cfg(1, &frame_cfg);
	if (ret) {
		ALWAYS_PRINT("frame pattern 1 config error! %d\n", ret);
		show_pattern_config(NULL, &frame_cfg);
		return ret;
	}

    s_radar_config.frame_B_config = frame_cfg;
    s_radar_config.frameB_flag =  RADAR_FRAMEWORK_FRAME_ENA;
#endif

	//FrameA config
	frame_cfg.velocity_mm    = FAST_FRAME_MAX_VELOC * 1000;
	frame_cfg.velocity_resol_mm =
		(frame_cfg.velocity_mm*2 + CFG_DOPPLER_FFT_NUM - 1) / CFG_DOPPLER_FFT_NUM;

	ret = mmw_frame_pattern_cfg(0, &frame_cfg);
	if (ret) {
		ALWAYS_PRINT("frame pattern 0 config error! %d\n", ret);
		show_pattern_config(NULL, &frame_cfg);
		return ret;
	}

    s_radar_config.frame_A_config = frame_cfg;
    s_radar_config.frameA_flag =  RADAR_FRAMEWORK_FRAME_ENA;

	ret = mmw_frame_cfg(200, 0);
	if (ret) {
		ALWAYS_PRINT("frame cfg error! %d\n", ret);
		return ret;
	}

    s_radar_config.framePeriod = 200;

	mmw_clutter_remove(0);
	mmw_angle_init(); /* For using DoA lib */
	mmw_tx_dop_decouple_hw(0); /* Disable hardware decouple, just do it in software */
	mmw_bb_autogain_drr_enable(1, 1, 1, -1);
	return ret;
}

int mmw_ambiguous_config_update(void)
{
	FRAME_PATTERN Aframe_cfg;
	if (mmw_frame_pattern_get(0, &Aframe_cfg) == 0) {
		FRAME_PATTERN Bframe_cfg;
		ambiguous_config.range_num         = Aframe_cfg.range_mm / Aframe_cfg.range_resol_mm;
		ambiguous_config.doppler_chirps    = Aframe_cfg.velocity_mm*2/Aframe_cfg.velocity_resol_mm;
		ambiguous_config.doppler_fast_vmax = ((float)Aframe_cfg.velocity_mm)/1000;
		ambiguous_config.fast_chirps_deltaVel = ((float)Aframe_cfg.velocity_resol_mm)/1000;
		if (mmw_frame_pattern_get(1, &Bframe_cfg) == 0) {
			ambiguous_config.slow_chirps_deltaVel = ((float)Bframe_cfg.velocity_resol_mm)/1000;
			ambiguous_config.slow_chirps_deltaVel_inv = 1000.0f/Bframe_cfg.velocity_resol_mm;
			return (Aframe_cfg.start_freq_MHz != Bframe_cfg.start_freq_MHz ||
		        Aframe_cfg.range_mm != Bframe_cfg.range_mm ||
		        Aframe_cfg.range_resol_mm != Bframe_cfg.range_resol_mm ||
		        Aframe_cfg.mimo_mode != Bframe_cfg.mimo_mode ||
		        Aframe_cfg.work_mode != Bframe_cfg.work_mode);
		} else {
			/* No B frame, just using A frame */
			ambiguous_config.slow_chirps_deltaVel_inv = 1000.0f/Aframe_cfg.velocity_resol_mm;
		}
		return 0;
	}
	return -1;
}

int mmw_ambiguous_init(void)
{
	ambiguous_config.cfar2d_range_skip_start = RANGE_START_SKIP_NUM;
	ambiguous_config.cfar2d_range_skip_end = RANGE_END_SKIP_NUM;
    ambiguous_config.range_num      = CFG_RANGE_FFT_NUM; //range num
    ambiguous_config.doppler_chirps = CFG_DOPPLER_FFT_NUM; //dop num
    ambiguous_config.doppler_fast_vmax = FAST_FRAME_MAX_VELOC;  //m/s
    ambiguous_config.fast_chirps_deltaVel = ((float)FAST_FRAME_MAX_VELOC*2)/CFG_DOPPLER_FFT_NUM;
    ambiguous_config.slow_chirps_deltaVel = ((float)SLOW_FRAME_MAX_VELOC*2)/CFG_DOPPLER_FFT_NUM;
    ambiguous_config.slow_chirps_deltaVel_inv = ((float)CFG_DOPPLER_FFT_NUM)/(SLOW_FRAME_MAX_VELOC*2);
    /* CFAR param */
    cfar_2d_result.maxDetObj         = MAX_POINT_NUM;

    cfar_2d_result.cfar_dop_snrth    = (DETECTION_SNR_LINEAR_TH<<2);
    cfar_2d_result.cfar_dop_noiselen = 3;
    cfar_2d_result.cfar_dop_guard    = 4;

    cfar_2d_result.cfar_range_snrth    = (DETECTION_SNR_LINEAR_TH<<2);
    cfar_2d_result.cfar_range_noiselen = 3;
    cfar_2d_result.cfar_range_guard    = 8;

    g_points_buf = OSI_Malloc(MAX_POINT_NUM * sizeof(PointCloud_Polar));
    if (g_points_buf == NULL) {
    	ALWAYS_PRINT("g_points_buf malloc failed!\n");
    	goto ambigu_err;
    }
    cfar_2d_result.range_idx = OSI_Malloc(MAX_POINT_NUM * sizeof(uint16_t));
    if (cfar_2d_result.range_idx == NULL) {
    	ALWAYS_PRINT("cfar_2d_result range_idx malloc failed!\n");
    	goto ambigu_err;
    }
    cfar_2d_result.dop_idx   = OSI_Malloc(MAX_POINT_NUM * sizeof(uint16_t));
    if (cfar_2d_result.dop_idx == NULL) {
    	ALWAYS_PRINT("cfar_2d_result dop_idx malloc failed!\n");
    	goto ambigu_err;
    }
    cfar_2d_result.real_vel = OSI_Malloc(MAX_POINT_NUM * sizeof(float));
    if (cfar_2d_result.dop_idx == NULL) {
    	ALWAYS_PRINT("cfar_2d_result real_vel malloc failed!\n");
    	goto ambigu_err;
    }
    g_rd_data = OSI_Malloc((CFG_RANGE_FFT_NUM + 7) * CFG_DOPPLER_FFT_NUM * sizeof(uint16_t));
    if (g_rd_data == NULL) {
    	ALWAYS_PRINT("g_rd_data malloc failed!\n");
    	goto ambigu_err;
    }
    return 0;

ambigu_err:
	if (g_rd_data != NULL) {
		OSI_Free(g_rd_data);
	}
	if (g_points_buf != NULL) {
		OSI_Free(g_points_buf);
	}
	if (cfar_2d_result.range_idx != NULL) {
		OSI_Free(cfar_2d_result.range_idx);
	}
	if (cfar_2d_result.dop_idx != NULL) {
		OSI_Free(cfar_2d_result.dop_idx);
	}
	if (cfar_2d_result.real_vel != NULL) {
		OSI_Free(cfar_2d_result.real_vel);
	}
	return -1;
}


int main(void)
{
    int ret = 0;
    LOG_PRINT("WELCOME to PSIC SDK MMW SAMPLE!\n");
    LOG_PRINT("-------------------------------------------\n");

    ret = radar_framework_sys_init();
    if (0 == ret) {
        OSI_MSleep(1000);               /* Wait for mmw ctrl startup process */

        /* 2. MMW frame paramters of application */
        ret = mmw_vehicle_frame_init_config();
        if (ret) {
            ALWAYS_PRINT("frame default config error %d!\n", ret);
            return ret;
        }

        /* Register essential operations into framework */
        if (radar_framework_register_callbacks(&s_radar_config, &s_app_ops)) {
            LOG_ERR("radar_framework_register_callbacks......FAILED!\n");
        } else {
            LOG_PRINT("radar_framework_register_callbacks......SUCCESS!\n");
        }

        ret = mmw_ambiguous_init();
        if (ret) {
            ALWAYS_PRINT("mmw_ambiguous_init error %d!\n", ret);
            return ret;
        }

        /* 3. MMW callback init for data processing */
        ret = mmw_ctrl_callback_cfg(&mmw_callback_frameA_process, MMW_DATA_TYPE_2DFFT, g_rd_data);
        if (ret) {
            ALWAYS_PRINT("mmw_ctrl_callback_cfg error %d!\n", ret);
            return ret;
        }
#if (DEBUG_MMW_BFRAME_DISABLE == 0)
        ret = mmw_ctrl_callback_frameB_event(&mmw_callback_frameB_process, g_rd_data);
        if (ret) {
            ALWAYS_PRINT("frameB callback config error %d!\n", ret);
            return ret;
        }
#endif

        ret = mmw_ctrl_start();
        if (ret) {
            LOG_ERR("mmw ctrl start......FAILED!\n");
        } else {
            LOG_PRINT("Radar Has Started!\n");
        }
    } else {
        if (ret != MMW_ERR_CODE_RUNNING) {
            LOG_ERR("Sys init failed!\n");
        } else {
            LOG_PRINT("Factory mode firmware config bypassed!\n");			
        }
    }

    return 0;
}

#if (TEST_RPOC_TIME)
static void update_test_time(uint32_t frame_cnt)
{
	if (frame_cnt == 0) {
		max_rd_time   = cur_rd_time;
		max_fast_time = cur_fast_time;
		max_slow_time = cur_slow_time;
	} else {
		if (cur_rd_time > max_rd_time)
			max_rd_time = cur_rd_time;
		if (cur_fast_time > max_fast_time)
			max_fast_time = cur_fast_time;
		if (cur_slow_time > max_slow_time)
			max_slow_time = cur_slow_time;
	}
}
#endif

#if (DEBUG_RESULT_PRINT)
void show_current_pattern_cfg(void)
{
	FRAME_PATTERN pattern_cfg;
	uint32_t pattern_id = mmw_frame_pattern_curid();
	mmw_frame_pattern_get(pattern_id, &pattern_cfg);
	if (pattern_id == 0) {
		show_pattern_config("PA", &pattern_cfg);
	} else {
		show_pattern_config("PB", &pattern_cfg);
	}
}

void show_cfar_result(char *prefix, mmwave_demo_obj_raw_t *result)
{
	ALWAYS_PRINT("%s %d\n", prefix, result->numDetObj);
	for (int i = 0; i < result->numDetObj; ++i) {
		ALWAYS_PRINT("[%d]:%d %d %d\n", i, result->range_idx[i],
			result->dop_idx[i], (int)(result->real_vel[i]*100));
	}
}
#endif

static uint8_t para_check(uint32_t para, uint32_t min, uint32_t max)
{
    return (para >= min) && (para <= max);
}

static int vehicle_frame_config_phrase(strMsgTlv *msgTlv, uint8_t patternId)
{
    int ret = MMW_ERR_CODE_INVALID_PARAM;
    uint32_t tmp_u32 = 0;
    FRAME_PATTERN *framePattern = NULL;
    RadarConfig_t *pRadarConfig = NULL;

    pRadarConfig = radar_framework_get_config();
    if (pRadarConfig == NULL) {
        return MMW_ERR_CODE_INVALID_PARAM;
    }

    if (patternId == 0) {
        framePattern = &(pRadarConfig->frame_A_config);
    } else if (patternId == 1) {
        framePattern = &(pRadarConfig->frame_B_config);
    } else {
        return MMW_ERR_CODE_INVALID_PARAM;
    }

    switch (msgTlv->type) {
        case TLV_R3_DATA_BOX_CONFIG_MIMO_MODE: {
            if (patternId == 1) {
                break;
            }
#if CONFIG_SOC_SERIES_RS613X
            if (para_check(msgTlv->value[0], MMW_MIMO_1T3R, MMW_MIMO_1T3R)) {
                framePattern->mimo_mode = msgTlv->value[0];
                ret = 0;
            }
#elif  CONFIG_SOC_SERIES_RS624X || CONFIG_SOC_RS7241_CPUF
            if (para_check(msgTlv->value[0], MMW_MIMO_2T4R, MMW_MIMO_2T4R)) {
                framePattern->mimo_mode = msgTlv->value[0];
                ret = 0;
            }
#else
#error "Please Choose Valid SOC Series"
#endif
            break;
        }
        case TLV_R3_DATA_BOX_CONFIG_START_FREQ: {
            if (patternId == 1) {
                break;
            }
            /* 1LSB = 1MHz */
            if (msgTlv->len == 4) {
                tmp_u32 = (msgTlv->value[3] << 24) + (msgTlv->value[2] << 16) + (msgTlv->value[1] << 8) + msgTlv->value[0];
            } else if (msgTlv->len == 2) {
                tmp_u32 = (msgTlv->value[1] << 8) + msgTlv->value[0];
            } else {
                break;
            }
#if CONFIG_SOC_SERIES_RS613X || CONFIG_SOC_SERIES_RS624X 
            if (para_check(tmp_u32, 57000, 64000)) {
                framePattern->start_freq_MHz = tmp_u32;
                ret = 0;
            }
#elif  CONFIG_SOC_RS7241_CPUF
            if (para_check(tmp_u32, 76000, 80300)) {
                framePattern->start_freq_MHz = tmp_u32;
                ret = 0;
            }
#else
#error "Please Choose Valid SOC Series"
#endif
            break;
        }
        case TLV_R3_DATA_BOX_CONFIG_FRAME_TYPE: {
            if (patternId == 1) {
                break;
            }
            if (msgTlv->value[0] == 0) {
#if CONFIG_RADAR_FRAMEWORK_1D_FRAME_EN
                framePattern->work_mode = MMW_WORK_MODE_1DFFT;
                ret = 0;
#endif
            } else if (msgTlv->value[0] == 1) {
#if CONFIG_RADAR_FRAMEWORK_2D_FRAME_EN
                framePattern->work_mode = MMW_WORK_MODE_2DFFT;
                ret = 0;
#endif
            } else {
                LOG_PRINT("Error Frame Type %d\n", msgTlv->value[0]);
            }
            break;
        }
        case TLV_R3_DATA_BOX_CONFIG_TRIGGER_RANGE: {
            if (patternId == 1) {
                break;
            }

            if (msgTlv->len == 4) {
                framePattern->range_mm = (msgTlv->value[3] << 24) + (msgTlv->value[2] << 16) + (msgTlv->value[1] << 8) + msgTlv->value[0];
            } else if (msgTlv->len == 2) {
                framePattern->range_mm = (msgTlv->value[1] << 8) + msgTlv->value[0];
            } else {
                break;
            }

            ret = 0;
            break;
        }
        case TLV_R3_DATA_BOX_CONFIG_RANGE_RESOLUTION: {
            if (patternId == 1) {
                break;
            }
            framePattern->range_resol_mm = (msgTlv->value[1] << 8) + msgTlv->value[0];
            ret = 0;
            break;
        }
        case TLV_R3_DATA_BOX_CONFIG_MAX_VELOCITY: {
            framePattern->velocity_mm = (msgTlv->value[1] << 8) + msgTlv->value[0];
            ret = 0;
            break;
        }

        case TLV_R3_DATA_BOX_CONFIG_VEL_RESOLUTION: {
            framePattern->velocity_resol_mm = (msgTlv->value[1] << 8) + msgTlv->value[0];
            ret = 0;
            break;
        }

        case TLV_R3_DATA_BOX_CONFIG_FRAME_PERIOD: {
            if (patternId == 1) {
                break;
            }
            pRadarConfig->framePeriod = (msgTlv->value[1] << 8) + msgTlv->value[0];
            ret = 0;
            break;
        }

        case TLV_R3_DATA_BOX_CONFIG_AZI_OUTPUT_RANGE: {
            /* Unsupported */
            ret = 0;
            break;
        }
        case TLV_R3_DATA_BOX_CONFIG_ELE_OUTPUT_RANGE: {
            /* Unsupported */
            ret = 0;
            break;
        }
#if (CONFIG_RADAR_FRAMEWORK_REPORT_HEART_BEAT)
        case TLV_R3_DATA_BOX_CONFIG_HEATBEAT_PERIOD: {
            uint32_t heartBeatPeriod = (msgTlv->value[3] << 24) + (msgTlv->value[2] << 16) + (msgTlv->value[1] << 8) + msgTlv->value[0];
            radar_framework_heartBeat_period_set(heartBeatPeriod * 1000);
            ret = 0;
            break;
        }
#endif
        default:
            ret = HIF_CMD_STATUS_UNSUPPORT;
            break;
    }

    return ret;
}

static int vehicle_config_hif_handler(HIF_MsgHdr_t *msg)
{
    int ret = 0;

    uint16_t offset = 0;
    uint8_t *pCmdData = (uint8_t *)(msg + 1);
    strMsgTlv *msgTlv = NULL;

    uint8_t ackStatus = HIF_CMD_STATUS_SUCCESS;
    uint8_t *pRspData = ((HIF_MsgGenAck_t *)pCmdData)->payload;
    uint8_t rspDataLen = 0;

    uint8_t patternId = 0;

    if (msg->length < 2) {
        ackStatus = HIF_CMD_STATUS_PARAM;
        rspDataLen = 0;
        goto radar_framework_config_handler_return;
    }

    RadarConfig_t *pRadarConfig = radar_framework_get_config();

    if (pRadarConfig == NULL) {
        ackStatus = HIF_CMD_STATUS_IO;
        rspDataLen = 0;
        goto radar_framework_config_handler_return;
    }

    msgTlv = (strMsgTlv *)(&pCmdData[offset]);

    if (msgTlv->type == TLV_R3_DATA_BOX_CONFIG_PATTERN) {
        if (msgTlv->len != 1) {
            ackStatus = HIF_CMD_STATUS_PARAM;
            rspDataLen = 0;
            goto radar_framework_config_handler_return;
        }
        if (msgTlv->value[0] == TLV_R3_DATA_BOX_CONFIG_PATTERN_FRAME_A) {
            patternId = 0;              // A frame
        } else if (msgTlv->value[0] == TLV_R3_DATA_BOX_CONFIG_PATTERN_FRAME_B) {
#if DEBUG_MMW_BFRAME_DISABLE == 0
            patternId = 1;              // B frame
#else
            ackStatus = HIF_CMD_STATUS_UNSUPPORT;
            rspDataLen = 1;
            *pRspData = TLV_R3_DATA_BOX_CONFIG_UNSUPPOR_PATTERN_FRAME_B;    // Unsupport pattern
            goto radar_framework_config_handler_return;
#endif
        } else {
            ackStatus = HIF_CMD_STATUS_PARAM;
            rspDataLen = 0;
            goto radar_framework_config_handler_return;
        }
        offset += (msgTlv->len + 2);
    } else {
        patternId = 0;                 // A frame(Default)
    }

#if 0
    LOG_PRINT("\n");
    LOG_PRINT("\n");
    LOG_PRINT("+++++++++++++++++++++++++++++++++++++++++\n");
    FRAME_PATTERN framePattern_A = {0};
    ret = mmw_frame_pattern_get(0, &framePattern_A);
    LOG_PRINT("\n");
    LOG_PRINT("Frame A, Old:\n");
    show_pattern_config(NULL, &framePattern_A);

    FRAME_PATTERN framePattern_B = {0};
    ret = mmw_frame_pattern_get(1, &framePattern_B);
    LOG_PRINT("\n");
    LOG_PRINT("Frame B, Old:\n");
    show_pattern_config(NULL, &framePattern_B);

    if (patternId == 0) {
        LOG_PRINT("\n");
        LOG_PRINT("Config A\n");
    } else if (patternId == 1) {
        LOG_PRINT("\n");
        LOG_PRINT("Config B\n");
    }
#endif

    while (offset < msg->length) {
        msgTlv = (strMsgTlv *)(&pCmdData[offset]);
        ret = vehicle_frame_config_phrase(msgTlv, patternId);
        if (ret != 0) {
            ackStatus = HIF_CMD_STATUS_UNSUPPORT;
            rspDataLen = 1;
            *pRspData = msgTlv->type;    // Unsupported param
            goto radar_framework_config_handler_return;
        }
        offset += (msgTlv->len + 2);
    }

#if 0
        LOG_PRINT("\n");
        LOG_PRINT("Frame A, New(Un-wrote):\n");
        show_pattern_config(NULL, &pRadarConfig->frame_A_config);

        LOG_PRINT("\n");
        LOG_PRINT("Frame B, New(Un-wrote):\n");
        show_pattern_config(NULL, &pRadarConfig->frame_B_config);

        LOG_PRINT("===================================\n");
#endif


radar_framework_config_handler_return:

    if (ackStatus == HIF_CMD_STATUS_SUCCESS) {
        if (patternId == 0) {
            pRadarConfig->frameA_flag =  RADAR_FRAMEWORK_FRAME_NEW_CFG;
        } else if (patternId == 1) {
            pRadarConfig->frameB_flag =  RADAR_FRAMEWORK_FRAME_NEW_CFG;
        }
    }

    return HIF_MsgResp(msg, rspDataLen, ackStatus);
}

static int radar_framework_report_handler(HIF_MsgHdr_t *msg)
{
    int ret = 0;
#if 0
    strMsgTlv *msgTlv = (strMsgTlv *)(msg + 1);

    s_read_current_config_flag = true;
    ret = vehicle_frame_config_phrase(msgTlv);
    s_read_current_config_flag = false;

    return HIF_MsgResp(msg, msgTlv->len+2 , ret);
#endif

    return HIF_MsgResp(msg, 0 , ret);
}
