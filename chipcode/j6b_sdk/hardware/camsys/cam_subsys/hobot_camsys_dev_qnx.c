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
#include "hobot_dev_camsys.h"
#include "hobot_camsys_ops.h"
#include "vio_config.h"
#include "regmap.h"

#define MODULE_NAME "J6 CAM_SUBSYS"
#define SYSFS_PATH "/sys/devices/platform/soc/cam_subsys"
static struct platform_device *g_pdevs;
extern s32 j6_camsys_probe(struct platform_device *pdev);
extern s32 j6_camsys_remove(struct platform_device *pdev);

u32 camsys_get_rx_diag_mask(u32 hw_id)
{
	u32 mask = 0;
	struct regmap *map;
	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return mask;
	}
	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			mask = cpe_get_rx_diag_mask(map);
			break;
		case CPEL_TOP_REG:
			mask = cpel_get_rx0_diag_mask(map);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
	return mask;
}

u32 camsys_get_ipi_mission_mask(u32 hw_id)
{
	u32 mask = 0;
	struct regmap *map;
	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return mask;
	}
	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			mask = cpe_get_mission_mask(map);
			break;
		case CPEL_TOP_REG:
			mask = cpel_get_mission1_mask(map);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
	return mask;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int j6_camsys_init(void)
{
	g_pdevs = qnx_drv_register_device_sysfs(NULL, "hobot,j6-cam-subsys", j6_camsys_probe, SYSFS_PATH);
	if (g_pdevs == NULL) {
		vio_err("%s failed\n", __func__);
		return -ENODEV;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void j6_camsys_exit(void)
{
	int ret;
	ret = j6_camsys_remove(g_pdevs);
	if (ret < 0)
		vio_err("%s failed\n", __func__);
	return;
}

