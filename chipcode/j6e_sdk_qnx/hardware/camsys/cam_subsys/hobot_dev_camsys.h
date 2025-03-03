/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef HOBOT_DEV_CAMSYS_H
#define HOBOT_DEV_CAMSYS_H


#include "vio_node_api.h"
#include "camsys_hw_api.h"

#ifdef IP_NAME
#undef IP_NAME
#define IP_NAME "CAMSYS"
#endif

#define CAM_HW_ID 0u
#define CAM_MAX_HW_ID 1u

struct j6_camsys_dev {
	struct regmap *map[HW_REG_NUM];
	osal_spinlock_t	slock;
};

struct j6_camsys_dev *camsys_get_drvdata(u32 hw_id);
#endif
