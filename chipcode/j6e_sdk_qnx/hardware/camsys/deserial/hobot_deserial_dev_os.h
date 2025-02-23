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

#ifndef __HOBOT_DESERIAL_OSAL_H__
#define __HOBOT_DESERIAL_OSAL_H__ /* PRQA S 0603 */ /* header file macro */

#include "osal.h"

#ifdef __linux__
#include <linux/miscdevice.h>
#endif

typedef struct os_dev {
	dev_t              devno;
	int32_t            minor_id;
	struct miscdevice  miscdev;
} os_dev_t;



struct deserial_device_s* deserial_dev_by_device(struct device *dev);
int32_t hobot_deserial_module_init(void);
void  hobot_deserial_module_exit(void);

/**
 * @def osdev_mod
 * deserial print mod string macro
 */
#ifndef osdev_mod
#define osdev_mod	"DES"
#endif
/**
 * @def osdev_name
 * deserial print name string macro
 */
#ifndef osdev_name
#define osdev_name	"DESERIAL"
#endif
/**
 * @def osdev_pre
 * deserial print pre string macro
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
 * @def des_pr
 * deserial print macro: support debug,info,warn,err,...
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define des_pr(level_pr, lev, dev, fmt, ...) do { \
		if ((dev) == NULL) \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ##__VA_ARGS__); \
		else \
			level_pr("[" lev osdev_mod "|%s+%d]:[" osdev_name "%u]" osdev_pre ": " fmt, \
				__FILENAME__, __LINE__, ((((os_dev_t *)(dev))->devno) & 0xFFU), ##__VA_ARGS__); \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define des_debug(dev, fmt, ...)	des_pr(osal_pr_debug, "D|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define des_info(dev, fmt, ...)		des_pr(osal_pr_info, "I|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define des_warn(dev, fmt, ...)		des_pr(osal_pr_warn, "W|", dev, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define des_err(dev, fmt, ...)		des_pr(osal_pr_err, "E|", dev, fmt, ##__VA_ARGS__)



#endif // __HOBOT_DESERIAL_OSAL_H__
