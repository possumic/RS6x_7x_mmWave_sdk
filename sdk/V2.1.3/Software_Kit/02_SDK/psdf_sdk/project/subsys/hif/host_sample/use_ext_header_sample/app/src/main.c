/**
 ******************************************************************************
 * @file    main.c
 * @brief   main define.
 * @verbatim    null
 ******************************************************************************
 * @attention
 *
 * Copyright (C) 2026 POSSUMIC TECHNOLOGY CO., LTD. All rights reserved.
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
 ******************************************************************************
 */


/* Includes.
 * ----------------------------------------------------------------------------
 */
#include "common.h"
#include "host_driver.h"
#include "host_mmw_api.h"

/* Define.
 * ------------------------------------------------------------------------------------------------
 */

#define TEST_HUGE_DATA                          0

/* shell be adapted by user according to its own platform. 
 */

#if (!TEST_HUGE_DATA)

#define HIF_BUS_TYPE                            LLC_BUS_TYPE_SPI
#define HIF_BUS_PARAM                           LLC_BUS_PARAM_SPI
#define HIF_BUS_ID                              0
#define HIF_BUS_SPEED                           16000000

#define HIF_IO_UPD                              4
#define HIF_IO_RST                              5
#define HIF_IO_NOTIFY                           6

#define HIF_PARAM                               0


#define HIF_CFG_EXT_HEADER_ENA                  1

#else

#define HIF_BUS_TYPE                            LLC_BUS_TYPE_SPI
#define HIF_BUS_PARAM                           LLC_BUS_PARAM_QSPI
#define HIF_BUS_ID                              0
#define HIF_BUS_SPEED                           64000000

#define HIF_IO_UPD                              11
#define HIF_IO_RST                              11
#define HIF_IO_NOTIFY                           6

#define HIF_PARAM                               0


#define HIF_CFG_EXT_HEADER_ENA                  1

#endif


/* Types.
 * ------------------------------------------------------------------------------------------------
 */
/* Define.
 * ------------------------------------------------------------------------------------------------
 */
/* Private var.
 * ------------------------------------------------------------------------------------------------
 */
static DEV_HANDLE devHandle  = NULL;

static void Internal_Msg_Report_CB(uint32_t msg_id, uint8_t *payload, uint32_t payload_len, void *arg);


/* Private Functions.
 * ------------------------------------------------------------------------------------------------
 */


int main(void)
{
    int status = HOST_ERRCODE_SUCCESS;

    HOST_LOG_INF("use ext header sample\n");
    HOST_LOG_INF("-------------------------------------------\n");


    do {
        HOST_LOG_INF("1>. Config HIF driver\n");
        DevHw_t devHw;
        HifCfg_t hifCfg = {
            .ext_header_enable      = HIF_CFG_EXT_HEADER_ENA,
        };

        DevHw_Set_DefaultParam(&devHw, HIF_BUS_TYPE, HIF_BUS_PARAM, HIF_BUS_ID, HIF_BUS_SPEED,
                               HIF_IO_UPD, HIF_IO_RST, HIF_IO_NOTIFY, HIF_PARAM);

        status = Host_Driver_Init();
        if (status != HOST_ERRCODE_SUCCESS) {
            HOST_LOG_ERR("init host driver fail(%d)\n", status);
            break;
        }

        status = Host_Device_Regist(&devHandle, &devHw, &hifCfg);
        if (HOST_ERRCODE_SUCCESS != status) {
            HOST_LOG_ERR("regist device1(%p) fail(%d)\n", devHandle, status);
            break;
        }



        HOST_LOG_INF("2>. Register report callback\n");
#if (!TEST_HUGE_DATA)
        status = Mmw_C2_FFTData_Handle_Set(devHandle, Internal_Msg_Report_CB, devHandle);
#else
        status = HIF_Report_Handle_Regist(Host_HIF_Handle_Get(devHandle), 0xC2, Internal_Msg_Report_CB, devHandle);
#endif
        if (status != HOST_ERRCODE_SUCCESS) {
            HOST_LOG_ERR("regist %d report handle fail(%d)\n", HIF_MSG_ID_FFT_DATA, status);
            break;
        }

        status = Mmw_FE_Heartbeat_Handle_Set(devHandle, Internal_Msg_Report_CB, devHandle);
        if (status != HOST_ERRCODE_SUCCESS) {
            HOST_LOG_ERR("regist %d report handle fail(%d)\n", HIF_MSG_ID_HEARTBEAT_DATA, status);
            break;
        }

        status = Mmw_FF_Startup_Handle_Set(devHandle, Internal_Msg_Report_CB, devHandle);
        if (status != HOST_ERRCODE_SUCCESS) {
            HOST_LOG_ERR("regist %d report handle fail(%d)\n", HIF_MSG_ID_STARTUP, status);
            break;
        }



        HOST_LOG_INF("3>. Open HIF driver\n");
        status = Host_Device_Open(devHandle);
        if (status != HOST_ERRCODE_SUCCESS) {
            HOST_LOG_ERR("open device(%p) fail(%d)\n", devHandle, status);
            break;
        }
    } while (0);


    if (status != HOST_ERRCODE_SUCCESS) {
        HOST_LOG_ERR("4>. Init fail, close and deinit driver\n");
        Host_Device_Close(devHandle);
        Host_Device_Unregist(devHandle);
        Host_Driver_Deinit();
    } else {
        HOST_LOG_INF("SUCCESS\n");
    }

    HOST_LOG_INF("-------------------------------------------\n");



    return 0;
}



static void Internal_Msg_Report_CB(uint32_t msg_id, uint8_t *payload, uint32_t payload_len, void *arg)
{
    int status;
    DevState_t devState;
#if (!TEST_HUGE_DATA)
    static uint64_t counter = 0;
    static uint32_t last_frame_idx = 0 - 1;
#endif
    if (msg_id == HIF_MSG_ID_FFT_DATA) {
#if (!TEST_HUGE_DATA)
        FrameHdr_Data_t *frame = (FrameHdr_Data_t *)payload;

        if (frame != NULL) {
            if (frame->frameIdx == last_frame_idx + 1) {
                HOST_LOG_INF("[%llu][%u] device(%p) recved %02X data(%p), len=%u\n",
                                counter++, frame->frameIdx, arg, msg_id, payload, payload_len);
            } else {
                HOST_LOG_ERR("device(%p) recved %02X frame idx are not consecutive!\n", arg, msg_id);
                HOST_LOG_ERR("last frame idx is %u\n", last_frame_idx);
                HOST_LOG_ERR("curr frame idx is %u\n", frame->frameIdx);
            }
            last_frame_idx = frame->frameIdx;
        } else {
            HOST_LOG_ERR("device(%p) recved frame data is NULL!\n", arg);
        }
#endif
    } else if (msg_id == HIF_MSG_ID_HEARTBEAT_DATA) {
        ;
    } else if (msg_id == HIF_MSG_ID_STARTUP) {
        status = Host_Device_Sync_Protocol(arg);
        if (status == HOST_ERRCODE_SUCCESS) {
            HOST_LOG_INF("dev(%p) sync protocol succ!\n", arg);
        } else {
            HOST_LOG_ERR("dev(%p) sync protocol fail! err code=%d\n", arg, status);
        }
        host_os_memset(&devState, 0, sizeof(devState));
        status = Host_Device_GetState(arg, &devState);
        if (status == HOST_ERRCODE_SUCCESS) {
            if (devState.hif_cfg != NULL) {
                HOST_LOG_INF("now ext header: %d\n", devState.hif_cfg->ext_header_enable);
            } else {
                HOST_LOG_ERR("get device state fail, devState.hif_cfg==NULL!\n");
            }
        } else {
            HOST_LOG_ERR("get device state fail(%d)\n", status);
        }
    }
}


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
