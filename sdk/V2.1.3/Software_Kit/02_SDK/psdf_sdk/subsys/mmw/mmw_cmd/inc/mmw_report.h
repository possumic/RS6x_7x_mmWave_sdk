
#ifndef MMW_REPORT_H
#define MMW_REPORT_H

#include "hif.h"
#include "mmw_ctrl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Set the resources for DATACUBE reporting. 
 * The priority set in prj_config.h is higher */
#ifndef CONFIG_DATACUBE_REPORT_MAX_HEAP_SIZE
#define CONFIG_DATACUBE_REPORT_MAX_HEAP_SIZE				(1024 * 24)
#endif

#define CUBE_DATA_SIZE	(3072)
#define CUBE_HEAD_LEN	(12)
#define CUBE_SIZE_MAX	(CUBE_HEAD_LEN+CUBE_DATA_SIZE)

/* 0.0174533f = PI / 180, converts degrees to radians. */
#define DEG_TO_RAD_COEFF							0.0174533f

/* 57.2958f = 180 / PI, converts radians to degrees. */
#define RAD_TO_DEG_COEFF							57.2958f

/* Minimum azimuth output range for point cloud reporting.
 * The unit is degrees, so -90 corresponds to -90 degrees. */
#ifndef MMW_AZI_OUTPUT_RANGE_DEGREE_MIN
#define MMW_AZI_OUTPUT_RANGE_DEGREE_MIN				(-90)
#endif

/* Maximum azimuth output range for point cloud reporting.
 * The unit is degrees, so 90 corresponds to 90 degrees. */
#ifndef MMW_AZI_OUTPUT_RANGE_DEGREE_MAX
#define MMW_AZI_OUTPUT_RANGE_DEGREE_MAX				(90)
#endif

/* Minimum elevation output range for point cloud reporting.
 * The unit is degrees, so -90 corresponds to -90 degrees. */
#ifndef MMW_ELE_OUTPUT_RANGE_DEGREE_MIN
#define MMW_ELE_OUTPUT_RANGE_DEGREE_MIN				(-90)
#endif

/* Maximum elevation output range for point cloud reporting.
 * The unit is degrees, so 90 corresponds to 90 degrees. */
#ifndef MMW_ELE_OUTPUT_RANGE_DEGREE_MAX
#define MMW_ELE_OUTPUT_RANGE_DEGREE_MAX				(90)
#endif

typedef struct {
    uint32_t frame_idx;
    uint32_t frame_len;
	uint32_t offset;
} MMW_FRAME_UPLOAD;

typedef struct {
    void    *payload;
    uint32_t length;
} MMW_REPORT_DATA;


int get_tx_rx_num(uint8_t *tx, uint8_t *rx);

void mmw_report_param_get(void);

void mmw_data_cube_report_init(void);

void mmw_data_cube_report_deinit(void);

int mmw_ctrl_data_cube_report_cb(void *mmw_data, void *arg);

void mmw_presence_point_report_init(void);

void mmw_presence_point_report_deinit(void);


#define MMW_TL_TYPE_POINTS            4
#define MMW_TL_TYPE_TARGET            5

#define MMW_TL_FLAG_POLAR             0  /* polar */
#define MMW_TL_FLAG_CART              BIT(0)  /* cartesian */
#define MMW_TL_FLAG_MICRO             BIT(1)  /* static pointcloud */

typedef struct {
	uint8_t  type;
	uint8_t  flag;
	uint16_t length;
} TL_HEADER;

typedef struct {
	uint16_t track_uid;
	uint8_t  track_state;
	uint8_t  points_num;
	/* 1LSB=1cm of range, or 1LSB=0.01 degree of angle.*/
	int16_t  x;
	int16_t  y;
	int16_t  z;
	/* vx, vy, vz: 1LSB=1cm/s */
	int16_t  vx;
	int16_t  vy;
	int16_t  vz;
} ClusterTrackElm;

typedef struct {
	PointCloud3D    *motion_points;
	PointCloud3D    *presence_points;
	ClusterTrackElm *tracker_objs;
	uint16_t         motion_points_num;
	uint16_t         presence_points_num;
	uint16_t         tracker_objs_num;
} Detection3D_Data;

typedef struct {
	uint32_t  proc_frame_num;
	uint32_t  proc_time_us;
} Detection3D_State;


#define POINT_DATA_SIZE	(3072)

int mmw_ctrl_data_point_report_cb(void *mmw_data, void *arg);

int mmw_objs_data_report(uint32_t frame_idx, MMW_REPORT_DATA *motion, MMW_REPORT_DATA *micro, MMW_REPORT_DATA *track);

/* obtain the skip frame status,it has been completed when returning to 0, skip RADAR_ANALYSIS_SKIP_FRAME_NUM frame after call mmw_ctrl_start() */
void radar_analysis_reset_skip_frame_status(void);

/**
 * @brief Set the azimuth output range for point cloud reporting.
 *
 * @param min_azi_deg Minimum azimuth in degrees.
 * @param max_azi_deg Maximum azimuth in degrees.
 *
 * @return 0 on success.
 */
uint8_t mmw_set_g_azimuth_output_range_phase(int8_t min_azi_deg, int8_t max_azi_deg);

/**
 * @brief Set the elevation output range for point cloud reporting.
 *
 * @param min_ele_deg Minimum elevation in degrees.
 * @param max_ele_deg Maximum elevation in degrees.
 *
 * @return 0 on success.
 */
uint8_t mmw_set_g_elevation_output_range_phase(int8_t min_ele_deg, int8_t max_ele_deg);

/**
 * @brief Initialize point cloud reporting and its related processing resources.
 *
 * Initializes the motion point cloud pipeline. When presence point cloud
 * reporting is enabled, it also initializes and restarts the presence point
 * cloud pipeline, applies the configured azimuth/elevation output range,
 * CFAR/auto-gain settings, and antenna alignment.
 *
 * @return 0 on success, or a non-zero error code if initialization failed.
 */
int mmw_point_cloud_report_init();

/**
 * @brief Deinitialize point cloud reporting and release its related processing resources.
 *
 * Deinitializes the motion point cloud pipeline. When presence point cloud
 * reporting is enabled, it also deinitializes the presence point cloud
 * data report and pipeline.
 *
 * @return 0 on success.
 */
int mmw_point_cloud_report_deinit();

/**
 * @brief Wait for the current MMW callback to return.
 *
 * Blocks until the MMW event process has completed after the sensor stops,
 * with a maximum timeout of 200 ms. Call this before releasing memory or
 * resources that may still be used by the last callback.
 */
void mmw_wait_for_mmw_callback_returns(void);
#ifdef __cplusplus
}
#endif


#endif


