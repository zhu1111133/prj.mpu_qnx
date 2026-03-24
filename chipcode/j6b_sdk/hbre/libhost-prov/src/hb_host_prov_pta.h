//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/**
 * @file hb_host_prov_pta.h
 *
 * @NO{S06E11C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef HB_HOST_PROV_PTA_H
#define HB_HOST_PROV_PTA_H

/**
 * @def HOST_PROV_UUID
 * host firmware update pta uuid
 */
#define HOST_PROV_UUID                                                 \
	{                                                              \
		0xb997cb0d, 0x810e, 0x46b9,                            \
		{                                                      \
			0x95, 0x42, 0xf8, 0x5d, 0x9c, 0x9b, 0x37, 0x29 \
		}                                                      \
	}

/**
 * @def HOST_PROV_PTA_NAME
 * host firmware update pta name
 */
#define HOST_PROV_PTA_NAME "host_prov.pta"

/**
 * @def HOST_PROV_CMD_PROV_EFUSEMAP
 * host firmware prov efusemap
 */
#define HOST_PROV_CMD_PROV_EFUSEMAP 0

#define HOST_PROV_CMD_PROV_FINISH 1

#define HOST_PROV_CMD_SET_MODE 2

#define HOST_PROV_CMD_GET_CHIPMODE 3

#define HOST_PROV_CMD_GET_PROVSTA 4

#endif
