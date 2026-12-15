/**
 ******************************************************************************
 * @file    ota_dev_hif.c
 * @brief   ota device hif define.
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
#include "types.h"

#include "hal_board.h"

#include "ota.h"

#include "ota_dev_hif.h"
#include "ota_dev_hif_com.h"


#ifndef CONFIG_OTA_DEV_LOG_LEVEL
#define CONFIG_OTA_DEV_LOG_LEVEL          LEVEL_DBG
#endif

#define LOG_MODULE                      "OTA_DEV"
#define LOG_LEVEL                       CONFIG_OTA_DEV_LOG_LEVEL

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

/* Private variables.
 * ----------------------------------------------------------------------------
 */

/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

HAL_Status_t ota_dev_hif_handler(uint8_t msgId, uint8_t msgSubId, void *pCmdData, void *pRsp, uint32_t *pCmdRspLen)
{
    HAL_Status_t status = HAL_STATUS_OK;

    switch (msgId) {
    case OTA_HIF_CMD_RST_DEV:
    {
        HAL_BOARD_Reset(HAL_RESET_SYS);
        break;
    }

    case OTA_HIF_CMD_GET_INF:
    {
        if (msgSubId == OTA_HIF_CMD_SUB_UPG_INF) {
            OTA_Info_t *pota_info = (OTA_Info_t *)pRsp;
            status = OTA_GetUpgradeInfo(pota_info);
            if (status == 0) {
                *pCmdRspLen = sizeof(OTA_Info_t);
            } else {
                *pCmdRspLen = 0;
            }
        } else if (msgSubId == OTA_HIF_CMD_SUB_CFM_INF) {       // ota state
            status = OTA_ImageIsPermanent();
            uint8_t *pconfirmState = (uint8_t *)pRsp;
            if (status == 0) {
                /* success, not confirmed */
                pconfirmState[0] = 0;
                *pCmdRspLen = 1;
            } else if (status == 1) {
                /* success, confirmed */
                status = 0;
                pconfirmState[0] = 1;
                *pCmdRspLen = 1;
            } else {
                /* error */
                *pCmdRspLen = 0;
            }
        } else {
            status = HAL_STATUS_NOT_SUPPORTED;
            *pCmdRspLen = 0;
        }
        break;
    }

    case OTA_HIF_CMD_WR_IMG: {
        uint8_t *pMsgData = (uint8_t *)pCmdData;
        uint32_t imgOffset = *((uint32_t *)pMsgData);
        uint16_t imgLen = *((uint16_t *)(&(pMsgData[4])));

        if (imgLen == 0) {
            LOG_HEX(pMsgData, 8, "OTA_HIF_CMD_WR_IMG Error");
            status = HAL_STATUS_INVALID_PARAM;
        } else {
            status = OTA_WriteImage(imgOffset, &pMsgData[6], imgLen);
        }

        *(uint32_t *)pRsp = imgOffset;      // datas responsed to host
        *pCmdRspLen = 4;
        break;
    }

    case OTA_HIF_CMD_REQ_UPG:
    {
        switch (msgSubId) {
        case OTA_HIF_CMD_SUB_REQ_VER:
            status = OTA_VerifyImage();
            break;
        case OTA_HIF_CMD_SUB_REQ_UPG:
            OTA_UpgradeMode_t mode = ((uint8_t *)pCmdData)[0];
            status = OTA_RequestUpgrade(mode);
            *pCmdRspLen = 0;
            break;
        case OTA_HIF_CMD_SUB_REQ_CFM:
            status = OTA_ConfirmImage();
            break;
        default:
            status = HAL_STATUS_NOT_SUPPORTED;
            break;
        }
        *pCmdRspLen = 0;
        break;
    }

    default:
        status = HAL_STATUS_NOT_SUPPORTED;
        break;
    }


    //LOG_DBG("<-- Msg[%02X] SubMsg[%02X] Status[%d] CmdLen[%d]", msgId, msgSubId, status, *pCmdRspLen);
    //if (*pCmdRspLen > 0) {
    //    LOG_DBG_HEX(pRsp, *pCmdRspLen, "<-- DATA");
    //}


    return status;
}


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
