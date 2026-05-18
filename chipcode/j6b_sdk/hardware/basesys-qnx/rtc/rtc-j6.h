/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef DRIVERS_RTC_RTC_J6_H_
#define DRIVERS_RTC_RTC_J6_H_

#ifdef __linux__
/* define DEBUG to open dev_dbg info */
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/rtc.h>
#include <linux/delay.h>
#include <linux/ptp_clock_kernel.h>
#include <linux/posix-clock.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <asm/irqflags.h>
#include "rtc-j6.h"
#include "../../kernel/drivers/ptp/ptp_private.h"
#include "../interrupt/hobot-irq-router.h"
#include <linux/irqreturn.h>
#include <linux/hobot_diag.h>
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
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <sys/mman_peer.h>
#include "osal.h"
#include "qnx_cdev.h"
#endif

#define RTC_NAME "j6-rtc"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define J6_RTC_BIN_TIME_SNAP_LTSECOND 0x20u
#define J6_RTC_BIN_TIME_SNAP_GESECOND 0X24u
#define J6_RTC_BIN_CUR_TIME_LTSECOND 0X28u
#define J6_RTC_BIN_CUR_TIME_GESECOND 0x2cu
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define J6_RTC_BIN_TIME_SNAP_LTSECOND 0x5cu
#define J6_RTC_BIN_TIME_SNAP_GESECOND 0X58u
#define J6_RTC_BIN_CUR_TIME_LTSECOND 0X54u
#define J6_RTC_BIN_CUR_TIME_GESECOND 0x50u
#endif


#define J6_MCU_RTC_CTRL 0x0u
#define J6_MCU_RTC_ALARM_LTSECOND 0X18u
#define J6_MCU_RTC_ALARM_GESECOND 0x1cu
#define J6_MCU_RTC_BIN_GIVEN_LTSECOND 0X10u
#define J6_MCU_RTC_BIN_GIVEN_GESECOND 0x14u
#define J6_MCU_RTC_CTRL_SFTGIVEN_MASK (0x100U)
#define RETRY_COUNT (3u)
#define RETRY_SETTIME_COUNT (50u)

#ifndef NS_PER_SEC
#define NS_PER_SEC 1000000000u
#endif

#ifdef __QNX__
#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "RTC"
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

/*
 * Divide positive or negative dividend by positive or negative divisor
 * and round to closest integer. Result is undefined for negative
 * divisors if the dividend variable type is unsigned and for negative
 * dividends if the divisor variable type is unsigned.
 */
#define DIV_ROUND_CLOSEST(x, divisor)(                  \
{                                                       \
        __typeof__(x) __x = x;                              \
        __typeof__(divisor) __d = divisor;                  \
        (((__typeof__(x))-1) > 0 ||                         \
         ((__typeof__(divisor))-1) > 0 ||                   \
         (((__x) > 0) == ((__d) > 0))) ?                \
                (((__x) + ((__d) / 2)) / (__d)) :       \
                (((__x) - ((__d) / 2)) / (__d));        \
}                                                       \
)

typedef unsigned long timeu64_t;

/*
 * The struct used to pass data via the following ioctl. Similar to the
 * struct tm in <time.h>, but it needs to be here so that the kernel
 * source is self contained, allowing cross-compiles, etc. etc.
 */

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
typedef struct rtc_time {
        int tm_sec;
        int tm_min;
        int tm_hour;
        int tm_mday;
        int tm_mon;
        int tm_year;
        int tm_wday;
        int tm_yday;
        int tm_isdst;
} rtc_time_t;

/*
 * This data structure is inspired by the EFI (v0.92) wakeup
 * alarm API.
 */
typedef struct rtc_wkalrm {
        unsigned char enabled;  /* 0 = alarm disabled, 1 = alarm enabled */
        unsigned char pending;  /* 0 = alarm not pending, 1 = alarm pending */
        struct rtc_time time;   /* time the alarm is set to */
} rtc_wkalrm_t;
#endif

typedef struct rtc_binary_time {
    uint32_t ltsecond_value;
    uint32_t gesecond_value;
} rtc_binary_time_t;

#ifdef __linux__
typedef struct {
    u32 tv_sec;
    u32 tv_nsec;
} time_t;
#endif

typedef struct j6_rtc_dev {
	uint32_t irq;
	struct qnx_cdev _cdev;
	bool binary_support;
	bool parity_support;
	bool lockstep_support;
	uint32_t source;
    void __iomem *rtc_base;
	uint32_t period;
	struct regmap *map;
	struct resource *res;
    osal_mutex_t lock;
} j6_rtc_dev_t;

typedef struct rtc_shm {
    bool is_mmap;
    pid_t pid;
    void *vaddr;
    uint32_t period;
} rtc_shm_t;

#ifdef __QNX__
#define RTC_IOC_MAGIC 'p'

/*
 * ioctl calls that are permitted to the /dev/rtc interface, if
 * any of the RTC drivers are enabled.
 */

#define RTC_AIE_ON	_IO('p', 0x01)	/* Alarm int. enable on		*/
#define RTC_AIE_OFF	_IO('p', 0x02)	/* ... off			*/
#define RTC_UIE_ON	_IO('p', 0x03)	/* Update int. enable on	*/
#define RTC_UIE_OFF	_IO('p', 0x04)	/* ... off			*/
#define RTC_PIE_ON	_IO('p', 0x05)	/* Periodic int. enable on	*/
#define RTC_PIE_OFF	_IO('p', 0x06)	/* ... off			*/
#define RTC_WIE_ON	_IO('p', 0x0f)  /* Watchdog int. enable on	*/
#define RTC_WIE_OFF	_IO('p', 0x10)  /* ... off			*/

#define RTC_ALM_SET	    _IOW('p', 0x07, struct rtc_time) /* Set alarm time  */
#define RTC_ALM_READ	_IOR('p', 0x08, struct rtc_time) /* Read alarm time */
#define RTC_RD_TIME	    _IOR('p', 0x09, struct rtc_time) /* Read RTC time   */
#define RTC_SET_TIME	_IOW('p', 0x0a, struct rtc_time) /* Set RTC time    */
#define RTC_IRQP_READ	_IOR('p', 0x0b, unsigned long)	 /* Read IRQ rate   */
#define RTC_IRQP_SET	_IOW('p', 0x0c, unsigned long)	 /* Set IRQ rate    */
#define RTC_EPOCH_READ	_IOR('p', 0x0d, unsigned long)	 /* Read epoch      */
#define RTC_EPOCH_SET	_IOW('p', 0x0e, unsigned long)	 /* Set epoch       */

#define RTC_WKALM_SET	_IOW('p', 0x0f, struct rtc_wkalrm)/* Set wakeup alarm*/
#define RTC_WKALM_RD	_IOR('p', 0x10, struct rtc_wkalrm)/* Get wakeup alarm*/

#define RTC_PLL_GET	_IOR('p', 0x11, struct rtc_pll_info)/* Get PLL correction */
#define RTC_PLL_SET	_IOW('p', 0x12, struct rtc_pll_info)/* Set PLL correction */

#define RTC_VL_READ	_IOR('p', 0x13, int)	/* Voltage low detector */
#define RTC_VL_CLR	_IO('p', 0x14)		/* Clear voltage low information */

#define RTC_RD_BINARY_TIME       _IOR('p', 0x15, struct rtc_binary_time) /* Read RTC binary time */
#define RTC_RD_SNAPSHOT_TIME     _IOR('p', 0x16, struct rtc_binary_time) /* Read RTC snapshot time */

#define RTC_RD_TIMESPEC_TIME       _IOR('p', 0x17, struct timespec) /* Read RTC timespec time */

#define RTC_MMAP_MUNMAP_SHM       _IOWR('p', 0x18, struct rtc_shm) /* Read RTC SHM VADDR */

static inline bool is_leap_year(unsigned int year)
{
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        return (!(year % 4) && (year % 100)) || !(year % 400);
}
#endif

static inline uint32_t j6_rtc_reg_read(const struct j6_rtc_dev *dev, uint32_t off)
{
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    return readl((void*)((u64)dev->rtc_base + (u64)off));
}

#endif
