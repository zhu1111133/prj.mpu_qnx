#ifndef _OSAL_LINUX_COMPAT_TYPES_H
#define _OSAL_LINUX_COMPAT_TYPES_H

#include <stdbool.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

typedef int64_t ktime_t;


typedef uint64_t dma_addr_t;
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

#define HZ 250

#define module_init(fn)
#define module_exit(fn)
#define MODULE_DESCRIPTION(str)
#define MODULE_AUTHOR(str)
#define MODULE_LICENSE(str)

#define ERESTARTSYS  85
#define __GFP_NOFAIL 0

#define __round_mask(x, y)  ((__typeof__(x))((y)-1))
#define round_up(x, y)      ((((x)-1) | __round_mask(x, y))+1)
#define round_down(x, y)    ((x) & ~(__round_mask(x, y)))
#define ARRAY_SIZE(x)       (sizeof(x) / sizeof((x)[0]))
#define ALIGN_MASK(x, mask)	(((x) + (mask)) & ~(mask))
#define __ALIGN_KERNEL_MASK             ALIGN_MASK
#define __ALIGN_MASK                    ALIGN_MASK
#define __ALIGN_KERNEL(x, a)            __ALIGN_KERNEL_MASK(x, (typeof(x))(a) - 1)

/* a should be a power of 2 value */
#define ALIGN(x, a)         ALIGN_MASK(x, (typeof(x))(a) - 1)
#define ALIGN_DOWN(x, a)    ALIGN((x) - ((a) - 1), (a))
#define PTR_ALIGN(p, a)    ((typeof(p))ALIGN((unsigned long)(p), (a)))
#define IS_ALIGNED(x, a)   (((x) & ((typeof(x))(a) - 1)) == 0)
#define PAGE_ALIGN(addr) ALIGN(addr, PAGE_SIZE)

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))


static inline uint64_t roundup_pow_of_two(uint64_t v64)
{
	uint32_t v = (uint32_t)v64;
    v--;
    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    v++;
    return v;
}

static inline uint64_t rounddown_pow_of_two(uint64_t n64)
{
	uint32_t n = (uint32_t)n64;
	n |= n >> 1;
	n |= n >> 2;
	n |= n >> 4;
	n |= n >> 8;
	n |= n >> 16;
	return (n+1) >> 1;
}

typedef uint64_t u_int64_t;

typedef unsigned short		umode_t;

#define MAX_ERRNO	4095
#define IS_ERR_VALUE(x) ((unsigned long)(void *)(x) >= (unsigned long)(-MAX_ERRNO))

static inline void * ERR_PTR(long error)
{
	return (void *) error;
}

static inline long PTR_ERR(const void *ptr)
{
	return (long) ptr;
}

static inline bool IS_ERR(const void *ptr)
{
	return IS_ERR_VALUE((unsigned long)ptr);
}

static inline bool IS_ERR_OR_NULL(const void *ptr)
{
	return (!ptr) || IS_ERR_VALUE((unsigned long)ptr);
}

static inline void * ERR_CAST(const void *ptr)
{
	/* cast away the const */
	return (void *) ptr;
}

static inline int PTR_ERR_OR_ZERO(const void *ptr)
{
	if (IS_ERR(ptr))
		return PTR_ERR(ptr);
	else
		return 0;
}

#endif
