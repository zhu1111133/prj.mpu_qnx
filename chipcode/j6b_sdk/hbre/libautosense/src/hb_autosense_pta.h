//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/**
 * @file hobot_autosense_pta.h
 *
 * @NO{S06E03C04}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef HOBOT_AUTOSENSE_PTA_H
#define HOBOT_AUTOSENSE_PTA_H
/**
 * @def HB_AUTOSENSE_UUID
 * autosense pta uuid
 */
#define HB_AUTOSENSE_UUID                                              \
	{                                                              \
		0x69746e1c, 0x8fe0, 0x4ab2,                            \
		{                                                      \
			0xbe, 0xb7, 0xb5, 0x70, 0x04, 0x5f, 0x46, 0x7b \
		}                                                      \
	}
/**
 * @def AUTOSENSE_PTA_NAME
 * autosense pta name
 */
#define AUTOSENSE_PTA_NAME "hb_autosense.pta"

/**
 * @def TA_AUTOSENSE_CMD_READ
 * read autosense cmd
 */
#define TA_AUTOSENSE_CMD_READ 0

/**
 * @def TA_AUTOSENSE_CMD_KEEP_RESET
 * Restart command to keep autosense value
 * Warn: This cmd will cause chip reset
 */
#define TA_AUTOSENSE_CMD_KEEP_RESET 1

/**
 * @def TA_AUTOSENSE_CMD_RESET
 * Restart command to flush autosense
 * Warn: This cmd will cause chip reset
 */
#define TA_AUTOSENSE_CMD_FLUSH_RESET 2

/**
 * @def TA_AUTOSENSE_CMD_WRITE
 * write autosense cmd
 */
#define TA_AUTOSENSE_CMD_DEBUG_WRITE 3

/**
 * @def TA_AUTOSENSE_CMD_DEBUG_CLEAR
 * clear autosense cmd
 */
#define TA_AUTOSENSE_CMD_DEBUG_CLEAR 4

#endif
