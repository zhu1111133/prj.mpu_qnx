/**
 * @file hsm_fw_update_interface.h
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _HSM_UPDATE_FW_INTERFACE_H_
#define _HSM_UPDATE_FW_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*
 * @def HSM FW UPDATE INIT CMD
 * fwupdate ipc command
 */
#define HSM_UPDATEFW_CMD_INIT 0 /**< hsm fw update init command */

/*
 * @def HSM FW UPDATE AUTH CMD
 * fwupdate ipc command
 */
#define HSM_UPDATEFW_CMD_AUTH 1 /**< hsm fw update auth command */

/*
 * @def HSM FW UPDATE RECRYPT CMD
 * fwupdate ipc command
 */
#define HSM_UPDATEFW_CMD_RECRYPT 2 /**< hsm fw update recrypt command */

/*
 * @def HSM FW UPDATE  LOAD RCA2HSM CMD
 * fwupdate ipc command
 */
#define TA_FW_UPDATE_CMD_LOAD_RCA 3 /**< hsm fw update load rca2hsm command */

/*
 * @def HSM FW HSM_UPDATEFW_CMD_REPLY_MASK AUTH CMD
 * fwupdate ipc reply command mask
 */
#define HSM_UPDATEFW_CMD_REPLY_MASK 0xff00 /**< hsm fw update cmd reply mask */

#define NOUCE_BUF_SIZE 32 /**< HSM success return code */
#define SIG_BUF_SIZE 64 /**< HSM success return code */

/**
 * @struct hsmFwUpdate_init_t
 * Define the descriptor of hsm image info.
 * @NO{S06E08C11}
 */
typedef struct {
	uint32_t fw_type;
	uintptr_t cert_paddr;
	uint32_t cert_size;
	uintptr_t hsm_fw_paddr;
	uint32_t hsm_fw_size;
	uint8_t nouce[NOUCE_BUF_SIZE];
	uint32_t nouce_size;
} hsmFwUpdate_init_t;

/**
 * @struct hsmFwUpdate_auth_t
 * Define the descriptor of hsm image info.
 * @NO{S06E08C11}
 */
typedef struct {
	uint32_t fw_type;
	uint8_t sig[SIG_BUF_SIZE];
} hsmFwUpdate_auth_t;

/**
 * @struct hsmFwUpdate_update_t
 * Define the descriptor of hsm image info.
 * @NO{S06E08C11}
 */
typedef struct {
	uint32_t fw_type;
	uintptr_t fw_paddr;
	uint32_t fw_size;
} hsmFwUpdate_recrypt_t;

typedef struct {
	uintptr_t rca_paddr;
	uint32_t rca_size;
} hsmFwUpdate_rca_t;

/**
 * @struct HsmFwUpdateSrv_t
 * Define the descriptor of hsm fw update ipc info.
 * @NO{S06E08C11}
 */
typedef struct {
	uint32_t cmd; /**< hsm fw update ipc cmd */
	union {
		hsmFwUpdate_init_t fwupdate_init_req; /**< hsm fw update req info */
		hsmFwUpdate_auth_t fwupdate_auth_req; /**< hsm fw update req info */
		hsmFwUpdate_recrypt_t fwupdate_recrypt_req; /**< hsm fw update req info */
		hsmFwUpdate_rca_t fwupdate_rca_req; /**< hsm fw update req info */
	} upfwdate_srv; /**< hsm fw update ipc cmd */
} HsmFwUpdateSrv_t;

#endif // _HSM_UPDATE_FW_INTERFACE_H_
