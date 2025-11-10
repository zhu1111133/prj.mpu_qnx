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
#ifdef __linux__
#include <linux/delay.h>
#include <linux/platform_device.h>
#endif
#include "vio_node_api.h"
#include "camsys_hw_api.h"

#ifdef IP_NAME
#undef IP_NAME
#define IP_NAME "CAMSYS"
#endif

#define CAM_HW_ID 0u
#define CAM_MAX_HW_ID 1u

#define CPE0_TOP_REG 0u
#define CPE1_TOP_REG 1u
#define CPE2_TOP_REG 2u
#define CPE3_TOP_REG 3u
#define CPEL_TOP_REG 4u
#define CPEL_1_TOP_REG 5u
#define CAM_SYS_REG 6u
#define CAM_CMM_REG 7u
#define HW_SYS_NUM 8u

#define MAX_TX_NUM 2u

#define CPE2_PG (1u << 25u)
#define CPE1_PG (1u << 24u)
#define CPE0_PG (1u << 23u)

struct j6_camsys_dev {
	struct regmap *map[HW_SYS_NUM];
	osal_spinlock_t	slock;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	osal_mutex_t dphy_mutex_lock;
#endif
};

struct regmap *camsys_get_regmap(u32 hw_id);
struct j6_camsys_dev *camsys_get_drvdata(u32 hw_id);
void camsys_set_alias_id(u32 pg_map);
#endif
