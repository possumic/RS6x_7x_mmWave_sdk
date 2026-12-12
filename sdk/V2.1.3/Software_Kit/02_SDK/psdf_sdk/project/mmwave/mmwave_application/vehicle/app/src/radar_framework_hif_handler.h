/**
 **************************************************************************************************
 * @brief   project config define.
 * @attention
 *
 * Copyright (C) 2025 POSSUMIC TECHNOLOGY CO., LTD. All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *    1. Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *    2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the
 *       distribution.
 *    3. Neither the name of POSSUMIC TECHNOLOGY CO., LTD. nor the names of
 *       its contributors may be used to endorse or promote products derived
 *       from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 **************************************************************************************************
 */

#ifndef __RADAR_FRAMEWORK_HIF_HANDLER_H__
#define __RADAR_FRAMEWORK_HIF_HANDLER_H__


#ifdef __cplusplus
extern "C" {
#endif

#include <common.h>
#include "mmw_ctrl.h"
#include "radar_framework.h"

// FRAME CONFIG
#define TLV_R3_DATA_BOX_CONFIG_MIMO_MODE            0x10
#define TLV_R3_DATA_BOX_CONFIG_FRAME_TYPE           0x11
#define TLV_R3_DATA_BOX_CONFIG_START_FREQ           0x12
#define TLV_R3_DATA_BOX_CONFIG_TRIGGER_RANGE        0x13
#define TLV_R3_DATA_BOX_CONFIG_RANGE_RESOLUTION	    0x14
#define TLV_R3_DATA_BOX_CONFIG_MAX_VELOCITY         0x15
#define TLV_R3_DATA_BOX_CONFIG_VEL_RESOLUTION       0x16
#define TLV_R3_DATA_BOX_CONFIG_FRAME_PERIOD         0x17

// POINT CLOUD FILTER CONFIG
#define TLV_R3_DATA_BOX_CONFIG_AZI_OUTPUT_RANGE     0x33
#define TLV_R3_DATA_BOX_CONFIG_ELE_OUTPUT_RANGE     0x34

#define TLV_R3_DATA_BOX_CONFIG_HEATBEAT_PERIOD      0x70

#define TLV_R3_DATA_BOX_CONFIG_PATTERN              0x81
    #define TLV_R3_DATA_BOX_CONFIG_PATTERN_FRAME_A  0x01
    #define TLV_R3_DATA_BOX_CONFIG_PATTERN_FRAME_B  0x02

#define TLV_R3_DATA_BOX_CONFIG_UNSUPPOR_PATTERN_FRAME_A         0x01
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPOR_PATTERN_FRAME_B         0x02
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_MIMO_MODE              0x10
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_FRAME_TYPE             0x11
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_START_FREQ             0x12
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_TRIGGER_RANGE          0x13
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_RANGE_RESOLUTION       0x14
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_MAX_VELOCITY           0x15
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_VEL_RESOLUTION         0x16
#define TLV_R3_DATA_BOX_CONFIG_UNSUPPORT_FRAME_PERIOD           0x17


/**
 * @brief Register hif config callbacks. Before invoke this function, make sure
 *        'mmw_hif_config_handler' and 'mmw_hif_report_handler' are correctly set.
 */
int radar_framework_regist_hif_config_callback(MMW_HIF_CONFIG hif_config_handler, MMW_HIF_CONFIG hif_report_handler);

#ifdef __cplusplus
}
#endif
#endif  // __RADAR_FRAMEWORK_HIF_HANDLER_H__

