/*
 **************************************************************************************************
 *          Copyright (c) 2022 Possumic Technology. all rights reserved.
 **************************************************************************************************
 */

#include <string.h>
#include <stdio.h>
#include <stdint.h>

#include "mmw_ctrl.h"
#include "cfar_casogo.h"
#include "mmw_alg_doa.h"
#include "doppler_ambiguous.h"

#define  TEST_DOP_AMBIGUOUS          0
#define  ambg_err(...)  printk(__VA_ARGS__)
#define  ambg_msg(...)

#define  os_malloc    OSI_Malloc
#define  os_free      OSI_Free

uint32_t  modulo_general(uint32_t a, doppler_ambiguous_t *ambiguous_param)
{
	uint32_t mask = ambiguous_param->doppler_chirps - 1;
	return a & mask;
}

uint32_t calculate_remainder(float v_hypo, doppler_ambiguous_t *ambiguous_param)
{
	int dop_index_v0 = (ambiguous_param->doppler_chirps>>1);
	int32_t peakIdx_slow_hypo = 0; /* calculate the remainder for  PeakIdx_slow_hypo ,and make sure result >0 */
	if (v_hypo < 0)
	{
		peakIdx_slow_hypo = (v_hypo * ambiguous_param->slow_chirps_deltaVel_inv - 0.5f);
	}
	else
	{
		peakIdx_slow_hypo = v_hypo * ambiguous_param->slow_chirps_deltaVel_inv + 0.5f;
	}
	peakIdx_slow_hypo += dop_index_v0;
	return modulo_general(peakIdx_slow_hypo, ambiguous_param); /* a % 2^n */
}

float fast_dop_fft_interpolate(uint32_t doppler_index,
	uint32_t mid_value, uint32_t left_value, uint32_t rigth_value)
{
	if (mid_value > rigth_value && mid_value > left_value) {
		int32_t down_value = (int32_t)(rigth_value + left_value - 2 * mid_value);
		float interpolation_fe = (float)doppler_index + (0.5f * (int32_t)(left_value - rigth_value)) / down_value;
		return interpolation_fe;
	} else {
		/* unexception, do nothing */
		return (float)doppler_index;
	}
}

uint16_t mmw_demo_get_doppler_line(mmw_demo_1d_doppelr_lines_t *ths)
{
	uint32_t index = ths->current_index;
	uint32_t word = index>>5;
	uint32_t bit = index & 31;

	while(((ths->doppler_line_mask[word]>>bit) & 0x1) == 0)
	{
		index++;
		bit++;
		if (bit == 32)
		{
			word++;
			bit=0;
			if(word >= ths->doppler_line_mask_len)
			{
				return -1;
			}
		}
	}
	ths->current_index = index + 1;
	return index;

}
void mmw_demo_set_doppler_line(mmw_demo_1d_doppelr_lines_t *ths,uint16_t dopplerIndex)
{
	uint32_t word = dopplerIndex>>5;
	uint32_t bit = dopplerIndex&31;
	ths->doppler_line_mask[word] |= (0x1<<bit);
}

int mmw_demo_init_doppler_lines(mmw_demo_1d_doppelr_lines_t *ths, doppler_ambiguous_t *ambiguous_param)
{
	ths->doppler_line_mask_len = MAX(ambiguous_param->doppler_chirps>>5,1);
	ths->doppler_line_mask = (uint32_t *)os_malloc(ths->doppler_line_mask_len*sizeof(uint32_t));
	if (ths->doppler_line_mask == NULL) {
		ambg_err("%s os_malloc failed!\n", __func__);
		return -1;
	}
	memset((void*)ths->doppler_line_mask, 0, ths->doppler_line_mask_len*sizeof(uint32_t));
	ths->current_index=0;
	return 0;
}

void mmw_demo_deinit_doppler_lines(mmw_demo_1d_doppelr_lines_t *ths)
{
	if (ths->doppler_line_mask != NULL) {
		os_free(ths->doppler_line_mask);
	}
}


uint32_t mmw_demo_isSetDoppler(mmw_demo_1d_doppelr_lines_t *ths,uint16_t index)
{
	uint32_t doppler_line_start;
	uint32_t word =index>>5;
	uint32_t bit =index&31;

	if (ths->doppler_line_mask[word]&(0x1<<bit))
	{
		doppler_line_start=1;
	}
	else
	{
		doppler_line_start =0;		
	}
	return doppler_line_start;
}

void mmw_fast_frame_process(CFAR_DATA_TYPE *fast_rd_data, /* rd_data[range][dop] */
	mmwave_demo_obj_raw_t *detobj2D_Raw, doppler_ambiguous_t *ambiguous_param)
{
	uint32_t range_off = ambiguous_param->cfar2d_range_skip_start;
	uint32_t range_num = ambiguous_param->range_num -
						range_off - ambiguous_param->cfar2d_range_skip_end;
	uint32_t doppler_num = ambiguous_param->doppler_chirps;
	// SW-CFRA
	int      numDetObj1D = 0;
	uint16_t numDetObj2D = 0;
	uint16_t doppler_line;
	CFAR_DATA_TYPE *data_in_2d = NULL;

	//mmw_demo_reset_detobj2D_Raw(detobj2D_Raw);
	uint16_t *cfarDetObjIndexBuf = os_malloc(MAX(range_num, doppler_num)*sizeof(uint16_t));
	if (cfarDetObjIndexBuf == NULL) {
		ambg_err("%s %d os_malloc failed!\n", __func__, __LINE__);
		goto fast_exit;
	}

	mmw_demo_1d_doppelr_lines_t det_doppler_lines;
	if (mmw_demo_init_doppler_lines(&det_doppler_lines, ambiguous_param)) {
		goto fast_exit;
	}

	//1d doppler cfar
	for (int i = 0; i < range_num; i++)
	{
		CFAR_DATA_TYPE *data_in = fast_rd_data + (range_off + i)*doppler_num; 
	   uint32_t numDetObjPerCfar = cfar_so(data_in, doppler_num, cfarDetObjIndexBuf,
	   						detobj2D_Raw->cfar_dop_snrth,  detobj2D_Raw->cfar_dop_noiselen,
	   						detobj2D_Raw->cfar_dop_guard, PASS_LINE_NONE);
		for(int detIdx1 = 0; detIdx1 < numDetObjPerCfar; detIdx1++)
		{
			if(!mmw_demo_isSetDoppler(&det_doppler_lines, cfarDetObjIndexBuf[detIdx1]))
			{
				mmw_demo_set_doppler_line(&det_doppler_lines, cfarDetObjIndexBuf[detIdx1]);
				numDetObj1D++;
			}
		}
	}

	//1d range cfar
	data_in_2d = (CFAR_DATA_TYPE*)os_malloc(sizeof(CFAR_DATA_TYPE)*range_num);
	if (data_in_2d == NULL) {
		ambg_err("%s %d os_malloc failed!\n", __func__, __LINE__);
		goto fast_exit;
	}
	
	for (int j = 0; j < numDetObj1D; j++)
	{
		doppler_line = mmw_demo_get_doppler_line(&det_doppler_lines);
		for (int k = 0; k < range_num; k++)
		{
			data_in_2d[k] = fast_rd_data[(range_off + k)*doppler_num + doppler_line];
		}
	    uint32_t numDetObjPerCfar = cfar_so(data_in_2d, range_num, cfarDetObjIndexBuf,
	    									detobj2D_Raw->cfar_range_snrth,  detobj2D_Raw->cfar_range_noiselen,
	    									detobj2D_Raw->cfar_range_guard,  PASS_LINE_NONE);
		for (int detIdx2 = 0; detIdx2 < numDetObjPerCfar; detIdx2++)
		{
			if (numDetObj2D < detobj2D_Raw->maxDetObj)	
			{
				detobj2D_Raw->range_idx[numDetObj2D] = range_off + cfarDetObjIndexBuf[detIdx2];
				detobj2D_Raw->dop_idx[numDetObj2D] = doppler_line;
				numDetObj2D++;	
			}
		}
	}

fast_exit:
	if (cfarDetObjIndexBuf != NULL)
		os_free(cfarDetObjIndexBuf);
	if (data_in_2d != NULL)
		os_free(data_in_2d);
	mmw_demo_deinit_doppler_lines(&det_doppler_lines);
	detobj2D_Raw->numDetObj = numDetObj2D;
}

#if (TEST_DOP_AMBIGUOUS == 0)
uint32_t mmw_cube_ants_abs_avrg_get(uint32_t range_idx, uint32_t dop_idx)
{
	uint16_t cube_ants_data[MMW_ANT_CHANNEL_NUM];
	__mmw_fft_abs_ants(&cube_ants_data[0], dop_idx, range_idx);
	uint32_t ant_sum = cube_ants_data[0];
	for (int i = 1; i < MMW_ANT_CHANNEL_NUM; ++i) {
		ant_sum += cube_ants_data[i];
	}
	return (ant_sum>>3);
}
#endif

void mmw_slow_frame_process(CFAR_DATA_TYPE *fast_rd_data, /* rd_data[range][dop] */
	mmwave_demo_obj_raw_t *detobj2D_Raw, doppler_ambiguous_t *ambiguous_param)
{
	uint32_t num_rangebin = ambiguous_param->range_num;
	uint32_t num_dopplerbin = ambiguous_param->doppler_chirps;
	uint32_t slow_cfar_cnt = 0;
	for (int m_idx = 0; m_idx < detobj2D_Raw->numDetObj; m_idx++) 
	{
		uint16_t range_index = detobj2D_Raw->range_idx[m_idx];
		uint16_t doppler_index = detobj2D_Raw->dop_idx[m_idx];
		uint32_t range_off = num_dopplerbin * range_index;

		/*get the peaks of fft interpolate data */
		uint32_t left_idx  = (doppler_index - 1) & (num_dopplerbin - 1);
		uint32_t right_idx = (doppler_index + 1) & (num_dopplerbin - 1);
		uint32_t max_value   = fast_rd_data[range_off + doppler_index];
		uint32_t left_value  = fast_rd_data[range_off + left_idx];
		uint32_t rigth_value = fast_rd_data[range_off + right_idx];
		float v_fe = fast_dop_fft_interpolate(doppler_index, max_value, left_value, rigth_value);
		ambg_msg("[%d]range %d dop %d max=%d left=%d right=%d\n", m_idx,
			range_index, doppler_index, max_value, left_value, rigth_value);

		v_fe = v_fe - (num_dopplerbin>>1);
		float vel_fast = v_fe * ambiguous_param->fast_chirps_deltaVel;
		float v_hypo[3] = {0.0f, 0.0f, 0.0f}; /* speed */
		v_hypo[0] = vel_fast - 2.0f * ambiguous_param->doppler_fast_vmax;
		v_hypo[1] = vel_fast;
		v_hypo[2] = vel_fast + 2.0f * ambiguous_param->doppler_fast_vmax;
		ambg_msg("[%d] v_fe=%d v_hypo %d %d %d\n", m_idx, (int)(v_fe*10000),
			(int)(v_hypo[0]*100), (int)(v_hypo[1]*100), (int)(v_hypo[2]*100));

		uint32_t  peakIdx_slow_hypo[3] = {0, 0, 0}; /* slow doppler bin */
		uint32_t  peakIdx_slow_range[3] = {0, 0, 0}; /* slow range bin */
		peakIdx_slow_hypo[0] = calculate_remainder(v_hypo[0], ambiguous_param);
		peakIdx_slow_hypo[1] = calculate_remainder(v_hypo[1], ambiguous_param);
		peakIdx_slow_hypo[2] = calculate_remainder(v_hypo[2], ambiguous_param);
		ambg_msg("[%d]slow_hypo %d %d %d\n", m_idx,
				peakIdx_slow_hypo[0], peakIdx_slow_hypo[1], peakIdx_slow_hypo[2]);

		/* get the max power from PeakIdx_slow_hypo */
		uint32_t power_erro_val[3] = {0, 0, 0}; /* power erro */

		for (int candIdx = 0; candIdx < 3; candIdx++)
		{
			uint32_t peak_slow_hypo = 0; /*slow peak*/
			int32_t index_doppler = peakIdx_slow_hypo[candIdx];
			for (int d_idx = index_doppler - 1; d_idx <= index_doppler + 1; d_idx++)
			{
				uint32_t slow_cube_d_idx = modulo_general(d_idx, ambiguous_param);
				int r_dix_start = MAX((int)(range_index - 2), 0);
				int r_dix_end = MIN(range_index + 2 + 1, num_rangebin);
				for (int i = r_dix_start; i < r_dix_end; ++i) 
				{
					uint32_t range_abs = mmw_cube_ants_abs_avrg_get(i, slow_cube_d_idx);
					if (range_abs > peak_slow_hypo)
					{
						peak_slow_hypo = range_abs; /*PeakVal_slow_hypo is max */
						peakIdx_slow_hypo[candIdx]  = slow_cube_d_idx;
						peakIdx_slow_range[candIdx] = i;
					}
				}
			}
			/* PeakVal_slow_hypo and  PeakVal_fast diff */
			float power_diff = ABS(fast_10log10(((float)peak_slow_hypo)/max_value)); /* insrease the differences*/
			if (power_diff < 5.0f) /*power threshold, dB */
			{
				power_erro_val[candIdx] = peak_slow_hypo;
			}
		} 

		/* select the final velocity as the true velocity */
		uint32_t  power_max_value = 0;
		uint32_t  power_max_idx = 0;
		for (int p_idx = 0; p_idx < 3; p_idx++)
		{
			if (power_erro_val[p_idx] > power_max_value)
			{
				power_max_value = power_erro_val[p_idx];
				power_max_idx   = p_idx;
				range_index     = peakIdx_slow_range[p_idx];
			}
		}

		if (power_max_value) {
			/* update Doppler index for DoA in slow cube */
			detobj2D_Raw->range_idx[slow_cfar_cnt] = range_index;
			detobj2D_Raw->dop_idx[slow_cfar_cnt]   = peakIdx_slow_hypo[power_max_idx];
			detobj2D_Raw->real_vel[slow_cfar_cnt]  = v_hypo[power_max_idx];
			slow_cfar_cnt++;
			ambg_msg("[%d]real_idx %d power=%d\n", m_idx, power_max_idx, power_erro_val[power_max_idx]);
		}
	}
	detobj2D_Raw->numDetObj = slow_cfar_cnt;
}
