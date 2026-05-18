/**
 * @file optee_com.h
 *
 * @NO{S18E15C01}
 *
 * @ASIL{D}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef _OPTEE_COM_H
#define _OPTEE_COM_H

#include <pthread.h>
#include <stdio.h>

#if 0
#define OPTEE_PRINT(fmt, ...) \
    do { \
        printf("<DEBUG: %s:%d> " fmt "\n", __func__, __LINE__, ##__VA_ARGS__); \
    } while (0)
#else
#define OPTEE_PRINT(fmt, ...) (void)0
#endif // !DEBUG

/* #define BITS_PER_LONG 64 */

#define BITMAP_FIRST_WORD_MASK(start) (~0UL << ((start) & (BITS_PER_LONG - 1)))
#define BITMAP_LAST_WORD_MASK(nbits) (~0UL >> (-(nbits) & (BITS_PER_LONG - 1)))

/* #define __ALIGN_KERNEL_MASK(x, mask)	(((x) + (mask)) & ~(mask)) */
/* #define __ALIGN_MASK(x, mask)	__ALIGN_KERNEL_MASK((x), (mask)) */

#define u64_to_user_ptr(x) (		\
{					\
	(void __user *)(uintptr_t)(x);	\
}					\
)

static inline void cpu_relax(void)
{
	__asm__ volatile("yield" ::: "memory");
}

static inline unsigned long cmpxchg(void *ptr, unsigned long old, unsigned long new)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	volatile atomic_ulong *tmp = (volatile atomic_ulong *)ptr;
	unsigned long *p_old = &old;

	if (atomic_compare_exchange_strong(tmp, p_old, new)) {
		return old;
	} else {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return *(unsigned long *)ptr;
	}
}

#endif  // _OPTEE_COM_H
