/**
 * @file regmap-def_qnx.h
 *
 * @NO{S18E15C01}
 *
 * @ASIL{D}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef _REGMAP_DEF_QNX_H
#define _REGMAP_DEF_QNX_H

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <osal.h>

#define __percpu
#define __iomem

/* hwspinlock mode argument */
#define HWLOCK_IRQSTATE		0x01 /* Disable interrupts, save state */
#define HWLOCK_IRQ		0x02 /* Disable interrupts, don't save state */
#define HWLOCK_RAW		0x03
#define HWLOCK_IN_ATOMIC	0x04 /* Called while in atomic context */

typedef u16 __le16;
typedef u16 __be16;
typedef u32 __le32;
typedef u32 __be32;
typedef u64 __le64;
typedef u64 __be64;


// #define dev_info(dev, fmt, ...) printf("regmap: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)
// #define dev_err(dev, fmt, ...)  printf("regmap: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)
// #define dev_warn(dev, fmt, ...)  printf("regmap: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)

// #define BITS_PER_BYTE		8
#if !defined DIV_ROUND_UP
#define DIV_ROUND_UP(n,d) (((n) + (d) - 1) / (d))
#endif
#define BITS_PER_TYPE(type)	(sizeof(type) * BITS_PER_BYTE)
#define BITS_TO_LONGS(nr)	DIV_ROUND_UP(nr, BITS_PER_TYPE(long))
#define BIT_WORD(nr)		((nr) / BITS_PER_LONG)

#define is_power_of_2(x)	((x) != 0 && (((x) & ((x) - 1)) == 0))

// #define IS_ALIGNED(x, a)		(((x) & ((typeof(x))(a) - 1)) == 0)
#ifndef WARN_ON
#define WARN_ON(condition) ({					\
	int __ret_warn_on = !!(condition);			\
	if (__ret_warn_on)				\
		printf("assertion failed at %s:%d\n",	\
				__FILE__, __LINE__);		\
	__ret_warn_on; \
})
#endif

#define BUG_ON(condition) ({					\
	int __ret_bug_on = !!(condition);			\
	if (__ret_bug_on)				\
		printf("BUG:assertion failed at %s:%d\n",	\
				__FILE__, __LINE__);		\
	__ret_bug_on; \
})

#define BUG() printf("BUG:assertion failed at %s:%d\n",	__FILE__, __LINE__);
#define WARN_ONCE(a, b) WARN_ON(a)

#define GENMASK_INPUT_CHECK(h, l) 0
#define __GENMASK(h, l) \
	(((~(uint64_t)(0)) - ((uint64_t)(1) << (l)) + 1) & \
	 (~(uint64_t)(0) >> (BITS_PER_LONG - 1 - (h))))
#ifndef GENMASK
#define GENMASK(h, l) \
	(GENMASK_INPUT_CHECK(h, l) + __GENMASK(h, l))
#endif
#define devm_kfree(d, m) osal_kfree(m)
#define devm_kcalloc(d, n, s, f) osal_kmalloc((n * s), f)
#define devm_kzalloc(d, s, f) osal_kzalloc(s, f)

struct lock_class_key { };

#define writel_relaxed writel
#define readl_relaxed readl
#define writew_relaxed writew
#define readw_relaxed readw
#define writeb_relaxed writeb
#define readb_relaxed readb

static inline void readsw(const volatile void __iomem *addr, void *buffer,
			  unsigned int count)
{
	if (count) {
		u16 *buf = buffer;

		do {
			u16 x = readw(addr);
			*buf++ = x;
		} while (--count);
	}
}
static inline void writesw(volatile void __iomem *addr, const void *buffer,
			   unsigned int count)
{
	if (count) {
		const u16 *buf = buffer;

		do {
			writew(*buf++, addr);
		} while (--count);
	}
}

static inline void readsb(const volatile void __iomem *addr, void *buffer,
			  unsigned int count)
{
	if (count) {
		u8 *buf = buffer;

		do {
			u8 x = readb(addr);
			*buf++ = x;
		} while (--count);
	}
}

static inline void writesb(volatile void __iomem *addr, const void *buffer,
			   unsigned int count)
{
	if (count) {
		const u8 *buf = buffer;

		do {
			writeb(*buf++, addr);
		} while (--count);
	}
}

static inline void readsl(const volatile void __iomem *addr, void *buffer,
			  unsigned int count)
{
	if (count) {
		u32 *buf = buffer;

		do {
			u32 x = readl(addr);
			*buf++ = x;
		} while (--count);
	}
}
static inline void writesl(volatile void __iomem *addr, const void *buffer,
			   unsigned int count)
{
	if (count) {
		const u32 *buf = buffer;

		do {
			writel(*buf++, addr);
		} while (--count);
	}
}


#endif  // _REGMAP_DEF_QNX_H
