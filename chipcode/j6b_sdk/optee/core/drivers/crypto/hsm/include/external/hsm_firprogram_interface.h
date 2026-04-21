/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 */

#ifndef _HSM_FIRPROG_INTERFACE_H_
#define _HSM_FIRPROG_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
#include "hsm_pkg_parase.h"
/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*
 * @brief:[HSM][KM]CMD
 */
#define HSM_FIRPROG_CMD_INJECT_TRANSKEY	0
#define HSM_FIRPROG_CMD_INJECT_MKEY		1
#define HSM_FIRPROG_CMD_GEN_MASTERKEY	2
#define HSM_FIRPROG_CMD_ALT_INIT		3
#define HSM_FIRPROG_CMD_LOAD_FW			4
#define HSM_FIRPROG_CMD_ALT_FINISH		5

#define HSM_SUCCESS 0

#define MAX_KEYDATA_SIZE 1024

typedef struct {
    uint32_t     keyid;
	uint32_t     key_sz;
	uint8_t      key[MAX_KEYDATA_SIZE];
} hsmFirProgInjectTranskey_t;

typedef struct {
	uint32_t     key_sz;
	uint8_t      key[MAX_KEYDATA_SIZE];
} hsmFirProgInjectMkey_t;

typedef struct {
	struct hsmfw_info_t hsmfw_info;
} hsmFirProgLoadFw_t;

typedef struct {
	uint32_t hsm_fw_offset;
	uint32_t hsm_fw_size;
} hsmFirProgReply_t;

typedef struct {
	uint32_t cmd;
	union {
		hsmFirProgInjectTranskey_t firprog_transkey_req;
		hsmFirProgInjectMkey_t firprog_Mkey_req;
		hsmFirProgLoadFw_t firprog_loadfw_req;
		hsmFirProgReply_t firprog_reply_req;
	}firprogram_srv;
} hsmFirProgSrv_t;

#endif  // _HSM_EFUSE_INTERFACE_H_



