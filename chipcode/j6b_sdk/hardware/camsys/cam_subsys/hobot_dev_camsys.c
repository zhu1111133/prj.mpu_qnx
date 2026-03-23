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
#if defined __linux__
#include <linux/module.h>
#include <linux/interrupt.h>
#include <linux/slab.h>
#include <linux/io.h>
#include "syscon-tee.h"
#elif defined __QNX__
#include "regmap.h"
#endif
#include "hobot_dev_camsys.h"
#include "hobot_camsys_ops.h"
#include "vio_config.h"

#define MODULE_NAME "J6 CAM_SUBSYS"

/**
 * Purpose: point to camsys device struct, for extern interface
 * Range: hobot_dev_camsys.c
 * Attention: NA
 */
static struct j6_camsys_dev *g_camsys_dev;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *g_np_name[] = {
	"cam_cpe0",
	"cam_cpe1",
	NULL,
	NULL,
	"cam_cpe_lite",
	NULL,
	"cam_top",
	NULL,
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *g_np_name[] = {
	"cam_cpe0",
	"cam_cpe1",
	"cam_cpe2",
	"cam_cpe3",
	"cam_cpe_lite",
	"cam_cpe_lite",
	"cam_subsys",
	"cam_cmm",
};
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *g_np_name[] = {
	"cam_cpe0",
	NULL,
	NULL,
	NULL,
	"cam_cpe_lite",
	NULL,
	"cam_top",
	NULL,
};
#endif

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get struct j6_camsys_dev instance;
 * @param[in] hw_id: hardware id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_01
struct j6_camsys_dev *camsys_get_drvdata(u32 hw_id)
{
	if (hw_id >= CAM_MAX_HW_ID)
		return NULL;

	return g_camsys_dev;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get regmap point;
 * @param[in] hw_id: hardware id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct regmap *camsys_get_regmap(u32 hw_id)
{
	struct j6_camsys_dev *camsys_dev;

	if (hw_id >= HW_SYS_NUM) {
		vio_err("%s: hw_id %d is beyond [0, 5]\n", __func__, hw_id);
		return NULL;
	}

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	if (camsys_dev == NULL) {
		vio_err("%s: camsys_dev is NULL\n", __func__);
		return NULL;
	}

	if (camsys_dev->map[hw_id] == NULL) {
		vio_err("%s: CPE%d not support\n", __func__, hw_id);
		return NULL;
	}

	return camsys_dev->map[hw_id];
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief save camsys device piont;
 * @param[in] *camsys: piont to struct j6_camsys_dev;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void camsys_set_drvdata(struct j6_camsys_dev *camsys)
{
	g_camsys_dev = camsys;
}

#ifdef __linux__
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

static const struct dev_pm_ops j6_camsys_pm_ops = {
	.suspend		= j6_camsys_suspend,
	.resume			= j6_camsys_resume,
	.runtime_suspend	= j6_camsys_runtime_suspend,
	.runtime_resume		= j6_camsys_runtime_resume,
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct camsys_interface_ops camsys_cops = {
	.cam_get_hw_id = camsys_get_hw_id,
	.cam_get_alias_id = camsys_get_alias_id,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
DECLARE_VIO_CALLBACK_OPS(cam_interface, 0, &camsys_cops);
/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
static struct attribute *debug_attributes[] = {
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

static void j6_camsys_alias_parse(struct device *dev)
{
	s32 ret = 0;
	u32 pg_map;
	struct device_node *boardinfo;

	boardinfo = of_parse_phandle(dev->of_node, "boardinfo", 0);
	if (boardinfo == NULL) {
        dev_info(dev, "boardinfo not exist\n");
        return;
    }
	ret = of_property_read_u32(boardinfo, "pg_map", &pg_map);
	if (ret) {
		dev_info(dev, "pg_map property not exist, ret = %d\n", ret);
	}
	of_node_put(boardinfo);
	dev_info(dev, "%s pg_map:0x%x\n", __func__, pg_map);
	camsys_set_alias_id(pg_map);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 j6_camsys_probe(struct platform_device *pdev)
{
	s32 ret = 0;
	u32 i, alias_id;
	struct j6_camsys_dev *camsys;
	struct device *dev = NULL;
	struct device_node *np;

	dev = &pdev->dev;
#if defined __linux__
	camsys = (struct j6_camsys_dev *)devm_kzalloc(dev, sizeof(struct j6_camsys_dev), GFP_KERNEL);
#elif defined __QNX__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	camsys = (struct j6_camsys_dev *)osal_calloc(1, sizeof(struct j6_camsys_dev));
#endif
	if (camsys == NULL) {
		dev_err(dev, "%s camsys is NULL", __func__);
		ret = -ENOMEM;
		return ret;
	}

	j6_camsys_alias_parse(dev);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for (i = 0; i < ARRAY_SIZE(g_np_name); i++) {
		alias_id = camsys_get_alias_id(i);
		if (g_np_name[i] == NULL || alias_id == INVALID_ALIAS_ID)
			continue;

		np = of_find_node_by_name(NULL, g_np_name[i]);
		if (np == NULL) {
			dev_err(&pdev->dev, "failed to get dts node %s\n", g_np_name[i]);
#ifdef __QNX__
			osal_free(camsys);
#endif
			return -ENODEV;
		}

		camsys->map[alias_id] = syscon_tee_node_to_regmap(np);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		if (IS_ERR((void *)camsys->map[alias_id])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
			//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
			dev_err(&pdev->dev, "failed to get regmap[%d] %s status %ld\n",
					i, np->name, PTR_ERR((void *)camsys->map[i]));
#ifdef __QNX__
			osal_free(camsys);
#endif
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
			return ret;
		}
	}

	ret = sysfs_create_group(&dev->kobj, &camsys_attr_group);
	if (ret < 0) {
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
#ifdef __QNX__
		osal_free(camsys);
#endif
		return ret;
	}

	vio_register_callback_ops(&cb_cam_interface, CAMSYS_MODULE, COPS_1);
	osal_spin_init(&camsys->slock);/*PRQA S 3334*/
	camsys_set_drvdata(camsys);
	platform_set_drvdata(pdev, camsys);

	dev_info(dev, "[FRT:D] %s(%d)\n", __func__, ret);

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_01
s32 j6_camsys_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct j6_camsys_dev *camsys;
	struct device *dev;

	if (pdev == NULL) {
		vio_err("%s pdev = NULL\n", __func__);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	camsys = (struct j6_camsys_dev *)platform_get_drvdata(pdev);
	dev = &pdev->dev;

	sysfs_remove_group(&dev->kobj, &camsys_attr_group);
	vio_unregister_callback_ops(CAMSYS_MODULE, COPS_1);
#if defined __linux__
	devm_kfree(dev, camsys);
#elif defined __QNX__
	osal_free(camsys);
#endif
	dev_info(dev, "%s\n", __func__);

	return ret;
}
#ifdef __linux__
static const struct of_device_id j6_camsys_match[] = {
	{
		.compatible = "hobot,j6-cam-subsys",
	},
	{},
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, j6_camsys_match);

static struct platform_driver j6_camsys_driver = {
	.probe		= j6_camsys_probe,
	.remove 	= j6_camsys_remove,
	.driver = {
		.name	= MODULE_NAME,
		.owner	= THIS_MODULE,
		.pm	= &j6_camsys_pm_ops,
		.of_match_table = j6_camsys_match,
	}
};

static s32 __init j6_camsys_init(void)
{
	s32 ret = platform_driver_register(&j6_camsys_driver);
	if (ret)
		vio_err("platform_driver_register failed: %d\n", ret);

	return ret;
}

late_initcall(j6_camsys_init);/*PRQA S 0605*/

static void __exit j6_camsys_exit(void)
{
	platform_driver_unregister(&j6_camsys_driver);
}
module_exit(j6_camsys_exit);/*PRQA S 0605*/

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.cc>");
MODULE_DESCRIPTION("J6 CAMSYS driver");
MODULE_LICENSE("GPL v2");
#endif
