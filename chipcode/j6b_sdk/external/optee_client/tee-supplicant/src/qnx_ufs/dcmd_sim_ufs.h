/*
 * $QNXLicenseC:
 * Copyright 2007-2021, QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

/*
 *  dcmd_sim_ufs.h   Non-portable low-level devctl definitions
 *
*/

#ifndef __DCMD_SIM_UFS_H_INCLUDED
#define __DCMD_SIM_UFS_H_INCLUDED

#ifndef _DEVCTL_H_INCLUDED
 #include <devctl.h>
#endif

#include <_pack64.h>
#include <sys/dcmd_cam.h>

typedef struct _ufs_boot_lu {
#define UFS_BOOT_LU_QUERY	0
#define UFS_BOOT_LU_SET		1
	_Uint32t		operation;

#define UFS_BOOT_LU_NONE		0
#define UFS_BOOT_LU_A			1
#define UFS_BOOT_LU_B			2
	_Uint32t		boot_lu;
	_Uint32t		rsvd[4];
} UFS_BOOT_LU;

/* Refer to UFS JEDEC Standard No. 220C for QUERY REQUEST UPIU packets. */
typedef struct _ufs_query {

#define UFS_QUERY_OPCODE_READ_DESC		0x1
#define UFS_QUERY_OPCODE_WRITE_DESC		0x2
#define UFS_QUERY_OPCODE_READ_ATTR		0x3
#define UFS_QUERY_OPCODE_WRITE_ATTR		0x4
#define UFS_QUERY_OPCODE_READ_FLAG		0x5
#define UFS_QUERY_OPCODE_SET_FLAG		0x6
#define UFS_QUERY_OPCODE_CLEAR_FLAG		0x7
#define UFS_QUERY_OPCODE_TOGGLE_FLAG	0x8
	_Uint8t		opcode;
	_Uint8t		idn;
	_Uint8t		index;
	_Uint8t		selector;
	_Uint8t		retries;

#define UFS_QUERY_RSP_SUCCESS				0x00
#define UFS_QUERY_RSP_NOT_READABLE			0xF6
#define UFS_QUERY_RSP_NOT_WRITEABLE			0xF7
#define UFS_QUERY_RSP_ALREADY_WRITTEN		0xF8
#define UFS_QUERY_RSP_INVAL_LENGTH			0xF9
#define UFS_QUERY_RSP_INVAL_VALUE			0xFA
#define UFS_QUERY_RSP_INVAL_SELECTOR		0xFB
#define UFS_QUERY_RSP_INVAL_INDEX			0xFC
#define UFS_QUERY_RSP_INVAL_IDN				0xFD
#define UFS_QUERY_RSP_INVAL_OPCODE			0xFE
#define UFS_QUERY_RSP_GENERAL_FAILURE		0xFF
	_Uint8t		rsp;
	_Uint16t	desc_len;	/* descriptor length to read/write, read/written returned */
	_Uint64t	timeout;    /* timeout in microseconds */
	_Uint32t	data;		/* returned attribute or flag data */
	_Uint32t	rsvd[7];
/*	_Uint8t		desc[]; */	/* variable length descrptor, Note:  data in BIG ENDIAN format */
} UFS_QUERY;

/* Refer to MIPI UniPro Spec for details */
typedef struct _ufs_dme_cfg {	/* Data Management Entity Configuration */
#define UFS_DME_GET					1
#define UFS_DME_SET					2
#define UFS_DME_PEER_GET			3
#define UFS_DME_PEER_SET			4
	_Uint8t		opcode;
#define UFS_RCODE_SUCCESS				0x00
#define UFS_RCODE_INVAL_ATTR			0x01
#define UFS_RCODE_FAILURE				0x01
#define UFS_RCODE_INVAL_ATTR_VALUE		0x02
#define UFS_RCODE_READ_ONLY_ATTR		0x03
#define UFS_RCODE_WRITE_ONLY_ATTR		0x04
#define UFS_RCODE_BAD_IDX				0x05
#define UFS_RCODE_LOCKED_ATTR			0x06
#define UFS_RCODE_BAD_TEST_FEATURE_IDX	0x07
#define UFS_RCODE_PEER_COMM_FAILURE		0x08
#define UFS_RCODE_BUSY					0x09
#define UFS_RCODE_DME_FAILURE			0x0A
	_Uint8t		result_code;		/* Config Result Code */
#define UFS_ATTR_SET_NORM		0
#define UFS_ATTR_SET_STATIC		1
	_Uint8t		attr_set;			/* Attribute Set Type */
	_Uint8t		retries;
	_Uint16t	mib_attr;			/* MIB attribute ID */
	_Uint16t	gen_sel_idx;		/* Gen Selector Index */
	_Uint32t	mib_val;			/* val to set or val from get */
	_Uint32t	rsvd[7];
} UFS_DME_CFG;

#define UFS_PM_STATE_ENABLE        0
#define UFS_PM_STATE_DISABLE       1
typedef struct _ufs_pm_state {
	_Uint32t		state;
} ufs_pm_state_t;

//#define _SIM_UFS 0
#define DCMD_SIM_UFS_BOOT_LU			(__DIOTF(_DCMD_CAM, _SIM_UFS + 0, struct _ufs_boot_lu))
#define DCMD_SIM_UFS_QUERY				(__DIOTF(_DCMD_CAM, _SIM_UFS + 1, struct _ufs_query))
#define DCMD_SIM_UFS_PM_STATE			(__DIOT (_DCMD_CAM, _SIM_UFS + 2, struct _ufs_pm_state))
#define DCMD_SIM_UFS_DME_CFG			(__DIOTF(_DCMD_CAM, _SIM_UFS + 3, struct _ufs_dme_cfg))

#include <_packpop.h>

#endif
