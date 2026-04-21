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
#include <xtensa/xos.h>

#include "hb_hwspinlock.h"
#include "hwspinlock_hardware.h"
#include "hb_hardware_cfg.h"

// #define DEBUG
/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_err(fmt, ...) printf("hwlock-drv: [DSP%u] %s()[%d] error: "fmt, xthal_get_prid(), \
								__func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_dbg(fmt, ...) printf("hwlock-drv: [DSP%u] %s()[%d] debug: "fmt, xthal_get_prid(), \
								__func__, __LINE__, ##__VA_ARGS__)
#else
#define hwlock_dbg(fmt, ...)
#endif

#define HWLOCK_US_TO_NS		(1000ULL)/**< us to ns*/
#define HWLOCK_SEC_TO_NS	(1000000000ULL)/**< second to ns*/

typedef XosMutex os_swlock_t;

static inline uint32_t os_read_register(uint8_t *addr)
{
	return *((volatile uint32_t *)(addr));
}

static inline void os_write_register(uint8_t *addr, uint32_t val)
{
	*((volatile uint32_t *)(addr)) = (val);
}

static inline void os_udelay(uint32_t timeout)
{
	uint64_t count0 = (uint64_t)xos_get_system_cycles();
	uint64_t freq = (uint64_t)xos_get_clock_freq();
	while ((uint64_t)timeout * HWLOCK_US_TO_NS >=
		(((uint64_t)xos_get_system_cycles() - count0) * HWLOCK_SEC_TO_NS /
		freq));
}

static inline int32_t os_swlock_init(os_swlock_t *swlock)
{
	return xos_mutex_create(swlock, 0, 0);
}

static inline int32_t os_swlock_deinit(os_swlock_t *swlock)
{
	return xos_mutex_delete(swlock);
}

static inline int32_t os_swlock_lock(os_swlock_t *swlock)
{
	return xos_mutex_lock(swlock);
}

static inline int32_t os_swlock_unlock(os_swlock_t *swlock)
{
	return xos_mutex_unlock(swlock);
}

static inline uint32_t os_preemption_enable(void)
{
	return xos_preemption_enable();
}

static inline uint32_t os_preemption_disble(void)
{
	return xos_preemption_disable();
}

static inline uint32_t os_interrupt_save(void)
{
	return xos_disable_interrupts();
}

static inline void os_interrupt_restore(uint32_t flag)
{
	xos_restore_interrupts(flag);
}

static inline int32_t os_check_lockbase(uint32_t base)
{
	if (base >= CPU_INS0_BASE && base < CPU_INS1_BASE + HWLOCK_INS_SIZE) {
		return 0;
	}

	return -1;
}

#endif /* HWSPINLOCK_OS_H */
