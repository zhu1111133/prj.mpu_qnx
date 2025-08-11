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
 * @file hobot_sensor_osal.h
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#ifndef __HOBOT_SENSOR_OSAL_H__
#define __HOBOT_SENSOR_OSAL_H__ /* PRQA S 0603 */ /* header file macro */

#include "osal.h"

#if defined __linux__
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <linux/miscdevice.h>
#elif defined __QNX__
#include "hw/i2c.h"
#endif

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct os_dev {
	dev_t              devno;
	int32_t            minor_id;
	struct miscdevice  miscdev;
	struct i2c_client *client;
	struct i2c_board_info board_info;
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} os_dev_t;

/**
 * @def osdev_mod
 * sensor print mod string macro
 */
#ifndef osdev_mod
#define osdev_mod	"SEN"
#endif
/**
 * @def osdev_name
 * sensor print name string macro
 */
#ifndef osdev_name
#define osdev_name	"SENSOR"
#endif
/**
 * @def osdev_pre
 * sensor print pre string macro
 */
#ifndef osdev_pre
#define osdev_pre
#endif

/**
 * @def __FILENAME__
 * file name string only macro
 */
#ifndef __FILENAME__
#define __FILENAME__ (&((char *)(__builtin_strrchr(__FILE__, '/')))[1])
#endif

/**
 * @def sen_pr
 * sensor print macro: support debug,info,warn,err,...
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define sen_pr(level_pr, lev, dev, fmt, ...) do { \
		if ((dev) == NULL) \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ##__VA_ARGS__); \
		else \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "%u]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ((((os_dev_t *)(dev))->devno) & 0xFFU), ##__VA_ARGS__); \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define sen_debug(dev, fmt, ...)	sen_pr(osal_pr_debug, "D|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define sen_info(dev, fmt, ...)		sen_pr(osal_pr_info, "I|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define sen_warn(dev, fmt, ...)		sen_pr(osal_pr_warn, "W|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define sen_err(dev, fmt, ...)		sen_pr(osal_pr_err, "E|", dev, fmt, ##__VA_ARGS__)

#ifdef __QNX__
int32_t hobot_sensor_module_init(void);
void hobot_sensor_module_exit(void);
#endif

#endif // __HOBOT_SENSOR_OSAL_H__
