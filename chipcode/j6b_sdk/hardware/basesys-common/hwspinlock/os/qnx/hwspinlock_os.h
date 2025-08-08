/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hwspinlock_os.h
 *
 * @NO{S17E09C04U}
 * @ASIL{B}
 */
#ifndef HWSPINLOCK_OS_H
#define HWSPINLOCK_OS_H

#include <stdio.h>
#include <stdint.h>
#include <osal.h>
#include "hb_hwspinlock.h"
#include "hwspinlock_hardware.h"

//#define DEBUG
/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_err(fmt, ...) osal_pr_err("hwlock-drv: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_dbg(fmt, ...) osal_pr_debug("hwlock-drv: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define hwlock_dbg(fmt, ...)
#endif

#define HWLOCK_US_TO_NS		(1000ULL)/**< us to ns*/
#define HWLOCK_SEC_TO_NS	(1000000000ULL)/**< second to ns*/

typedef osal_spinlock_t os_swlock_t;

static inline uint32_t os_read_register(uint8_t *addr)
{
	//uint32_t val = *((volatile uint32_t *)(addr));
	uint32_t val = ioread32(addr);
	return val;
}

static inline void os_write_register(uint8_t *addr, uint32_t val)
{
	//*((volatile uint32_t *)(addr)) = (val);
	iowrite32(val, addr);
}

static inline void os_udelay(uint32_t timeout)
{
	osal_udelay(timeout);
}

static inline int32_t os_swlock_init(os_swlock_t *swlock)
{
	osal_spin_init(swlock);
	return 0;
}

static inline int32_t os_swlock_deinit(os_swlock_t *swlock)
{
	return 0;
}

static inline int32_t os_swlock_lock(os_swlock_t *swlock)
{
	osal_spin_lock(swlock);
	return 0;
}

static inline int32_t os_swlock_unlock(os_swlock_t *swlock)
{
	osal_spin_unlock(swlock);
	return 0;
}

static inline uint32_t os_preemption_enable(void)
{
	return 0;
}

static inline uint32_t os_preemption_disble(void)
{
	return 0;
}

static inline uint32_t os_interrupt_save(void)
{
	return 0;
}

static inline void os_interrupt_restore(uint32_t flag)
{
	;
}

static inline int32_t os_check_lockbase(void* base)
{
	return 0;
}

#endif /* HWSPINLOCK_OS_H */
