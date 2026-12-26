/**
 ******************************************************************************
 * @file    ota_dev_hif.h
 * @brief   ota device hif define.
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

#ifndef _OTA_HIF_HST_H
#define _OTA_HIF_HST_H

/* Includes.
 * ----------------------------------------------------------------------------
 */
#include "hal_types.h"
#include "ota.h"

#ifdef __cplusplus
extern "C" {
#endif


/* Exported types.
 * ----------------------------------------------------------------------------
 */
typedef struct {
    /*! @brief  0=reserve, 1=to device, 2=to host, 3=local msg
        this type is useful for HIF message bridging. */
    uint32_t    type    : 2;

    /*! @brief  bit0: 0=no ACK, 1=need ACK.(1-request，0-ack or indication)
     *          bit1: 0=no encrypt, 1=encrypt.
     *          bit2: 0=no check code, 1=with check code.
     *          bit3: 0=no more, 1=more data.
     *          bit4: 0=no extent header, 1=with extent header.
     *          bit5: 0=checksum, 1=mac32.
     */
    uint32_t    flag    : 6;

    /*! @brief  Message ID */
    uint32_t    msg_id  : 8;

    /*! @brief  Payload length, unit=byte */
    uint32_t    length  : 12;

    /*! @brief  Sequence number and Fragment flag*/
    uint32_t    seq     : 3;
    uint32_t    frag    : 1;
} hif_msg_hdr_t;


typedef struct {
    uint8_t     magic;      /**< magic for determine the UART header. */
    uint8_t     checksum;   /**< checksum for MMW_MSG_HEADER */
} hif_phy_hdr_t;

/* Exported constants.
 * ----------------------------------------------------------------------------
 */
#define OTA_HIF_CMD_RST_DEV                     0x04
#define OTA_HIF_CMD_GET_INF                     0x1A
    #define OTA_HIF_CMD_SUB_UPG_INF                     0x01
    #define OTA_HIF_CMD_SUB_CFM_INF                     0x02
#define OTA_HIF_CMD_WR_IMG                      0x1B
#define OTA_HIF_CMD_REQ_UPG                     0x1C
    #define OTA_HIF_CMD_SUB_REQ_VER                     0x01
    #define OTA_HIF_CMD_SUB_REQ_UPG                     0x02
    #define OTA_HIF_CMD_SUB_REQ_CFM                     0x03



#define HIF_CMD_STATUS_SUCCESS                  0   /**< Cmd Success */
#define HIF_CMD_STATUS_UNSUPPORT                1   /**< Unsupport Cmd */
#define HIF_CMD_STATUS_VERSION                  2   /**< Version not match */
#define HIF_CMD_STATUS_TOOLONG                  3   /**< Message too long */
#define HIF_CMD_STATUS_CHECK                    4   /**< Head or Data check failed */
#define HIF_CMD_STATUS_PARAM                    5   /**< Invalid Param */
#define HIF_CMD_STATUS_REPLAY                   6   /**< Replay message */
#define HIF_CMD_STATUS_AUTH                     7   /**< Auth failed */
#define HIF_CMD_STATUS_LATE                     8   /**< Result need report later */
#define HIF_CMD_STATUS_BUSY                     9   /**< Device is busy now */
#define HIF_CMD_STATUS_STATE                    10  /**< Invalid Device State to process Cmd */
#define HIF_CMD_STATUS_SYSERR                   11  /**< System error in Cmd Handler */
#define HIF_CMD_STATUS_IO                       12  /**< Genenal error */

/* Exported macro.
 * ----------------------------------------------------------------------------
 */
#define HIF_PHY_HEAD_LEN                        (sizeof(hif_phy_hdr_t))
#define HIF_MSG_HEAD_LEN                        (sizeof(hif_msg_hdr_t))
#define HIF_HEAD_LEN                            (HIF_PHY_HEAD_LEN + HIF_MSG_HEAD_LEN)
#define HIF_CHKEC_LEN                           (4)

#define HIF_MSG_TYPE_TO_DEVICE                  1   /**< Message to Device */
#define HIF_MSG_FLAG_REQ_BIT                    (1U << 0)  /**< Req need a ACK to the msg      */
#define HIF_MSG_FLAG_CHECK_BIT                  (1U << 2)  /**< Message with check code        */

#define HIF_PHY_MSG_MAGIC                       0xA5

/* Exported functions.
 * ----------------------------------------------------------------------------
 */
HAL_Status_t ota_hst_hif_init(void);

HAL_Status_t OTA_HIF_ResetDevice(void);

HAL_Status_t OTA_HIF_GetUpgradeInfo(OTA_Info_t *pinfo);

HAL_Status_t OTA_HIF_GetConfirmInfo(uint8_t *pinfo);

HAL_Status_t OTA_HIF_VerifyImage(void);

HAL_Status_t OTA_HIF_ReqUpgrade(const OTA_UpgradeMode_t type);

HAL_Status_t OTA_HIF_ConfirmedImage(void);

HAL_Status_t OTA_HIF_WriteImage(uint32_t addr, uint32_t size);


#ifdef __cplusplus
}
#endif

#endif /* _OTA_HIF_HST_H */

/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
