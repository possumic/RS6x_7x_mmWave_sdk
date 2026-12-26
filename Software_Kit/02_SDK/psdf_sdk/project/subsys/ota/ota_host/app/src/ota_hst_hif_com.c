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
#include "common.h"
#include "ota_hst_hif.h"
#include "ota_hst_hif_com.h"
#include "hal_uart.h"


#ifndef CONFIG_OTA_HST_LOG_LEVEL
#define CONFIG_OTA_HST_LOG_LEVEL          LEVEL_DBG
#endif

#define LOG_MODULE                      "OTA_HST"
#define LOG_LEVEL                       CONFIG_OTA_HST_LOG_LEVEL

#include "log.h"

/* Private typedef.
 * ----------------------------------------------------------------------------
 */
typedef enum {
    TRF_IDLE                = 0,
    TRF_HDR                 = 1,
    TRF_DATA                = 2,
    TRF_CHK                 = 3,
} hif_trf_state_t;

typedef struct {
    uint8_t *           pbuff;
    uint16_t            size;
    uint16_t            offset;
    uint8_t             chk[HIF_CHKEC_LEN];
    uint8_t             hdr[HIF_HEAD_LEN];
    hif_trf_state_t     state;
} ota_com_trf_t;

/* Private defines.
 * ----------------------------------------------------------------------------
 */
#define OTA_COM_SEM_TX_MAX                    5
#define OTA_COM_SEM_RX_MAX                    5

/* Private macros.
 * ----------------------------------------------------------------------------
 */

/* Private variables.
 * ----------------------------------------------------------------------------
 */
static ota_com_trf_t ota_com_tx_trf;
static ota_com_trf_t ota_com_rx_trf;

static OSI_Semaphore_t ota_com_tx_sem;
static OSI_Semaphore_t ota_com_rx_sem;

//static uint8_t ota_com_seq = 0;

HAL_Dev_t *pUartDev = NULL;

/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

static uint8_t checksum8(uint8_t* data, int data_len)
{
    register uint8_t checksum8 = 0;
    while (data_len--) {
        checksum8 += *data++;
    }

    return checksum8;
}

static uint32_t checksum32(uint32_t* data, int data_len)
{
    register uint32_t checksum32 = 0;
    register int dword_len = (data_len >> 2);
    while (dword_len--) {
        checksum32 += *data++;
    }
    data_len = (data_len & 0x3);
    if (data_len) {
        uint32_t mask = (0x00FFFFFF >> ((3 - data_len) << 3));
        checksum32 += *data & mask;
    }

    return checksum32;
}

int ota_com_data_write(uint8_t *pbuff, uint16_t size)
{
    uint16_t idx = 0;

    for (idx = 0; idx < size; idx++) {
        if (HAL_UART_IsTxReady(pUartDev) == 0) {
            break;
        }

        HAL_UART_PutTxData(pUartDev, pbuff[idx]);
    }

    return idx;
}

int ota_com_data_read(uint8_t *pbuff, uint16_t size)
{
    uint16_t idx = 0;

    for (idx = 0; idx < size; idx++) {
        if (HAL_UART_IsRxReady(pUartDev) == 0) {
            break;
        }

        pbuff[idx] = HAL_UART_GetRxData(pUartDev);
    }

    return idx;
}

void user_rx_callback(HAL_Dev_t *dev, void *param)
{
    int rx_len = 0;
    uint8_t tmp;
    bool loop_break = false;
    hif_msg_hdr_t *msg = (hif_msg_hdr_t *)(ota_com_rx_trf.hdr + HIF_PHY_HEAD_LEN);


    do {
        switch (ota_com_rx_trf.state) {
        case TRF_HDR:
            if (ota_com_rx_trf.offset == 1) {
                if (ota_com_rx_trf.hdr[0] != HIF_PHY_MSG_MAGIC) {
                    ota_com_rx_trf.offset = 0;
                }
            } else if (ota_com_rx_trf.offset == HIF_HEAD_LEN) {
                tmp = ~(checksum8(ota_com_rx_trf.hdr, HIF_HEAD_LEN));
                if (tmp == 0) {
                    if (msg->length <= ota_com_rx_trf.size) {
                        ota_com_rx_trf.size = msg->length;
                        ota_com_rx_trf.offset = 0;
                        ota_com_rx_trf.state = TRF_DATA;
                    } else {
                        ota_com_rx_trf.size = 1;
                        ota_com_rx_trf.state = TRF_IDLE;
                        ota_com_rx_trf.pbuff[0] = HIF_CMD_STATUS_TOOLONG;
                        OSI_SemaphoreRelease(&ota_com_rx_sem);
                        // HAL_UART_DisableRxReadyIRQ(dev);
                    }
                } else { /* head check error */
                    ota_com_rx_trf.size = 1;
                    ota_com_rx_trf.state = TRF_IDLE;
                    ota_com_rx_trf.pbuff[0] = HIF_CMD_STATUS_CHECK;
                    OSI_SemaphoreRelease(&ota_com_rx_sem);
                    // HAL_UART_DisableRxReadyIRQ(dev);
                }

                break;
            }

            rx_len = ota_com_data_read(&ota_com_rx_trf.hdr[ota_com_rx_trf.offset], 1);
            if (rx_len <= 0) {
                //OTA_LOG_ERR("RX EMPT\n");
                loop_break = true;
            } else {
                ota_com_rx_trf.offset += rx_len;
            }
            break;

        case TRF_DATA:
            if (ota_com_rx_trf.offset >= ota_com_rx_trf.size) {
                if (msg->flag & HIF_MSG_FLAG_CHECK_BIT) {
                    ota_com_rx_trf.offset = 0;
                    ota_com_rx_trf.state = TRF_CHK;
                } else {
                    ota_com_rx_trf.state = TRF_IDLE;
                    OSI_SemaphoreRelease(&ota_com_rx_sem);
                    // HAL_UART_DisableRxReadyIRQ(dev);
                }

                break;
            }

            rx_len = ota_com_data_read(&ota_com_rx_trf.pbuff[ota_com_rx_trf.offset], 1);
            if (rx_len <= 0) {
                //OTA_LOG_ERR("RX EMPT\n");
                loop_break = true;
                break;
            } else {
                ota_com_rx_trf.offset += rx_len;
            }
            break;

        case TRF_CHK:
            if (ota_com_rx_trf.offset >= HIF_CHKEC_LEN) {
                ota_com_rx_trf.state = TRF_IDLE;

                uint32_t check_calc;
                check_calc = checksum32((uint32_t *)msg, HIF_MSG_HEAD_LEN);
                check_calc += checksum32((uint32_t *)ota_com_rx_trf.pbuff, msg->length);
                if (*(uint32_t *)ota_com_rx_trf.chk != ~check_calc) {
                    ota_com_rx_trf.size = 1;
                    ota_com_rx_trf.pbuff[0] = HIF_CMD_STATUS_CHECK;
                }

                OSI_SemaphoreRelease(&ota_com_rx_sem);
                // HAL_UART_DisableRxReadyIRQ(dev);
                break;
            }

            rx_len = ota_com_data_read(&ota_com_rx_trf.chk[ota_com_rx_trf.offset], 1);
            if (rx_len <= 0) {
                //OTA_LOG_ERR("RX EMPT\n");
                loop_break = true;
            } else {
                ota_com_rx_trf.offset += rx_len;
            }
            break;

        case TRF_IDLE:
        default:
            rx_len = ota_com_data_read(&tmp, 1);
            loop_break = true;
            break;
        }
    } while (!loop_break);
}


void user_tx_callback(HAL_Dev_t *dev, void *param)
{
    int tx_len = 0;
    bool loop_break = false;
    hif_msg_hdr_t *msg = (hif_msg_hdr_t *)(ota_com_tx_trf.hdr + HIF_PHY_HEAD_LEN);


    do {
        switch (ota_com_tx_trf.state) {
            case TRF_HDR:
                if (ota_com_tx_trf.offset >= HIF_HEAD_LEN) {
                    ota_com_tx_trf.offset = 0;
                    ota_com_tx_trf.state = TRF_DATA;
                } else {
                    tx_len = ota_com_data_write(&ota_com_tx_trf.hdr[ota_com_tx_trf.offset], 1);
                    if (tx_len <= 0) {
                        loop_break = true;
                        break;
                    }
                    ota_com_tx_trf.offset += 1;
                }
                break;

            case TRF_DATA:
                if (ota_com_tx_trf.offset >= ota_com_tx_trf.size) {
                    ota_com_tx_trf.offset = 0;
                    if ((msg->flag & HIF_MSG_FLAG_CHECK_BIT) != 0) {
                        ota_com_tx_trf.state = TRF_CHK;
                    } else {
                        ota_com_tx_trf.state = TRF_IDLE;
                        OSI_SemaphoreRelease(&ota_com_tx_sem);
                        HAL_UART_DisableTxReadyIRQ(dev);
                    }
                } else {
                    tx_len = ota_com_data_write(&ota_com_tx_trf.pbuff[ota_com_tx_trf.offset], ota_com_tx_trf.size - ota_com_tx_trf.offset);
                    if (tx_len <= 0) {
                        loop_break = true;
                        break;
                    }
                    ota_com_tx_trf.offset += tx_len;
                }
                break;

            case TRF_CHK:
                if (ota_com_tx_trf.offset >= HIF_CHKEC_LEN) {
                    ota_com_tx_trf.state = TRF_IDLE;
                    OSI_SemaphoreRelease(&ota_com_tx_sem);
                    HAL_UART_DisableTxReadyIRQ(dev);
                } else {
                    tx_len = ota_com_data_write(&ota_com_tx_trf.chk[ota_com_tx_trf.offset], HIF_CHKEC_LEN - ota_com_tx_trf.offset);
                    if (tx_len <= 0) {
                        loop_break = true;
                        break;
                    }
                    ota_com_tx_trf.offset += tx_len;
                }
                break;

            case TRF_IDLE:
            default:
                loop_break = true;
                break;
        }
    } while (!loop_break);
}


int ota_hif_com_send(uint8_t msgid, uint8_t *pbuff, uint16_t size, uint32_t timeout)
{
    int status = 0;
    int tx_len = 0;

    if ((pbuff == NULL) && (size != 0)) {
        LOG_ERR("param error");
        return -HIF_CMD_STATUS_PARAM;
    }

    if (ota_com_tx_trf.state != TRF_IDLE) {
        LOG_ERR("state error");
        return -HIF_CMD_STATUS_STATE;
    }

    hif_msg_hdr_t *pmsg_hdr = (hif_msg_hdr_t *)&ota_com_tx_trf.hdr[HIF_PHY_HEAD_LEN];
    pmsg_hdr->msg_id = msgid;
    pmsg_hdr->length = size;
    pmsg_hdr->seq    = 0;
    pmsg_hdr->flag   = HIF_MSG_FLAG_REQ_BIT;

    if (size != 0) {
        pmsg_hdr->flag |= HIF_MSG_FLAG_CHECK_BIT;
        *(uint32_t *)ota_com_tx_trf.chk = ~(checksum32((uint32_t *)pmsg_hdr,
                                                       HIF_MSG_HEAD_LEN)
                                          + checksum32((uint32_t *)pbuff, size));
    }
    hif_phy_hdr_t *pphy_hdr = (hif_phy_hdr_t *)ota_com_tx_trf.hdr;
    pphy_hdr->checksum = ~(pphy_hdr->magic
                           + checksum8(&ota_com_tx_trf.hdr[HIF_PHY_HEAD_LEN],
                                       HIF_MSG_HEAD_LEN));

    tx_len = ota_com_data_write(ota_com_tx_trf.hdr, HIF_HEAD_LEN);
    if (tx_len <= 0) {
        LOG_ERR("trf error %d", tx_len);
        return -HIF_CMD_STATUS_SYSERR;
    }

    ota_com_tx_trf.pbuff = pbuff;
    ota_com_tx_trf.size = size;

    if (tx_len >= HIF_HEAD_LEN) {
        ota_com_tx_trf.offset = 0;
        ota_com_tx_trf.state = TRF_DATA;
    } else {
        ota_com_tx_trf.offset = tx_len;
        ota_com_tx_trf.state = TRF_HDR;
    }

    HAL_UART_EnableTxReadyIRQ(pUartDev);

    status = OSI_SemaphoreWait(&ota_com_tx_sem, timeout);
    if (status != 0) {
        LOG_ERR("timeout");
        return -HIF_CMD_STATUS_SYSERR;
    }

    return ota_com_tx_trf.size;
}


int ota_hif_com_recv(uint8_t *pmsgid, uint8_t *pbuff, uint16_t size, uint32_t timeout)
{
    int status = 0;

    if ((pbuff == NULL) && (size != 0)) {
        return -1;
    }

    if (ota_com_rx_trf.state != TRF_IDLE) {
        return -2;
    }

    ota_com_rx_trf.pbuff  = pbuff;
    ota_com_rx_trf.size   = size;
    ota_com_rx_trf.offset = 0;
    ota_com_rx_trf.state  = TRF_HDR;

    HAL_UART_EnableRxReadyIRQ(pUartDev);

    status = OSI_SemaphoreWait(&ota_com_rx_sem, timeout);
    if (status != 0) {
        ota_com_rx_trf.state = TRF_IDLE;
        return -3;
    }

    hif_msg_hdr_t *pmsg_hdr = (hif_msg_hdr_t *)&ota_com_rx_trf.hdr[HIF_PHY_HEAD_LEN];
    *pmsgid = pmsg_hdr->msg_id;

    //LOG_HEX(ota_com_rx_trf.hdr, HIF_HEAD_LEN, "head");
    //LOG_HEX(ota_com_rx_trf.pbuff, ota_com_rx_trf.size, "payload");
    //LOG_HEX(ota_com_rx_trf.chk, HIF_CHKEC_LEN, "tail");


    return ota_com_rx_trf.size;
}


HAL_Status_t ota_hst_hif_com_init(void)
{
    HAL_Status_t status = HAL_STATUS_OK;
    OSI_Status_t osi_status = OSI_STATUS_OK;

    osi_status = OSI_SemaphoreCreate(&ota_com_tx_sem, 0, OTA_COM_SEM_TX_MAX);
    if (osi_status != OSI_STATUS_OK) {
        return osi_status;
    }

    osi_status = OSI_SemaphoreCreate(&ota_com_rx_sem, 0, OTA_COM_SEM_RX_MAX);
    if (osi_status != OSI_STATUS_OK) {
        return osi_status;
    }


    hif_msg_hdr_t *pmsg_hdr = (hif_msg_hdr_t *)&ota_com_tx_trf.hdr[HIF_PHY_HEAD_LEN];
    pmsg_hdr->msg_id = 0;
    pmsg_hdr->type   = HIF_MSG_TYPE_TO_DEVICE;
    pmsg_hdr->flag   = HIF_MSG_FLAG_REQ_BIT | HIF_MSG_FLAG_CHECK_BIT;
    pmsg_hdr->frag   = 0;
    pmsg_hdr->seq    = 0;
    pmsg_hdr->length = 0;

    hif_phy_hdr_t *pphy_hdr = (hif_phy_hdr_t *)ota_com_tx_trf.hdr;
    pphy_hdr->magic = HIF_PHY_MSG_MAGIC;


    UART_InitParam_t uartParam = {
        .baudRate       = 115200,
        .parity         = UART_PARITY_NONE,
        .stopBits       = UART_STOP_BIT_1,
        .dataBits       = UART_DATA_WIDTH_8,
        .autoFlowCtrl   = UART_FLOW_CTRL_NONE
    };
    
    pUartDev = HAL_UART_Init(UART1_ID, &uartParam);
    if (pUartDev == NULL) {
        status = HAL_STATUS_ERROR;
        LOG_PRINT("uart init fail\n");
        return status;
    }
    
    status = HAL_UART_Open(pUartDev);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("uart open fail\n");
        return status;
    }
    
    status = HAL_UART_SetTransferMode(pUartDev, UART_DIR_TX, UART_TRANS_MODE_INTERRUPT);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("set transfer mode fail\n");
        return status;
    }
    status = HAL_UART_SetTransferMode(pUartDev, UART_DIR_RX, UART_TRANS_MODE_INTERRUPT);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("set transfer mode fail\n");
        return status;
    }

    HAL_Callback_t uartRxCb = {
            .cb = user_rx_callback,
            .arg =NULL
        };
    status = HAL_UART_RegisterIRQ(pUartDev, UART_DIR_RX, &uartRxCb);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("register irq callback function fail\n");
        return status;
    }

    HAL_Callback_t uartTxCb = {
            .cb = user_tx_callback,
            .arg =NULL
        };
    status = HAL_UART_RegisterIRQ(pUartDev, UART_DIR_TX, &uartTxCb);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("register irq callback function fail\n");
        return status;
    }

    status = HAL_UART_EnableRxReadyIRQ(pUartDev);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("enable rx interrupt fail\n");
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
