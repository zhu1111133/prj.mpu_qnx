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

/**
 * @file hobot_mipi_csi_linux.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/types.h>
#include "hobot_mipi_csi.h"

static int32_t __init hobot_mipi_csi_module_linux_init(void)
{
	hobot_mipi_csi_module_init();
	return 0;
}

static void __exit hobot_mipi_csi_module_linux_exit(void)
{
	hobot_mipi_csi_module_exit();
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
late_initcall_sync(hobot_mipi_csi_module_linux_init); /* PRQA S 0605 */ /* late_initcall_sync macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hobot_mipi_csi_module_linux_exit); /* PRQA S 0605 */ /* module_exit macro */
MODULE_LICENSE("GPL"); /* PRQA S ALL */ /* linux macro */
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>"); /* PRQA S ALL */ /* linux macro */
MODULE_DESCRIPTION("HOBOT MIPI CSI Driver"); /* PRQA S ALL */ /* linux macro */
