/**
 **************************************************************************************************
 * @brief   project config define.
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
 **************************************************************************************************
 */


#ifndef _PRJ_CONFIG_H
#define _PRJ_CONFIG_H


// #define CONFIG_BOARD_MRS6240_P2512_CPUF                          1

#define CONFIG_PM                                   0

#define CONFIG_PRINTF_EARLY                         1
#define CONFIG_PRINTF_EARLY_UART_NUM                0
#define CONFIG_PRINTF                               1
#define CONFIG_PRINTF_UART_NUM                      0

#define CONFIG_DRIVER_CAN                           1

#define CONFIG_CLK_DCXO_EN                          1
#define CONFIG_CLK_DCXO_OUT_DEV                     1
#define CONFIG_CLK_DCXO_OUT_PLL                     1

/**
 * @brief CAN node index
 */
#if (CAN_TEST_NODE_IDX == 1)

#define CAN_ID_STD_FRAME_RX                             0x118
#define CAN_ID_STD_MASK_RX                              0x00F           /* High 7 bits must match, low 4 bits not care */

#define CAN_ID_EXT_FRAME_RX                             0x01111118
#define CAN_ID_EXT_MASK_RX                              0x0000000F      /* High 25 bits must match, low 4 bits not care */

#define CAN_ID_STD_FRAME_TX_TICK                        0x111
#define CAN_TICK_PERIOD_MS                              1000            /*< ms */

#elif (CAN_TEST_NODE_IDX == 2)

#define CAN_ID_STD_FRAME_RX                             0x228
#define CAN_ID_STD_MASK_RX                              0x00F           /* High 7 bits must match, low 4 bits not care */

#define CAN_ID_EXT_FRAME_RX                             0x02222228
#define CAN_ID_EXT_MASK_RX                              0x0000000F      /* High 25 bits must match, low 4 bits not care */

#define CAN_ID_STD_FRAME_TX_TICK                        0x222
#define CAN_TICK_PERIOD_MS                              1000            /*< ms */

#else

#error "Undefiend CAN_TEST_NODE_IDX"

#endif


#define CONFIG_LOG_IO_TAG_MASK                      0x02000000
#define CONFIG_LOG_IO_MASK                          ((1U << (11)) | (1U << (4)) | (1U << (2)))
#define CONFIG_LOG_IO_TAG_MASK_CAN_DRIVER           CONFIG_LOG_IO_TAG_MASK


#endif /* _PRJ_CONFIG_H */

/*
 **************************************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
