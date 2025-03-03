/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file hb_wdt.h
 *
 * @NO{S17E05C01}
 * @ASIL{B}
 */
#ifndef DRIVERS_WATCHDOG_HB_WDT_H_
#define DRIVERS_WATCHDOG_HB_WDT_H_

#ifdef __linux__
#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/of.h>
#include <linux/pm.h>
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/reset.h>
#include <linux/cpumask.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/kthread.h>
#include <uapi/linux/sched/types.h>
#include <linux/cpuhotplug.h>
#include <linux/nmi.h>
#include <linux/irq.h>
#include <linux/cpu.h>
#include <linux/notifier.h>
#include <linux/panic_notifier.h>
#include <linux/hobot_security_notifier.h>
#include <linux/reboot.h>
#include <linux/console.h>
#include <linux/sched/debug.h>
#include <uapi/linux/hobot_watchdog.h>
#include <asm/sysreg.h>
#ifdef CONFIG_PREEMPT_RT
#include <linux/swait.h>
#endif
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#ifdef CONFIG_HOBOT_STL_WATCHDOG
#include <linux/kfifo.h>
#endif
#ifdef CONFIG_HB_DW_WATCHDOG
#include "hb_dw_wdt_hw.h"
#endif
#include "hobot_sdei_backtrace.h"
#endif


#ifdef __QNX__
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <regmap.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include "osal.h"
#include "qnx_cdev.h"
#include "irq_router.h"
#include "sysfs.h"
#include "osal_bitops.h"
#include "osal_time.h"
#include "reset.h"
#include "hobot_watchdog.h"
#include "hb_dw_wdt_hw.h"
#endif

#ifdef __QNX__
#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "WATCHDOG"
#endif

#ifndef pr_err
#define pr_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_warn
#define pr_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_dbg
#define pr_dbg(fmt, ...)	(void)osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_info
#define pr_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif

#endif


/**
 * @def  HB_WDT_NAME_MAX
 *  The maximum length of wwdt name
 */
#define HB_WDT_NAME_MAX				(16)

/**
 * @struct hb_wdt
 * Define the hobot watchdog device.
 * @NO{S17E05C01}
 */
struct hb_wdt {
	/* keep dev at the first begin position */
	struct device		*dev;
	/**< Device node data of driver model */
	dev_t			devno;
	// /**< Device number */
	// struct class		*class_ptr;
	/**< Class data of watchdog */
	struct qnx_cdev		wdt_cdev;
	/**< Char device data of watchdog */
	struct hb_wdt_hw	hw;
	/**< The structure of the hobot watchdog hardware. */
	int32_t			id;
	/**< The index of watchdog number. */
	int32_t			irq;
	/**< The interrupt number of first irq of watchdog. */
	int32_t			second_irq;
	/**< The interrupt number of second irq of watchdog. */
	unsigned long		status;
	/**< The status of watchdog. */
	unsigned long		suspend_status;
	/**< The status of watchdog when suspend. */
	uint64_t		first_irq_stat;
	/**< The counter of watchdog first irq. */
	uint64_t		touch_stat;
	/**< The counter of kicking dog. */
	char			wdt_name[HB_WDT_NAME_MAX];
	/**< The array of watchdog names. */
	osal_mutex_t	ioctl_mutex;
	struct reset_control	*rst;
	/**< The reset control of watchdog. */
	struct reset_control	*pause;
	/**< The lock to prevent concurrent ioctl operations. */
	struct regmap   *map;
	/**< The memory map used for regmap. */
};

/**
 * @def HB_WDT_STARTED
 * Whether the watchdog is started
 */
#define HB_WDT_STARTED		0
/**
 * @def HB_WDT_PAUSED
 * Whether the watchdog is paused
 */
#define HB_WDT_PAUSED		1
/**
 * @def HB_WDT_NO_WAY_OUT
 * Whether the watchdog is no way out
 */
#define HB_WDT_NO_WAY_OUT	2

/**
 * @def HB_WDT_NOWAYOUT
 * Whether CONFIG_WATCHDOG_NOWAYOUT is opened
 */
#define HB_WDT_NOWAYOUT		IS_BUILTIN(CONFIG_WATCHDOG_NOWAYOUT)

#ifdef CONFIG_PM_SLEEP
#define SUSPEND_TIMEOUT 60000
#endif
#endif // DRIVERS_WATCHDOG_HB_WDT_H_
