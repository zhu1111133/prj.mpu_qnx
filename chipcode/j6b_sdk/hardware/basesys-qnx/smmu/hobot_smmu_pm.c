/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/module.h>

static int arm_smmu_pm_device_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "arm_smmu_pm_device_probe done\n");
	return 0;
}

static int arm_smmu_pm_device_remove(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "arm_smmu_pm_device_probe done\n");
	return 0;
}

static const struct of_device_id arm_smmu_pm_of_match[] = {
	{ .compatible = "arm,smmu-v3-pm", },
	{ },
};
MODULE_DEVICE_TABLE(of, arm_smmu_pm_of_match);

static int arm_smmu_pm_driver_register(struct platform_driver *drv)
{
	//init iovmm debugfs
	int ret = 0;

	ret = platform_driver_register(drv);

	return ret;
}

static void arm_smmu_pm_driver_unregister(struct platform_driver *drv)
{
	platform_driver_unregister(drv);
}

static struct platform_driver arm_smmu_pm_driver = {
	.driver	= {
		.name			= "arm-smmu-v3-pm",
		.of_match_table		= arm_smmu_pm_of_match,
	},
	.probe	= arm_smmu_pm_device_probe,
	.remove	= arm_smmu_pm_device_remove,
};
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_driver(arm_smmu_pm_driver, arm_smmu_pm_driver_register,
	      arm_smmu_pm_driver_unregister);

MODULE_DESCRIPTION("HOBOT SMMU power domain manager driver");
MODULE_AUTHOR("Jiahu Zhang <jiahui.zhang@horizon.cc>");
MODULE_ALIAS("platform:arm-smmu-v3-pm");
MODULE_LICENSE("GPL v2");