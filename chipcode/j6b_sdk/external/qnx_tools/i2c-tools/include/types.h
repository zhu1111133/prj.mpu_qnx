#ifndef _OSAL_LINUX_COMPAT_TYPES_H
#define _OSAL_LINUX_COMPAT_TYPES_H


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

typedef int64_t ktime_t;

typedef uint64_t resource_size_t;

typedef uint64_t dma_addr_t;

#define EXPORT_SYMBOL(sym)

#define __iomem
#define __maybe_unused
#define __user


#define PAGE_SIZE 4096
#define NSEC_PER_SEC 1000000000
#define NSEC_PER_USEC 1000

#define HZ 250

#define module_init(fn)
#define module_exit(fn)
#define MODULE_DESCRIPTION(str)
#define MODULE_AUTHOR(str)
#define MODULE_LICENSE(str)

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


#endif
