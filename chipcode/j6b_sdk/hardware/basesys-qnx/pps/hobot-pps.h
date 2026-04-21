/*
*Copyright (C) 2020 Hobot Robotics.
*/
#ifndef DRIVERS_PPS_CLIENTS_HOBOT_PPS_H_
#define DRIVERS_PPS_CLIENTS_HOBOT_PPS_H_
#ifdef __linux__
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/pps_kernel.h>
#include <linux/pinctrl/consumer.h>
#include <uapi/linux/sched/types.h>
#endif
#ifdef __QNX__
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/poll.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include "osal.h"
#include "qnx_cdev.h"
#include "pps_kernel.h"

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "PPS"
#endif

#ifndef pr_err
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_warn
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_dbg
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_dbg(fmt, ...)	(void)osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_info
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#endif

#if defined(CONFIG_HOBOT_FUSA_DIAG)
#include <linux/hobot_diag.h>
#endif
#ifdef CONFIG_PPS_STL
#include "./hobot-pps-stl.h"
#endif

#define MASK_8BIT 0xffu
#define BIT_8 8u


/* Info for each registered platform device */
struct hobot_pps_device_data {
	int32_t irq;			/* IRQ used as PPS source */
	struct pps_device *pps;		/* PPS source device */
	struct pps_source_info info;	/* PPS source information */
	bool assert_falling_edge;
	bool capture_clear;
	uint32_t gpio_pin;
	uint16_t safety_moduleId;
#ifdef CONFIG_PPS_STL
	struct pps_stl_ops *hobot_pps_stl_ops;
	struct tasklet_struct hobot_pps_stl_tasklet;
#endif
};

#endif //DRIVERS_PPS_CLIENTS_HOBOT_PPS_H_
