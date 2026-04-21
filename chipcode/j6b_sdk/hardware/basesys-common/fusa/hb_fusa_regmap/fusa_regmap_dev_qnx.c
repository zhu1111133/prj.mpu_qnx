/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: jiahua.zhang<jiahua.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */	
#include <osal.h>
#include "qnx_cdev.h"

#include "fusa_regmap_dev.h"
struct hobot_fusa_regmap_os {
	char name[32];
	struct qnx_cdev diag_cdev;
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hobot_fusa_regmap_os os_fusa_regmap;

extern const struct file_operations hobot_regmap_dev_fops;
extern osal_spinlock_t g_regmap_spinlock;
extern osal_mutex_t g_regmap_ioctl_mutex;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t  hobot_fusa_regmap_init(void) {
    int32_t ret;

    osal_spin_init(&g_regmap_spinlock);
    osal_mutex_init(&g_regmap_ioctl_mutex);
	//coverity[cert_err33_c_violation:SUPPRESS]
    snprintf(os_fusa_regmap.name, sizeof(os_fusa_regmap.name), "hb_regmap");
	ret = qnx_drv_register_ops(&os_fusa_regmap.diag_cdev, os_fusa_regmap.name, 0, &hobot_regmap_dev_fops);
	if (ret) {
		osal_pr_err("Failed Register char device %s, ret = %d", os_fusa_regmap.name, ret);
		return ret;
	}
    osal_pr_info("hobot fusa regmap init done\n");
    return 0;
}
