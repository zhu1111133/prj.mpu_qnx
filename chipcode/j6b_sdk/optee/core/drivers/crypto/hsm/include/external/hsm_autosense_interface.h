/**
 * @file hsm_autosense_interface.h
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _HSM_AUTOSENSE_INTERFACE_H_
#define _HSM_AUTOSENSE_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*
 * @def HSM AUTOSENSE CMD
 * autosense ipc command
 */
/*单调计数器接口要不要写？*/
#define HSM_AUTOSENSE_CMD_READ				(0U)	 /**< autosense read command */
#define HSM_AUTOSENSE_CMD_WRITE				(1U)	 /**< autosense write command */
#define HSM_AUTOSENSE_CMD_KEEP_RESET		(2U)	 /**< keep autosense reset */
#define HSM_AUTOSENSE_CMD_FLUSH_RESET		(3U)	 /**< flush autosense reset */
#define HSM_AUTOSENSE_CMD_CLEAR				(4U)	 /**< flush autosense reset */
#define HSM_AUTOSENSE_CMD_REPLY_MASK		(0xff00U)	 /**< autosense reply command mask */

/**
 * @struct hsmAutosenseInfo_t
 * Define the descriptor of autosense info.
 * @NO{S06E08C09}
 */
typedef struct {
	uint32_t     bank;	/**< autosense bank number */
    uint32_t     value;	/**< autosense write value */
} hsmAutosenseInfo_t;

/**
 * @struct HsmAutosenseSrv_t
 * Define the descriptor of autosense ipc transfer struct.
 * @NO{S06E08C09}
 */
typedef struct {
	uint32_t cmd;	/**< autosense cmd */
	union {
		hsmAutosenseInfo_t hsm_autosense_info; /**< autosense IPC cmd info */
	}autosense_srv;	/**< autosense info for IPC */
} HsmAutosenseSrv_t;


#endif  // _HSM_AUTOSENSE_INTERFACE_H_
