/**
 ******************************************************************************
 * @file    ota_dev_shell.c
 * @brief   ota device shell define.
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
#include "hal_dev.h"

#include "common.h"

#include "ota.h"
#include "ota_hst_shell.h"

#include "shell_config.h"
#include "shell.h"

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
#define OTA_HST_SHELL_QUEUE_SIZE                        2

/* Private variables.
 * ----------------------------------------------------------------------------
 */
static OSI_Queue_t otaShellQueue;

/* Private function prototypes.
 * ----------------------------------------------------------------------------
 */

/* Exported functions.
 * ----------------------------------------------------------------------------
 */

int ota_hst_shell_init(void)
{
    return OSI_QueueCreate(&otaShellQueue,
                           OTA_HST_SHELL_QUEUE_SIZE,
                           OTA_HST_SHELL_MSG_SIZE);
}

void ota_hst_get_shell_msg(ota_hst_shell_msg_t * pMsg)
{
    OSI_QueueReceive(&otaShellQueue, pMsg, OSI_WAIT_FOREVER);
}

int ota_reset_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;

    shellMsg.cmd = OTA_HST_SHELL_MSG_RESET;

    OSI_QueueSend(&otaShellQueue, &shellMsg, 0);

    return HAL_STATUS_OK;
}

int ota_info_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;

    if (argc == 1) {
        shellMsg.cmd = OTA_HST_SHELL_MSG_INFO_UPD;

        OSI_QueueSend(&otaShellQueue, &shellMsg, 0);
    } else {
        shellPrint(shell, "USAGE: get ota current img version and upgrade area size\n");

        return HAL_STATUS_INVALID_PARAM;
    }


    return HAL_STATUS_OK;
}

int ota_state_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;

    if (argc == 1) {
        shellMsg.cmd = OTA_HST_SHELL_MSG_INFO_CFM;

        OSI_QueueSend(&otaShellQueue, &shellMsg, 0);
    } else {
        shellPrint(shell, "USAGE: get ota uprage img confirmed state\n");

        return HAL_STATUS_INVALID_PARAM;
    }


    return HAL_STATUS_OK;
}


int ota_write_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;

    if (argc == 3) {
        shellMsg.cmd = OTA_HST_SHELL_MSG_IMAGE;
        shellMsg.param[0] = strtoul(argv[1], NULL, 16);
        shellMsg.param[1] = strtoul(argv[2], NULL, 16);

        OSI_QueueSend(&otaShellQueue, &shellMsg, 0);
    } else {
        shellPrint(shell, "USAGE: write upgrade img to ota device\n\t%s\n",
            "<image-store-addr> <image-total-size>");
        return HAL_STATUS_INVALID_PARAM;
    }


    return HAL_STATUS_OK;
}


int ota_upgrade_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;
    int status = HAL_STATUS_INVALID_PARAM;

    do {
        if (argc == 2) {
            if (!strcmp(argv[1], "test")) {
                shellMsg.param[0] = OTA_UPGRADE_MODE_TEST;
            } else if (!strcmp(argv[1], "perm")) {
                shellMsg.param[0] = OTA_UPGRADE_MODE_PERM;
            } else {
                break;
            }

            shellMsg.cmd      = OTA_HST_SHELL_MSG_REQ_UPD;

            OSI_QueueSend(&otaShellQueue, &shellMsg, 0);

            status = HAL_STATUS_OK;
        }
    } while (0);

    if (status != HAL_STATUS_OK) {
        shellPrint(shell, "USAGE: request ota device upgrade\n\t%s\n",
            "<test/perm>");
    }


    return status;
}


int ota_verify_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;

    if (argc == 1) {
        shellMsg.cmd = OTA_HST_SHELL_MSG_REQ_VER;

        OSI_QueueSend(&otaShellQueue, &shellMsg, 0);
    } else {
        shellPrint(shell, "USAGE: get ota uprage img confirmed state\n");

        return HAL_STATUS_INVALID_PARAM;
    }


    return HAL_STATUS_OK;
}


int ota_confirmed_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;

    if (argc == 1) {
        shellMsg.cmd = OTA_HST_SHELL_MSG_REQ_CFM;

        OSI_QueueSend(&otaShellQueue, &shellMsg, 0);
    } else {
        shellPrint(shell, "USAGE: Confirm current device img as permanent. No param\n");

        return HAL_STATUS_INVALID_PARAM;
    }

    return HAL_STATUS_OK;
}

int ota_auto_cmd(Shell *shell, int argc, char *argv[])
{
    ota_hst_shell_msg_t shellMsg;
    int status = HAL_STATUS_INVALID_PARAM;

    do {
        if ((argc != 5) && (argc != 6)) {
            break;
        }

        if (!strcmp(argv[1], "test")) {
            shellMsg.param[0] = OTA_UPGRADE_MODE_TEST;
        } else if (!strcmp(argv[1], "perm")) {
            shellMsg.param[0] = OTA_UPGRADE_MODE_PERM;
        } else {
            break;
        }

        /* img-0 store addr */
        shellMsg.param[1] = strtoul(argv[2], NULL, 16);
        /* img-1 store addr */
        shellMsg.param[2] = strtoul(argv[3], NULL, 16);
        /* img size */
        shellMsg.param[3] = strtoul(argv[4], NULL, 16);

        /* count */
        if (argc == 6) {
            shellMsg.param[4] = strtoul(argv[5], NULL, 10);
        } else {
            shellMsg.param[4] = 1;
        }

        shellMsg.cmd      = OTA_HST_SHELL_MSG_AUTO;
        OSI_QueueSend(&otaShellQueue, &shellMsg, 0);

        status = HAL_STATUS_OK;

    } while (0);

    if (status != HAL_STATUS_OK) {
        shellPrint(shell, "USAGE: auto run the ota process\n\t%s\n",
            "<test/perm> <1-img-addr> <2-img-addr> <img-size> [count]");
    }


    return status;
}


ShellCommand ota_hst_cmds[] = {
    SHELL_CMD_ITEM(reset,       ota_reset_cmd,      "reset ota device"                  ),
    SHELL_CMD_ITEM(info ,       ota_info_cmd ,      "get ota device info"               ),
    SHELL_CMD_ITEM(state,       ota_state_cmd ,     "get ota device comfirmed state"    ),
    SHELL_CMD_ITEM(write,       ota_write_cmd ,     "write upgrade img to ota device"   ),
    SHELL_CMD_ITEM(upgrade,     ota_upgrade_cmd ,   "request ota device upgrade"        ),
    SHELL_CMD_ITEM(verify,      ota_verify_cmd ,    "verify ota device image"           ),
    SHELL_CMD_ITEM(confirmed,   ota_confirmed_cmd , "confirmed ota device image"        ),

    SHELL_CMD_ITEM(auto ,       ota_auto_cmd ,      "auto run the ota process"          ),
    SHELL_CMD_ITEM_END()
};

SHELL_CMD_GROUP(ota, ota_hst_cmds, "ota host command");


/*
 ******************************************************************************
 * (C) COPYRIGHT POSSUMIC TECHNOLOGY
 * END OF FILE
 */
