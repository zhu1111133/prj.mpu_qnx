/**
 * @file hsm_prov_interface.h
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _HSM_PROV_INTERFACE_H_
#define _HSM_PROV_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*
 * @def HSM_PROV_CMD_KEY
 * fwupdate ipc command
 */
#define HSM_PROV_CMD_KEY 0 /**< hsm fw update init command */

/*
 * @def HSM_PROV_CMD_FW_FINISH
 * fwupdate ipc command
 */
#define HSM_PROV_CMD_FW_FINISH 1 /**< hsm fw update auth command */

/*
 * @def HSM_PROV_CMD_SET_MODE
 * fwupdate ipc command
 */
#define HSM_PROV_CMD_SET_MODE 2 /**< hsm fw update auth command */

/*
 * @def HSM_PROV_CMD_DIS_FAKEMODE
 * fwupdate ipc command
 */
#define HSM_PROV_CMD_DIS_FAKEMODE 3 /**< disable fake efuse */

/*
 * @def HSM FW HSM_UPDATEFW_CMD_REPLY_MASK AUTH CMD
 * fwupdate ipc reply command mask
 */
#define HSM_PROV_CMD_REPLY_MASK 0xff00 /**< hsm fw update cmd reply mask */

/**
 * @struct HsmFwUpdateSrv_t
 * Define the descriptor of hsm fw update ipc info.
 * @NO{S06E08C11}
 */
typedef struct {
	uint32_t Cmd; /**< hsm fw update ipc cmd */
	union {
		uint32_t ProvMode; /**< hsm fw update req info */
	} HsmProvSrv; /**< hsm fw update ipc cmd */
} HsmProvSrvType;

#endif // _HSM_PROV_INTERFACE_H_
