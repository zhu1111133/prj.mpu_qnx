//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 - 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_fw_update_pta.h
 *
 * @NO{S06E03C04}
 *
 * @ASIL{B}
 *
 */

#ifndef HOBOT_FW_UPDATE_PTA_H
#define HOBOT_FW_UPDATE_PTA_H

/**
 * @def HSM_FW_UPDATE_UUID
 * hsm firmware update pta uuid
 */
#define HSM_FW_UPDATE_UUID                                             \
	{                                                              \
		0xf7fabf1f, 0x6918, 0x4621,                            \
		{                                                      \
			0x87, 0x1e, 0xb9, 0x19, 0x69, 0x75, 0x12, 0xf9 \
		}                                                      \
	}
/**
 * @def HSM_FW_UPDATE_PTA_NAME
 * hsm firmware update pta name
 */
#define HSM_FW_UPDATE_PTA_NAME "hsm_fw_update.pta"

/**
 * @def TA_FW_UPDATE_CMD_INIT
 * hsm firmware update init cmd
 */
#define TA_FW_UPDATE_CMD_INIT 0

/**
 * @def TA_FW_UPDATE_CMD_AUTH
 * hsm firmware update auth cmd
 */
#define TA_FW_UPDATE_CMD_AUTH 1

#define TA_FW_UPDATE_CMD_RECRYPT 2

#define TA_FW_UPDATE_CMD_LOAD_RCA 3

#endif
