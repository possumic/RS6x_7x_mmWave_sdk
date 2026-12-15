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
#include "hal_board.h"

#define LOG_MODULE                          "MAIN"
#define LOG_LEVEL                           LEVEL_INF
#include "log.h"

/* Private typedef.
 * ----------------------------------------------------------------------------
 */
/* Private defines.
 * ----------------------------------------------------------------------------
 */
#define TEST_GPADC_PORT                     GPADC_PORT_S
#define TEST_GPADC_IDX                      GPADC_CHANNEL_6

#define TEST_VDDIO                          GPADC_VDDIO_3V3

#define TEST_BUFFER_SIZE                    (64)

#define TEST_TIME                           (10000)  // 10s


/* Private macros.
 * ----------------------------------------------------------------------------
 */
/* Private variables.
 * ----------------------------------------------------------------------------
 */
static HAL_Dev_t *gpadcDev = NULL;
static uint16_t buffer[TEST_BUFFER_SIZE] = { 0 };

static uint32_t timestamp = 0;


/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */
void test_gpadc_burst_dma_callback(HAL_Dev_t * pDevice, void *arg)
{
    static int32_t counter = TEST_BUFFER_SIZE > 1000 ? -5 : -10;

    if (pDevice == gpadcDev) {
        counter++;
        if (counter == 0) {
            timestamp = HAL_BOARD_GetTime(HAL_TIME_MS);
        }
        if (counter > 0) {
            if (HAL_BOARD_GetTime(HAL_TIME_MS) - timestamp >= TEST_TIME) {
                // This stopping method is only for demo purposes.
                // In actual use, GPADC should be stopped in other threads.
                HAL_GPADC_Stop(pDevice);

                LOG_INF("test %dms burst dma, got %u*%u data\n", TEST_TIME, counter, TEST_BUFFER_SIZE);
                uint32_t total = counter * TEST_BUFFER_SIZE;
                uint32_t per_sec = (uint32_t)((float)total / ((float)TEST_TIME / 1000));
                LOG_INF("sampling rate=%.2fMHz(%uHz)\n", (float)per_sec / 1000 / 1000, per_sec);
            }
        }
    }
}


/* Exported functions.
 * ----------------------------------------------------------------------------
 */
#include "ll_gpadc.h"
int main(void)
{
    HAL_Status_t status = HAL_STATUS_OK;
    GPADC_Base_Cfg_t baseCfg;
    GPADC_Sample_Rate_Cfg_t sampleRateCfg;
    uint32_t sample_rate;
    HAL_Callback_t tmp_cb;

    LOG_PRINT("==================================================\n");
    LOG_PRINT("    test GPADC burst mode use DMA\n");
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
        baseCfg.work_mode = GPADC_MODE_BURST;
        status = HAL_GPADC_Config(gpadcDev, &baseCfg);
        if (status == HAL_STATUS_OK) {
            LOG_INF("config base configuration succ\n");
        } else {
            LOG_ERR("config base configuration fail, status=%d\n", status);
            break;
        }

        sampleRateCfg.src = GPADC_CLK_SOURCE_MSI;
        sampleRateCfg.pre_div = GPADC_CLK_PRE_DIV_2;
        sampleRateCfg.fclk_div = GPADC_FCLK_DIV_1;
        status = HAL_GPADC_SetSampleRate(gpadcDev, &sampleRateCfg);
        if (status == HAL_STATUS_OK) {
            LOG_INF("config sampling rate succ\n");
        } else {
            LOG_ERR("config sampling rate fail, status=%d\n", status);
            break;
        }

        status = HAL_GPADC_GetSampleRate(gpadcDev, &sample_rate);
        if (status == HAL_STATUS_OK) {
            LOG_INF("sampling rate=%u\n", sample_rate);
        } else {
            LOG_ERR("get sampling rate fail, status=%d\n", status);
            break;
        }

        tmp_cb.cb = test_gpadc_burst_dma_callback;
        tmp_cb.arg = NULL;
        status = HAL_GPADC_RegisterIRQ(gpadcDev, TEST_GPADC_IDX,
            GPADC_IRQ_DMA_DONE, NULL, (const HAL_Callback_t *)&tmp_cb);
        if (status == HAL_STATUS_OK) {
            LOG_INF("register GPADC dma done irq succ\n");
        } else {
            LOG_ERR("register GPADC dma done irq fail, status=%d\n", status);
            break;
        }

        status = HAL_GPADC_Open(gpadcDev, TEST_GPADC_IDX);
        if (status == HAL_STATUS_OK) {
            LOG_INF("open GPADC ch=0x%02X succ\n", TEST_GPADC_IDX);
        } else {
            LOG_ERR("open GPADC ch=0x%02X fail, status=%d\n", TEST_GPADC_IDX, status);
            break;
        }

        HAL_GPADC_SetBurstDMABuffer(gpadcDev, buffer, TEST_BUFFER_SIZE);

        status = HAL_GPADC_Start(gpadcDev);
        if (status == HAL_STATUS_OK) {
            LOG_INF("start GPADC succ\n");
        } else {
            LOG_ERR("start GPADC fail, status=%d\n", status);
            break;
        }
    } while (0);

    LOG_PRINT("--------------------------------------------------\n");
    if (status == HAL_STATUS_OK) {
        LOG_PRINT("sample run success\n");
    } else {
        LOG_PRINT("sample run fail, status=%d\n", status);
    }
    LOG_PRINT("==================================================\n");
    LOG_INF("test %dms burst dma...\n", TEST_TIME);

    return 0;
}


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */

