/**
 * apb-timer of HOBOT
 *
 * Copyright (C) 2020, Hobot.
 *
 * This software file (the "File") is distributed by Hobot International
 * Ltd. under the terms of the GNU General Public License Version 2, June 1991
 * (the "License").  You may use, redistribute and/or modify this File in
 * accordance with the terms and conditions of the License, a copy of which
 * is available on the worldwide web at
 * http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt.
 *
 * THE FILE IS DISTRIBUTED AS-IS, WITHOUT WARRANTY OF ANY KIND, AND THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE
 * ARE EXPRESSLY DISCLAIMED.  The License provides additional details about
 * this warranty disclaimer.
 **/
/*************************************************************************
 *	> File Name: hb_apbtimer.h
 *	> Author: ping.li
 *	> Mail: ping.li@horizon.ai
 *	> Created Time: 2022-11-29
 *	> Func: HOBOT apb-timer driver
 ************************************************************************/
#ifndef DRIVERS_HOBOT_APBTIMER_H_
#define DRIVERS_HOBOT_APBTIMER_H_

#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/ioctl.h>
#include <linux/reset.h>
#include <linux/proc_fs.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>
#include <linux/mm.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/sched/signal.h>
#include <linux/irq.h>
#include <linux/poll.h>
#include <linux/regmap.h>
#include <linux/clk.h>
#include <linux/export.h>
#include <linux/time.h>
#include <linux/types.h>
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
#endif

#ifndef __kernel_old_timeval
struct __kernel_old_timeval {
	int64_t tv_sec;
	int64_t tv_usec;
};
#endif

/**
 * @def HOBOT_TIMER_NAME
 *
 * @NO{S17E04C02}
 * @brief  timer device name
 */
#define HOBOT_TIMER_NAME "counter"

/**
 * @def ENABLE
 *
 * @NO{S17E04C02}
 * @brief  enable
 */
#define ENABLE				1U

/**
 * @def DISABLE
 *
 * @NO{S17E04C02}
 * @brief  disable
 */
#define DISABLE				0U

#define COUNTER_NUM			28U

#define NAME_LENGTH			20U

#define PART_NUM			2U

/**
 * @def REG_OFFSET
 *
 * @NO{S17E04C02}
 * @brief  register offest
 */
#define REG_OFFSET			0x14U

#define REG_OFFSET_MAX			0x28

/**
 * @def TIMER_LOAD_COUNT
 *
 * @NO{S17E04C02}
 * @brief  load count register
 */
#define TIMER_LOAD_COUNT(n)		(0x00U + REG_OFFSET * n)


/**
 * @def TIMER_CURRENT_VALUE
 *
 * @NO{S17E04C02}
 * @brief  current value register
 */
#define TIMER_CURRENT_VALUE(n)		(0x04U + REG_OFFSET * n)


/**
 * @def TIMER_CONTROL_REG
 *
 * @NO{S17E04C02}
 * @brief  controller register
 */
#define TIMER_CONTROL_REG(n)		(0x08U + REG_OFFSET * n)


/**
 * @def TIMER_EOI
 *
 * @NO{S17E04C02}
 * @brief  clear interrupt register
 */
#define TIMER_EOI(n)			(0x0cU + REG_OFFSET * n)


/**
 * @def TIMER_INT_STATUS
 *
 * @NO{S17E04C02}
 * @brief  interrupt status register
 */
#define TIMER_INT_STATUS(n)		(0x10U + REG_OFFSET * n)

/**
 * @def TIMER_ENABLE
 *
 * @NO{S17E04C02}
 * @brief  timer enable bit
 */
#define TIMER_ENABLE			BIT(0)

/**
 * @def TIMER_USER_MODE
 *
 * @NO{S17E04C02}
 * @brief  timer user_mode bit
 */
#define TIMER_USER_MODE			BIT(1)

/**
 * @def TIMER_INTERRUPT_MASK
 *
 * @NO{S17E04C02}
 * @brief  timer interrupt mask bit
 */
#define TIMER_INTERRUPT_MASK		BIT(2)

/**
 * @def TIMER_64_MODE
 *
 * @NO{S17E04C02}
 * @brief  timer64 bit
 */
#define TIMER_64_MODE			BIT(5)

/**
 * @def TIMERS_INT_STATUS
 *
 * @NO{S17E04C02}
 * @brief  timers interrupt status register
 */
#define TIMERS_INT_STATUS		(0xa0U)


/**
 * @def TIMERS_EOI
 *
 * @NO{S17E04C02}
 * @brief  timers clear interrupt status register
 */
#define TIMERS_EOI			(0xa4)

/**
 * @def TIMERS_RAW_INT_STATUS
 *
 * @NO{S17E04C02}
 * @brief  timers raw interrupt status register
 */
#define TIMERS_RAW_INT_STATUS		(0xa8)

/**
 * @def TIMERS_COMP_VERSION
 *
 * @NO{S17E04C02}
 * @brief  timers comp version register
 */
#define TIMERS_COMP_VERSION		(0xac)

/**
 * @def INTERRPUT_STATUS
 *
 * @NO{S17E04C02}
 * @brief  timer interrupt status bit
 */
#define INTERRPUT_STATUS		BIT(0)

/**
 * @def INTERRPUT_STATUS
 *
 * @NO{S17E04C02}
 * @brief  timer interrupt statuses bit
 */
#define INTERRPUT_STATUSES		(BIT(0) | BIT(1) | BIT(2) | BIT(3))

/**
 * @def UNINITIALIZED
 *
 * @NO{S17E04C02}
 * @brief  timer status:uninitialized
 */
#define UNINITIALIZED			0U

/**
 * @def INITIALIZED
 *
 * @NO{S17E04C02}
 * @brief  timer status:initialized
 */
#define INITIALIZED			BIT(0)

/**
 * @def RUNNING
 *
 * @NO{S17E04C02}
 * @brief  timer status:running
 */
#define RUNNING				BIT(1)

/**
 * @def STOPPED
 *
 * @NO{S17E04C02}
 * @brief  timer status:stopped
 */
#define STOPPED				BIT(2)

/**
 * @def EXPIRED
 *
 * @NO{S17E04C02}
 * @brief  timer status:expired
 */
#define EXPIRED				BIT(3)

/**
 * @def USER_SPACE
 *
 * @NO{S17E04C02}
 * @brief  timer status:user_space
 */
#define USER_SPACE			BIT(4)


/**
 * @def MAGIC_NUM
 *
 * @NO{S17E04C02}
 * @brief  magic num
 */
#define MAGIC_NUM 'S'

/**
 * @def START_COUNTER
 *
 * @NO{S17E04C02}
 * @brief  start counter macro
 */
#define START_COUNTER   			_IOW(MAGIC_NUM, 1, struct timerconfig)

/**
 * @def GET_ELAPSEDTIME
 *
 * @NO{S17E04C02}
 * @brief  get elapsedtime macro
 */
#define GET_ELAPSEDTIME				_IOR(MAGIC_NUM, 2, struct __kernel_old_timeval)

/**
 * @def GET_REMAININGTIME
 *
 * @NO{S17E04C02}
 * @brief  get remainingtime macro
 */
#define GET_REMAININGTIME			_IOR(MAGIC_NUM, 3, struct __kernel_old_timeval)

/**
 * @def STOP_COUNTER
 *
 * @NO{S17E04C02}
 * @brief  stop counter macro
 */
#define STOP_COUNTER				_IO(MAGIC_NUM, 4)

/**
 * @def MAX_32_BIT
 *
 * @NO{S17E04C02}
 * @brief  max 32bit value
 */
#define MAX_32_BIT				0xFFFFFFFF

/**
 * @def MAX_64_BIT
 *
 * @NO{S17E04C02}
 * @brief  max 32bit value
 */
#define MAX_64_BIT				0xFFFFFFFFFFFFFFFF

/**
 * @def TIMER64_CYCLE_COUNT
 *
 * @NO{S17E04C02}
 * @brief  timer64 try cycle count
 */
#define TIMER64_CYCLE_COUNT			3U

/**
 * @def LOWER_COUNTER_INDEX
 *
 * @NO{S17E04C02}
 * @brief  the lower index of counter64
 */
#define LOWER_COUNTER_INDEX			0U

/**
 * @def HIGHER_COUNTER_INDEX
 *
 * @NO{S17E04C02}
 * @brief  the higher index of counter64
 */
#define HIGHER_COUNTER_INDEX			1U

#define APBTIMER_MAX	2

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "APBTIMER"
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

/* debug marco */
#ifdef CONFIG_HOBOT_APBTIMER_DEBUG
#define DEBUG(format, ...)							\
	osal_pr_err("%s, %s, %d. " format "\n", __FILE__, __func__, __LINE__,	\
		##__VA_ARGS__)
#else
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DEBUG(format, ...) osal_pr_err(format "\n", ##__VA_ARGS__)
#endif

/**
 * @enum counter_mode
 *
 * @NO{S17E04C02}
 * @brief  counter_mode
 */
enum counter_mode {
	COUNTER32_MODE,			/**< 32bit counter mode */
	COUNTER64_MODE,			/**< 64bit counter mode */
};

/**
 * @enum free_mode
 *
 * @NO{S17E04C02}
 * @brief  free_mode
 */
enum free_mode {
	FREE_MODE,			/**< free-running mode */
	USER_MODE,			/**< user-defined mode */
};

/**
 * @enum oneshot_mode
 *
 * @NO{S17E04C02}
 * @brief  oneshot_mode
 */
enum oneshot_mode {
	PERIODIC_MODE,			/**< periodically mode */
	ONESHOT_MODE,			/**< one-shot mode */
};

/**
 * @enum running_mode
 *
 * @NO{S17E04C02}
 * @brief  oneshot_mode
 */
enum running_mode {
	USERDEFINED_ONESHOT,
	USERDEFINED_PERIODIC,
	FREERUNNING_ONESHOT,
};

/**
 * @struct counter
 *
 * @NO{S17E04C02}
 * @brief  counter info structure
 */
typedef struct counter {
	/* device part */
	char name[32];				/**< apb timer device name */
	uint32_t devno;				/**< device number */
	void __iomem *base;			/**< register base address */
	uint32_t freq;				/**< clock frequency */
	//struct clk *clk_counter;		/**< clock info */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device *device;			/**< device data of apb timer */
#ifdef __linux__
	struct cdev cdev;			/**< cdev data of apb timer */
#endif
#ifdef __QNX__
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct qnx_cdev cdev;			/**< cdev data of apb timer */
#endif
	ulong size;				/**< the register size of every apb-timer instance */
	/* counter part */
	void*    data;				/**< handler function data */
	uint32_t irq;				/**< counter irq number */
	uint32_t irq_flag;			/**< interrupt flag */
	uint32_t release_flag;			/**< release delay flag */
	uint32_t status;			/**< counter status */
	uint32_t counter_index;			/**< counter index */
	uint32_t user_mode;			/**< 0:free_mode, 1:user_mode */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t oneshot_mode;			/**< 0:periodic_mode, 1:oneshot_mode */
	uint32_t interrput_mode;		/**< 0:interrupt enable, 1:interrupt disable */
	uint64_t usecs;				/**< usseconds */
	void (*function)(void*);		/**< handler function */
	osal_spinlock_t lock;			/**< protect counter info */
#ifdef __linux__
	wait_queue_head_t irq_queue;		/**< irq wait queue */
	struct tasklet_struct tasklet;		/**< interrupt tasklet */
#endif
#ifdef __QNX__
	iofunc_notify_t 		notify[3];  /**< irq notify */
#endif
} counter_t;

/**
 * @struct config
 *
 * @NO{S17E04C02}
 * @brief  config info structure
 */
typedef struct timerconfig {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t running_mode;			/**< 0:oneshot&userdefined; 2:peridoc&userdefined; 3:peridoc&freerunning */
	uint32_t interrupt_mode;		/**< 0:disable interrupt; 1:enable interrupt */
	struct __kernel_old_timeval timeval;	/**< usecconds */
} timerconfig_t;

typedef struct apbtimer_pthread {
    pthread_t pthread;
    int idx;
} apbtimer_pthread_t;

#ifndef USEC_PER_SEC
#define USEC_PER_SEC		1000000	/** Linux compatibility */
#endif

#endif // DRIVERS_HOBOT_APBTIMER_H_
