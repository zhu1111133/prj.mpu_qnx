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
#include <csi_kernel.h>

#include "hb_hwspinlock.h"
#include "hwspinlock_hardware.h"

// #define DEBUG
/* convenience wrappers for printing errors and debug messages */
#define hwlock_err(fmt, ...) printf("hwlock-drv: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define hwlock_dbg(fmt, ...) printf("hwlock-drv: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define hwlock_dbg(fmt, ...)
#endif

#define SWLOCK_IS_ERR			(-1)/**< software lock error*/
#define SWLOCK_KEEP_WAIT		(-1)/**< software lock keep waiting*/
#define HWLOCK_DELAY_CNT		(10000U)/**< dealy count times*/

typedef k_mutex_handle_t os_swlock_t;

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
	while ((timeout--) * HWLOCK_DELAY_CNT);
}

static inline int32_t os_swlock_init(os_swlock_t *swlock)
{
	*swlock = csi_kernel_mutex_new();
	if (!(*swlock)) {
		return SWLOCK_IS_ERR;
	}

	return 0;
}

static inline int32_t os_swlock_deinit(os_swlock_t *swlock)
{
	return csi_kernel_mutex_del(*swlock);
}

static inline int32_t os_swlock_lock(os_swlock_t *swlock)
{
	return csi_kernel_mutex_lock(*swlock, SWLOCK_KEEP_WAIT);
}

static inline int32_t os_swlock_unlock(os_swlock_t *swlock)
{
	return xos_mutex_unlock(*swlock);
}

static inline uint32_t os_preemption_enable(void)
{
	//todo
	return 0;
}

static inline uint32_t os_preemption_disble(void)
{
	//todo
	return 0;
}

static inline uint32_t os_interrupt_save(void)
{
	//todo
	return 0;
}

static inline void os_interrupt_restore(uint32_t flag)
{
	//todo
	(void)flag;
}

static inline int32_t os_check_lockbase(uint32_t base)
{
	if ((base >= CPU_INS0_BASE && base < CPU_INS1_BASE + HWLOCK_INS_SIZE) ||
	    (base >= BPU_INS0_BASE && base < BPU_INS0_BASE + HWLOCK_INS_SIZE)) {
		return 0;
	}

	return -1;
}

#endif /* HWSPINLOCK_OS_H */
