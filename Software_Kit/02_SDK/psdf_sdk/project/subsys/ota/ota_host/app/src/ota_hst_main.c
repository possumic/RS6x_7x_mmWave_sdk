/**
 ******************************************************************************
 * @file    ota_hst_main.c
 * @brief   ota host main define.
 * @verbatim    null
 ******************************************************************************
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
 ******************************************************************************
 */


/* Includes.
 * ----------------------------------------------------------------------------
 */
#include "hal_types.h"
#include "hal_dev.h"

#include "ota_hst_shell.h"

#include "ota_hst_hif.h"
#include "ota_hst_hif_com.h"

#include "ota.h"
#include "ota_utils.h"

#ifndef CONFIG_OTA_HST_LOG_LEVEL
#define CONFIG_OTA_HST_LOG_LEVEL          LEVEL_DBG
#endif

#define LOG_MODULE                        "OTA_HST"
#define LOG_LEVEL                         CONFIG_OTA_HST_LOG_LEVEL

#include "log.h"

/* Private typedef.
 * ----------------------------------------------------------------------------
 */

/* Private defines.
 * ----------------------------------------------------------------------------
 */

/* Private macros.
 * ----------------------------------------------------------------------------
 */

#define CONFIG_OTA_DEVICE_RESET_TO               10

/* Private variables.
 * ----------------------------------------------------------------------------
 */

/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

static int otaHstAuto(const OTA_UpgradeMode_t mode, const uint32_t storeAddr, const uint32_t imgSize)
{
    HAL_Status_t status = HAL_STATUS_OK;
    OSI_Time_t startTime = OSI_TicksToMSecs(OSI_GetTicks());


    do {

        LOG_INF("\n\n-------------------------------------------");
        LOG_INF("OTA Start (store addr: 0x%08X, img size: 0x%08X, mode: %s)\n",
                storeAddr, imgSize, (mode == OTA_UPGRADE_MODE_TEST) ? "test" : "perm");



        /* 0. get version and slot info of device
         */
        OTA_Info_t otaInfo = {0};
        LOG_INF("++[0] Get device infomation");
        status = OTA_HIF_GetUpgradeInfo(&otaInfo);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("\tFAIL");
            break;
        }
        LOG_INF("\tupgrade area size: %d KB", otaInfo.area_size / 1024);
        LOG_INF("\tcurrent image version: R %d.%d M %d.%d.%d V %d.%d.%02X\n",
                otaInfo.version.minorR   ,
                otaInfo.version.typeR    ,
                otaInfo.version.projectM ,
                otaInfo.version.numberM  ,
                otaInfo.version.minorM   ,
                otaInfo.version.majorV   ,
                otaInfo.version.minorV   ,
                otaInfo.version.revisionV);



        /* 1. transmit upgrade img to device
         */
        LOG_INF("++[1] Write upgrade image to device (size: %d KB)", imgSize);
        status = OTA_HIF_WriteImage(storeAddr, imgSize);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("\tFAIL");
            break;
        }



        /* 2. requst device verify the upgrade img
         */
        LOG_INF("++[2] Request device verify upgrade image");
        status = OTA_HIF_VerifyImage();
        if (status != HAL_STATUS_OK) {
            LOG_ERR("\tFAIL");
            break;
        }



        /* 3. requst device set upgrade state
         */
        LOG_INF("++[3] Request device upgrade (%s mode)",
                (mode == OTA_UPGRADE_MODE_TEST) ? "test" : "perm");
        status = OTA_HIF_ReqUpgrade(mode);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("\tFAIL");
            break;
        }



        /* 4. reset device
         */
        LOG_INF("++[4] Reset device and wait device power on");
        status = OTA_HIF_ResetDevice();
        if (status != HAL_STATUS_OK) {
            LOG_ERR("\tFAIL");
            break;
        }

        LOG_INF("\t%2d s", CONFIG_OTA_DEVICE_RESET_TO);
        for (int32_t waitTime = CONFIG_OTA_DEVICE_RESET_TO; waitTime > 0; waitTime--) {
            LOG_INF("\033[1A" "\t%2d s", waitTime);
            OSI_MSleep(1000);
        }



        /* 5. get device img version
         */
        LOG_INF("++[5] Get the upgrade img version");
        status = OTA_HIF_GetUpgradeInfo(&otaInfo);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("\tFAIL");
            break;
        }
        LOG_INF("\tcurrent image version: R %d.%d M %d.%d.%d V %d.%d.%02X\n",
                otaInfo.version.minorR   ,
                otaInfo.version.typeR    ,
                otaInfo.version.projectM ,
                otaInfo.version.numberM  ,
                otaInfo.version.minorM   ,
                otaInfo.version.majorV   ,
                otaInfo.version.minorV   ,
                otaInfo.version.revisionV);



        if (mode == OTA_UPGRADE_MODE_PERM) {
            OSI_Time_t endTime = OSI_TicksToMSecs(OSI_GetTicks());

            LOG_INF("\n\nOTA Done (SUCCESS, time: %d ms)\n", endTime - startTime);
            LOG_INF("-------------------------------------------\n\n");

        } else if (mode == OTA_UPGRADE_MODE_TEST) {
            /* 6. requst device confirm upgrade img
             */
            LOG_INF("++[6] Confirmed this img");
            status = OTA_HIF_ConfirmedImage();
            if (status != HAL_STATUS_OK) {
                LOG_ERR("\tFAIL");
                break;
            }



            /* 7. check device upgrade img confirm state
             */
            LOG_INF("++[7] Check confirmed state");
            uint8_t confirmed = 0;
            status = OTA_HIF_GetConfirmInfo(&confirmed);
            if (status != HAL_STATUS_OK) {
                LOG_ERR("\tFAIL");
                break;
            }
            if (confirmed == 0) {
                LOG_INF("\tConfirmed fail");
                status = HAL_STATUS_ERROR;
                break;
            } else {
                LOG_INF("\tConfirmed success");
            }



            /* 8. reset device
             */
            LOG_INF("++[8] Reset device and wait device power on");
            status = OTA_HIF_ResetDevice();
            if (status != HAL_STATUS_OK) {
                LOG_ERR("\tFAIL");
                break;
            }

            LOG_INF("\t%2d s", CONFIG_OTA_DEVICE_RESET_TO);
            for (int32_t waitTime = CONFIG_OTA_DEVICE_RESET_TO; waitTime > 0; waitTime--) {
                LOG_INF("\033[1A" "\t%2d s", waitTime);
                OSI_MSleep(1000);
            }



            /* 9. get device img version
             */
            LOG_INF("++[9] Get current img version");
            status = OTA_HIF_GetUpgradeInfo(&otaInfo);
            if (status != HAL_STATUS_OK) {
                LOG_ERR("\tFAIL");
                break;
            }
            LOG_INF("\tcurrent image version: R %d.%d M %d.%d.%d V %d.%d.%02X\n",
                    otaInfo.version.minorR   ,
                    otaInfo.version.typeR    ,
                    otaInfo.version.projectM ,
                    otaInfo.version.numberM  ,
                    otaInfo.version.minorM   ,
                    otaInfo.version.majorV   ,
                    otaInfo.version.minorV   ,
                    otaInfo.version.revisionV);



            OSI_Time_t endTime = OSI_TicksToMSecs(OSI_GetTicks());

            LOG_INF("\n\nOTA Done (SUCCESS, time: %d ms)\n", endTime - startTime);
            LOG_INF("-------------------------------------------\n\n");

        }

    } while (0);


    return status;
}

static void otaHstThread(void *arg)
{
    ota_hst_shell_msg_t otaShellMsg;
    OTA_Info_t otaInfo = {0};
    HAL_Status_t status = HAL_STATUS_OK;

    do {
        LOG_INF("OTA Host Shell Init");
        status = ota_hst_shell_init();
        if (status != HAL_STATUS_OK) {
            break;
        }

        LOG_INF("OTA Host HIF Init");
        status = ota_hst_hif_init();
        if (status != HAL_STATUS_OK) {
            break;
        }

    } while (0);


    if (status != HAL_STATUS_OK) {
        LOG_INF("OTA Host Init Fail");
        return;
    } else {
        LOG_INF("OTA Host Init SUCCESS");
    }


    while (1) {
        ota_hst_get_shell_msg(&otaShellMsg);

        switch (otaShellMsg.cmd) {
        case OTA_HST_SHELL_MSG_RESET:
            LOG_INF("Reset Device");
            status = OTA_HIF_ResetDevice();
            if (status != HAL_STATUS_OK) {
                LOG_ERR("FAIL");
            } else {
                LOG_INF("SUCCESS");
            }
            break;

        case OTA_HST_SHELL_MSG_INFO_UPD:
        {
            LOG_INF("Get OTA Info");
            status = OTA_HIF_GetUpgradeInfo(&otaInfo);
            if (status != HAL_STATUS_OK) {
                LOG_ERR("FAIL");
            } else {
                LOG_INF("slot size: %dKB(%d)", otaInfo.area_size / 1024,
                                               otaInfo.area_size);
                LOG_INF("\tVersion: R %d.%d M %d.%d.%d V %d.%d.%02X\n",
                        otaInfo.version.minorR   ,
                        otaInfo.version.typeR    ,
                        otaInfo.version.projectM ,
                        otaInfo.version.numberM  ,
                        otaInfo.version.minorM   ,
                        otaInfo.version.majorV   ,
                        otaInfo.version.minorV   ,
                        otaInfo.version.revisionV);
            }
            break;
        }

        case OTA_HST_SHELL_MSG_INFO_CFM:        // ota state
        {
            LOG_INF("Get Confirmed Info");
            uint8_t cfmInfo;
            status = OTA_HIF_GetConfirmInfo(&cfmInfo);
            if (status != HAL_STATUS_OK) {
                LOG_ERR("FAIL");
            } else {
                LOG_INF("device img: %s (%d)", (cfmInfo == 0) ? "not confirmed" : "is confirmed",
                    cfmInfo);
            }
            break;
        }

        case OTA_HST_SHELL_MSG_REQ_VER:
            LOG_INF("Req Verify");
            status = OTA_HIF_VerifyImage();
            if (status != HAL_STATUS_OK) {
                LOG_INF("FAIL");
            } else {
                LOG_INF("SUCCESS");
            }
            break;

        case OTA_HST_SHELL_MSG_REQ_UPD:
            LOG_INF("Req Upgrade");
            status = OTA_HIF_ReqUpgrade((OTA_UpgradeMode_t)otaShellMsg.param[0]);
            if (status != HAL_STATUS_OK) {
                LOG_INF("FAIL");
            } else {
                LOG_INF("SUCCESS");
            }
            break;

        case OTA_HST_SHELL_MSG_REQ_CFM:
            LOG_INF("Req Confirmed");
            status = OTA_HIF_ConfirmedImage();
            if (status != HAL_STATUS_OK) {
                LOG_INF("FAIL");
            } else {
                LOG_INF("SUCCESS");
            }
            break;

        case OTA_HST_SHELL_MSG_IMAGE:
        {
            const uint32_t addr = otaShellMsg.param[0];
            const int32_t  size = otaShellMsg.param[1] & 0x7FFFFFFF;

            LOG_INF("Write image [0x%08x + %u B]\n", addr, size);
            status = OTA_HIF_WriteImage(addr, size);
            if (status != HAL_STATUS_OK) {
                LOG_INF("FAIL %d\n", status);
            } else {
                LOG_INF("SUCCESS");
            }

            break;
        }


        case OTA_HST_SHELL_MSG_AUTO:
        {
            LOG_INF("Auto OTA %d", otaShellMsg.param[4]);
            for(uint32_t times = 0; times < otaShellMsg.param[4]; times++) {
                LOG_INF("\n[%d] -----------------------", times);
                if ((times & 1) == 0) {
                    status = otaHstAuto((OTA_UpgradeMode_t)otaShellMsg.param[0],
                                        otaShellMsg.param[1],
                                        otaShellMsg.param[3]);
                } else {
                    status = otaHstAuto((OTA_UpgradeMode_t)otaShellMsg.param[0],
                                        otaShellMsg.param[2],
                                        otaShellMsg.param[3]);
                }
                if (status != HAL_STATUS_OK) {
                    LOG_INF("FAIL");
                    break;
                } else {
                    LOG_INF("SUCCESS");
                }

                OSI_MSleep(10000); // wait for device reset
            }
            break;
        }

        default:
            break;
        }
    }
}


int ota_hst_init(void)
{
    LOG_INF("OTA Host Init");

    OSI_Thread_t xHandle;
    OSI_ThreadSetInvalid(&xHandle);
    OSI_Status_t ret = OSI_ThreadCreate(&xHandle,
                                        "ota hst",
                                        otaHstThread,
                                        NULL,
                                        3,
                                        1024);
    if (ret != OSI_STATUS_OK) {
        LOG_PRINT("create ota host thread fail\n");
        return HAL_STATUS_ERROR;
    }

    LOG_INF("OTA Host Done");

    return 0;
}


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
