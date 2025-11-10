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
 * @file hobot_vin_vcon_osal.h
 *
 * @NO{S10E01C02}
 * @ASIL{B}
 */

#ifndef __HOBOT_VIN_VCON_OSAL_H__
#define __HOBOT_VIN_VCON_OSAL_H__ /* PRQA S 0603 */ /* header file macro */

#include "osal.h"

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct os_dev {
	dev_t              devno;
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} os_dev_t;

/**
 * @def osdev_mod
 * vcon print mod string macro
 */
#ifndef osdev_mod
#define osdev_mod	"VCON"
#endif
/**
 * @def osdev_name
 * vcon print name string macro
 */
#ifndef osdev_name
#define osdev_name	"VCON"
#endif
/**
 * @def osdev_pre
 * vcon print pre string macro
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
 * @def vcon_pr
 * vcon print macro: support debug,info,err,...
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcon_pr(level_pr, lev, dev, fmt, ...) do { \
		if ((dev) == NULL) \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ##__VA_ARGS__); \
		else \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "%u]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ((((os_dev_t *)(dev))->devno) & 0xFFU), ##__VA_ARGS__); \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcon_debug(dev, fmt, ...)	vcon_pr(osal_pr_debug, "D|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcon_info(dev, fmt, ...)	vcon_pr(osal_pr_info, "I|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vcon_err(dev, fmt, ...)		vcon_pr(osal_pr_err, "E|", dev, fmt, ##__VA_ARGS__)

#endif // __HOBOT_VIN_VCON_OSAL_H__
