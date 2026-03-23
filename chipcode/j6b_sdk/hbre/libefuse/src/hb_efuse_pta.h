//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_efuse_pta.h
 *
 * @NO{S06E03C04}
 *
 * @ASIL{B}
 *
 */

#ifndef HOBOT_EFUSE_PTA_H
#define HOBOT_EFUSE_PTA_H
/**
 * @def HB_EFUSE_UUID
 * efuse pta uuid
 */
#define HB_EFUSE_UUID                                                  \
	{                                                              \
		0x733e8a55, 0x2bee, 0x4695,                            \
		{                                                      \
			0xbb, 0x1b, 0x61, 0x21, 0x4d, 0x3d, 0xba, 0xcf \
		}                                                      \
	}
/**
 * @def EFUSE_PTA_NAME
 * efuse pta name
 */
#define EFUSE_PTA_NAME "hb_efuse.pta"

/**
 * @def TA_EFUSE_CMD_READ
 * read efuse cmd
 */
#define TA_EFUSE_CMD_READ 0

/**
 * @def TA_EFUSE_CMD_WRITE
 * write efuse cmd
 */
#define TA_EFUSE_CMD_WRITE 1

/**
 * @def TA_EFUSE_CMD_LOCK
 * lock efuse cmd
 */
#define TA_EFUSE_CMD_LOCK 2

/**
 * @def TA_EFUSE_CMD_GET_PERM
 * get efuse bank permmission cmd
 */
#define TA_EFUSE_CMD_GET_PERM 3

/**
 * @def TA_EFUSE_CMD_GET_LOCK_STATUS
 * get efuse lock satatus cmd
 */
#define TA_EFUSE_CMD_GET_LOCK_STATUS 4

#define TA_EFUSE_CMD_DESTROY_KEY 5

#define TA_EFUSE_CMD_HOST_ANTI_WRITE 6

#define TA_EFUSE_CMD_HOST_ANTI_READ 7

#define TA_EFUSE_CMD_SET_AUTODEBUG 8

#define TA_EFUSE_CMD_SET_NORMAL 9

#define TA_EFUSE_CMD_HSM_ANTI_UPDATE 10

#define TA_EFUSE_CMD_HSM_ANTI_READ 11

#define TA_EFUSE_CMD_HSM_ANTI_READ_FW 12

#endif
