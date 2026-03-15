//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_lifecycle_pta.h
 *
 * @NO{S06E03C04}
 *
 * @ASIL{B}
 *
 */

#ifndef HOBOT_LIFECYCLE_PTA_H
#define HOBOT_LIFECYCLE_PTA_H

/**
 * @def HB_LIFECYCLE_UUID
 * life cycle pta uuid
 */
#define HB_LIFECYCLE_UUID                                              \
	{                                                              \
		0x6adefbd3, 0x25ae, 0x4083,                            \
		{                                                      \
			0xb6, 0x78, 0xe8, 0x38, 0xf4, 0x07, 0x3c, 0xc7 \
		}                                                      \
	}

/**
 * @def LIFECYCLE_PTA_NAME
 * life cycle pta name
 */
#define LIFECYCLE_PTA_NAME "hb_lifecycle.pta"

/**
 * @def TA_LIFECYCLE_CMD_READ
 * read life cycle state cmd
 */
#define TA_LIFECYCLE_CMD_READ 0

/**
 * @def TA_LIFECYCLE_CMD_READ
 * write life cycle state cmd
 */
#define TA_LIFECYCLE_CMD_WRITE 1

#define TA_LIFECYCLE_CMD_AUTH_WRITE 2

#define TA_DEBUGCTRL_READ 3

#endif
