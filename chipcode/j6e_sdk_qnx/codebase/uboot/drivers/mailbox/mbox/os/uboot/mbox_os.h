/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

#ifndef MBOX_OS__H
#define MBOX_OS__H

#include <log.h>
#include <linux/errno.h>
#include <asm/io.h>

#ifndef BIT
#define BIT(n)				(1<<n)
#endif /*BIT*/

/* convenience wrappers for printing errors and debug messages */
#define mbox_err(fmt, ...) printf("mbox-drv: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define mbox_dbg(fmt, ...) printf("mbox-drv: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define mbox_dbg(fmt, ...)
#endif

static inline uint32_t os_read_register(uint8_t *addr)
{
	return readl((void __iomem *)addr);
}

static inline void os_write_register(uint8_t *addr, uint32_t val)
{
	writel(val, (void __iomem *)addr);
}

#endif /*MBOX_OS__H*/
