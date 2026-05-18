/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HOBOT_SMMU_H
#define HOBOT_SMMU_H

#include <stdint.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/cache.h>
#include <sys/wait.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <stdatomic.h>

#include "osal.h"
#include "rbtree.h"
#include "linux/refcount.h"
#include "regmap.h"

//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
typedef int64_t	ktime_t;

#define DECLARE_BITMAP(name, bits) \
	unsigned long name[BITS_TO_LONGS(bits)]
#define DMA_BIT_MASK(n)	(((n) == 64) ? ~0ULL : ((1ULL<<(n))-1))
#define SMP_CACHE_BYTES		64
#define U32_MAX		(~((u32)0))
#define writel_relaxed		writel
#define writeq_relaxed		writeq
#define readl_relaxed		readl
#define readq_relaxed		readq
#define IRQF_ONESHOT		0x00002000
#define MAX_ORDER 11

#define __bf_shf(x) (__builtin_ffsll(x) - 1)

#define FIELD_PREP(_mask, _val)						\
({								\
	((__typeof__(_mask))(_val) << __bf_shf(_mask)) & (_mask);	\
})

#define FIELD_GET(_mask, _reg)						\
({								\
	(__typeof__(_mask))(((_reg) & (_mask)) >> __bf_shf(_mask));	\
})

#define ktime_get osal_time_get_ns

static inline int ktime_compare(const int64_t cmp1, const int64_t cmp2)
{
	if (cmp1 < cmp2)
		return -1;
	if (cmp1 > cmp2)
		return 1;
	return 0;
}

static inline int64_t ktime_add_us(const int64_t kt, const uint64_t usec)
{
	return kt + (int64_t)usec;
}

#define READ_ONCE(x)			atomic_load(&(x))
#undef WRITE_ONCE
#define WRITE_ONCE(x, value)	atomic_store(&(x), value)
#define atomic_dec_return_release(ptr)	atomic_sub(ptr, 1)
#define atomic_set_release(ptr, value)	atomic_store(ptr, value)
#define atomic_cond_read_relaxed(ptr, cond_expr) ({	\
	__typeof__(ptr) __PTR = (ptr);				\
	__typeof__(*ptr) VAL;			\
	for (;;) {						\
		VAL = READ_ONCE(*__PTR);			\
		if (cond_expr)					\
			break;					\
	}							\
	(__typeof__(*ptr))VAL;					\
})
#define atomic_long_cond_read_relaxed(ptr, cond_expr)	atomic_cond_read_relaxed(ptr, cond_expr)
#define smp_cond_load_relaxed(ptr, cond_expr)	atomic_cond_read_relaxed(ptr, cond_expr)
#define atomic_fetch_andnot_relaxed(mask, ptr)	atomic_fetch_and(ptr, ~mask)

#define readl_relaxed_poll_timeout(addr, val, cond, delay_us, timeout_us)	\
({																			\
	bool notimeout = 0;												\
	uint64_t t = (timeout_us);										\
	(val) = readl((addr));								\
	while (!(cond) && (t > 0U || notimeout)) {								\
		(val) = readl((addr));								\
		osal_usleep((delay_us));								\
		t -= (delay_us);														\
	}																		\
	(cond) ? 0 : -ETIMEDOUT;													\
})

#define SMMU_DIV_ROUND_UP(n, d) (((n) + (d) - 1UL) / (d))
#define SMMU_BITS_TO_U64(nr)		SMMU_DIV_ROUND_UP(nr, (sizeof(uint64_t) * 8UL))
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline int ilog2(unsigned int value)
{
	int result = -1;

	while (value > 0U) {
		value >>= 1;
		result++;
	}

	return result;
}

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

#define atomic_cmpxchg_relaxed(ptr, old_value, new_value)	\
			cmpxchg(ptr, old_value, new_value)
#define cmpxchg_relaxed(ptr, old_value, new_value)	\
			cmpxchg(ptr, old_value, new_value)
#define cmpxchg64_relaxed(ptr, old_value, new_value)	\
			cmpxchg(ptr, old_value, new_value)

#endif/*HOBOT_SMMU_H*/