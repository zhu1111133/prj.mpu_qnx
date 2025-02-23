/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_MISC_H__
#define __OSAL_QNX_MISC_H__

#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <sys/neutrino.h>
#include "osal_debug.h"

static inline uint32_t osal_get_pid(void)
{
	return (uint32_t)getpid();
}

static inline uint32_t osal_get_random_u32(void)
{
	return (uint32_t)random();
}

extern uint32_t irq_num_to_irq_id(uint32_t irq);
static inline void osal_enable_irq(uint32_t irq)
{
	int ret;
	ret = InterruptUnmask(0, irq_num_to_irq_id(irq));
	if (ret != 0)
		osal_pr_err("osal_enable_irq with irq %d failed, ret:%d\n", irq, ret);
}

static inline void osal_disable_irq(uint32_t irq)
{
	int ret;
	ret = InterruptMask(0, irq_num_to_irq_id(irq));
	if (ret != 0)
		osal_pr_err("osal_disable_irq with irq %d failed, ret:%d\n", irq, ret);
}

static inline void osal_panic(const char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);

	osal_pr_err("Panic: ");
	vprintf(fmt, args);
	osal_pr_err("\n");

	va_end(args);

	abort();
}

#endif
