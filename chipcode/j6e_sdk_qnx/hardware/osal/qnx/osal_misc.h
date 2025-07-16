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

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline uint32_t osal_get_pid(void)
{
	return (uint32_t)getpid();
}

static inline uint32_t osal_get_random_u32(void)
{
	return (uint32_t)random();
}

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t qnx_drv_enable_irq(uint32_t irq);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t qnx_drv_disable_irq(uint32_t irq);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t qnx_drv_disable_irq_nosync(uint32_t irq);
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void osal_enable_irq(uint32_t irq)
{
	qnx_drv_enable_irq(irq);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void osal_disable_irq(uint32_t irq)
{
	qnx_drv_disable_irq(irq);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void osal_disable_irq_nosync(uint32_t irq)
{
	qnx_drv_disable_irq_nosync(irq);
}

static inline void osal_panic(const char *fmt, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list args;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(args, fmt);

	osal_pr_err("Panic: ");
	vprintf(fmt, args);
	osal_pr_err("\n");
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(args);
	//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
	abort();
}

#endif
