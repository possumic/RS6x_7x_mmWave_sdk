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

#include "hal_flash.h"

#include "ota.h"
#include "ota_utils.h"

#include "ota_hst_hif.h"
#include "ota_hst_hif_com.h"


#ifndef CONFIG_OTA_HST_LOG_LEVEL
#define CONFIG_OTA_HST_LOG_LEVEL        LEVEL_DBG
#endif

#define LOG_MODULE                      "OTA_HST"
#define LOG_LEVEL                       CONFIG_OTA_HST_LOG_LEVEL

#include "log.h"

/* Private typedef.
 * ----------------------------------------------------------------------------
 */

/* Private defines.
 * ----------------------------------------------------------------------------
 */
#define CFG_WRITE_IMAGE_MAX             256
#define OTA_HIF_WRITE_EXMSG_SIZE        (sizeof(uint32_t) + sizeof(uint16_t))
#define OTA_HIF_WRITE_RSP_SIZE          (sizeof(uint8_t)  + sizeof(uint32_t))

/* Private macros.
 * ----------------------------------------------------------------------------
 */
#define OTA_HST_RSP_TO                  8000

#define OTA_HIF_CMD_BUFF_SIZE           32
#define OTA_HIF_RSP_BUFF_SIZE           32

/* Private variables.
 * ----------------------------------------------------------------------------
 */

/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */
static HAL_Status_t ota_HIF_GetStoreImage(uint32_t offset, uint8_t *pbuff, uint32_t size);

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

HAL_Status_t ota_hst_hif_init(void)
{
    ota_hst_hif_com_init();
    return 0;
}


HAL_Status_t OTA_HIF_GetUpgradeInfo(OTA_Info_t *pinfo)
{
    int ret = 0;

    uint8_t  rspMsg;
    uint8_t  cmdBuff[OTA_HIF_CMD_BUFF_SIZE];
    uint8_t  rspBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;

    //LOG_INF("OTA_HIF_GetUpgradeInfo");

    /* msg + subMsg
     */
    cmdBuff[0] = OTA_HIF_CMD_SUB_UPG_INF;
    cmdLen     = 1;

    ret = ota_hif_com_send(OTA_HIF_CMD_GET_INF, cmdBuff, cmdLen, OSI_WAIT_FOREVER);
    if (ret <= 0) {
        LOG_INF("OTA HIF Send Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    /* msg + subMsg + status + ota_info
     */
    rspLen = 1 + sizeof(OTA_Info_t);
    ret = ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO);
    if (ret <= 0) {
        LOG_INF("OTA HIF Transfer Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    if (rspMsg != OTA_HIF_CMD_GET_INF) {
        LOG_INF("HIF CMD Error %02X", rspMsg);
        return HAL_STATUS_ERROR;
    }

    if (rspBuff[0] != 0) {
        LOG_INF("HIF RSP Status Error %02X", rspBuff[0]);
        return HAL_STATUS_ERROR;
    }

    OTA_Info_t * pOtaInfo = (OTA_Info_t *)&rspBuff[1];
    pinfo->area_size         = pOtaInfo->area_size;
    pinfo->version.minorR    = pOtaInfo->version.minorR   ;
    pinfo->version.typeR     = pOtaInfo->version.typeR    ;
    pinfo->version.projectM  = pOtaInfo->version.projectM ;
    pinfo->version.numberM   = pOtaInfo->version.numberM  ;
    pinfo->version.minorM    = pOtaInfo->version.minorM   ;
    pinfo->version.majorV    = pOtaInfo->version.majorV   ;
    pinfo->version.minorV    = pOtaInfo->version.minorV   ;
    pinfo->version.revisionV = pOtaInfo->version.revisionV;


    return HAL_STATUS_OK;
}


HAL_Status_t OTA_HIF_GetConfirmInfo(uint8_t *pinfo)
{
    int ret = 0;

    uint8_t  rspMsg;
    uint8_t  cmdBuff[OTA_HIF_CMD_BUFF_SIZE];
    uint8_t  rspBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;

    //LOG_INF("OTA_HIF_GetUpgradeInfo");

    /* msg + subMsg
     */
    cmdBuff[0] = OTA_HIF_CMD_SUB_CFM_INF;
    cmdLen     = 1;

    ret = ota_hif_com_send(OTA_HIF_CMD_GET_INF, cmdBuff, cmdLen, OSI_WAIT_FOREVER);
    if (ret <= 0) {
        LOG_INF("OTA HIF Send Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    /* msg + status + confirmed (0: not; 1: yes)
     */
    rspLen = 1 + 1;
    ret = ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO);
    if (ret <= 0) {
        LOG_INF("OTA HIF Transfer Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    if (rspBuff[0] != 0) {
        LOG_INF("HIF RSP Status Error %02X", rspBuff[0]);
        return HAL_STATUS_ERROR;
    }

    *pinfo = rspBuff[1];


    return HAL_STATUS_OK;
}


HAL_Status_t OTA_HIF_VerifyImage(void)
{
    int ret = 0;

    uint8_t  rspMsg;
    uint8_t  cmdBuff[OTA_HIF_CMD_BUFF_SIZE];
    uint8_t  rspBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;

    //LOG_INF("OTA_HIF_GetUpgradeInfo");

    /* msg + subMsg
     */
    cmdBuff[0] = OTA_HIF_CMD_SUB_REQ_VER;
    cmdLen     = 1;

    ret = ota_hif_com_send(OTA_HIF_CMD_REQ_UPG, cmdBuff, cmdLen, OSI_WAIT_FOREVER);
    if (ret <= 0) {
        LOG_INF("OTA HIF Send Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    /* msg + status
     */
    rspLen = 1;
    ret = ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO);
    if (ret <= 0) {
        LOG_INF("OTA HIF Transfer Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    if (rspBuff[0] != 0) {
        LOG_INF("HIF RSP Status Error %02X", rspBuff[0]);
        return HAL_STATUS_ERROR;
    }


    return HAL_STATUS_OK;
}


HAL_Status_t OTA_HIF_ReqUpgrade(const OTA_UpgradeMode_t type)
{
    int ret = 0;

    uint8_t  rspMsg;
    uint8_t  cmdBuff[OTA_HIF_CMD_BUFF_SIZE];
    uint8_t  rspBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;

    //LOG_INF("OTA_HIF_GetUpgradeInfo");

    /* msg + subMsg + data(test/perm)
     */
    cmdBuff[0] = OTA_HIF_CMD_SUB_REQ_UPG;
    cmdBuff[1] = type;
    cmdLen     = 2;

    ret = ota_hif_com_send(OTA_HIF_CMD_REQ_UPG, cmdBuff, cmdLen, OSI_WAIT_FOREVER);
    if (ret <= 0) {
        LOG_INF("OTA HIF Send Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    /* msg + status
     */
    rspLen = 1;
    ret = ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO);
    if (ret <= 0) {
        LOG_INF("OTA HIF Transfer Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    if (rspBuff[0] != 0) {
        LOG_INF("HIF RSP Status Error %02X", rspBuff[0]);
        return HAL_STATUS_ERROR;
    }


    return HAL_STATUS_OK;
}


HAL_Status_t OTA_HIF_ConfirmedImage(void)
{
    int ret = 0;

    uint8_t  rspMsg;
    uint8_t  cmdBuff[OTA_HIF_CMD_BUFF_SIZE];
    uint8_t  rspBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;

    //LOG_INF("OTA_HIF_GetUpgradeInfo");

    /* msg + subMsg
     */
    cmdBuff[0] = OTA_HIF_CMD_SUB_REQ_CFM;
    cmdLen     = 1;

    ret = ota_hif_com_send(OTA_HIF_CMD_REQ_UPG, cmdBuff, cmdLen, OSI_WAIT_FOREVER);
    if (ret <= 0) {
        LOG_INF("OTA HIF Send Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    /* msg + status
     */
    rspLen = 1;
    ret = ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO);
    if (ret <= 0) {
        LOG_INF("OTA HIF Transfer Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    if (rspBuff[0] != 0) {
        LOG_INF("HIF RSP Status Error %02X", rspBuff[0]);
        return HAL_STATUS_ERROR;
    }


    return HAL_STATUS_OK;
}

HAL_Status_t OTA_HIF_ResetDevice(void)
{
    int ret = HAL_STATUS_OK;

    uint8_t  rspMsg;
    uint8_t  cmdBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint8_t  rspBuff[OTA_HIF_WRITE_RSP_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;

    /* msg + subMsg
     */
    cmdBuff[0] = 1;
    cmdLen     = 1;

    ret = ota_hif_com_send(OTA_HIF_CMD_RST_DEV, cmdBuff, cmdLen, OSI_WAIT_FOREVER);
    if (ret <= 0) {
        LOG_INF("OTA HIF Send Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    /* msg + status
     */
    rspLen = 1;
    ret = ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO);
    if (ret <= 0) {
        LOG_INF("OTA HIF Transfer Fail %d", ret);
        return HAL_STATUS_ERROR;
    }

    if (rspBuff[0] != 0) {
        LOG_INF("HIF RSP Status Error %02X", rspBuff[0]);
        return HAL_STATUS_ERROR;
    }


    return HAL_STATUS_OK;
}


HAL_Status_t OTA_HIF_WriteImage(uint32_t storeAddr, uint32_t imgSize)
{
    int status = HAL_STATUS_OK;

    uint8_t  rspMsg;
    uint8_t  *pCmdBuff = NULL;
    uint8_t  rspBuff[OTA_HIF_RSP_BUFF_SIZE];
    uint16_t cmdLen = 0;
    uint16_t rspLen = 0;


    pCmdBuff = OSI_Malloc(CFG_WRITE_IMAGE_MAX + 8);
    if (pCmdBuff == NULL) {
        return HAL_STATUS_NO_MEM;
    }


    LOG_INF("\t0x%08X 0x%04X %d", 0, 0, 0);

    for (uint32_t ofs = 0, step = 0; ofs < imgSize; ofs += step) {
        {
            const uint32_t res = imgSize - ofs;
            step = res < CFG_WRITE_IMAGE_MAX ? res : CFG_WRITE_IMAGE_MAX;
        }

        /*
         * offset [4B] + len [2B] + data
         */
        *(uint32_t *)&pCmdBuff[0] = ofs;
        *(uint16_t *)&pCmdBuff[4] = (uint16_t)step;

        status = ota_HIF_GetStoreImage(storeAddr + ofs, &pCmdBuff[6], step);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("Get store img fail %d", status);
            break;
        }

        cmdLen = 6 + step;
        if (ota_hif_com_send(OTA_HIF_CMD_WR_IMG, pCmdBuff, cmdLen, OSI_WAIT_FOREVER) <= 0) {
            LOG_ERR("Send fail %d", status);
            status = HAL_STATUS_ERROR;
            break;
        }


        /*
         * status (1 B)
         * offset (4 B)
         */
        rspLen = 1 + sizeof(uint32_t);
        if (ota_hif_com_recv(&rspMsg, rspBuff, rspLen, OTA_HST_RSP_TO) <= 0) {
            LOG_ERR("Resv fail 0x%x", status);
            status = HAL_STATUS_ERROR;
            break;
        }

        if (rspMsg != OTA_HIF_CMD_WR_IMG) {
            LOG_ERR("HIF CMD Error %02X", rspMsg);
            status = HAL_STATUS_ERROR;
            break;
        }

        if (rspBuff[0] != 0) {
            LOG_ERR("HIF RSP Status Error %02X", rspBuff[0]);
            status = HAL_STATUS_ERROR;
            break;
        }

        if ((*(uint32_t *)&rspBuff[1]) != ofs) {
            LOG_ERR("HIF RSP offset Error %08X", (*(uint32_t *)&rspBuff[1]));
            status = HAL_STATUS_ERROR;
            break;
        }

        LOG_INF("\033[1A" "\t0x%08X 0x%04X %d%%",
                ofs, step, ((ofs + step) * 100) / imgSize);

    }


    OSI_Free(pCmdBuff);

    return status;
}


static HAL_Status_t ota_HIF_GetStoreImage(uint32_t offset, uint8_t *pbuff, uint32_t size)
{
    HAL_Dev_t *pFlashDev = HAL_DEV_Find(HAL_DEV_TYPE_FLASH, 0);
    if (pFlashDev == NULL) {
        return HAL_STATUS_ERROR;
    }


    return HAL_FLASH_Read(pFlashDev, offset, pbuff, size);
}

/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
