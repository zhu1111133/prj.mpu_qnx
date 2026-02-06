/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

#ifndef MBOX_OS__H
#define MBOX_OS__H

#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <linux/string.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/err.h>
#include <asm/io.h>
#include <linux/io.h>
#include <linux/mailbox_controller.h>

#include "mbox_platform.h"

#ifndef BIT
#define BIT(n)			(1<<n)
#endif /*BIT*/

/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_err(fmt, ...)	pr_err("mbox-drv: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_dbg(fmt, ...)	pr_debug("mbox-drv: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_info(fmt, ...)	pr_info("mbox-drv: %s()[%d] info: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_warn(fmt, ...)	pr_warn("mbox-drv: %s()[%d] warn: "fmt, __func__, __LINE__, ##__VA_ARGS__)

static inline uint32_t os_read_register(uint8_t *addr)
{
	return readl((void __iomem *)addr);
}

static inline void os_write_register(uint8_t *addr, uint32_t val)
{
	writel(val, (void __iomem *)addr);
}

#endif /*MBOX_OS__H*/
