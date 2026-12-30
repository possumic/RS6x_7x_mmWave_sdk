/**
 ******************************************************************************
 * @file       hal_gpadc.c
 * @brief      gpadc hardware abstract layer define source.
 * @verbatim   null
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
#include "hal_types.h"
#include "hal_dev.h"
#include "ll_gpadc.h"
#include "hal_gpadc.h"
#include "irq.h"
#include "hal_board.h"
#include "ll_rcc_dev.h"
#include "hal_efuse.h"
#include "hal_dma.h"

#define LOG_MODULE                      "GPADC"
#define LOG_LEVEL                       LEVEL_ERR
#include "log.h"


/* Private defines.
 * ----------------------------------------------------------------------------
 */
/* Private macros.
 * ----------------------------------------------------------------------------
 */
#define GPADC_ID_GET(ID)                                        (ID >> 8)
#define GPADC_TYPE_GET(ID)                                      (ID & 0XFF)

#define GPADC_TBL(name, tag)                                    GPADC_TBL_(name, tag)
#define GPADC_TBL_(name, tag)                                   _gpadc_ ## name ## _ ## tag
#define GPADC_TBL_NAME(name, tag)                               GPADC_TBL_STR_(GPADC_TBL(name, tag))
#define GPADC_TBL_STR_(str)                                     #str
#define GPADC_TBL_DEFINE(name, tag, ...) \
    static const uint32_t GPADC_TBL(name, tag)[] = { __VA_ARGS__ }
#define GPADC_TBL_LEN(name, tag) \
    (sizeof(GPADC_TBL(name, tag)) / sizeof(GPADC_TBL(name, tag)[0]))
#if (CONFIG_DRIVER_GPADC)
static uint32_t gpadc_table_of(const uint32_t tbl[], uint32_t tbl_len, const char *name, uint32_t idx, uint32_t def);
#define GPADC_TBL_OF(name, tag, idx, def) \
    gpadc_table_of(GPADC_TBL(name, tag), GPADC_TBL_LEN(name, tag), (const char *)GPADC_TBL_NAME(name, tag), (uint32_t)(idx), (uint32_t)(def))
#else
#define GPADC_TBL_OF(name, tag, idx, def)                       (0)
#endif


/* Private typedef.
 * ----------------------------------------------------------------------------
 */
typedef enum {
    GPADC_STATE_UNINIT              = 0U,
    GPADC_STATE_INIT,
    GPADC_STATE_OPEN,
    GPADC_STATE_BUSY,
} GPADC_State_t;

/**
 * @defgroup GPADC_Cal_State_t
 */
enum {
    GPADC_CAL_NULL                  = 0,
    GPADC_CAL_WAIT_DONE,
    GPADC_CAL_DONE
};

typedef struct {
#if (CONFIG_GPADC_CAL_ENA)
    bool                            cal_en;
    uint8_t                         cal_state;  // @refgroup GPADC_Cal_State_t
    uint8_t                         cal_val;
#endif

    GPADC_Sample_Rate_Cfg_t         smp_rate;  // sampling rate

    GPADC_Base_Cfg_t                base;
    GPADC_Ext_Cfg_t                 ext;

    gpadc_timming_t                 timming;

    uint16_t                        trim06;
    uint16_t                        trim24;
} GPADC_Config_t;

typedef struct {
    struct {
        struct {
            uint8_t                 lower                : 1;
            uint8_t                 upper                : 1;
            uint8_t                 data_ready           : 1;
        } ch[GPADC_CHANNEL_NUM];
        uint8_t                     ultra_ovr_data_ready : 1;
        uint8_t                     fifo_not_empty       : 1;
        uint8_t                     fifo_thr             : 1;
        uint8_t                     dma_done             : 1;
    } enable;

    // lower irq parameter
    uint16_t low_thr[GPADC_CHANNEL_NUM];

    // upper irq parameter
    uint16_t high_thr[GPADC_CHANNEL_NUM];

    // data_ready irq parameter

    // ultra_ovr_data_ready irq parameter

    // fifo_not_empty irq parameter

    // fifo_thr irq parameter
    uint8_t fifo_thr;

    // dma_done irq parameter
    uint8_t dma_fifo_thr;

    // callback function and parameter
#define GPADC_IRQ_CH_CALLBACK_LOWER                 (0)
#define GPADC_IRQ_CH_CALLBACK_UPPER                 (1)
#define GPADC_IRQ_CH_CALLBACK_DATA_READY            (2)
#define GPADC_IRQ_CH_CALLBACK_NUM                   (3)
    HAL_Callback_t                  chcb[GPADC_CHANNEL_NUM][GPADC_IRQ_CH_CALLBACK_NUM];
#define GPADC_IRQ_IP_CALLBACK_ULTRA_OVR_DATA_READY  (0)
#define GPADC_IRQ_IP_CALLBACK_FIFO_NOT_EMPTY        (1)
#define GPADC_IRQ_IP_CALLBACK_FIFO_THR              (2)
#define GPADC_IRQ_IP_CALLBACK_DMA_DONE              (3)
#define GPADC_IRQ_IP_CALLBACK_NUM                   (4)
    HAL_Callback_t                  ipcb[GPADC_IRQ_IP_CALLBACK_NUM];
} GPADC_IRQ_State_t;

typedef struct {
    HAL_Dev_t                       device;

    GPADC_Config_t                  config;

    uint32_t                        sample_rate;

    GPADC_State_t                   state;

#define SMP_VAL_MSK_IDX_NORMAL              (0)
#define SMP_VAL_MSK_IDX_UTRA                (1)
#define SMP_VAL_MSK_SIZE                    (2)
    uint32_t                        smp_val_msk[SMP_VAL_MSK_SIZE];  // to mask reg val by resolution
    uint8_t                         smp_val_pos[SMP_VAL_MSK_SIZE];  // to mark the fixed-point decimal places

    uint32_t                        active_ch_msk;

    GPADC_IRQ_State_t               irq;

    HAL_Dev_t                      *dmaDev;
    uint8_t                         dmaChannelId;

    uint16_t                       *burst_dma_buffer;
    uint32_t                        burst_dma_buffer_size;

#if (CONFIG_GPADC_PM)
    uint32_t                        pm_active_ch_msk;
#endif  /* CONFIG_GPADC_PM */
} gpadc_device_t;


/* Private variables.
 * ----------------------------------------------------------------------------
 */
#if (CONFIG_DRIVER_GPADC)

GPADC_TBL_DEFINE(mode, reg,
    [GPADC_MODE_SINGLE]         = LL_GPADC_SIGLE_MODE,
    [GPADC_MODE_SINGLE_CYCLE]   = LL_GPADC_SIGLE_CYCLE_MODE,
    [GPADC_MODE_CONTINUOUS]     = LL_GPADC_CONTINUE_MODE,
    [GPADC_MODE_BURST]          = LL_GPADC_BURST_MODE,
);
// GPADC_TBL_DEFINE(irq, reg,
//     [GPADC_IRQ_LOWER]           = ,
//     [GPADC_IRQ_UPPER]           = ,
//     [GPADC_IRQ_DATA_READY]      = ,
//     [GPADC_IRQ_ULTRA_OVR_DATA_READY]    = ,
//     [GPADC_IRQ_FIFO_NOT_EMPTY]  = ,
//     [GPADC_IRQ_FIFO_THR]        = ,
//     [GPADC_IRQ_DMA_DONE]        = ,
// );
GPADC_TBL_DEFINE(clk_src, reg,
    [GPADC_CLK_SOURCE_LPCLK]    = LL_GPADC_SOURCE_LPCLK,
    [GPADC_CLK_SOURCE_DCXO]     = LL_GPADC_SOURCE_DCXO,
    [GPADC_CLK_SOURCE_MSI]      = LL_GPADC_SOURCE_MSI,
    [GPADC_CLK_SOURCE_PLLDEV]   = LL_GPADC_SOURCE_PLL_DEV,
);
GPADC_TBL_DEFINE(clk_pre_div, reg,
    [GPADC_CLK_PRE_DIV_2]       = LL_GPADC_CLK_PRE_DIV_2,
    [GPADC_CLK_PRE_DIV_4]       = LL_GPADC_CLK_PRE_DIV_4,
    [GPADC_CLK_PRE_DIV_6]       = LL_GPADC_CLK_PRE_DIV_6,
    [GPADC_CLK_PRE_DIV_8]       = LL_GPADC_CLK_PRE_DIV_8,
    [GPADC_CLK_PRE_DIV_10]      = LL_GPADC_CLK_PRE_DIV_10,
    [GPADC_CLK_PRE_DIV_12]      = LL_GPADC_CLK_PRE_DIV_12,
    [GPADC_CLK_PRE_DIV_14]      = LL_GPADC_CLK_PRE_DIV_14,
);
GPADC_TBL_DEFINE(clk_fclk_div, reg,
    [GPADC_FCLK_DIV_1]          = LL_GPADC_CLK_DIV_1,
    [GPADC_FCLK_DIV_2]          = LL_GPADC_CLK_DIV_2,
    [GPADC_FCLK_DIV_4]          = LL_GPADC_CLK_DIV_4,
    [GPADC_FCLK_DIV_8]          = LL_GPADC_CLK_DIV_8,
    [GPADC_FCLK_DIV_16]         = LL_GPADC_CLK_DIV_16,
    [GPADC_FCLK_DIV_32]         = LL_GPADC_CLK_DIV_32,
    [GPADC_FCLK_DIV_64]         = LL_GPADC_CLK_DIV_64,
    [GPADC_FCLK_DIV_128]        = LL_GPADC_CLK_DIV_128,
);
GPADC_TBL_DEFINE(ref_vol_mode, reg,
    [GPADC_REF_VOL_MODE_BG]     = LL_GPADC_VREF_SOURCE_BG,
    [GPADC_REF_VOL_MODE_VDDIO]  = LL_GPADC_VREF_SOURCE_VDDIO,
);
GPADC_TBL_DEFINE(input_shrink, reg,
    [GPADC_INPUT_SHRINK_2_3]    = LL_GPADC_INPUT_SHRINK_SCALE_2_3,
    [GPADC_INPUT_SHRINK_1_2]    = LL_GPADC_INPUT_SHRINK_SCALE_1_2,
    [GPADC_INPUT_SHRINK_1_3]    = LL_GPADC_INPUT_SHRINK_SCALE_1_3,
    [GPADC_INPUT_SHRINK_1_5]    = LL_GPADC_INPUT_SHRINK_SCALE_1_5,
    [GPADC_INPUT_SHRINK_1_9]    = LL_GPADC_INPUT_SHRINK_SCALE_1_9,
);
GPADC_TBL_DEFINE(rcf_bw, reg,
    [GPADC_RCFILTER_BANDWIDTH_NONE]     = LL_GPADC_BANDWITH_RC_OFF,
    [GPADC_RCFILTER_BANDWIDTH_2_M]      = LL_GPADC_BANDWITH_2MHZ,
    [GPADC_RCFILTER_BANDWIDTH_1_M]      = LL_GPADC_BANDWITH_1MHZ,
    [GPADC_RCFILTER_BANDWIDTH_0_5_M]    = LL_GPADC_BANDWITH_0_P_5MHZ,
    [GPADC_RCFILTER_BANDWIDTH_0_25_M]   = LL_GPADC_BANDWITH_0_P_25MHZ,
    [GPADC_RCFILTER_BANDWIDTH_0_13_M]   = LL_GPADC_BANDWITH_0_P_13MHZ,
);
GPADC_TBL_DEFINE(qua_acc, reg,
    [GPADC_QUA_ACC_6_BIT]       = LL_GPADC_RES_6bit,
    [GPADC_QUA_ACC_8_BIT]       = LL_GPADC_RES_8bit,
    [GPADC_QUA_ACC_10_BIT]      = LL_GPADC_RES_10bit,
    [GPADC_QUA_ACC_12_BIT]      = LL_GPADC_RES_12bit,
);
GPADC_TBL_DEFINE(sample_over, reg,
    [GPADC_SAMPLE_OVER_16X]     = LL_GPADC_OVER_SMPL_16x,
    [GPADC_SAMPLE_OVER_32X]     = LL_GPADC_OVER_SMPL_32x,
    [GPADC_SAMPLE_OVER_64X]     = LL_GPADC_OVER_SMPL_64x,
    [GPADC_SAMPLE_OVER_128X]    = LL_GPADC_OVER_SMPL_128x,
);


GPADC_TBL_DEFINE(clk_pre_div, val,
    [GPADC_CLK_PRE_DIV_2]       = 2,
    [GPADC_CLK_PRE_DIV_4]       = 4,
    [GPADC_CLK_PRE_DIV_6]       = 6,
    [GPADC_CLK_PRE_DIV_8]       = 8,
    [GPADC_CLK_PRE_DIV_10]      = 10,
    [GPADC_CLK_PRE_DIV_12]      = 12,
    [GPADC_CLK_PRE_DIV_14]      = 14,
);
GPADC_TBL_DEFINE(clk_fclk_div, val,
    [GPADC_FCLK_DIV_1]          = 1,
    [GPADC_FCLK_DIV_2]          = 2,
    [GPADC_FCLK_DIV_4]          = 4,
    [GPADC_FCLK_DIV_8]          = 8,
    [GPADC_FCLK_DIV_16]         = 16,
    [GPADC_FCLK_DIV_32]         = 32,
    [GPADC_FCLK_DIV_64]         = 64,
    [GPADC_FCLK_DIV_128]        = 128,
);
GPADC_TBL_DEFINE(qua_acc, val,
    [GPADC_QUA_ACC_6_BIT]       = 6,
    [GPADC_QUA_ACC_8_BIT]       = 8,
    [GPADC_QUA_ACC_10_BIT]      = 10,
    [GPADC_QUA_ACC_12_BIT]      = 12,
);
//GPADC_TBL_DEFINE(sample_over, val,
//    [GPADC_SAMPLE_OVER_NONE]    = 1,
//    [GPADC_SAMPLE_OVER_16X]     = 16,
//    [GPADC_SAMPLE_OVER_32X]     = 32,
//    [GPADC_SAMPLE_OVER_64X]     = 64,
//    [GPADC_SAMPLE_OVER_128X]    = 128,
//);


GPADC_TBL_DEFINE(sample_over, pos,
    [GPADC_SAMPLE_OVER_NONE]    = 0,
    [GPADC_SAMPLE_OVER_16X]     = 4,
    [GPADC_SAMPLE_OVER_32X]     = 5,
    [GPADC_SAMPLE_OVER_64X]     = 6,
    [GPADC_SAMPLE_OVER_128X]    = 7,
);


GPADC_TBL_DEFINE(clk_src, hal_clk,
    [GPADC_CLK_SOURCE_LPCLK]    = CLOCK_LPCLK,
    [GPADC_CLK_SOURCE_DCXO]     = CLOCK_DCXO,
    [GPADC_CLK_SOURCE_MSI]      = CLOCK_MSI,
    [GPADC_CLK_SOURCE_PLLDEV]   = CLOCK_PLL_DEV,
);


/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */
static uint32_t gpadc_get_channel_num(GPADC_Channel_t ch);


static __gpadc_sram_text void gpadc_irq_handler(void *hdev)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)hdev;
    uint32_t flag0, flag1;
    HAL_Callback_t *cb = NULL;
    uint32_t mask;

    // TODO: add DMA DONE between UPPER and FIFO THR
    if (hdev != NULL) {
        flag0 = LL_GPADC_Get_Intr_Flag0();
        flag1 = LL_GPADC_Get_Intr_Flag1();
        LL_GPADC_Clr_Intr_Flag0();
        LL_GPADC_Clr_Intr_Flag1();

        if (flag0 & GPADC_CH_CMP_LOW_INT_CLR_Msk) {  // lowwer
            mask = (flag0 & GPADC_CH_CMP_LOW_INT_CLR_Msk) >> GPADC_CH_CMP_LOW_INT_CLR_Pos;
            for (uint32_t i = 0; i < GPADC_CHANNEL_NUM; i++) {
                if (mask & BIT(i)) {
                    cb = &temp_handle->irq.chcb[i][GPADC_IRQ_CH_CALLBACK_LOWER];
                    if (cb->cb != NULL) {
                        cb->cb((HAL_Dev_t *)hdev, cb->arg);
                    }
                }
            }
        }
        if (flag1 & GPADC_CH_CMP_HIGH_INT_CLR_Msk) {  // upper
            mask = (flag1 & GPADC_CH_CMP_HIGH_INT_CLR_Msk) >> GPADC_CH_CMP_HIGH_INT_CLR_Pos;
            for (uint32_t i = 0; i < GPADC_CHANNEL_NUM; i++) {
                if (mask & BIT(i)) {
                    cb = &temp_handle->irq.chcb[i][GPADC_IRQ_CH_CALLBACK_UPPER];
                    if (cb->cb != NULL) {
                        cb->cb((HAL_Dev_t *)hdev, cb->arg);
                    }
                }
            }
        }
        if (flag1 & GPADC_FIFO_TRIG_INT_CLR_Msk) {  // fifo thr
            cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_FIFO_THR];
            if (cb->cb != NULL) {
                cb->cb((HAL_Dev_t *)hdev, cb->arg);
            }
        }
        if (flag0 & GPADC_CH_DATA_INT_CLR_Msk) {  // data ready
            mask = (flag0 & GPADC_CH_DATA_INT_CLR_Msk) >> GPADC_CH_DATA_INT_CLR_Pos;
            for (uint32_t i = 0; i < GPADC_CHANNEL_NUM; i++) {
                if (mask & BIT(i)) {
                    cb = &temp_handle->irq.chcb[i][GPADC_IRQ_CH_CALLBACK_DATA_READY];
                    if (cb->cb != NULL) {
                        cb->cb((HAL_Dev_t *)hdev, cb->arg);
                    }
                }
            }
        }
        if (flag1 & GPADC_ULTRA_OVR_SMPL_INT_CLR_Msk) {  // ultra ovr data ready
            cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_ULTRA_OVR_DATA_READY];
            if (cb->cb != NULL) {
                cb->cb((HAL_Dev_t *)hdev, cb->arg);
            }
        }
        if (flag1 & GPADC_FIFO_DATA_INT_CLR_Msk) {  // fifo not empty
            cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_FIFO_NOT_EMPTY];
            if (cb->cb != NULL) {
                cb->cb((HAL_Dev_t *)hdev, cb->arg);
            }
        }
    }
}

static HAL_Status_t gpadc_dma_start(gpadc_device_t *adc);
static HAL_Status_t gpadc_dma_config(gpadc_device_t *adc, uint32_t addr, uint32_t size);
static HAL_Status_t gpadc_dma_stop(gpadc_device_t *adc);
static __gpadc_sram_text void gpadc_dma_done_irq_handler(HAL_Dev_t * pDevice, void *arg)
{
    HAL_Status_t status;
    gpadc_device_t *temp_handle = (gpadc_device_t *)arg;
    HAL_Callback_t *callback;

    if (arg != NULL) {
//        status = gpadc_dma_stop(temp_handle);
//        if (status != HAL_STATUS_OK) {
//            LOG_ERR("%s: stop dma fail, status=%d\n", __func__, status);
//        }
        callback = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_DMA_DONE];
        // need reset buffer in callback
        if (callback->cb != NULL) {
            callback->cb((HAL_Dev_t *)arg, callback->arg);
        }
        status = gpadc_dma_config(temp_handle, (uint32_t)temp_handle->burst_dma_buffer, temp_handle->burst_dma_buffer_size);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: config buffer for dma fail, status=%d\n", __func__, status);
            return ;
        }
        status = gpadc_dma_start(temp_handle);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: restart dma fail, status=%d\n", __func__, status);
        }
    }
}

static __gpadc_sram_text void gpadc_disable_all_intr(void)
{
    LL_GPADC_Disable_AllChCmpLowIntr();
    LL_GPADC_Disable_AllChDataIntr();
    LL_GPADC_Disable_UltraOvrSmplData_Intr();
    LL_GPADC_Disable_FifoTrig_Intr();
    LL_GPADC_Disable_FifoDataIn_Intr();
    LL_GPADC_Disable_AllChCmpHigh_Intr();
}

static __gpadc_sram_text void gpadc_clear_all_intr(void)
{
    LL_GPADC_Clear_AllChCmpLow_Intr();
    LL_GPADC_Clear_AllChData_Intr();
    LL_GPADC_Clear_UltraOvrSmpl_Intr();
    LL_GPADC_Clear_FifoTrig_Intr();
    LL_GPADC_Clear_FifoData_Intr();
    LL_GPADC_Clear_AllChCmpHigh_Intr();
}

static __gpadc_sram_text void gpadc_disable_ch_intr(GPADC_Channel_t ch)
{
    uint32_t ch_num = gpadc_get_channel_num(ch);

    LL_GPADC_Disable_ChCmpLowIntr(ch_num);
    LL_GPADC_Disable_ChDataIntr(ch_num);
    LL_GPADC_Disable_ChCmpHigh_Intr(ch_num);
}

static __gpadc_sram_text void gpadc_clear_ch_intr(GPADC_Channel_t ch)
{
    uint32_t ch_num = gpadc_get_channel_num(ch);

    LL_GPADC_Clear_ChCmpLow_Intr(ch_num);
    LL_GPADC_Clear_ChData_Intr(ch_num);
    LL_GPADC_Clear_ChCmpHigh_Intr(ch_num);

}

static __gpadc_sram_text uint32_t gpadc_table_of(
    const uint32_t tbl[], uint32_t tbl_len, const char *name,
    uint32_t idx, uint32_t def
)
{
    uint32_t cat = idx;

    if (tbl == NULL) {
        LOG_ERR("[%s]tbl=NULL\n", name);
        return 0;
    }
    if (idx >= tbl_len) {
        LOG_ERR("[%s]idx(%u)>=tbl_len(%u)\n", name, idx, tbl_len);
        if (def < tbl_len) {
            LOG_WRN("[%s]use def(%u)\n", name, def);
            cat = def;
        } else {
            LOG_ERR("[%s]def(%u)>=tbl_len(%u)\n", name, def, tbl_len);
            return 0;
        }
    }

    return tbl[cat];
}

static __gpadc_sram_text uint32_t gpadc_get_channel_num(GPADC_Channel_t ch)
{
    uint32_t ch_num;

    if (!GPADC_CHANNEL_IS_VALID(ch)) {
        return 0;
    }

    for (ch_num = 0; ch_num < GPADC_CHANNEL_NUM; ch_num++) {
        if (ch & (1U << ch_num)) {
            return ch_num;
        }
    }

    return 0;
}

#if (CONFIG_GPADC_PM)
//static void gpadc_register_save(HAL_Dev_t *dev)
//{
//}
//
//static HAL_Status_t gpadc_register_resume(HAL_Dev_t *dev)
//{
//    return HAL_STATUS_NOT_SUPPORTED;
//}

static inline HAL_Status_t gpadc_pm_suspend(HAL_Dev_t *gpadc)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    temp_handle->pm_active_ch_msk = temp_handle->active_ch_msk;

    HAL_GPADC_Close(gpadc);

    return HAL_STATUS_OK;
}

static inline HAL_Status_t gpadc_pm_resume(HAL_Dev_t *gpadc)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    return HAL_GPADC_Open(gpadc, temp_handle->pm_active_ch_msk);
}

static int gpadc_pm_action(void *dev, enum pm_device_action action)
{
    int ret = -1;

    switch (action) {
        case PM_DEVICE_ACTION_SUSPEND:
            ret = gpadc_pm_suspend((HAL_Dev_t *)dev);
            break;
        case PM_DEVICE_ACTION_RESUME:
            ret = gpadc_pm_resume((HAL_Dev_t *)dev);
            break;
        default:
            break;
    }
    return (ret == HAL_STATUS_OK) ? 0 : -1;
}

static inline void gpadc_pm_register(HAL_Dev_t *dev)
{
    struct pm_device *pm_dev = &dev->pmDev;

    pm_dev->action = gpadc_pm_action;
    pm_dev->early_action = NULL;
    pm_dev->flags = 0;
    pm_device_register(pm_dev, gpadc_pm_action);
}

static inline void gpadc_pm_unregister(HAL_Dev_t *dev)
{
    struct pm_device *pm_dev = &dev->pmDev;

    pm_device_unregister(pm_dev);
}
#endif  /* CONFIG_GPADC_PM */

static inline void GPADC_CLOCK_ON(GPADC_Clk_Source_t src, GPADC_FClk_Div_t fclk_div)
{
    LL_RCC_GPADC_SetClockSource(GPADC_TBL_OF(clk_src, reg, src, GPADC_CLK_SOURCE_DEFAULT));
    LL_RCC_GPADC_SetPrescaler(GPADC_TBL_OF(clk_fclk_div, reg, fclk_div, GPADC_FCLK_DIV_DEFAULT));
    LL_RCC_GPADC_DisableBusClock();
    LL_RCC_GPADC_DisableClock();
    LL_RCC_GPADC_Reset();
    LL_RCC_GPADC_EnableBusClock();
    LL_RCC_GPADC_EnableClock();
}

static inline void GPADC_CLOCK_OFF(void)
{
    LL_RCC_GPADC_DisableBusClock();
    LL_RCC_GPADC_DisableClock();
    LL_RCC_GPADC_Reset();
    LL_RCC_GPADC_DisableClock();
    LL_RCC_GPADC_DisableBusClock();
}

static HAL_Status_t gpadc_get_sample_rate(gpadc_device_t *adc, uint32_t *sample_rate)
{
    uint32_t bus_freq = 0;

    if (adc == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }
    if (sample_rate == NULL) {
        return HAL_STATUS_OK;
    }
    if (!GPADC_CLK_SOURCE_IS_VALID(adc->config.smp_rate.src)) {
        LOG_ERR("GPADC=%p clock source=%u is invalid!\n", adc, adc->config.smp_rate.src);
        return HAL_STATUS_INVALID_PARAM;
    }

    bus_freq = HAL_BOARD_GetFreq(GPADC_TBL_OF(clk_src, hal_clk, adc->config.smp_rate.src, GPADC_CLK_SOURCE_DEFAULT));

    *sample_rate = bus_freq \
        / GPADC_TBL_OF(clk_pre_div, val, adc->config.smp_rate.pre_div, GPADC_CLK_PRE_DIV_DEFAULT) \
        / GPADC_TBL_OF(clk_fclk_div, val, adc->config.smp_rate.fclk_div, GPADC_FCLK_DIV_DEFAULT)  \
        / 16;

    return HAL_STATUS_OK;
}

static uint32_t gpadc_input_restore(uint32_t val, GPADC_Input_Shrink_t shrink)
{
    uint32_t tmp;

    if (shrink == GPADC_INPUT_SHRINK_NONE) {
        return val;
    } else if (shrink == GPADC_INPUT_SHRINK_2_3) {
        tmp = (val >> 1) + val;
        if ((val & 0x1U) && (tmp & 0x1U)) {  // make an even number
            tmp++;
        }
        return tmp;
    } else if (shrink == GPADC_INPUT_SHRINK_1_2) {
        return (val << 1);
    } else if (shrink == GPADC_INPUT_SHRINK_1_3) {
        return ((val << 1) + val);
    } else if (shrink == GPADC_INPUT_SHRINK_1_5) {
        return ((val << 2) + val);
    } else if (shrink == GPADC_INPUT_SHRINK_1_9) {
        return ((val << 3) + val);
    }

    return 0;
}

static bool gpadc_input_mvol_is_valid(
    uint32_t max_mvol, GPADC_Input_Shrink_t shrink,
    GPADC_Ref_Vol_Mode_t ref_mode, uint32_t ref_mvol
)
{
    if (ref_mode == GPADC_REF_VOL_MODE_BG) {
        ref_mvol = GPADC_PORT_S_BG_MODE_INPUT_MVOL;
    }

    if (shrink != GPADC_INPUT_SHRINK_2_3) {
        return (max_mvol <= gpadc_input_restore(ref_mvol, shrink));
    } else {
        return (max_mvol <= ((ref_mvol >> 1) + ref_mvol));
    }
}

static HAL_Status_t gpadc_dma_init(gpadc_device_t *adc)
{
    int status;
    HAL_Callback_t temp_cb;
    DMA_ChannelConf_t dmaCfg;

    if (adc->dmaDev == NULL) {
        adc->dmaDev = HAL_DMA_Init(DMA0_ID);
        if (adc->dmaDev == NULL) {
            LOG_ERR("%s: init dma fail\n", __func__);
            return HAL_STATUS_ERROR;
        }

        memset((void *)&dmaCfg, 0, sizeof(dmaCfg));

        dmaCfg.priority        = DMA_PRIORITY_3;
        dmaCfg.srcBrustNum     = DMA_BURSTNUM_8;
        dmaCfg.dstBrustnum     = DMA_BURSTNUM_8;
        dmaCfg.srcWidth        = DMA_BITWIDTH_16;
        dmaCfg.dstWidth        = DMA_BITWIDTH_16;
        dmaCfg.direction       = DMA_DIRECTION_PER2MEM;
        dmaCfg.srcHandShake    = DMA_HANDSHAKE_GPADC;
        dmaCfg.srcIncreMode    = DMA_ADDR_FIXED;
        dmaCfg.dstIncreMode    = DMA_ADDR_INCREMENT;
        status = HAL_DMA_Open(adc->dmaDev, &dmaCfg);
        if (status < 0) {
            LOG_ERR("%s: open dma channel fail, status=%d\n", __func__, status);
            return status;
        } else {
            adc->dmaChannelId = status;
        }

        temp_cb.cb = gpadc_dma_done_irq_handler;
        temp_cb.arg = adc;
        status = HAL_DMA_RegisterIRQ(adc->dmaDev, adc->dmaChannelId, DMA_EVENT_DONE, &temp_cb);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: dma register channel done irq fail, status=%d\n", __func__, status);
            return status;
        }
        status = HAL_DMA_EnableIRQ(adc->dmaDev, adc->dmaChannelId, DMA_EVENT_DONE);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: dma enable channel done irq fail, status=%d\n", __func__, status);
            return status;
        }
    }

    return HAL_STATUS_OK;
}

static void gpadc_dma_deinit(gpadc_device_t *adc)
{
    int status;

    if (adc->dmaDev != NULL) {
        status = HAL_DMA_Close(adc->dmaDev, adc->dmaChannelId);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: close dma fail, status=%d\n", __func__, status);
        }
        adc->dmaChannelId = 255;
        status = HAL_DMA_DeInit(adc->dmaDev);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: deinit dma fail, status=%d\n", __func__, status);
        }
        adc->dmaDev = NULL;
    }
}

static __gpadc_sram_text HAL_Status_t gpadc_dma_config(gpadc_device_t *adc, uint32_t addr, uint32_t size)
{
    DMA_BlockConf_t DMA_BlockConf = {0x00};
    gpadc_dev_t *reg = adc->device.reg;

    DMA_BlockConf.srcAddr   = (uint32_t)&reg->GPADC_FIFO_VAL;
    DMA_BlockConf.dstAddr   = addr;
    DMA_BlockConf.blockSize = size * sizeof(uint16_t);

    return HAL_DMA_ConfigBlockTranfer(adc->dmaDev, adc->dmaChannelId, &DMA_BlockConf);;
}

static __gpadc_sram_text HAL_Status_t gpadc_dma_start(gpadc_device_t *adc)
{
    return HAL_DMA_StartTransfer(adc->dmaDev, adc->dmaChannelId);
}

static __gpadc_sram_text HAL_Status_t gpadc_dma_stop(gpadc_device_t *adc)
{
    return HAL_DMA_AbortTransfer(adc->dmaDev, adc->dmaChannelId);
}


/* Exported functions.
 * ----------------------------------------------------------------------------
 */
HAL_Dev_t * HAL_GPADC_Init(GPADC_Port_t id)
{
    HAL_Status_t err;
    uint32_t adc_trim06 = 0;
    uint32_t adc_trim24 = 0;
    gpadc_device_t *temp_handle = NULL;

    if (id != GPADC_PORT_S) {
        return NULL;
    }

    temp_handle = (gpadc_device_t *)HAL_DEV_Find(HAL_DEV_TYPE_GPADC, id);

    if (temp_handle == NULL) {
        temp_handle = (gpadc_device_t *)HAL_DEV_MemMalloc(sizeof(gpadc_device_t));
        if (temp_handle == NULL) {
            return NULL;
        }
        memset(temp_handle, 0, sizeof(gpadc_device_t));
        temp_handle->device.reg = GPADC_DEV;
        temp_handle->device.irqNum = GPADC_IRQn;
        temp_handle->device.irqHandler = gpadc_irq_handler;
        IRQ_Disable(temp_handle->device.irqNum);
        IRQ_Priority(temp_handle->device.irqNum, 8);
        IRQ_Attach(temp_handle->device.irqNum, temp_handle->device.irqHandler);
        IRQ_AttachDevice(temp_handle->device.irqNum, (HAL_Dev_t *)temp_handle);
        IRQ_Enable(temp_handle->device.irqNum);
        HAL_DEV_Register((HAL_Dev_t *)temp_handle, HAL_DEV_TYPE_GPADC, id);

    #if (CONFIG_GPADC_PM)
        gpadc_pm_register((HAL_Dev_t *)temp_handle);
    #endif

        /* set default parameter */
    #if (CONFIG_GPADC_CAL_ENA)
        temp_handle->config.cal_en              = false;
        temp_handle->config.cal_state           = GPADC_CAL_NULL;
        temp_handle->config.cal_val             = 0;
    #endif
        temp_handle->config.smp_rate.src        = GPADC_CLK_SOURCE_DEFAULT;
        temp_handle->config.smp_rate.pre_div    = GPADC_CLK_PRE_DIV_DEFAULT;
        temp_handle->config.smp_rate.fclk_div   = GPADC_FCLK_DIV_DEFAULT;
        temp_handle->config.base.work_mode      = GPADC_MODE_DEFAULT;
        temp_handle->config.base.vddio_mvol     = GPADC_VDDIO_DEFAULT;
        temp_handle->config.base.max_mvol       = gpadc_input_restore(GPADC_PORT_S_BG_MODE_INPUT_MVOL,
                                                    GPADC_INPUT_SHRINK_DEFAULT);
        if (temp_handle->config.base.max_mvol > GPADC_PORT_S_BG_MODE_INPUT_MVOL_MAX) {
            temp_handle->config.base.max_mvol   = GPADC_PORT_S_BG_MODE_INPUT_MVOL_MAX;
        }
        temp_handle->config.base.input_shrink   = GPADC_INPUT_SHRINK_DEFAULT;
        temp_handle->config.ext.rcf_bw          = GPADC_RCFILTER_BANDWIDTH_DEFAULT;
        temp_handle->config.ext.reference       = GPADC_REF_VOL_MODE_DEFAULT;
        temp_handle->config.ext.ref_mvol        = GPADC_PORT_S_BG_MODE_INPUT_MVOL;
        temp_handle->config.ext.resolution      = GPADC_QUA_ACC_DEFAULT;
        temp_handle->config.ext.smp_ovr_en      = false;
        temp_handle->config.ext.smp_utra_ovr_en = false;
        temp_handle->config.ext.smp_ovr         = GPADC_SAMPLE_OVER_NONE;
        temp_handle->config.ext.smp_utra_ovr_ch = GPADC_CHANNEL_NONE;

        /* clock timming param setting */
        temp_handle->config.timming.flags.p3_delay_en               = 1;
        temp_handle->config.timming.flags.p2_delay_en               = 1;
        temp_handle->config.timming.flags.p3_wait_ldo_ready         = 0;
        temp_handle->config.timming.flags.p2_wait_ldo_ready         = 0;
        temp_handle->config.timming.flags.smpl_finish_low_signal    = (1U << 3);
        temp_handle->config.timming.flags.smpl_start_high_signal    = (1U << 3);
        temp_handle->config.timming.flags.smpl_p3_high_signal       = (1U << 3);
        temp_handle->config.timming.flags.smpl_p2_high_signal       = 0U;
//        temp_handle->config.timming.flags.smpl_p1_high_signal       = 0x17;
        temp_handle->config.timming.flags.smpl_p1_high_signal       = 0x1F;
//        temp_handle->config.timming.phase3_delay_time               = 32;
        temp_handle->config.timming.phase3_delay_time               = 0x8ff;
        temp_handle->config.timming.phase2_delay_time               = 0x0;
        temp_handle->config.timming.smpl_finish_2_start_time        = 32;
        temp_handle->config.timming.start_2_smpl_time               = 64;

        /* get efuse parameter */
        err = HAL_EFUSE_GetGpadcTrim(pEfuseDevice, EFUSE_GPADC_VOLT_06, (uint16_t *)&adc_trim06);
        if (err == HAL_STATUS_OK && adc_trim06 != 0) {
            temp_handle->config.trim06 = adc_trim06 * 3;
            LOG_DBG("efuse06 %d", temp_handle->config.trim06);
        } else {
            temp_handle->config.trim06 = 2202;
        }
        err = HAL_EFUSE_GetGpadcTrim(pEfuseDevice, EFUSE_GPADC_VOLT_24, (uint16_t *)&adc_trim24);
        if (err == HAL_STATUS_OK && adc_trim24 != 0) {
            temp_handle->config.trim24 = adc_trim24 * 3;
            LOG_DBG("efuse24 %d", temp_handle->config.trim24);
        } else {
            temp_handle->config.trim24 = 8985;
        }
        if (temp_handle->config.trim24 <= temp_handle->config.trim06) {
            temp_handle->config.trim06 = 2202;
            temp_handle->config.trim24 = 8985;
        }

        /* get sampling rate */
        err = gpadc_get_sample_rate(temp_handle, &temp_handle->sample_rate);
        if (err == HAL_STATUS_OK) {
            LOG_DBG("%s: get sampling rate=%u\n", __func__, temp_handle->sample_rate);
        } else {
            LOG_ERR("%s: get sampling rate fail(%d)\n", __func__, err);
            temp_handle->sample_rate = 0;
        }

        /* initilize sample value */
        temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_NORMAL]    = \
            BIT(GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT)) - 1;
        temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_UTRA]      = \
            BIT(GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT) + 12) - 1;
//        temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_NORMAL]    = 0;
        temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_UTRA]      = 12;

        /* initilize channel state */
        temp_handle->active_ch_msk                          = 0x0;

        /* initilize irq */

        /* initilize dma */
        temp_handle->dmaDev                                 = NULL;
        temp_handle->dmaChannelId                           = 255;

    #if (CONFIG_GPADC_PM)
    #endif

        /* set state */
        temp_handle->state                                  = GPADC_STATE_INIT;
    }

    return (HAL_Dev_t *)temp_handle;
}

void HAL_GPADC_DeInit(HAL_Dev_t *gpadc)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        LOG_ERR("%s: gpadc=NULL\n", __func__);
        return ;
    }
    if ((GPADC_ID_GET(gpadc->id) >= GPADC_PORT_NUM)
        || (GPADC_TYPE_GET(gpadc->id) != HAL_DEV_TYPE_GPADC)) {
        LOG_ERR("%s: dev->id=%d\n", __func__, gpadc->id);
        return ;
    }

    switch (temp_handle->state) {
        case GPADC_STATE_BUSY:
            HAL_GPADC_Stop(gpadc);
        case GPADC_STATE_OPEN:
            HAL_GPADC_Close(gpadc);
        case GPADC_STATE_INIT:
            temp_handle->state = GPADC_STATE_UNINIT;
        case GPADC_STATE_UNINIT:
            break;
        default:
            LOG_ERR("%s: dev(%p) unknow state=%d\n", __func__, gpadc, temp_handle->state);
            return ;
    }

#if (CONFIG_GPADC_PM)
    gpadc_pm_unregister(gpadc);
#endif
    HAL_DEV_Unregister(gpadc);
    HAL_DEV_MemFree(gpadc);
}

void HAL_GPADC_BaseConfig_SetDefaultParam(
    GPADC_Base_Cfg_t *cfg, uint32_t vddio_mvol,
    bool is_test_dcdc_or_vbat
)
{
    if (cfg != NULL) {
        cfg->work_mode        = GPADC_MODE_DEFAULT;
        if (vddio_mvol == GPADC_VDDIO_1V8) {
            cfg->vddio_mvol   = GPADC_VDDIO_1V8;
            cfg->input_shrink = GPADC_INPUT_SHRINK_2_3;
        } else {
            cfg->vddio_mvol   = GPADC_VDDIO_3V3;
            cfg->input_shrink = GPADC_INPUT_SHRINK_1_3;
        }
        if (is_test_dcdc_or_vbat) {
            cfg->input_shrink = GPADC_INPUT_SHRINK_2_3;
        }
        cfg->max_mvol         = gpadc_input_restore(GPADC_PORT_S_BG_MODE_INPUT_MVOL, cfg->input_shrink);
        if (cfg->max_mvol > GPADC_PORT_S_BG_MODE_INPUT_MVOL_MAX) {
            cfg->max_mvol     = GPADC_PORT_S_BG_MODE_INPUT_MVOL_MAX;
        }
    }
}

HAL_Status_t HAL_GPADC_Config(HAL_Dev_t *gpadc, GPADC_Base_Cfg_t *cfg)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL || cfg == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }
    if (temp_handle->state >= GPADC_STATE_OPEN) {
        return HAL_STATUS_INVALID_STATE;
    }

    if (!GPADC_MODE_IS_VALID(cfg->work_mode)
        || !GPADC_INPUT_SHRINK_IS_VALID(cfg->input_shrink)
        || cfg->max_mvol > GPADC_PORT_S_BG_MODE_INPUT_MVOL_MAX) {
        return HAL_STATUS_INVALID_PARAM;
    }
    if (!gpadc_input_mvol_is_valid(cfg->max_mvol, cfg->input_shrink,
            temp_handle->config.ext.reference,
            temp_handle->config.ext.ref_mvol)) {
        return HAL_STATUS_INVALID_PARAM;
    }

    memcpy(&temp_handle->config.base, cfg, sizeof(GPADC_Base_Cfg_t));

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_SetSampleRate(HAL_Dev_t *gpadc, GPADC_Sample_Rate_Cfg_t *cfg)
{
    HAL_Status_t ret = HAL_STATUS_OK;
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL || cfg == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }
    if (!GPADC_CLK_SOURCE_IS_VALID(cfg->src)
        || !GPADC_CLK_PRE_DIV_IS_VALID(cfg->pre_div)
        || !GPADC_FCLK_DIV_IS_VALID(cfg->fclk_div)) {
        return HAL_STATUS_INVALID_PARAM;
    }

    if (temp_handle->state >= GPADC_STATE_OPEN) {
        return HAL_STATUS_INVALID_STATE;
    }

    memcpy(&temp_handle->config.smp_rate, cfg, sizeof(GPADC_Sample_Rate_Cfg_t));

    ret = gpadc_get_sample_rate(temp_handle, &temp_handle->sample_rate);
    if (ret == HAL_STATUS_OK) {
        LOG_DBG("%s: get sampling rate=%u\n", __func__, temp_handle->sample_rate);
    } else {
        LOG_ERR("%s: get sampling rate fail(%d)\n", __func__, ret);
        temp_handle->sample_rate = 0;
    }

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_GetSampleRate(HAL_Dev_t *gpadc, uint32_t *sample_rate)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL || sample_rate == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    *sample_rate = temp_handle->sample_rate;

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_ExtControl(HAL_Dev_t *gpadc, GPADC_Param_Type_t type, void *param)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    if (temp_handle->state >= GPADC_STATE_OPEN) {
        return HAL_STATUS_INVALID_STATE;
    }

    switch (type) {
        case GPADC_PARAM_TYPE_SET_OVR_SAMPLE:
            if (param != NULL) {
                GPADC_Sample_Over_t pa = *(GPADC_Sample_Over_t *)param;
                if (GPADC_SAMPLE_OVER_IS_VALID(pa)) {
                    temp_handle->config.ext.smp_ovr = pa;
                    if (temp_handle->config.ext.smp_ovr == GPADC_SAMPLE_OVER_NONE) {
                        temp_handle->config.ext.smp_ovr_en = false;
                    } else {
                        temp_handle->config.ext.smp_ovr_en = true;
                    }
                } else {
                    return HAL_STATUS_INVALID_PARAM;
                }
            } else {
                return HAL_STATUS_INVALID_PARAM;
            }
            break;
        case GPADC_PARAM_TYPE_SET_ULTRA_OVR_SAMPLE:
            if (param != NULL) {
                GPADC_Channel_t pa = *(GPADC_Channel_t *)param;
                if (pa == GPADC_CHANNEL_NONE) {  // disable ultra ovr sample
                    temp_handle->config.ext.smp_utra_ovr_ch = GPADC_CHANNEL_NONE;
                    temp_handle->config.ext.smp_utra_ovr_en = false;
                } else if (GPADC_CHANNEL_IS_VALID(pa) && GPADC_CHANNEL_IS_ONLY_ONE(pa)) {
                    temp_handle->config.ext.smp_utra_ovr_ch = pa;
                    temp_handle->config.ext.smp_utra_ovr_en = true;
                } else {
                    return HAL_STATUS_INVALID_PARAM;
                }
            } else {
                return HAL_STATUS_INVALID_PARAM;
            }
            break;
        default:
            return HAL_STATUS_INVALID_PARAM;
    }

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_Open(HAL_Dev_t *gpadc, uint32_t channels)
{
    HAL_Status_t status;
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    HAL_Pinmux_t gpadc_pinmux, temp_pinmux;
    GPADC_Channel_t c;

    if (gpadc == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    if (temp_handle->state != GPADC_STATE_INIT) {
        return HAL_STATUS_INVALID_STATE;
    }

#if (CONFIG_BOARD_MRS6130_P1806 || CONFIG_BOARD_MRS6130_P1812 || CONFIG_BOARD_MRS6240_P2512_CPUS \
     || CONFIG_BOARD_MRS6240_P2512_CPUF || CONFIG_BOARD_MRS6241_P2828_M62_CPUS \
     || CONFIG_BOARD_MRS6241_P2828_M62_CPUF || CONFIG_BOARD_MRS6241_P2840_M81_CPUS \
     || CONFIG_BOARD_MRS6241_P2840_M81_CPUF || CONFIG_BOARD_MRS7241_P2828_CPUS \
     || CONFIG_BOARD_MRS7241_P2828_CPUF || CONFIG_BOARD_MRS7241_P2840_CPUS \
     || CONFIG_BOARD_MRS7241_P2840_CPUF)
    if (channels & GPADC_CHANNEL_VBAT) {  // not support VBAT channel
        return HAL_STATUS_NOT_SUPPORTED;
    }
#endif

    if ((temp_handle->irq.enable.ultra_ovr_data_ready || temp_handle->config.ext.smp_ovr_en || temp_handle->config.ext.smp_utra_ovr_en)
        && temp_handle->config.base.work_mode == GPADC_MODE_BURST) {
        LOG_ERR("%s: burst mode is not support oversampling!\n\n", __func__);
        return HAL_STATUS_NOT_SUPPORTED;
    }
    if ((temp_handle->irq.enable.fifo_not_empty || temp_handle->irq.enable.fifo_thr || temp_handle->irq.enable.dma_done)
        && temp_handle->config.base.work_mode != GPADC_MODE_BURST) {
        LOG_ERR("%s: only burst mode supports FIFO or DMA activation!\n", __func__);
        return HAL_STATUS_NOT_SUPPORTED;
    }

    status = HAL_BOARD_GetPinMux(HAL_DEV_TYPE_GPADC, GPADC_ID_GET(gpadc->id), HAL_PINMUX_TYPE_INIT, &gpadc_pinmux);
    if (status != HAL_STATUS_OK) {
        LOG_ERR("%s: get pinmux fail, status=%d\n", __func__, status);
        return status;
    }

    if (temp_handle->config.base.work_mode == GPADC_MODE_BURST && temp_handle->irq.enable.dma_done) {
        status = gpadc_dma_init(temp_handle);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: init dma fail, status=%d\n", __func__, status);
            return status;
        }
        if (temp_handle->dmaDev == NULL || temp_handle->dmaChannelId < DMA_MIN_CHID || temp_handle->dmaChannelId > DMA_MAX_CHID) {
            return HAL_STATUS_ERROR;
        }
    }

    LL_PMU_SW_RTC1SoftEnable();
    GPADC_CLOCK_ON(temp_handle->config.smp_rate.src, temp_handle->config.smp_rate.fclk_div);

    /* init timming param */
    LL_GPADC_SetTimming(&temp_handle->config.timming);

    /* init GPADC_CAL_CTRL register */
    LL_GPADC_SetClockDivision(GPADC_TBL_OF(clk_pre_div, reg, temp_handle->config.smp_rate.pre_div, GPADC_CLK_PRE_DIV_DEFAULT));
    LL_GPADC_SetInputBw(GPADC_TBL_OF(rcf_bw, reg, temp_handle->config.ext.rcf_bw, GPADC_RCFILTER_BANDWIDTH_DEFAULT));
    LL_GPADC_SetVrefBg(GPADC_TBL_OF(ref_vol_mode, reg, temp_handle->config.ext.reference, GPADC_REF_VOL_MODE_DEFAULT));

    if (temp_handle->sample_rate > LL_GPADC_FAST_MODE_FREQ) {
        LL_GPADC_EnableFastMode();
    } else {
        LL_GPADC_SetTestSel(0x3);  /* test select 0b11 */
        /* when clock slower than 32Mhz use slow mode */
        LL_GPADC_DisableFastMode();
    }
    LL_GPADC_SetResolution(GPADC_TBL_OF(qua_acc, reg, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT));

    /* init GPADC_MODE register */
    LL_GPADC_SetMode(GPADC_TBL_OF(mode, reg, temp_handle->config.base.work_mode, GPADC_MODE_DEFAULT));

    /* config scaleing */
    if (temp_handle->config.base.input_shrink == GPADC_INPUT_SHRINK_NONE) {
        LL_GPADC_Enable_InputShrink_Bypass();
    } else {
        LL_GPADC_Disable_InputShrink_Bypass();
        LL_GPADC_SetInputShrink(GPADC_TBL_OF(input_shrink, reg,
            temp_handle->config.base.input_shrink, GPADC_INPUT_SHRINK_DEFAULT));
    }

    /* config over sample*/
    if (temp_handle->config.ext.smp_ovr_en) {
        if (temp_handle->config.ext.smp_ovr == GPADC_SAMPLE_OVER_NONE) {
            LOG_ERR("%s: smp_ovr_en=%s smp_ovr=%u is invalid!\n", __func__,
                temp_handle->config.ext.smp_ovr_en ? "true" : "false",
                temp_handle->config.ext.smp_ovr);
            LOG_WRN("%s: set smp_ovr to 16x", __func__);
            temp_handle->config.ext.smp_ovr = GPADC_SAMPLE_OVER_16X;
        }
        LL_GPADC_EnableOverSmpl();
        LL_GPADC_SetOverSmpl(GPADC_TBL_OF(sample_over, reg,
            temp_handle->config.ext.smp_ovr, GPADC_SAMPLE_OVER_DEFAULT));
        temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_NORMAL]    = \
            GPADC_TBL_OF(sample_over, pos, temp_handle->config.ext.smp_ovr, GPADC_SAMPLE_OVER_DEFAULT);
        temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_NORMAL]    = \
            BIT(GPADC_TBL_OF(
                    qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT
                ) + temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_NORMAL]
            ) - 1;
    } else {
        LL_GPADC_DisableOverSmpl();
        temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_NORMAL]    = 0;
        temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_NORMAL]    = \
            BIT(GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT)) - 1;
    }
    /* IP support ultra over sample except VBAT channel */
    if (temp_handle->config.ext.smp_utra_ovr_en) {
        LL_GPADC_EnableUltraOverSmpl();
        LL_GPADC_SetChForUltraOverSmpl(gpadc_get_channel_num(temp_handle->config.ext.smp_utra_ovr_ch));
    } else {
        LL_GPADC_DisableUltraOverSmpl();
    }
    temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_UTRA]  = 12;
    temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_UTRA]  = \
        BIT(GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT) + 12) - 1;

    gpadc_disable_all_intr();
    LL_GPADC_Disable_DMA();
    gpadc_clear_all_intr();

#if (CONFIG_GPADC_CAL_ENA)
    /* check and start cal or set cal value */
    if (temp_handle->config.cal_en) {
        LL_GPADC_EnableCal();
        if (temp_handle->config.cal_state == GPADC_CAL_NULL) {
            LL_GPADC_SetCalStart();
            temp_handle->config.cal_state = GPADC_CAL_WAIT_DONE;
            /* mask following source codes for save init used time
            * while(LL_GPADC_GetCalStatus()) {
            *     ;
            * }
            * temp_handle->config.cal_state = GPADC_CAL_DONE;
            * temp_handle->config.cal_val = LL_GPADC_GetCalOutValue();
            * LL_GPADC_SetCalInValue(temp_handle->config.cal_val);
            */
        } else if (temp_handle->config.cal_state == GPADC_CAL_DONE) {
            LL_GPADC_SetCalInValue(temp_handle->config.cal_val);
        }
    } else {
        LL_GPADC_DisableCal();
    }
#else
    LL_GPADC_DisableCal();
    LL_GPADC_SetCalInValue(0x40);
#endif

    /* open channel */
    for (uint32_t i = 0; i < GPADC_CHANNEL_NUM; i++) {
        c = BIT(i);
        if (channels & c) {
            // open channel
            /* 1. disable and clear irq */
            gpadc_disable_ch_intr(c);
            gpadc_clear_ch_intr(c);
            /* 2. enable irq */
            if (temp_handle->irq.enable.ch[i].lower) {
                LL_GPADC_Enable_ChCmpLowIntr(i);
                LL_GPADC_SetCmpLowValue(i, temp_handle->irq.low_thr[i]);
            }
            if (temp_handle->irq.enable.ch[i].upper) {
                LL_GPADC_Enable_ChCmpHigh_Intr(i);
                LL_GPADC_SetCmpHighValue(i, temp_handle->irq.high_thr[i]);
            }
            if (temp_handle->irq.enable.ch[i].data_ready) {
                LL_GPADC_Enable_ChDataIntr(c);
            }
            /* 3. enable channel */
            LL_GPADC_EnableChannel(c);

            // mark
            temp_handle->active_ch_msk |= c;

            // apply pinmux
            if (i < GPADC_CHANNEL_GPIO_NUM) {
                temp_pinmux.pinConfig = &gpadc_pinmux.pinConfig[i];
                temp_pinmux.pinCnt = 1;
                status = HAL_BOARD_SetPinMux(&temp_pinmux);
                if (status != HAL_STATUS_OK) {
                    LL_GPADC_DisableChannel(c);
                    temp_handle->active_ch_msk &= ~c;
                    LOG_ERR("%s: proc ch%u, set pinmux fail, status=%d\n",
                        __func__, i, status);
                }
            }
        }
    }

    /* open public irq */
    if (temp_handle->irq.enable.ultra_ovr_data_ready) {
        LL_GPADC_Disable_UltraOvrSmplData_Intr();
        LL_GPADC_Clear_UltraOvrSmpl_Intr();
        LL_GPADC_Enable_UltraOvrSmplData_Intr();
    }
    if (temp_handle->irq.enable.fifo_not_empty) {
        LL_GPADC_Disable_FifoTrig_Intr();
        LL_GPADC_Clear_FifoTrig_Intr();
        LL_GPADC_Enable_FifoTrig_Intr();
    }
    if (temp_handle->irq.enable.fifo_thr) {
        LL_GPADC_Disable_FifoDataIn_Intr();
        LL_GPADC_Clear_FifoData_Intr();
        LL_GPADC_SetFifoTrig_Level(temp_handle->irq.fifo_thr);
        LL_GPADC_Enable_FifoDataIn_Intr();
    }
    if (temp_handle->irq.enable.dma_done) {
        LL_GPADC_SetDmaTrig_Level(temp_handle->irq.dma_fifo_thr);
        LL_GPADC_Enable_DMA();
    }

    temp_handle->state = GPADC_STATE_OPEN;

    return HAL_STATUS_OK;
}

void HAL_GPADC_Close(HAL_Dev_t *gpadc)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        return ;
    }

    switch (temp_handle->state) {
        case GPADC_STATE_BUSY:
            HAL_GPADC_Stop(gpadc);
        case GPADC_STATE_OPEN:
            gpadc_disable_all_intr();
            LL_GPADC_Disable_DMA();
            gpadc_clear_all_intr();
            LL_GPADC_DisableAllChannel();
            temp_handle->active_ch_msk = 0x0;
            gpadc_dma_deinit(temp_handle);
            GPADC_CLOCK_OFF();
            temp_handle->state = GPADC_STATE_INIT;
            break;
        case GPADC_STATE_INIT:
        case GPADC_STATE_UNINIT:
            break;
        default:
            LOG_ERR("%s: dev(%p) unknow state=%d\n", __func__, gpadc, temp_handle->state);
            break;
    }
}

void HAL_GPADC_SetBurstDMABuffer(HAL_Dev_t *gpadc, uint16_t *buffer, uint32_t size)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc != NULL) {
        temp_handle->burst_dma_buffer      = buffer;
        temp_handle->burst_dma_buffer_size = size;
    }
}

HAL_Status_t HAL_GPADC_Start(HAL_Dev_t *gpadc)
{
    HAL_Status_t status;
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    if (temp_handle->state != GPADC_STATE_OPEN) {
        return HAL_STATUS_INVALID_STATE;
    }

#if (CONFIG_GPADC_CAL_ENA)
    if (temp_handle->config.cal_en) {
        if (temp_handle->config.cal_state == GPADC_CAL_NULL) {
            LL_GPADC_EnableCal();
            LL_GPADC_SetCalStart();
            temp_handle->config.cal_state = GPADC_CAL_WAIT_DONE;
        }
        if (temp_handle->config.cal_state == GPADC_CAL_WAIT_DONE) {
            while (LL_GPADC_GetCalStatus()) {
                ;
            }
            temp_handle->config.cal_val = LL_GPADC_GetCalOutValue();
            LL_GPADC_SetCalInValue(temp_handle->config.cal_val);
            temp_handle->config.cal_state = GPADC_CAL_DONE;
        }
    }
#endif

    if (temp_handle->config.base.work_mode == GPADC_MODE_BURST && temp_handle->irq.enable.dma_done) {
        if (temp_handle->burst_dma_buffer == NULL || temp_handle->burst_dma_buffer_size <= 0) {
            return HAL_STATUS_INVALID_PARAM;
        }
    }

    if (temp_handle->config.base.work_mode == GPADC_MODE_BURST) {
        LL_GPADC_SetFifoFlush();
        while (!LL_GPADC_IsFifoFlushed()) {
            ;
        }
    }

    if (temp_handle->irq.enable.dma_done) {
        status = gpadc_dma_config(temp_handle, (uint32_t)temp_handle->burst_dma_buffer, temp_handle->burst_dma_buffer_size);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: config dma fail, status=%d\n", __func__, status);
            return status;
        }
        status = gpadc_dma_start(temp_handle);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: start dma fail, status=%d\n", __func__, status);
            HAL_Status_t ret = gpadc_dma_stop(temp_handle);
            if (ret != HAL_STATUS_OK) {
                LOG_ERR("%s: stop dma fail, status=%d\n", __func__, ret);
            }
            return status;
        }
    }

    LL_GPADC_Enable();

    temp_handle->state = GPADC_STATE_BUSY;

    return HAL_STATUS_OK;
}

void HAL_GPADC_Stop(HAL_Dev_t *gpadc)
{
    HAL_Status_t status;
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;

    if (gpadc == NULL) {
        return ;
    }

    if (temp_handle->state != GPADC_STATE_BUSY) {
        return ;
    }

    LL_GPADC_Disable();

    if (temp_handle->irq.enable.dma_done) {
        status = gpadc_dma_stop(temp_handle);
        if (status != HAL_STATUS_OK) {
            LOG_ERR("%s: stop dma fail, status=%d\n", __func__, status);
        }
    }

    temp_handle->state = GPADC_STATE_OPEN;
}

HAL_Status_t HAL_GPADC_ReadChannelRaw(HAL_Dev_t *gpadc, GPADC_Channel_t ch, void *buffer)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    uint32_t ch_num, mask, raw;
    uint8_t bits;
    bool is_ultra = false;

    if (gpadc == NULL || !GPADC_CHANNEL_IS_VALID(ch) || buffer == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }
    if (temp_handle->config.base.work_mode == GPADC_MODE_BURST) {
        return HAL_STATUS_NOT_SUPPORTED;
    }

    if ((temp_handle->config.base.work_mode == GPADC_MODE_SINGLE)
        || (temp_handle->config.base.work_mode == GPADC_MODE_SINGLE_CYCLE)) {
        while (!LL_GPADC_IsDone()) {
        }
    }

    ch_num = gpadc_get_channel_num(ch);

    if (temp_handle->config.ext.smp_utra_ovr_en && temp_handle->config.ext.smp_utra_ovr_ch == ch) {
        is_ultra = true;
        raw = LL_GPADC_GetUltraOvrSmplVal();
    } else {
        raw = LL_GPADC_GetChVal(ch_num);
    }

    // get bits and mask
    if (is_ultra) {
        bits = temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_UTRA];
        mask = temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_UTRA];
    } else {
        bits = temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_NORMAL];
        mask = temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_NORMAL];
    }
    bits += GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT);

    raw &= mask;

    // give data
    if (bits <= 8) {
        *(uint8_t *)buffer = raw;
    } else if (bits <= 16) {
        *(uint16_t *)buffer = raw;
    } else if (bits <= 32) {
        *(uint32_t *)buffer = raw;
    } else {
        LOG_ERR("%s: bits=%d > 32 is invalid\n", __func__, bits);
        LOG_ERR("%s: qua_acc=%u, smp_ovr=%u\n", __func__,
            temp_handle->config.ext.resolution, temp_handle->config.ext.smp_ovr);
        return HAL_STATUS_INVALID_PARAM;
    }

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_ReadFifoRaw(
    HAL_Dev_t *gpadc,
    uint16_t *buffer, uint32_t *read_num,
    uint32_t timeout_ms
)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    uint32_t left, count;
    TickType_t tick_start = HAL_BOARD_GetTime(HAL_TIME_MS);

    if (gpadc == NULL || buffer == NULL || read_num == NULL || *read_num == 0) {
        return HAL_STATUS_INVALID_PARAM;
    }
    left = *read_num;
    count = 0;
    *read_num = 0;
    if (temp_handle->config.base.work_mode != GPADC_MODE_BURST) {
        return HAL_STATUS_NOT_SUPPORTED;
    }

    while (left) {
        if (!LL_GPADC_FifoIsEmpty()) {
            buffer[count] = LL_GPADC_GetFifoVal();
            count++;
            left--;
        } else {
            if (HAL_BOARD_GetTime(HAL_TIME_MS) - tick_start > timeout_ms || timeout_ms == 0) {
                break;
            }
        }
    }
    *read_num = count;

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_Raw2MVol(
    HAL_Dev_t *gpadc, GPADC_Channel_t ch,
    void *raw, uint32_t *mvol, uint32_t trans_len
)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    uint32_t mask;
    uint8_t bits, pos;
    bool is_ultra = false;
    uint32_t tmp_raw;
    uint32_t tmp_dec;
    uint32_t tmp_half_dec;

    if (gpadc == NULL || raw == NULL || mvol == NULL || trans_len == 0) {
        return HAL_STATUS_INVALID_PARAM;
    }
    if (temp_handle->config.base.work_mode == GPADC_MODE_BURST) {
        return HAL_STATUS_NOT_SUPPORTED;
    }
    if ((temp_handle->config.ext.resolution != GPADC_QUA_ACC_12_BIT)
        || (temp_handle->config.ext.reference != GPADC_REF_VOL_MODE_BG)
        || (temp_handle->config.ext.ref_mvol != GPADC_PORT_S_BG_MODE_INPUT_MVOL)) {
        return HAL_STATUS_NOT_SUPPORTED;
    }
    if ((temp_handle->config.base.input_shrink != GPADC_INPUT_SHRINK_1_3)
        && (temp_handle->config.base.input_shrink != GPADC_INPUT_SHRINK_2_3)) {
        return HAL_STATUS_NOT_SUPPORTED;
    }

    if (temp_handle->config.ext.smp_utra_ovr_en && temp_handle->config.ext.smp_utra_ovr_ch == ch) {
        if (ch != GPADC_CHANNEL_VBAT) {  // VBAT channel cannot be set to 4096x
            is_ultra = true;
        }
    }

    // get pos bits and mask
    if (is_ultra) {
        pos  = temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_UTRA];
        mask = temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_UTRA];
    } else {
        pos  = temp_handle->smp_val_pos[SMP_VAL_MSK_IDX_NORMAL];
        mask = temp_handle->smp_val_msk[SMP_VAL_MSK_IDX_NORMAL];
    }
    bits = pos + GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT);

    // trans data
    // tmp_raw: shrink=2/3, smp_ovr=1x, resolution=12bits, ref_vol=1.2V
    for (uint32_t i = 0; i < trans_len; i++) {
        // get raw data
        if (bits <= 8) {
            tmp_raw = (uint32_t)*((uint8_t *)raw + i);
        } else if (bits <= 16) {
            tmp_raw = (uint32_t)*((uint16_t *)raw + i);
        } else if (bits <= 32) {
            tmp_raw = (uint32_t)*((uint32_t *)raw + i);
        } else {
            LOG_ERR("%s: bits=%d > 32 is invalid\n", __func__, bits);
            LOG_ERR("%s: qua_acc=%u, smp_ovr=%u\n", __func__,
                temp_handle->config.ext.resolution, temp_handle->config.ext.smp_ovr);
            return HAL_STATUS_ERROR;
        }
        tmp_raw &= mask;
        // round half to even
        if (pos > 0) {
            tmp_dec = tmp_raw & (BIT(pos) - 1);
            tmp_raw >>= pos;
            tmp_half_dec = BIT(pos - 1);
            if (tmp_dec > tmp_half_dec) {
                tmp_raw++;
            } else if (tmp_dec == tmp_half_dec) {
                if (tmp_raw & 0x1) {
                    tmp_raw++;
                }
            }
        }
        tmp_raw = LL_GPADC_ChVal_Calibration(tmp_raw);

        // restore data
        if (temp_handle->config.base.input_shrink == GPADC_INPUT_SHRINK_1_3) {  // shrink=1/3
            tmp_raw = gpadc_input_restore(tmp_raw, GPADC_INPUT_SHRINK_1_3);
            if (tmp_raw >= temp_handle->config.trim06) {
                mvol[i] = ((2400 - 600) * (tmp_raw - temp_handle->config.trim06))
                    / (temp_handle->config.trim24 - temp_handle->config.trim06);
                mvol[i] += 600;
            } else {
                mvol[i] = ((2400 - 600) * (temp_handle->config.trim06 - tmp_raw))
                    / (temp_handle->config.trim24 - temp_handle->config.trim06);
                mvol[i] = 600 - mvol[i];
            }
        } else {  // shrink=2/3
            if (ch == GPADC_CHANNEL_VBAT) {  // VBAT will be further attenuated to 1/3
                tmp_raw = (tmp_raw << 1) + tmp_raw;
            }
//            mvol[i] = (uint32_t)((0.0004465 * tmp_raw - 0.0064) * 1000);
            mvol[i] = (uint32_t)((0.4465 * tmp_raw - 6.4));
        }
    }

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_FifoRaw2ChannelData(
    HAL_Dev_t *gpadc,
    uint16_t *raw, uint8_t *channel, void *data,
    uint32_t trans_len
)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    uint32_t mask, channel_mask, channel_part;
    uint8_t bits;

    if (gpadc == NULL || raw == NULL || (channel == NULL && data == NULL) || trans_len == 0) {
        return HAL_STATUS_INVALID_PARAM;
    }

    bits = GPADC_TBL_OF(qua_acc, val, temp_handle->config.ext.resolution, GPADC_QUA_ACC_DEFAULT);
    mask = BIT(bits) - 1;
    channel_mask = (BIT(bits + 4) - 1) & ~mask;

    for (uint32_t i = 0; i < trans_len; i++) {
        if (channel != NULL) {
            channel_part = (raw[i] & channel_mask) >> bits;
            if (channel_part == 0xFFFF) {
                channel_part = GPADC_CHANNEL_VBAT;
            }
            channel[i] = gpadc_get_channel_num(channel_part);
        }
        if (data != NULL) {
            if (bits <= 8) {
                *((uint8_t *)data + i) = raw[i] & mask;
            } else if (bits <= 16) {
                *((uint16_t *)data + i) = raw[i] & mask;
            } else if (bits <= 32) {
                *((uint32_t *)data + i) = raw[i] & mask;
            } else {
                LOG_ERR("%s: bits=%d > 32 is invalid\n", __func__, bits);
                LOG_ERR("%s: qua_acc=%u\n", __func__, temp_handle->config.ext.resolution);
                return HAL_STATUS_ERROR;
            }
        }
    }

    return HAL_STATUS_OK;
}

HAL_Status_t HAL_GPADC_RegisterIRQ(
    HAL_Dev_t *gpadc, GPADC_Channel_t ch,
    GPADC_IRQ_t irq_type, void *data,
    const HAL_Callback_t *irq_Cb
)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    uint32_t ch_num;
    HAL_Callback_t *target_cb = NULL;

    if (gpadc == NULL || !GPADC_CHANNEL_IS_VALID(ch) || !GPADC_IRQ_IS_VALID(irq_type)
        || irq_Cb == NULL || irq_Cb->cb == NULL) {
        return HAL_STATUS_INVALID_PARAM;
    }

    if (temp_handle->state != GPADC_STATE_INIT) {
        return HAL_STATUS_INVALID_STATE;
    }

    ch_num = gpadc_get_channel_num(ch);

    if (irq_type == GPADC_IRQ_LOWER) {
        if (data == NULL) {
            return HAL_STATUS_INVALID_PARAM;
        }
        temp_handle->irq.enable.ch[ch_num].lower = 1;
        temp_handle->irq.low_thr[ch_num] = *(uint16_t *)data;
        target_cb = &temp_handle->irq.chcb[ch_num][GPADC_IRQ_CH_CALLBACK_LOWER];
    } else if (irq_type == GPADC_IRQ_UPPER) {
        if (data == NULL) {
            return HAL_STATUS_INVALID_PARAM;
        }
        temp_handle->irq.enable.ch[ch_num].upper = 1;
        temp_handle->irq.high_thr[ch_num] = *(uint16_t *)data;
        target_cb = &temp_handle->irq.chcb[ch_num][GPADC_IRQ_CH_CALLBACK_UPPER];
    } else if (irq_type == GPADC_IRQ_DATA_READY) {
        temp_handle->irq.enable.ch[ch_num].data_ready = 1;
        target_cb = &temp_handle->irq.chcb[ch_num][GPADC_IRQ_CH_CALLBACK_DATA_READY];
    } else if (irq_type == GPADC_IRQ_ULTRA_OVR_DATA_READY) {
        temp_handle->irq.enable.ultra_ovr_data_ready = 1;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_ULTRA_OVR_DATA_READY];
    } else if (irq_type == GPADC_IRQ_FIFO_NOT_EMPTY) {
        temp_handle->irq.enable.fifo_not_empty = 1;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_FIFO_NOT_EMPTY];
    } else if (irq_type == GPADC_IRQ_FIFO_THR) {
        if (data == NULL) {
            return HAL_STATUS_INVALID_PARAM;
        }
        temp_handle->irq.enable.fifo_thr = 1;
        temp_handle->irq.fifo_thr = *(uint8_t *)data;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_FIFO_THR];
    } else if (irq_type == GPADC_IRQ_DMA_DONE) {
        temp_handle->irq.enable.dma_done = 1;
        temp_handle->irq.dma_fifo_thr = 7;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_DMA_DONE];
    } else {
        return HAL_STATUS_NOT_SUPPORTED;
    }
    target_cb->cb  = irq_Cb->cb;
    target_cb->arg = irq_Cb->arg;

    return HAL_STATUS_OK;
}

void HAL_GPADC_UnRegisterIRQ(
    HAL_Dev_t *gpadc, GPADC_Channel_t ch,
    GPADC_IRQ_t irq_type
)
{
    gpadc_device_t *temp_handle = (gpadc_device_t *)gpadc;
    uint32_t ch_num;
    HAL_Callback_t *target_cb = NULL;

    if (gpadc == NULL || !GPADC_CHANNEL_IS_VALID(ch) || !GPADC_IRQ_IS_VALID(irq_type)) {
        return ;
    }

    if (temp_handle->state != GPADC_STATE_INIT) {
        return ;
    }

    ch_num = gpadc_get_channel_num(ch);

    if (irq_type == GPADC_IRQ_LOWER) {
        temp_handle->irq.enable.ch[ch_num].lower = 0;
        target_cb = &temp_handle->irq.chcb[ch_num][GPADC_IRQ_CH_CALLBACK_LOWER];
    } else if (irq_type == GPADC_IRQ_UPPER) {
        temp_handle->irq.enable.ch[ch_num].upper = 0;
        target_cb = &temp_handle->irq.chcb[ch_num][GPADC_IRQ_CH_CALLBACK_UPPER];
    } else if (irq_type == GPADC_IRQ_DATA_READY) {
        temp_handle->irq.enable.ch[ch_num].data_ready = 0;
        target_cb = &temp_handle->irq.chcb[ch_num][GPADC_IRQ_CH_CALLBACK_DATA_READY];
    } else if (irq_type == GPADC_IRQ_ULTRA_OVR_DATA_READY) {
        temp_handle->irq.enable.ultra_ovr_data_ready = 0;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_ULTRA_OVR_DATA_READY];
    } else if (irq_type == GPADC_IRQ_FIFO_NOT_EMPTY) {
        temp_handle->irq.enable.fifo_not_empty = 0;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_FIFO_NOT_EMPTY];
    } else if (irq_type == GPADC_IRQ_FIFO_THR) {
        temp_handle->irq.enable.fifo_thr = 0;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_FIFO_THR];
    } else if (irq_type == GPADC_IRQ_DMA_DONE) {
        temp_handle->irq.enable.dma_done = 0;
        target_cb = &temp_handle->irq.ipcb[GPADC_IRQ_IP_CALLBACK_DMA_DONE];
    } else {
        return ;
    }
    target_cb->cb  = NULL;
    target_cb->arg = NULL;
}

#endif  /* CONFIG_DRIVER_GPADC */


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */

