/**
 ******************************************************************************
 * @file    main.c
 * @brief   main define.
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
#include "hal_can.h"

#include "log.h"

/* Private typedef.
 * ----------------------------------------------------------------------------
 */

typedef struct {
    CAN_FrameHeader_t hdr;
    uint8_t *data;
} canFrame_t;

#if CONFIG_CAN_FD_ENABLE
#define CAN_DATA_BUFF_SIZE          64
#else
#define CAN_DATA_BUFF_SIZE          8
#endif

#define CAN_RX_FRAME_MAX            8

typedef struct {
    OSI_Queue_t MsgQueue;
    OSI_Semaphore_t TxSem;

    canFrame_t rxCanFrame[CAN_RX_FRAME_MAX];
    uint8_t rxCanFrameIdx_in;
    uint8_t rxCanFrameIdx_out;

    canFrame_t txCanFrame;

    uint32_t tick;
} canCtrl_t;


/* Private defines.
 * ----------------------------------------------------------------------------
 */

/* Private macros.
 * ----------------------------------------------------------------------------
 */
#define CAN_WAIT_TX_TIMEOUT             8000

#define CAN_MSG_NULL                    0
#define CAN_MSG_RX_FRAME                1
#define CAN_MSG_TICK                    2
#define CAN_MSG_ERR                     3

/* Private variables.
 * ----------------------------------------------------------------------------
 */
static canCtrl_t canCtrl;
static uint8_t rxCanDataBuf[CAN_RX_FRAME_MAX][CAN_DATA_BUFF_SIZE];
static uint8_t txCanDataBuf[CAN_DATA_BUFF_SIZE];

#if CONFIG_CAN_PM
static struct wakelock canPmDev = {0x00};
static uint8_t pmLockCtrlCnt = 0;
static uint8_t isPmLock = 0;
#endif
/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */
static void canIRQ(HAL_Dev_t * pDevice, void *arg);
int32_t CAN_Transmit(HAL_Dev_t *pCanDev, CAN_FrameHeader_t *pHdr, uint8_t * pData, int32_t size, uint32_t timeout);
static void CAN_TickThread(void *arg);

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

int main(void)
{
    LOG_PRINT("CAN Demo\n");
    LOG_PRINT("-----------------------------\n");
#if CONFIG_CAN_FD_ENABLE
    LOG_PRINT("CAN FD\n");
#else
    LOG_PRINT("STD CAN\n");
#endif
    LOG_PRINT("CAN Node %d\n", CAN_TEST_NODE_IDX);

    LOG_PRINT("STD FRAME ID       0x%03X\n", CAN_ID_STD_FRAME_RX);
    LOG_PRINT("STD FRAME ID MASK  0x%03X\n", CAN_ID_STD_MASK_RX);

    LOG_PRINT("EXT FRAME ID       0x%08X\n", CAN_ID_EXT_FRAME_RX);
    LOG_PRINT("EXT FRAME ID MASK  0x%08X\n", CAN_ID_EXT_MASK_RX);

    LOG_PRINT("STD FRAME ID(TICK) 0x%03X\n", CAN_ID_STD_FRAME_TX_TICK);
    LOG_PRINT("TICK PERIOD MS     %d\n",     CAN_TICK_PERIOD_MS);
    LOG_PRINT("-----------------------------\n");

    for (uint8_t i = 0; i < CAN_RX_FRAME_MAX; i++) {
        canCtrl.rxCanFrame[i].data = rxCanDataBuf[i];
    }

    for (uint8_t i = 0; i < CAN_DATA_BUFF_SIZE; i++) {
        txCanDataBuf[i] = i;
    }
    canCtrl.txCanFrame.data = txCanDataBuf;

    do {
        HAL_Status_t status = HAL_STATUS_OK;

        HAL_Dev_t *pCanDev = HAL_DEV_Find(HAL_DEV_TYPE_CAN, 0);
        if (pCanDev == NULL) {
            pCanDev = HAL_CAN_Init(0);
            if (pCanDev == NULL) {
                LOG_PRINT("CAN init Fail\n");
                break;
            }
        }

        CAN_InitParam_t canInitParam = {
#if CONFIG_CAN_FD_ENABLE
            /* baudrate: 500K, Sample point: 81.25% */
            .ClkPresc       = 0,    /* ClkPresc + 1 */
            .SyncJumpWidth  = 3,    /* SyncJumpWidth + 1 */
            .TimeSeg1       = 49,   /* TimeSeg1 + 2 */
            .TimeSeg2       = 12,   /* TimeSeg2 + 1 */

            /* baudrate: 2M, Sample point: 81.25% */
            .FDMode             = CAN_FD_MODE_ISO,
            .FDClkPresc         = 0,    /* FDClkPresc + 1 */
            .FDSyncJumpWidth    = 1,    /* FDSyncJumpWidth + 1 */
            .FDTimeSeg1         = 10,   /* FDTimeSeg1 + 2 */
            .FDTimeSeg2         = 3,    /* FDTimeSeg2 + 1 */

            .TxDelayComp    = 8,
            .RxDelayComp    = 8,
#else
            /* baudrate: 1000K, Sample point: 81.25% */
            .ClkPresc       = 0,    /* ClkPresc + 1 */
            .SyncJumpWidth  = 3,    /* SyncJumpWidth + 1 */
            .TimeSeg1       = 23,   /* TimeSeg1 + 2 */
            .TimeSeg2       = 6,    /* TimeSeg2 + 1 */
#endif
            .RecvOverMode   = CAN_RECV_OVER_MODE_OVERWRITEN,
            .RecvFFOThresh  = 2,
        };

        status = HAL_CAN_Open(pCanDev, &canInitParam);
        if (status != HAL_STATUS_OK) {
            LOG_PRINT("CAN open Fail %d\n", status);
            break;
        }

        LOG_PRINT("1. CAN init&open success. baudrate: 1000K\n");

        /* demo process */
        OSI_Status_t osStatus = OSI_STATUS_OK;
        OSI_QueueSetInvalid(&canCtrl.MsgQueue);
        osStatus = OSI_QueueCreate(&canCtrl.MsgQueue, 5, sizeof(uint32_t));
        if (osStatus != OSI_STATUS_OK) {
            LOG_PRINT("Create queue Fail %d\n", osStatus);
            break;
        }

        OSI_SemaphoreIsValid(&canCtrl.TxSem);
        osStatus = OSI_SemaphoreCreateBinary(&canCtrl.TxSem);
        if (osStatus != OSI_STATUS_OK) {
            LOG_PRINT("Create queue Fail %d\n", osStatus);
            break;
        }

        OSI_Thread_t xHandle;
        OSI_ThreadSetInvalid(&xHandle);
        osStatus = OSI_ThreadCreate(&xHandle,
                                    "can tick thread",
                                    CAN_TickThread,
                                    NULL,
                                    6,
                                    1024);

        if (osStatus != OSI_STATUS_OK) {
            LOG_PRINT("Create task Fail %d\n", osStatus);
            break;
        }

        LOG_PRINT("2. Create os resources success.\n");

        CAN_Acf_t canAFC;
        canAFC.enable = 1;
        canAFC.idMsk = CAN_ID_STD_MASK_RX;
        canAFC.idVal = CAN_ID_STD_FRAME_RX;
        canAFC.mode = CAN_ACF_MODE_STD_ONLY;
        status = HAL_CAN_SetACF(pCanDev, 0, &canAFC);
        if (status != HAL_STATUS_OK) {
            LOG_PRINT("CAN add AFC Fail %d\n", status);
            break;
        }

        canAFC.enable = 1;
        canAFC.idMsk = CAN_ID_EXT_MASK_RX;
        canAFC.idVal = CAN_ID_EXT_FRAME_RX;
        canAFC.mode = CAN_ACF_MODE_EXT_ONLY;
        status = HAL_CAN_SetACF(pCanDev, 1, &canAFC);
        if (status != HAL_STATUS_OK) {
            LOG_PRINT("CAN add AFC Fail %d\n", status);
            break;
        }

        LOG_PRINT("3. CAN add AFC success.\n");

        HAL_Callback_t canCallback = {
            .cb = canIRQ,
            .arg = &canCtrl,
        };

        status = HAL_CAN_RegisterIRQ(pCanDev, &canCallback);
        if (status != HAL_STATUS_OK) {
            LOG_PRINT("CAN register irq Fail %d\n", status);
            break;
        }

        HAL_CAN_EnableIRQ(pCanDev, CAN_INTR_ERR | CAN_INTR_TX | CAN_INTR_RX | CAN_INTR_BUS_ERR);

        uint32_t msg;
        do {
            OSI_QueueReceive(&canCtrl.MsgQueue, &msg, OSI_WAIT_FOREVER);

            switch (msg) {
                case CAN_MSG_RX_FRAME: {
                    while (canCtrl.rxCanFrameIdx_out != canCtrl.rxCanFrameIdx_in) {
                        LOG_PRINT("\nCan_%d rx:\n", CAN_TEST_NODE_IDX);
                        LOG_PRINT("ID: 0x%08X\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.ID);
                        LOG_PRINT("LEN: %d\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.LEN);
                        LOG_PRINT("IDE: %d\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.IDE);
                        LOG_PRINT("RTR: %d\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.RTR);
#if CONFIG_CAN_FD_ENABLE
                        LOG_PRINT("FDF: %d\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.FDF);
                        LOG_PRINT("BRS: %d\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.BRS);
                        LOG_PRINT("ESI: %d\n", canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.ESI);
#endif
                        LOG_HEX(canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].data,
                                canCtrl.rxCanFrame[canCtrl.rxCanFrameIdx_out].hdr.LEN,
                                "Datas:");

                        canCtrl.rxCanFrameIdx_out++;
                        if (canCtrl.rxCanFrameIdx_out >= CAN_RX_FRAME_MAX) {
                            canCtrl.rxCanFrameIdx_out = 0;
                        }
                    }

                    break;
                }
                case CAN_MSG_TICK: {
                    static uint8_t dataLen = 0;

                    static uint8_t isExtId = 0;
                    static uint32_t canId_low4Bit = 0;
                    static uint32_t canId_high4Bit = 0;
                    static uint32_t canId;

                    if (isExtId) {
                        isExtId = 0;
                        canId = CAN_ID_STD_FRAME_TX_TICK;
                    } else {
                        isExtId = 1;
                        canId = CAN_ID_EXT_FRAME_TX_TICK;
                    }

                    canId_low4Bit = (canId_low4Bit + 1) & 0xF;

                    if (canId_high4Bit == 0) {
                        canId_high4Bit = 0xF0;
                    } else {
                        canId_high4Bit = 0;
                    }

                    canId = (canId & 0xFFFFFFF0) | canId_low4Bit;
                    canId |= canId_high4Bit;

                    if (dataLen == 8) {
                        dataLen = 12;
                    } else if (dataLen == 12) {
                        dataLen = 16;
                    } else if (dataLen == 16) {
                        dataLen = 20;
                    } else if (dataLen == 20) {
                        dataLen = 24;
                    } else if (dataLen == 24) {
                        dataLen = 32;
                    } else if (dataLen == 32) {
                        dataLen = 48;
                    } else if (dataLen == 48) {
                        dataLen = 64;
                    } else if (dataLen == 64) {
                        dataLen = sizeof(canCtrl.tick);     // 4
                    } else if (dataLen < 8) {
                        dataLen++;
                    }

                    LOG_PRINT("\nCAN tick %d\n", canCtrl.tick);
                    OSI_Memcpy(canCtrl.txCanFrame.data,
                                &canCtrl.tick,
                                sizeof(canCtrl.tick));
                    canCtrl.txCanFrame.hdr.ID = canId;
                    canCtrl.txCanFrame.hdr.LEN = dataLen;
                    canCtrl.txCanFrame.hdr.IDE = isExtId;
                    canCtrl.txCanFrame.hdr.RTR = 0;
#if CONFIG_CAN_FD_ENABLE
                    canCtrl.txCanFrame.hdr.FDF = 1;     // Tick used CAN FD
                    canCtrl.txCanFrame.hdr.BRS = 1;
                    canCtrl.txCanFrame.hdr.ESI = 0;
#endif
                    LOG_PRINT("Can_%d tx:\n", CAN_TEST_NODE_IDX);
                    if (isExtId) {
                        LOG_PRINT("ID: 0x%08X\n", canCtrl.txCanFrame.hdr.ID);
                    } else {
                        LOG_PRINT("ID: 0x%03X\n", canCtrl.txCanFrame.hdr.ID);
                    }
                    LOG_PRINT("LEN: %d\n", canCtrl.txCanFrame.hdr.LEN);
                    LOG_PRINT("IDE: %d\n", canCtrl.txCanFrame.hdr.IDE);
                    LOG_PRINT("RTR: %d\n", canCtrl.txCanFrame.hdr.RTR);
#if CONFIG_CAN_FD_ENABLE
                    LOG_PRINT("FDF: %d\n", canCtrl.txCanFrame.hdr.FDF);
                    LOG_PRINT("BRS: %d\n", canCtrl.txCanFrame.hdr.BRS);
                    LOG_PRINT("ESI: %d\n", canCtrl.txCanFrame.hdr.ESI);
#endif
                    LOG_HEX(canCtrl.txCanFrame.data,
                            canCtrl.txCanFrame.hdr.LEN,
                            "Datas:");

                    int retVal = CAN_Transmit(pCanDev,
                                    &(canCtrl.txCanFrame.hdr),
                                    canCtrl.txCanFrame.data,
                                    canCtrl.txCanFrame.hdr.LEN,
                                    CAN_WAIT_TX_TIMEOUT);
                    if (retVal != 0) {
                        LOG_PRINT("CAN_Transmit tick err %d\n", retVal);
                        break;
                    }
                    LOG_IO(CONFIG_LOG_IO_TAG_MASK_CAN_DRIVER, 11, 1, 5);
                    HAL_CAN_StartTransmit(pCanDev, CAN_TRANS_AUTO_RTX | CAN_TRANS_TX_ALL);
                    OSI_SemaphoreWait(&canCtrl.TxSem, CAN_TICK_PERIOD_MS / 3);
                    LOG_IO(CONFIG_LOG_IO_TAG_MASK_CAN_DRIVER, 11, 1, 7);

                    break;
                }
                case CAN_MSG_ERR: {
                    LOG_PRINT("CAN ERROR\n");
                    break;
                }
                default:
                    break;
            }
        } while (1);
    } while (0);


    return 0;
}


uint8_t tmpRxBuff[CAN_DATA_BUFF_SIZE];
static void canIRQ(HAL_Dev_t * pDevice, void *arg)
{
    if ((pDevice == NULL) || (arg == NULL)) {
        return ;
    }

    uint32_t msg;
    uint32_t flag = HAL_CAN_GetIRQFlag(pDevice, CAN_INTR_ERR | CAN_INTR_TX | CAN_INTR_RX | CAN_INTR_BUS_ERR);
    canCtrl_t *pCanCtrl = (canCtrl_t *)arg;
    HAL_Status_t status = HAL_STATUS_OK;

    LOG_IO(CONFIG_LOG_IO_TAG_MASK_CAN_DRIVER, 4, 1, 1);

    if (flag & (CAN_INTR_ERR | CAN_INTR_BUS_ERR)) {
        msg = CAN_MSG_ERR;
        OSI_QueueSend(&pCanCtrl->MsgQueue, &msg, 0);
    }

    CAN_FrameFifoState_t fifoState = FRAME_FIFO_STATE_EMPTY;
    CAN_FrameHeader_t FrameHdr = {0};

    if (flag & CAN_INTR_TX) {
        LOG_IO(CONFIG_LOG_IO_TAG_MASK_CAN_DRIVER, 4, 1, 3);
        OSI_SemaphoreRelease(&pCanCtrl->TxSem);
        HAL_CAN_ClearIRQFlag(pDevice, CAN_INTR_TX);
    }

    if (flag & CAN_INTR_RX) {
        LOG_IO(CONFIG_LOG_IO_TAG_MASK_CAN_DRIVER, 4, 1, 5);
        do {
            fifoState = HAL_CAN_GetFrameFIFOState(pDevice, CAN_DIR_RX);
            if (fifoState == FRAME_FIFO_STATE_EMPTY) {
                break;
            }
            status = HAL_CAN_ReadFrame(pDevice, &FrameHdr, tmpRxBuff);
            if (status != HAL_STATUS_OK) {
                LOG_PRINT("Read Frame Error %d\n", status);
                break;
            }

            /* process frame */
            if (FrameHdr.LEN <= CAN_DATA_BUFF_SIZE) {
                pCanCtrl->rxCanFrame[pCanCtrl->rxCanFrameIdx_in].hdr = FrameHdr;
                memcpy(pCanCtrl->rxCanFrame[pCanCtrl->rxCanFrameIdx_in].data, tmpRxBuff, FrameHdr.LEN);

                pCanCtrl->rxCanFrameIdx_in++;
                if (pCanCtrl->rxCanFrameIdx_in >= CAN_RX_FRAME_MAX) {
                    pCanCtrl->rxCanFrameIdx_in = 0;
                }

                if (pCanCtrl->rxCanFrameIdx_in == pCanCtrl->rxCanFrameIdx_out) {
                    pCanCtrl->rxCanFrameIdx_out++;
                    if (pCanCtrl->rxCanFrameIdx_out >= CAN_RX_FRAME_MAX) {
                        pCanCtrl->rxCanFrameIdx_out = 0;
                    }
                }

                msg = CAN_MSG_RX_FRAME;
                OSI_QueueSend(&pCanCtrl->MsgQueue, &msg, 0);
            } else {
                LOG_PRINT("Data length of can frame is too long\n");
            }
        } while (1);
    }

    HAL_CAN_ClearIRQFlag(pDevice, CAN_INTR_ERR | CAN_INTR_RX | CAN_INTR_BUS_ERR);
}

/**
 * @brief
 * @param pCanDev
 * @param pHdr  header of can frame
 * @param pData data that need to send
 * @param size  size of the data
 * @param timeout
 * @return int32_t: 
 *                  
 */
int32_t CAN_Transmit(HAL_Dev_t *pCanDev, CAN_FrameHeader_t *pHdr, uint8_t *pData, int32_t size, uint32_t timeout)
{
    uint32_t to = 0;
    CAN_FrameFifoState_t fifoState;
    HAL_Status_t status = HAL_STATUS_OK; 

    /* wait tx frame FIFO empt */
    do {
        fifoState = HAL_CAN_GetFrameFIFOState(pCanDev, CAN_DIR_TX);
        if (fifoState == FRAME_FIFO_STATE_EMPTY) {
            break;
        }

        if (timeout != OSI_WAIT_FOREVER) {
            if (to++ >= timeout) {
                return HAL_STATUS_TIMEOUT;
            }
        }
        OSI_MSleep(1);
    } while (1);

    /* write data to frame FIFO */
    if (pHdr->LEN > CAN_DATA_BUFF_SIZE) {
        LOG_PRINT("pHdr->LEN %d > CAN_DATA_BUFF_SIZE %d\n", pHdr->LEN, CAN_DATA_BUFF_SIZE);
        return HAL_STATUS_INVALID_PARAM;
    }

    status = HAL_CAN_WriteFrame(pCanDev, pHdr, pData);
    if (status != HAL_STATUS_OK) {
        LOG_PRINT("CAN write frame Fail %d\n", status);
    }

    return HAL_STATUS_OK;
}


static void CAN_TickThread(void *arg)
{
    uint32_t msg;

#if CONFIG_CAN_PM
    pm_policy_wake_lock(&canPmDev);
    isPmLock = 1;
#endif

    for ( ;; ) {
#if CONFIG_CAN_PM
        canCtrl.tick++;

        if ((canCtrl.tick & 0xF) == 0x7) {
            pm_policy_wake_unlock(&canPmDev);
            isPmLock = 0;
            LOG_PRINT("can sample UN-LOCK pm\n");
        } else if ((canCtrl.tick & 0xF) == 0xF) {
            pm_policy_wake_lock(&canPmDev);
            isPmLock = 1;
            pmLockCtrlCnt = 0;
            LOG_PRINT("can sample LOCK pm\n");
        }

        msg = CAN_MSG_TICK;
        OSI_QueueSend(&canCtrl.MsgQueue, &msg, 0);

        if (isPmLock) {
            OSI_MSleep(CAN_TICK_PERIOD_MS);
        } else {
            OSI_MSleep(CAN_TICK_PERIOD_MS * 2);
        }
#else
        OSI_MSleep(CAN_TICK_PERIOD_MS);
        canCtrl.tick++;
        msg = CAN_MSG_TICK;
        OSI_QueueSend(&canCtrl.MsgQueue, &msg, 0);
#endif

    }
}


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */

