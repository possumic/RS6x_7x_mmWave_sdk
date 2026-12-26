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

#define CONFIG_MMW_CTRL                                     1
#define CONFIG_MMW_CALIB_DATA_LOAD                          1  // load ant calib data from flash
#define CONFIG_MMW_DRIVER                                   1
#define CONFIG_MMW_CTRL_HS                                  1  // high speed with AB frame.


#define CONFIG_MMW_CTRL_AUTO_CALIB                          1  // enable Auto-Calibration.
#define CONFIG_MMW_CTRL_HDR_CALIB                           0  // enable HDR-Calibration.


#define CONFIG_HEAP_SIZE                                   (1024 * 150)

/*
 * Set the resources for DATACUBE reporting. 
 * Configuring additional SRAM provides the capability to buffer more frame data
 * The calculation method for the number of cacheable integer frames is: 
 * CONFIG_DATACUBE_REPORT_MAX_HEAP_SIZE divided by the per-frame data size
 * Users can perform this calculation based on their frame configuration and adjust accordingly. 
 * Important: This value cannot be greater than CONFIG_HEAP_SIZE
 */
#define CONFIG_DATACUBE_REPORT_MAX_HEAP_SIZE				(1024 * 96)

/* Default specification 'Nomal' is used,
 * please refer to the hif_config.h filer for detailed configuration
 * */
#define CONFIG_HIF                                          1

#define CONFIG_HIF_APP_DATA_POOL							1

#define CONFIG_HIF_PHY_UART_DEF_NUM                         1

#define CONFIG_MMW_DRIVER                                   1

#define CONFIG_SHELL                                        0
#if (CONFIG_SHELL)
#define CONFIG_SHELL_UART_NUM                               0
#define CONFIG_DRIVER_UART_0                                1
#define CONFIG_MMW_SHELL                                    1
#define CONFIG_SHELL_CMD_VERSION                            1
#define CONFIG_SHELL_CMD_HEAP                               1
// #define CONFIG_SHELL_CMD_FLASH                              1
#define CONFIG_SHELL_CMD_MEM                                1
#define CONFIG_SHELL_CMD_CLK                                1
#define CONFIG_SHELL_CMD_KERNEL                             1
#define CONFIG_SHELL_CMD_SYS                                1
#endif

//#define CONFIG_LOG_IO_TAG_MASK                            (0x1000)
//#define CONFIG_LOG_IO_MASK                                (0x800)

#define CONFIG_PM                                           0
#define CONFIG_PMU_EXTLDO_SLEEP_SW_SUBMODE                  1

/* radar_framework_sys_init macro */
#define CONFIG_HIF_PHY_TYPE                                 4
#define CONFIG_HIF_APP_SPEC_POOL                            0
#define CONFIG_RADAR_FRAMEWORK_FT                           1
#define CONFIG_MMW_DRIVER_TEMP_MGMT                         1
#define CONFIG_MMW_LOOP_TASK_MONITOR                        1
#define CONFIG_MMW_WATCHDOG                                 1

#define CONFIG_WDG_TIMEOUT_MS                               5000

#define CONFIG_RADAR_FRAMEWORK_1D_FRAME_EN                  0
#define CONFIG_RADAR_FRAMEWORK_2D_FRAME_EN                  1

#define CONFIG_VEHICLE_DEMO                                 1

#define DEBUG_MMW_BFRAME_DISABLE                            0

#endif /* _PRJ_CONFIG_H */

/*
 **************************************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
