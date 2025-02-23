/**
 * @file regmap-ipc-drv_lnx.c
 *
 * @NO{S18E15C01}
 *
 * @ASIL{D}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <linux/err.h>
#include <linux/of.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/regmap.h>
#include <linux/slab.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>

#include "regmap-ipc_lnx.h"

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL_GPL(__regmap_init_ipc);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL_GPL(__devm_regmap_init_ipc);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL_GPL(regmap_syscon_ipc_init);
// coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
// coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
EXPORT_SYMBOL_GPL(__regmap_init_tee);
// coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
// coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
EXPORT_SYMBOL_GPL(__devm_regmap_init_tee);


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
_DEFINE_DEV_PM_OPS(regmap_ipc_pm, regmap_ipc_suspend, regmap_ipc_resume,
			NULL, NULL, NULL);

static const struct of_device_id regmap_ipc_of_match[] = {
	{
	 .compatible = "regmap-ipc",
	 .data = NULL,
	 },
	{}, /* PRQA S 1041 */
};

static struct platform_driver regmap_ipc_driver = {
	.probe = regmap_ipc_probe,
	.remove = regmap_ipc_remove,
	.driver = {
		.name = "regmap-ipc",
		.of_match_table = regmap_ipc_of_match,
		.pm = &regmap_ipc_pm,
	},
};

/**
 * @NO{S18E15C01I}
 * @ASIL{D}
 * @brief Init function for regmap ipc
 * It will register regmap-ipc driver into kernel module platform.
 *
 * @retval return_value: description
 *
 * @data_read regmap_ipc_driver: platform_driver of regmap ipc
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int __init regmap_ipc_init(void)
{
	return platform_driver_register(&regmap_ipc_driver);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
arch_initcall(regmap_ipc_init);

/**
 * @NO{S18E15C01I}
 * @ASIL{D}
 * @brief Remove function for regmap ipc.
 * It will remove regmap ipc driver from kernel module platform.
 *
 *
 * @data_read regmap_ipc_driver: platform_driver of regmap ipc
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit regmap_ipc_exit(void)
{
	platform_driver_unregister(&regmap_ipc_driver);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_exit(regmap_ipc_exit);

MODULE_AUTHOR("Zhipeng.Shi <zhipeng.shi@horizon.cc>");
MODULE_DESCRIPTION("Regmap IPC Driver");
MODULE_LICENSE("GPL v2");
