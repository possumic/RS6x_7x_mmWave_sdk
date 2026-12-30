/**
 ******************************************************************************
 * @file    main.c
 * @brief   gpadc poll test define.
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
#include "hal_gpadc.h"

#define LOG_MODULE                          "MAIN"
#define LOG_LEVEL                           LEVEL_INF
#include "log.h"

#define TEST_OVR_SAMPLE                     0
#define TEST_OVR_SAMPLE_X                   GPADC_SAMPLE_OVER_16X

#define TEST_ULTRA_OVR_SAMPLE               0

/* Private typedef.
 * ----------------------------------------------------------------------------
 */
/* Private defines.
 * ----------------------------------------------------------------------------
 */
#define TEST_LOOP_TIMES                     (10)

#define TEST_GPADC_PORT                     GPADC_PORT_S
#define TEST_GPADC_IDX                      GPADC_CHANNEL_6

#define TEST_VDDIO                          GPADC_VDDIO_3V3


/* Private macros.
 * ----------------------------------------------------------------------------
 */
/* Private variables.
 * ----------------------------------------------------------------------------
 */
HAL_Dev_t *gpadcDev = NULL;


/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */
/* Exported functions.
 * ----------------------------------------------------------------------------
 */
int main(void)
{
    HAL_Status_t status = HAL_STATUS_OK;
    GPADC_Base_Cfg_t baseCfg;
    uint16_t data;
    uint32_t mvol;

    LOG_PRINT("==================================================\n");
    LOG_PRINT("    test GPADC poll\n");
    LOG_PRINT("--------------------------------------------------\n");

    do {
        gpadcDev = HAL_GPADC_Init(TEST_GPADC_PORT);
        if (gpadcDev != NULL) {
            LOG_INF("initialize GPADC succ, dev=%p\n", gpadcDev);
        } else {
            LOG_ERR("initialize GPADC fail\n");
            status = HAL_STATUS_ERROR;
            break;
        }

        if ((TEST_GPADC_IDX == GPADC_CHANNEL_DCDC) || (TEST_GPADC_IDX == GPADC_CHANNEL_VBAT)) {
            HAL_GPADC_BaseConfig_SetDefaultParam(&baseCfg, TEST_VDDIO, true);
        } else {
            HAL_GPADC_BaseConfig_SetDefaultParam(&baseCfg, TEST_VDDIO, false);
        }
        status = HAL_GPADC_Config(gpadcDev, &baseCfg);
        if (status == HAL_STATUS_OK) {
            LOG_INF("config base configuration succ\n");
        } else {
            LOG_ERR("config base configuration fail, status=%d\n", status);
            break;
        }

#if (TEST_OVR_SAMPLE)
        GPADC_Sample_Over_t smp_ovr = TEST_OVR_SAMPLE_X;
        status = HAL_GPADC_ExtControl(gpadcDev, GPADC_PARAM_TYPE_SET_OVR_SAMPLE, &smp_ovr);
        if (status == HAL_STATUS_OK) {
            LOG_INF("set over sample to %d succ\n", smp_ovr);
        } else {
            LOG_ERR("set over sample to %d fail, status=%d\n", smp_ovr, status);
        }
#endif  /* TEST_OVR_SAMPLE */

#if (TEST_ULTRA_OVR_SAMPLE)
        GPADC_Channel_t smp_utra_ovr_ch = TEST_GPADC_IDX;
        status = HAL_GPADC_ExtControl(gpadcDev, GPADC_PARAM_TYPE_SET_ULTRA_OVR_SAMPLE, &smp_utra_ovr_ch);
        if (status == HAL_STATUS_OK) {
            LOG_INF("set ultra over sample succ\n");
        } else {
            LOG_ERR("set ultra over sample fail, status=%d\n", status);
        }
#endif  /* TEST_ULTRA_OVR_SAMPLE */

        status = HAL_GPADC_Open(gpadcDev, TEST_GPADC_IDX);
        if (status == HAL_STATUS_OK) {
            LOG_INF("open GPADC ch=0x%02X succ\n", TEST_GPADC_IDX);
        } else {
            LOG_ERR("open GPADC ch=0x%02X fail, status=%d\n", TEST_GPADC_IDX, status);
            break;
        }

        for (uint32_t i = 0; i < TEST_LOOP_TIMES; i++) {
            status = HAL_GPADC_Start(gpadcDev);
            if (status != HAL_STATUS_OK) {
                LOG_ERR("[%u/%u]start fail, status=%d\n",
                    i, TEST_LOOP_TIMES, status);
                break;
            }
            status = HAL_GPADC_ReadChannelRaw(gpadcDev, TEST_GPADC_IDX, &data);
            if (status == HAL_STATUS_OK) {
                LOG_INF("[%u/%u]read channel=0x%02X raw data=%u\n",
                    i, TEST_LOOP_TIMES, TEST_GPADC_IDX, data);
            } else {
                LOG_ERR("[%u/%u]read channel=0x%02X fail, status=%d\n",
                    i, TEST_LOOP_TIMES, TEST_GPADC_IDX, status);
                break;
            }
            HAL_GPADC_Stop(gpadcDev);
            status = HAL_GPADC_Raw2MVol(gpadcDev, TEST_GPADC_IDX, &data, &mvol, 1);
            if (status != HAL_STATUS_OK) {
                LOG_ERR("trans data from raw to mvol fail, status=%d\n", status);
                break;
            }
            LOG_INF("mvol=%umV\n", mvol);
            OSI_MSleep(100);
        }
    } while (0);

    LOG_PRINT("--------------------------------------------------\n");
    if (status == HAL_STATUS_OK) {
        LOG_PRINT("sample run success\n");
    } else {
        LOG_PRINT("sample run fail, status=%d\n", status);
    }
    LOG_PRINT("==================================================\n");

    return 0;
}


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */

