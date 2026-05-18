#ifndef _OSAL_LINUX_COMPAT_TYPES_H
#define _OSAL_LINUX_COMPAT_TYPES_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint8_t u8;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint16_t u16;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint32_t u32;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint64_t u64;

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef int8_t s8;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef int16_t s16;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef int32_t s32;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef int64_t s64;

typedef int64_t ktime_t;

#ifndef DMA_ADDR_T_DEFINED
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint64_t dma_addr_t;
#endif
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint64_t phys_addr_t;


#define EXPORT_SYMBOL(sym)

#define __iomem
#define __maybe_unused
#define __user


#define PAGE_SIZE 4096
#define PAGE_SHIFT 12
#define PAGE_MASK (~(PAGE_SIZE - 1))

#define NSEC_PER_SEC 1000000000
#define NSEC_PER_USEC 1000
#define NSEC_PER_MSEC 1000000L
#define USEC_PER_MSEC 1000U

//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
#define HZ 250

#define module_init(fn)
#define module_exit(fn)
#define MODULE_DESCRIPTION(str)
#define MODULE_AUTHOR(str)
#define MODULE_LICENSE(str)

#define ERESTARTSYS  512
#define __GFP_NOFAIL 0

#define __round_mask(x, y)  ((__typeof__(x))((y)-1))
#define round_up(x, y)      ((((x)-1) | __round_mask(x, y))+1)
#define round_down(x, y)    ((x) & ~(__round_mask(x, y)))
#define ARRAY_SIZE(x)       (sizeof(x) / sizeof((x)[0]))
#define ALIGN_MASK(x, mask)	(((x) + (mask)) & ~(mask))
#define __ALIGN_KERNEL_MASK             ALIGN_MASK
#define __ALIGN_MASK                    ALIGN_MASK
#define __ALIGN_KERNEL(x, a)            __ALIGN_KERNEL_MASK(x, (__typeof__(x))(a) - 1)

/* a should be a power of 2 value */
#define ALIGN(x, a)         ALIGN_MASK(x, (__typeof__(x))(a) - 1U)
#define ALIGN_DOWN(x, a)    ALIGN((x) - ((a) - 1), (a))
#define PTR_ALIGN(p, a)    ((__typeof__(p))ALIGN((unsigned long)(p), (a)))
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define IS_ALIGNED(x, a)   (((x) & ((__typeof__(x))(a) - 1UL)) == 0UL)
#define PAGE_ALIGN(addr) ALIGN(addr, PAGE_SIZE)

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline uint64_t roundup_pow_of_two(uint64_t v64)
{
    uint32_t lz;
    if (v64 == 0UL) {
        return 1UL;
    }

    lz = (uint32_t)__builtin_clzl(v64);
    if (lz == 0U) {
        /* overflow after round up */
        return 0UL;
    }

    return 1UL << (64U - lz);
}

static inline uint64_t rounddown_pow_of_two(uint64_t n64)
{
    uint32_t lz;
    if (n64 == 0UL) {
        return 0UL;
    }

    lz = (uint32_t)__builtin_clzl(n64);

    return 1UL << (63U - lz);
}

//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef uint64_t u_int64_t;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef unsigned short		umode_t;

#define MAX_ERRNO	4095
#define IS_ERR_VALUE(x) ((unsigned long)(void *)(x) >= (unsigned long)(-MAX_ERRNO))

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
static inline void * ERR_PTR(long error)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return (void *) error;
}

static inline long PTR_ERR(const void *ptr)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return (long) ptr;
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline bool IS_ERR(const void *ptr)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return IS_ERR_VALUE((unsigned long)ptr);
}

static inline bool IS_ERR_OR_NULL(const void *ptr)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return (ptr == NULL) || IS_ERR_VALUE((unsigned long)ptr);
}

static inline void * ERR_CAST(const void *ptr)
{
	/* cast away the const */
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return (void *) ptr;
}

static inline int PTR_ERR_OR_ZERO(const void *ptr)
{
	if (IS_ERR(ptr))
		return (int)PTR_ERR(ptr);
	else
		return 0;
}

#endif
