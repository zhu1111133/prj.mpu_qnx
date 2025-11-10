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
 * @file hobot_mipi_osal.h
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#ifndef __HOBOT_MIPI_OSAL_H__
#define __HOBOT_MIPI_OSAL_H__ /* PRQA S 0603 */ /* header file macro */

#include "osal.h"

/* pr with dev */
#if defined __linux__
#include <linux/device.h>
#include <linux/cdev.h>
#elif defined (__QNX__)
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include "camsys.h"
#endif

/**
 * @struct os_dev
 * os device struct
 * @NO{S10E03C02}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct os_dev {
	dev_t              devno;
#if defined (__linux__)
	struct cdev        cdev_s;
#elif defined (__QNX__)
	struct qnx_cdev cdev_s;
#endif
	struct device     *dev;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
} os_dev_t;

/**
 * @def osdev_mod
 * mipi print mod string macro
 */
#ifndef osdev_mod
#define osdev_mod	"MIPI"
#endif
/**
 * @def osdev_name
 * mipi print name string macro
 */
#ifndef osdev_name
#define osdev_name	"RX"
#endif
/**
 * @def osdev_pre
 * mipi print pre string macro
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
 * @def mipi_pr
 * mipi print macro: support debug,info,err,...
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_pr(level_pr, lev, dev, fmt, ...) do { \
		if ((dev) == NULL) \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ##__VA_ARGS__); \
		else \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "%u]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ((((os_dev_t *)(dev))->devno) & 0xFFU), ##__VA_ARGS__); \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
#define mipi_debug(dev, fmt, ...)	mipi_pr(osal_pr_debug, "D|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
#define mipi_info(dev, fmt, ...)	mipi_pr(osal_pr_info, "I|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
#define mipi_err(dev, fmt, ...)		mipi_pr(osal_pr_err, "E|", dev, fmt, ##__VA_ARGS__)

#endif //__HOBOT_MIPI_OSAL_H__
