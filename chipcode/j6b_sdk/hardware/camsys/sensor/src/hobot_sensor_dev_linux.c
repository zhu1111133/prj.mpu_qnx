
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 */

/**
 * @file hobot_deserial_dev_linux.c
 *
 * @NO{S10E02C11}
 * @ASIL{B}
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include "hobot_sensor_osal.h"

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief hobot sensor driver init module init
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init _hobot_sensor_module_init(void)
{
	return hobot_sensor_module_init();
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief hobot sensor driver module exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit _hobot_sensor_module_exit(void)
{
	hobot_sensor_module_exit();
}

late_initcall_sync(_hobot_sensor_module_init); /* PRQA S 0605 */ /* late_initcall_sync macro */
module_exit(_hobot_sensor_module_exit); /* PRQA S 0605 */ /* module_exit macro */
MODULE_LICENSE("GPL"); /* PRQA S ALL */ /* linux macro */
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>"); /* PRQA S ALL */ /* linux macro */
MODULE_DESCRIPTION("HOBOT VIN SENSOR Driver"); /* PRQA S ALL */ /* linux macro */