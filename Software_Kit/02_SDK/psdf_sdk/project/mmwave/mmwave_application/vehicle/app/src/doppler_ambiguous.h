/*
 **************************************************************************************************
 *          Copyright (c) 2022 Possumic Technology. all rights reserved.
 **************************************************************************************************
 */
#ifndef _DOPPLER_AMBIGUOUS_H_ 
#define _DOPPLER_AMBIGUOUS_H_

#include <stdint.h>
#include "mmw_ctrl.h"
#include "cfar_casogo.h"

#ifdef WIN32
#include <stdlib.h>
#endif

#ifdef __cplusplus
extern "C" {

#endif
#define DOPPLER_AMBIGUOUS_ENABALE 1
#define CFAR_2D_ENABLE            1
#define MAX_DET_OBJECTS_RAM       512

typedef struct doppler_ambiguous {
	uint16_t cfar2d_range_skip_start; //range num
	uint16_t cfar2d_range_skip_end; //range num
    uint16_t range_num; //range num
    uint16_t doppler_chirps;     //dop num

    float doppler_fast_vmax;  //m/s
    float fast_chirps_deltaVel;  //m/s
    float slow_chirps_deltaVel;  //m/s
    float slow_chirps_deltaVel_inv;  // 1/slow_chirps_deltaVel
} doppler_ambiguous_t;

typedef struct mmw_demo_obj_raw {
	uint16_t maxDetObj;
	uint16_t cfar_dop_snrth;
	uint8_t  cfar_dop_guard;
	uint8_t  cfar_dop_noiselen;
	uint16_t cfar_range_snrth;
	uint8_t  cfar_range_guard;
	uint8_t  cfar_range_noiselen;
    uint16_t numDetObj;
    uint16_t *range_idx;
    uint16_t *dop_idx;
	float    *real_vel;
} mmwave_demo_obj_raw_t;

typedef struct mmw_demo_1d_doppelr_lines {
    uint32_t *doppler_line_mask;
    uint16_t current_index;
    uint16_t doppler_line_mask_len;
} mmw_demo_1d_doppelr_lines_t;

uint32_t mmw_cube_ants_abs_avrg_get(uint32_t range_idx, uint32_t dop_idx);
void mmw_fast_frame_process(CFAR_DATA_TYPE *fast_rd_data, /* rd_data[range][dop] */
	mmwave_demo_obj_raw_t *detobj2D_Raw, doppler_ambiguous_t *ambiguous_param);

void mmw_slow_frame_process(CFAR_DATA_TYPE *fast_rd_data, /* rd_data[range][dop] */
	mmwave_demo_obj_raw_t *detobj2D_Raw, doppler_ambiguous_t *ambiguous_param);

#ifdef __cplusplus
}
#endif

#endif  //_DOPPLER_AMBIGUOUS_H_
