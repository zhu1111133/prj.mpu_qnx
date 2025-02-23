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
 * @file hobot_dev_cim_os.h
 *
 * @NO{S10E01C02}
 * @ASIL{B}
 */
#ifndef  __HOBOT_DEV_CIM_OS_H__
#define  __HOBOT_DEV_CIM_OS_H__

#ifdef __linux__
#include <uapi/linux/types.h>
#include <linux/sched.h>
#include <uapi/linux/sched/types.h>
#include <linux/kthread.h>
#include <linux/cdev.h>
#include <linux/wait.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/poll.h>

#ifdef CONFIG_HOBOT_GLOBAL_TIME
#ifdef CONFIG_HOBOT_CIM_PHC
#define CIM_TIME_SYNC
#endif  // CONFIG_HOBOT_CIM_PHC
#endif  // CONFIG_HOBOT_GLOBAL_TIME
#else
// #include "camsys_common.h"
#endif

#include "osal.h"

struct hobot_cim_dev_os {
#ifdef __linux__
	/**
	 * @var j6_cim_dev:s*pdev
	 * pointers to platform device drivers.
	 * range:N/A; default: N/A
	 */
	struct platform_device *pdev;
	/**
	 * @var j6_cim_dev:*class
	 * device classes.
	 * range:N/A; default: N/A
	 */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct class *class;
	/**
	 * @var j6_cim_dev:cdev
	 * char device.
	 * range:N/A; default: N/A
	 */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct cdev cdev;
	/**
	 * @var j6_cim_dev:devno
	 * devno.
	 * range:N/A; default: N/A
	 */
	dev_t devno;
	/**
	  * @var j6_cim_dev::*base_reg
	  * ynr register base address.
	  * range:N/A; default: N/A
	  */
#else
	/**
	 * @var j6_cim_dev:s*pdev
	 * pointers to platform device drivers.
	 * range:N/A; default: N/A
	 */
	struct platform_device *pdev;
#endif
};


extern int cim_clk_freq(void);
extern int cim_tpn_fps(void);
extern int cim_reset_en(void);
extern struct device_attribute dev_attr_regdump;
extern struct device_attribute dev_attr_simu_irq;
extern struct device_attribute dev_attr_cim_stat;
extern struct device_attribute dev_attr_cim_sync;
extern struct device_attribute dev_attr_tp_blank;
extern struct device_attribute dev_attr_isp_param;
extern struct device_attribute dev_attr_simu_size_err;



void cim_attr_policy_prio_set(osal_thread_attr_t attr);

#endif //__HOBOT_DEV_CIM_OS_H__



