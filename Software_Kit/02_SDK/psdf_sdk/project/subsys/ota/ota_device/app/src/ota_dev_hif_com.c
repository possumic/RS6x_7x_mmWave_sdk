/**
 ******************************************************************************
 * @file    ota_dev_hif_com.c
 * @brief   ota device hif com define.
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
#include "hif.h"
#include "ota_dev_hif.h"
#include "ota_dev_hif_com.h"


//#ifndef CONFIG_OTA_DEV_LOG_LEVEL
//#define CONFIG_OTA_DEV_LOG_LEVEL          LEVEL_DBG
//#endif

//#define LOG_MODULE                      "OTA_DEV"
//#define LOG_LEVEL                       CONFIG_OTA_DEV_LOG_LEVEL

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

int hif_msg_ota_get_info(HIF_MsgHdr_t *msg)
{
    HAL_Status_t status = HAL_STATUS_OK;
    uint8_t *pCmdData = (uint8_t *)(msg + 1);
    uint8_t *pRspData = HIF_Msg_AckDataPtr(msg);
    uint32_t CmdRspLen = msg->length - 1;

    // LOG_DBG("--> MSG[%d] LEN[%d]", msg->msg_id, msg->length);

    status = ota_dev_hif_handler(msg->msg_id, pCmdData[0], NULL, pRspData, &CmdRspLen);
    if (status != HAL_STATUS_OK) {
        CmdRspLen = 1;
    }

    // LOG_DBG("<-- MSG[%d] LEN[%d] STATUS[%02X]", msg->msg_id, CmdRspLen, status);

    return HIF_MsgResp(msg, CmdRspLen, status);
}


int hif_msg_ota_write_img(HIF_MsgHdr_t *msg)
{
    HAL_Status_t status = HAL_STATUS_OK;
    uint8_t *pCmdData = (uint8_t *)(msg + 1);
    uint8_t *pRspData = HIF_Msg_AckDataPtr(msg);
    uint32_t CmdRspLen = 0;

    if (msg->length <= 6) {                             // 0-3: image offset; 4-5: image lenght; 6-...: image
        status = HAL_STATUS_INVALID_PARAM;
        CmdRspLen = 4;
        *(uint32_t *)pRspData = *(uint32_t *)pCmdData;
    } else {
        status = ota_dev_hif_handler(msg->msg_id, 0, pCmdData, pRspData, &CmdRspLen);
    }

    return HIF_MsgResp(msg, CmdRspLen, status);
}


int hif_msg_ota_req_upg(HIF_MsgHdr_t *msg)
{
    HAL_Status_t status = HAL_STATUS_OK;
    uint8_t *pCmdData = (uint8_t *)(msg + 1);
    uint8_t *pRspData = HIF_Msg_AckDataPtr(msg);
    uint32_t rspDataLen = 0;

    status = ota_dev_hif_handler(msg->msg_id, pCmdData[0], &(pCmdData[1]), pRspData, &rspDataLen);

    return HIF_MsgResp(msg, rspDataLen, status);
}


HAL_Status_t ota_dev_hif_init(void)
{
    HAL_Status_t status = HAL_STATUS_OK;
    HIF_CfgParam_t hifCfgParam;

    HIF_DefaultInitParam(&hifCfgParam, HIF_COM_TYPE_UART, 115200);
    LOG_INF("HIF Init: uart 115200\n");

    status = HIF_Init(&hifCfgParam);
    if (status != HAL_STATUS_OK) {
       LOG_ERR("HIF init fail\n");
       return status;
    }

    status = HIF_MsgHdl_Regist(OTA_HIF_CMD_GET_INF, hif_msg_ota_get_info);
    if (status != HAL_STATUS_OK) {
        LOG_ERR("HIF msg register fail\n");
        return status;
    }

    status = HIF_MsgHdl_Regist(OTA_HIF_CMD_WR_IMG, hif_msg_ota_write_img);
    if (status != HAL_STATUS_OK) {
        LOG_ERR("HIF msg register fail\n");
        return status;
    }

    status = HIF_MsgHdl_Regist(OTA_HIF_CMD_REQ_UPG, hif_msg_ota_req_upg);
    if (status != HAL_STATUS_OK) {
        LOG_ERR("HIF msg register fail\n");
        return status;
    }

    LOG_INF("HIF Init: SUCCESS\n");

    return HAL_STATUS_OK;
}



/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
