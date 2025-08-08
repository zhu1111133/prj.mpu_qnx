/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

#ifndef MBOX_OS__H
#define MBOX_OS__H

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <ipc_os.h>
// #include <linux/spinlock.h>
// #include <linux/interrupt.h>
// #include <linux/string.h>
// #include <linux/module.h>
// #include <linux/kernel.h>
// #include <linux/err.h>
// #include <asm/io.h>
// #include <linux/io.h>
// #include <linux/mailbox_controller.h>

#include <qh/log.h>
#include "mbox_platform.h"

#ifndef BIT
#define BIT(n)			(1<<n)
#endif /*BIT*/

/**
 * @def mbox_err
 * @brief error level message print in ipc mailbox driver
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_err(fmt, ...)	osal_pr_err("mbox error: %s()[%d] "fmt, __func__, __LINE__, ##__VA_ARGS__)

/**
 * @def mbox_info
 * @brief information level message print in ipc mailbox driver
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_info(fmt, ...)	osal_pr_info("mbox info: %s()[%d] "fmt, __func__, __LINE__, ##__VA_ARGS__)

#ifdef IPC_DEBUG
/**
 * @def mbox_dbg
 * @brief debug level message print in ipc mailbox driver
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_dbg(fmt, ...)	osal_pr_debug("mbox debug: %s()[%d] "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
/**
 * @def ipc_dbg
 * @brief debug level message print in ipc driver
 * @NO{S17E09C06}
 */
#define mbox_dbg(fmt, ...)	do {} while (0)
#endif

static inline uint32_t os_read_register(uint8_t *addr)
{
	return readl((void __iomem *)addr);
}

static inline void os_write_register(uint8_t *addr, uint32_t val)
{
	writel(val, (void __iomem *)addr);
}

int mbox_framework_api_init(void);
int32_t mbox_chan_irq_register(uint32_t mbox_id, struct of_phandle_args *spec);
int mbox_controller_register(struct mbox_controller *mbox);
void mbox_chan_received_data(struct mbox_chan *chan, void *mssg);
void mbox_chan_txdone(struct mbox_chan *chan, int r);
struct mbox_chan *mbox_request_channel(struct mbox_client *cl, int index);
void mbox_free_channel(struct mbox_chan *chan);
int mbox_send_message(struct mbox_chan *chan, void *mssg);
int mbox_flush(struct mbox_chan *chan, unsigned long timeout);
int32_t hb_pl320_probe(struct platform_device *pdev);


#endif /*MBOX_OS__H*/
