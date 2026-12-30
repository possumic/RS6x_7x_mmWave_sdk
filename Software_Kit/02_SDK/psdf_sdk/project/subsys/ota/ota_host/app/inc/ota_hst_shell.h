/**
 ******************************************************************************
 * @file    ota_hst_shell.h
 * @brief   ota host shell define.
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

#ifndef _OTA_HST_SHELL_H
#define _OTA_HST_SHELL_H

/* Includes.
 * ----------------------------------------------------------------------------
 */
#include "hal_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Exported constants.
 * ----------------------------------------------------------------------------
 */
#define OTA_HST_SHELL_PARAM_CNT_MAX             5

#define OTA_HST_SHELL_MSG_RESET                 1
#define OTA_HST_SHELL_MSG_INFO_UPD              2
#define OTA_HST_SHELL_MSG_INFO_CFM              3
#define OTA_HST_SHELL_MSG_REQ_VER               4
#define OTA_HST_SHELL_MSG_REQ_UPD               5
#define OTA_HST_SHELL_MSG_REQ_CFM               6
#define OTA_HST_SHELL_MSG_IMAGE                 7
#define OTA_HST_SHELL_MSG_AUTO                  9

/* Exported types.
 * ----------------------------------------------------------------------------
 */

typedef struct {
    uint32_t    cmd;
    uint32_t    param[OTA_HST_SHELL_PARAM_CNT_MAX];
} ota_hst_shell_msg_t;

#define OTA_HST_SHELL_MSG_SIZE                      sizeof(ota_hst_shell_msg_t)

/* Exported macro.
 * ----------------------------------------------------------------------------
 */

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

int ota_hst_shell_init(void);

void ota_hst_get_shell_msg(ota_hst_shell_msg_t * pMsg);

#ifdef __cplusplus
}
#endif

#endif /* _OTA_HST_SHELL_H */

/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
