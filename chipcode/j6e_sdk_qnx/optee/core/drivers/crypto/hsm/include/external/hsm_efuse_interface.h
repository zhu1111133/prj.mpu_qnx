/**
 * @file hsm_efuse_interface.h
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _HSM_EFUSE_INTERFACE_H_
#define _HSM_EFUSE_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

/*
 * @def HSM EFUSE CMD
 * efuse ipc command
 */
/*单调计数器接口要不要写？*/
#define HSM_EFUSE_CMD_READ					(0U)	/**< efuse read command */
#define HSM_EFUSE_CMD_WRITE					(1U)	/**< efuse write command */
#define HSM_EFUSE_CMD_LOCK					(2U)	/**< efuse lock command */
#define HSM_EFUSE_CMD_GET_LOCK_STATUS		(3U)	/**< efuse get lock status command */
#define HSM_EFUSE_CMD_GET_PERM				(4U)	/**< efuse get crc status command */
#define HSM_EFUSE_CMD_AUTH_DESTROY_KEYS		(5U)
#define HSM_EFUSE_CMD_HOST_ANTI_AUTH_WRITE	(6U)
#define HSM_EFUSE_CMD_HOST_ANTI_READ		(7U)
#define HSM_EFUSE_CMD_SET_AUTODEBUG			(8U)
#define HSM_EFUSE_CMD_SET_NORMAL			(9U)
#define HSM_EFUSE_CMD_HSM_ANTI_UPDATE		(10U)
#define HSM_EFUSE_CMD_HSM_ANTI_READ		    (11U)
#define HSM_EFUSE_CMD_HSM_ANTI_READ_FW		(12U)

#define HSM_EFUSE_CMD_REPLY_MASK			(0xff00U) /**< HSM replay cmd mask */

#define EFUSE_NOUCE_SIZE		(32U)
#define EFUSE_GMAC_SIZE			(16U)
#define EFUSE_IV_SIZE			(12U)

/**
 * @struct HsmEfuseInfo_t
 * Define the descriptor of efuse info.
 * @NO{S06E08C09}
 */
typedef struct {
	uint32_t     Bank;		/**< Efuse bank number */
	uint32_t     Value;		/**< Efuse write value */
} HsmEfuseInfoType;

typedef struct {
	uint32_t  Value;
	uint8_t   Nouce[EFUSE_NOUCE_SIZE];
	uint8_t   Iv[EFUSE_IV_SIZE];
	uint8_t   Gmac[EFUSE_GMAC_SIZE];
} HsmEfuseAuthInfoType;

typedef struct {
	uint32_t length;
	uint32_t anti;
	uint32_t header_paddr;
} HsmFwInfoType;
/**
 * @struct HsmEfuseSrv_t
 * Define the descriptor of efuse ipc info.
 * @NO{S06E08C09}
 */
typedef struct {
	uint32_t Cmd;	/**< efuse ipc cmd */
	union {
		HsmEfuseInfoType HsmEfuseInfo; /**< autosense IPC cmd info */
		HsmEfuseAuthInfoType HsmEfuseAuthInfo;
		HsmFwInfoType HsmFwInfo;
	}HsmEfuseSrv; /**< efuse info for IPC */
} HsmEfuseSrvType;

#endif  // _HSM_EFUSE_INTERFACE_H_
