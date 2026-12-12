/**
 ******************************************************************************
 * @file       hal_gpadc.h
 * @brief      GPADC hadware abstract layer define
 * @verbatim   null
 * @note       Currently, only single point measurement is supported, and
 *             the measurement mode is GPADC_MODE_SINGLE_CYCLE.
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

#ifndef _HAL_GPADC_H_
#define _HAL_GPADC_H_


/* Includes ------------------------------------------------------------------*/
#include "hal_types.h"
#include "hal_dev.h"

#ifdef __cplusplus
extern "C" {
#endif


/* Macro define.
 * ----------------------------------------------------------------------------
 */
#ifndef CONFIG_GPADC_PM
#define CONFIG_GPADC_PM                             CONFIG_PM
#endif

#ifndef CONFIG_GPADC_CAL_ENA
#define CONFIG_GPADC_CAL_ENA                        0
#endif

#if (CONFIG_SECTION_ATTRIBUTE_SRAM && CONFIG_DRIVER_GPADC)
#define __gpadc_sram_text               __sram_text
#define __gpadc_sram_rodata             __sram_rodata
#define __gpadc_sram_data               __sram_data
#define __gpadc_sram_bss                __sram_bss
#else
#define __gpadc_sram_text
#define __gpadc_sram_rodata
#define __gpadc_sram_data
#define __gpadc_sram_bss
#endif

#ifndef BIT
#define BIT(n)                          (1U << (n))
#endif

#define GPADC_PORT_S_BG_MODE_INPUT_MVOL             (1200U)  // 1.2V
#define GPADC_PORT_S_BG_MODE_INPUT_MVOL_MAX         (3600U)  // 3.6V


/* Type define.
 * ----------------------------------------------------------------------------
 */
typedef enum {
    GPADC_PORT_S                        = 0U,

    GPADC_PORT_NUM,
} GPADC_Port_t;

typedef enum {
    GPADC_CHANNEL_NONE                  = 0U,
    GPADC_CHANNEL_0                     = BIT(0),  // PA8
    GPADC_CHANNEL_1                     = BIT(1),  // PA9
    GPADC_CHANNEL_2                     = BIT(2),  // PA10
    GPADC_CHANNEL_3                     = BIT(3),  // PA11
    GPADC_CHANNEL_4                     = BIT(4),  // PA12
    GPADC_CHANNEL_5                     = BIT(5),  // PA13
    GPADC_CHANNEL_6                     = BIT(6),  // PA6
    GPADC_CHANNEL_7                     = BIT(7),  // PA7

    GPADC_CHANNEL_8                     = BIT(8),  // DCDC, V13 on board
    GPADC_CHANNEL_9                     = BIT(9),  // VBAT, VCC on board, not support now!

    GPADC_CHANNEL_DCDC                  = GPADC_CHANNEL_8,
    GPADC_CHANNEL_VBAT                  = GPADC_CHANNEL_9,

    GPADC_CHANNEL_NUM                   = 10U,
    GPADC_CHANNEL_GPIO_NUM              = 8U,
    GPADC_CHANNEL_MASK                  = BIT(GPADC_CHANNEL_NUM) - 1,
} GPADC_Channel_t;
#define GPADC_CHANNEL_IS_VALID(ch) \
    (((ch) & GPADC_CHANNEL_MASK) && (((ch) & (~GPADC_CHANNEL_MASK)) == 0x0))
#define GPADC_CHANNEL_IS_ONLY_ONE(ch) \
    (((ch) != 0) && (((ch) & ((ch) - 1)) == 0))

typedef enum {
    GPADC_MODE_SINGLE                   = 0U,
    GPADC_MODE_SINGLE_CYCLE,
    GPADC_MODE_CONTINUOUS,
    GPADC_MODE_BURST,  // support DMA and FIFO

    GPADC_MODE_DEFAULT                  = GPADC_MODE_SINGLE_CYCLE,
} GPADC_Mode_t;
#define GPADC_MODE_IS_VALID(mode) \
    (((mode) == GPADC_MODE_SINGLE) || ((mode) == GPADC_MODE_SINGLE_CYCLE) \
     || ((mode) == GPADC_MODE_CONTINUOUS) || ((mode) == GPADC_MODE_BURST))

typedef enum {
    GPADC_IRQ_LOWER                     = 0U,
    GPADC_IRQ_UPPER,
    GPADC_IRQ_DATA_READY,
    GPADC_IRQ_ULTRA_OVR_DATA_READY,            // 4096 times oversampling
    GPADC_IRQ_FIFO_NOT_EMPTY,
    GPADC_IRQ_FIFO_THR,
    GPADC_IRQ_DMA_DONE,

    GPADC_IRQ_NUM,
} GPADC_IRQ_t;
#define GPADC_IRQ_IS_VALID(irq) \
    (((irq) == GPADC_IRQ_ULTRA_OVR_DATA_READY) || ((irq) == GPADC_IRQ_LOWER) \
     || ((irq) == GPADC_IRQ_DATA_READY) || ((irq) == GPADC_IRQ_UPPER)        \
     || ((irq) == GPADC_IRQ_FIFO_NOT_EMPTY) || ((irq) == GPADC_IRQ_FIFO_THR) \
     || ((irq) == GPADC_IRQ_DMA_DONE))

typedef enum {
    GPADC_CLK_SOURCE_LPCLK              = 0U,
    GPADC_CLK_SOURCE_DCXO,
    GPADC_CLK_SOURCE_MSI,
    GPADC_CLK_SOURCE_PLLDEV,

    GPADC_CLK_SOURCE_DEFAULT            = GPADC_CLK_SOURCE_MSI,
} GPADC_Clk_Source_t;
#define GPADC_CLK_SOURCE_IS_VALID(src) \
    (((src) == GPADC_CLK_SOURCE_LPCLK) || ((src) == GPADC_CLK_SOURCE_DCXO)   \
     || ((src) == GPADC_CLK_SOURCE_MSI) || ((src) == GPADC_CLK_SOURCE_PLLDEV))

typedef enum {
    GPADC_CLK_PRE_DIV_2                 = 0U,
    GPADC_CLK_PRE_DIV_4,
    GPADC_CLK_PRE_DIV_6,
    GPADC_CLK_PRE_DIV_8,
    GPADC_CLK_PRE_DIV_10,
    GPADC_CLK_PRE_DIV_12,
    GPADC_CLK_PRE_DIV_14,

    GPADC_CLK_PRE_DIV_DEFAULT           = GPADC_CLK_PRE_DIV_2,
} GPADC_Clk_PreDiv_t;
#define GPADC_CLK_PRE_DIV_IS_VALID(div) \
    (((div) == GPADC_CLK_PRE_DIV_2) || ((div) == GPADC_CLK_PRE_DIV_4)      \
     || ((div) == GPADC_CLK_PRE_DIV_6) || ((div) == GPADC_CLK_PRE_DIV_8)   \
     || ((div) == GPADC_CLK_PRE_DIV_10) || ((div) == GPADC_CLK_PRE_DIV_12) \
     || ((div) == GPADC_CLK_PRE_DIV_14))

typedef enum {
    GPADC_FCLK_DIV_1                    = 0U,
    GPADC_FCLK_DIV_2,
    GPADC_FCLK_DIV_4,
    GPADC_FCLK_DIV_8,
    GPADC_FCLK_DIV_16,
    GPADC_FCLK_DIV_32,
    GPADC_FCLK_DIV_64,
    GPADC_FCLK_DIV_128,

    GPADC_FCLK_DIV_DEFAULT              = GPADC_FCLK_DIV_1,
} GPADC_FClk_Div_t;
#define GPADC_FCLK_DIV_IS_VALID(div) \
    (((div) == GPADC_FCLK_DIV_1) || ((div) == GPADC_FCLK_DIV_2)      \
     || ((div) == GPADC_FCLK_DIV_4) || ((div) == GPADC_FCLK_DIV_8)   \
     || ((div) == GPADC_FCLK_DIV_16) || ((div) == GPADC_FCLK_DIV_32) \
     || ((div) == GPADC_FCLK_DIV_64) || ((div) == GPADC_FCLK_DIV_128))

typedef enum {
    GPADC_REF_VOL_MODE_BG               = 0U,  // use internal reference voltage
    GPADC_REF_VOL_MODE_VDDIO,                  // use external reference voltage

    GPADC_REF_VOL_MODE_DEFAULT          = GPADC_REF_VOL_MODE_BG,
} GPADC_Ref_Vol_Mode_t;  // reference voltage mode
#define GPADC_REF_VOL_MODE_IS_VALID(mode) \
    (((mode) == GPADC_REF_VOL_MODE_BG) || ((mode) == GPADC_REF_VOL_MODE_VDDIO))

typedef enum {
    GPADC_INPUT_SHRINK_NONE             = 0U,  // no shrink
    GPADC_INPUT_SHRINK_2_3,                    // 2/3
    GPADC_INPUT_SHRINK_1_2,                    // 1/2
    GPADC_INPUT_SHRINK_1_3,                    // 1/3
    GPADC_INPUT_SHRINK_1_5,                    // 1/5
    GPADC_INPUT_SHRINK_1_9,                    // 1/9

    GPADC_INPUT_SHRINK_DEFAULT          = GPADC_INPUT_SHRINK_1_3,
} GPADC_Input_Shrink_t;
#define GPADC_INPUT_SHRINK_IS_VALID(shrink) \
    (((shrink) == GPADC_INPUT_SHRINK_NONE) || ((shrink) == GPADC_INPUT_SHRINK_2_3)   \
     || ((shrink) == GPADC_INPUT_SHRINK_1_2) || ((shrink) == GPADC_INPUT_SHRINK_1_3) \
     || ((shrink) == GPADC_INPUT_SHRINK_1_5) || ((shrink) == GPADC_INPUT_SHRINK_1_9))

typedef enum {
    GPADC_RCFILTER_BANDWIDTH_NONE       = 0U,  // no RC Filter
    GPADC_RCFILTER_BANDWIDTH_2_M,              // 2M
    GPADC_RCFILTER_BANDWIDTH_1_M,              // 1M
    GPADC_RCFILTER_BANDWIDTH_0_5_M,            // 0.5M
    GPADC_RCFILTER_BANDWIDTH_0_25_M,           // 0.25M
    GPADC_RCFILTER_BANDWIDTH_0_13_M,           // 0.13M

    GPADC_RCFILTER_BANDWIDTH_DEFAULT    = GPADC_RCFILTER_BANDWIDTH_1_M,
} GPADC_RCF_BW_t;  // RC Filter bandwidth
#define GPADC_RCF_BW_IS_VALID(bw) \
    (((bw) == GPADC_RCFILTER_BANDWIDTH_NONE) || ((bw) == GPADC_RCFILTER_BANDWIDTH_2_M)         \
     || ((bw) == GPADC_RCFILTER_BANDWIDTH_1_M) || ((bw) == GPADC_RCFILTER_BANDWIDTH_0_5_M)    \
     || ((bw) == GPADC_RCFILTER_BANDWIDTH_0_25_M) || ((bw) == GPADC_RCFILTER_BANDWIDTH_0_13_M))

typedef enum {
    GPADC_QUA_ACC_6_BIT                 = 0U,
    GPADC_QUA_ACC_8_BIT,
    GPADC_QUA_ACC_10_BIT,
    GPADC_QUA_ACC_12_BIT,

    GPADC_QUA_ACC_DEFAULT               = GPADC_QUA_ACC_12_BIT,
} GPADC_Qua_Acc_t;  // quantization accuracy
#define GPADC_QUA_ACC_IS_VALID(res) \
    (((res) == GPADC_QUA_ACC_6_BIT) || ((res) == GPADC_QUA_ACC_8_BIT)     \
     || ((res) == GPADC_QUA_ACC_10_BIT) || ((res) == GPADC_QUA_ACC_12_BIT))

typedef enum {
    GPADC_SAMPLE_OVER_NONE              = 0U,
    GPADC_SAMPLE_OVER_16X,
    GPADC_SAMPLE_OVER_32X,
    GPADC_SAMPLE_OVER_64X,
    GPADC_SAMPLE_OVER_128X,

    GPADC_SAMPLE_OVER_DEFAULT           = GPADC_SAMPLE_OVER_16X,
} GPADC_Sample_Over_t;
#define GPADC_SAMPLE_OVER_IS_VALID(smp_ovr) \
    (((smp_ovr) == GPADC_SAMPLE_OVER_NONE) || ((smp_ovr) == GPADC_SAMPLE_OVER_16X)  \
     || ((smp_ovr) == GPADC_SAMPLE_OVER_32X) || ((smp_ovr) == GPADC_SAMPLE_OVER_64X)\
     || ((smp_ovr) == GPADC_SAMPLE_OVER_128X))

typedef enum {
    GPADC_PARAM_TYPE_SET_OVR_SAMPLE     = 0U,
    GPADC_PARAM_TYPE_SET_ULTRA_OVR_SAMPLE,
} GPADC_Param_Type_t;

/**
 * To set sampling rate.
 *
 * sampling rate = clock(src) / pre_div / fclk_div
 */
typedef struct {
    GPADC_Clk_Source_t                  src;
    GPADC_Clk_PreDiv_t                  pre_div;
    GPADC_FClk_Div_t                    fclk_div;
} GPADC_Sample_Rate_Cfg_t;

typedef struct {
    GPADC_Mode_t                        work_mode;

#define GPADC_VDDIO_3V3                 (3300)
#define GPADC_VDDIO_1V8                 (1800)
#define GPADC_VDDIO_DEFAULT             GPADC_VDDIO_3V3
    uint32_t                            vddio_mvol;

    uint32_t                            max_mvol;  // unit is mv
    GPADC_Input_Shrink_t                input_shrink;
} GPADC_Base_Cfg_t;

typedef struct {
    GPADC_RCF_BW_t                      rcf_bw;
    GPADC_Ref_Vol_Mode_t                reference;
    uint32_t                            ref_mvol;
    GPADC_Qua_Acc_t                     resolution;
    bool                                smp_ovr_en;
    bool                                smp_utra_ovr_en;
    GPADC_Sample_Over_t                 smp_ovr;
    GPADC_Channel_t                     smp_utra_ovr_ch;
} GPADC_Ext_Cfg_t;


/* Exported functions.
 * ----------------------------------------------------------------------------
 */
#if (CONFIG_DRIVER_GPADC)

/**
 * @brief       Initialize the GPADC peripheral.
 *
 * @param id    GPADC device id.
 *
 * @retval      GPADC device handler pointer.
 */
HAL_Dev_t * HAL_GPADC_Init(GPADC_Port_t id);

/**
 * @brief       DeInitialize the GPADC peripheral.
 *
 * @param gpadc GPADC device handler pointer.
 */
void HAL_GPADC_DeInit(HAL_Dev_t *gpadc);

/**
 * @brief       Set default parameter for base config.
 *
 * @note        If measuring DCDC(ch8) or VBAT(ch9), is_test_dcdc_or_vbat needs
 *              to be set to true, otherwise the voltage value will be inaccurate.
 *              If GPIO is needed for ADC, do not set is_test_dcdc_or_vbat to
 *              true, which means that GPIO and (DCDC or VBAT) cannot be measured
 *              simultaneously.
 *
 * @param cfg   The base config.
 *
 * @param vddio_mvol
 *              The vddio mvol.
 *
 * @param is_test_dcdc_or_vbat
 *              Use ch8 to test dcdc or use ch9 to test vbat.
 *              if true, will set shrink=2/3.
 */
void HAL_GPADC_BaseConfig_SetDefaultParam(
    GPADC_Base_Cfg_t *cfg, uint32_t vddio_mvol,
    bool is_test_dcdc_or_vbat
);

/**
 * @brief       Config GPADC base parameter.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param cfg   GPADC base configuration.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_Config(HAL_Dev_t *gpadc, GPADC_Base_Cfg_t *cfg);

/**
 * @brief       Config GPADC sampling rate parameter.
 *
 * @note        Must be called before HAL_GPADC_Open or after HAL_GPADC_Close,
 *              witch can be used to configure the sampling rate.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param cfg   GPADC sampling rate configuration.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_SetSampleRate(HAL_Dev_t *gpadc, GPADC_Sample_Rate_Cfg_t *cfg);

/**
 * @brief       Get current sampling rate.
 *
 * @note        The higher the clock freq, the higher the sampling rate.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param sample_rate
 *              The current sampling rate.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_GetSampleRate(HAL_Dev_t *gpadc, uint32_t *sample_rate);

/**
 * @brief       Extended configuration.
 *
 * @note        The returned sampling rate is inaccurate.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param type  The extended configuration type.
 *
 * @param param The extended configuration parameter.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_ExtControl(HAL_Dev_t *gpadc, GPADC_Param_Type_t type, void *param);

/**
 * @brief       Open GPADC peripheral.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param channels
 *              The channels will be open, @reftype GPADC_Channel_t.
 *              If testing DCDC(ch8) or VBAT(ch9), shrink=2/3 is required.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_Open(HAL_Dev_t *gpadc, uint32_t channels);

/**
 * @brief       Close GPADC peripheral.
 *
 * @param gpadc GPADC device handler pointer.
 */
void HAL_GPADC_Close(HAL_Dev_t *gpadc);

/**
 * @brief       Set buffer for DMA when use burst mode.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param buffer
 *              The buffer for DMA.
 *
 * @param size  The size of buffer.
 */
void HAL_GPADC_SetBurstDMABuffer(HAL_Dev_t *gpadc, uint16_t *buffer, uint32_t size);

/**
 * @brief       Start GPADC peripheral.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_Start(HAL_Dev_t *gpadc);

/**
 * @brief       Stop GPADC peripheral.
 *
 * @param gpadc GPADC device handler pointer.
 */
void HAL_GPADC_Stop(HAL_Dev_t *gpadc);

/**
 * @brief       Read a GPADC channel raw data.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param ch    GPADC channel.
 *
 * @param buffer
 *              The buffer to store raw data.
 *              If the data bit width is less or equal to 8 bits,  consider it as uint8_t*,
 *              if the data bit width is less or equal to 16 bits,  consider it as uint16_t*,
 *              if the data bit width is less or equal to 32 bits,  consider it as uint32_t*.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_ReadChannelRaw(HAL_Dev_t *gpadc, GPADC_Channel_t ch, void *buffer);

/**
 * @brief       Read GPADC FIFO raw data.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param buffer
 *              The buffer to store raw data.
 *
 * @param read_num
 *              The palnned number of sampling points to be read
 *              will also return the actual number of points read.
 *
 * @param timeout_ms
 *              The timeout time, unit is ms.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_ReadFifoRaw(
    HAL_Dev_t *gpadc,
    uint16_t *buffer, uint32_t *read_num,
    uint32_t timeout_ms
);

/**
 * @brief       Transform data from raw to mvol.
 *
 * @note        Only support:
 *                  shrink       = 2/3
 *                  ref_vol_mode = BG
 *                  ref_vol      = 1.2V
 *                  resolution   = 12bits
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param ch    GPADC channel.
 *
 * @param raw   The raw data.
 *              If the data bit width is less or equal to 8 bits,  consider it as uint8_t*,
 *              if the data bit width is less or equal to 16 bits,  consider it as uint16_t*,
 *              if the data bit width is less or equal to 32 bits,  consider it as uint32_t*.
 *
 * @param mvol  The transed data.
 *
 * @param trans_len
 *              The trans len.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_Raw2MVol(
    HAL_Dev_t *gpadc, GPADC_Channel_t ch,
    void *raw, uint32_t *mvol, uint32_t trans_len
);

/**
 * @brief       Transform fifo data from raw to channel and data.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param raw   The fifo raw data.
 *
 * @param channel
 *              The channel info.
 *
 * @param data  The transed raw data.
 *              If the data bit width is less or equal to 8 bits,  consider it as uint8_t*,
 *              if the data bit width is less or equal to 16 bits,  consider it as uint16_t*,
 *              if the data bit width is less or equal to 32 bits,  consider it as uint32_t*.
 *
 * @param trans_len
 *              The trans len.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_FifoRaw2ChannelData(
    HAL_Dev_t *gpadc,
    uint16_t *raw, uint8_t *channel, void *data,
    uint32_t trans_len
);

/**
 * @brief       Register one IRQ for a GPADC channel.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param ch    GPADC channel.
 *
 * @param irq_type
 *              The IRQ type to be registered.
 *
 * @param data  The data required for IRQ type.
 *              GPADC_IRQ_LOWER                need uint16_t(cmp),
 *              GPADC_IRQ_UPPER                need uint16_t(cmp),
 *              GPADC_IRQ_DATA_READY           need NULL,
 *              GPADC_IRQ_ULTRA_OVR_DATA_READY need NULL,          no need to set channel,
 *              GPADC_IRQ_FIFO_NOT_EMPTY       need NULL,          no need to set channel,
 *              GPADC_IRQ_FIFO_THR             need uint8_t(thr),  no need to set channel,
 *              GPADC_IRQ_DMA_DONE             need NULL,          no need to set channel.
 *
 * @param irq_Cb
 *              The callback function and arg.
 *
 * @return      HAL_STATUS_OK if successful,
 *              Negative HAL_STATUS_* errno for possible error codes.
 */
HAL_Status_t HAL_GPADC_RegisterIRQ(
    HAL_Dev_t *gpadc, GPADC_Channel_t ch,
    GPADC_IRQ_t irq_type, void *data,
    const HAL_Callback_t *irq_Cb
);

/**
 * @brief       Unregister one IRQ for a GPADC channel.
 *
 * @param gpadc GPADC device handler pointer.
 *
 * @param ch    GPADC channel.
 *
 * @param irq_type
 *              The IRQ type to be unregistered.
 */
void HAL_GPADC_UnRegisterIRQ(
    HAL_Dev_t *gpadc, GPADC_Channel_t ch,
    GPADC_IRQ_t irq_type
);

#endif  /* CONFIG_DRIVER_GPADC */


#ifdef __cplusplus
}
#endif

#endif /* _HAL_GPADC_H_ */
/*
 **************************************************************************************************
 * (C) COPYRIGHT POSSUMIC Technology
 * END OF FILE
 */

