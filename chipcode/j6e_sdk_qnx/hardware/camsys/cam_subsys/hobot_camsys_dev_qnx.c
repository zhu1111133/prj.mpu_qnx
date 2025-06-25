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
static s32 j6_camsys_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static s32 j6_camsys_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static s32 j6_camsys_runtime_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static s32 j6_camsys_runtime_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}
#if 0
static const struct dev_pm_ops j6_camsys_pm_ops = {
	.suspend		= j6_camsys_suspend,
	.resume			= j6_camsys_resume,
	.runtime_suspend	= j6_camsys_runtime_suspend,
	.runtime_resume		= j6_camsys_runtime_resume,
};
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t camsys_reg_dump(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct j6_camsys_dev *camsys;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	camsys = (struct j6_camsys_dev *)dev_get_drvdata(dev);
	vio_info("=======================cam subsys======================");
	cam_subsys_hw_dump(camsys->map[CAM_SYS_REG]);
	vio_info("=======================cpe0 top======================");
	cpe_top_hw_dump(camsys->map[CPE0_TOP_REG]);
	vio_info("=======================cpe1 top======================");
	cpe_top_hw_dump(camsys->map[CPE1_TOP_REG]);
	vio_info("=======================cpe lite======================");
	cpe_lite_hw_dump(camsys->map[CPEL_TOP_REG]);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static DEVICE_ATTR(regdump, 0444, camsys_reg_dump, NULL);/*PRQA S 4501,0636*/
/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
static struct attribute *debug_attributes[] = {
	&dev_attr_regdump.attr,
	NULL,
};

/**
 * Purpose: debug sys group attributes
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
static struct attribute_group camsys_attr_group = {
	.attrs	= debug_attributes,
};

static u32 camsys_match_node(struct device_node *np)
{
	u32 i;
	const char *node_name[] = {
		"cam_top",
		"cam_cpe0",
		"cam_cpe1",
		"cam_cpe_lite",
	};

	for (i = 0; i < HW_REG_NUM; i++) {
		if (of_node_name_eq(np, node_name[i]))
			break;
	}

	return i;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 j6_camsys_probe(struct platform_device *pdev)
{
	s32 ret = 0;
	u32 index;
	struct j6_camsys_dev *camsys;
	struct device *dev = NULL;
	struct device_node *np;

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	camsys = (struct j6_camsys_dev *)osal_calloc(1, sizeof(struct j6_camsys_dev));
	if (camsys == NULL) {
		dev_err(dev, "%s camsys is NULL", __func__);
		ret = -ENOMEM;
		return ret;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_available_child_of_node(pdev->dev.of_node, np) {
		index = camsys_match_node(np);
		if (index >= HW_REG_NUM) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(camsys);
			return -EFAULT;
		}

		camsys->map[index] = syscon_tee_node_to_regmap(np);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		if (IS_ERR((void *)camsys->map[index])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
			dev_err(&pdev->dev, "failed to get regmap[%d] %s status %ld\n",
					index, np->name, PTR_ERR((void *)camsys->map[index]));
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(camsys);
			return ret;
		}
	}

	ret = sysfs_create_group(&dev->kobj, &camsys_attr_group);
	if (ret < 0) {
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(camsys);
		return ret;
	}

	osal_spin_init(&camsys->slock);/*PRQA S 3334*/
	camsys_set_drvdata(camsys);
	platform_set_drvdata(pdev, camsys);
	camsys_set_wt_ctrl(0, DEFAULT_WT_CTRL);
	camsys_set_wt_ctrl(1, DEFAULT_WT_CTRL);
	camsys_set_wt_thres(0, DEFAULT_WT_THRES);
	camsys_set_wt_thres(1, DEFAULT_WT_THRES);
	dev_info(dev, "[FRT:D] %s(%d)\n", __func__, ret);

	return 0;
}

static s32 j6_camsys_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct j6_camsys_dev *camsys;
	struct device *dev;

	if (pdev == NULL) {
		vio_err("%s g_camsys_dev = NULL\n", __func__);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	camsys = (struct j6_camsys_dev *)platform_get_drvdata(pdev);
	dev = &pdev->dev;

	sysfs_remove_group(&dev->kobj, &camsys_attr_group);
	vio_unregister_callback_ops(CAMSYS_MODULE, COPS_1);

	osal_free(camsys);
	dev_info(dev, "%s\n", __func__);

	return ret;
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

