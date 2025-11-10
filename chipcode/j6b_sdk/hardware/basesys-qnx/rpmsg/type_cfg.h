/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef _INC_TYPE_CFG_H_
#define _INC_TYPE_CFG_H_

#include <stdint.h>
#include <hw/inout.h>
#include "ctype.h"

#if !defined smp_wmb
#define smp_wmb() mem_barrier()
#endif

#define PAGE_SHIFT		12
#if !defined PAGE_SIZE
#define PAGE_SIZE		getpagesize() /*(_AC(1,UL) << PAGE_SHIFT)*/
#endif
#if !defined PAGE_MASK
#define PAGE_MASK		(~((1 << PAGE_SHIFT) - 1))
#endif

#define CONFIG_64BIT

#ifndef BITS_PER_LONG_LONG
#define BITS_PER_LONG_LONG 64
#endif

#ifndef UL
#define UL  (unsigned long)
#endif

// typedef signed char s8;
// typedef unsigned char u8;

// typedef signed short s16;
// typedef unsigned short u16;

// typedef signed int s32;
// typedef unsigned int u32;

// typedef signed long long s64;
// typedef unsigned long long u64;


// typedef __signed__ char __s8;
// typedef unsigned char __u8;

// typedef __signed__ short __s16;
// typedef unsigned short __u16;

// typedef __signed__ int __s32;
// typedef unsigned int __u32;
// #ifdef __GNUC__
// __extension__ typedef __signed__ long long __s64;
// __extension__ typedef unsigned long long __u64;
// #else
// //typedef __signed__ long long __s64;
// //typedef unsigned long long __u64;
// #endif


/*linux/gfp.h*/
#define ___GFP_IO		0x40u
#define ___GFP_FS		0x80u
#define ___GFP_DIRECT_RECLAIM	0x400000u
#define ___GFP_KSWAPD_RECLAIM	0x1000000u
#define ___GFP_COMP		0x40000u
#define ___GFP_DMA		0x01u
#define ___GFP_HIGHMEM		0x02u
#define ___GFP_DMA32		0x04u
#define ___GFP_MOVABLE		0x08u
#define ___GFP_RECLAIMABLE	0x10u
#define ___GFP_HIGH		0x20u


#define ___GFP_ZERO		0x100u
#define ___GFP_ATOMIC		0x200u
#define ___GFP_WRITE		0x1000u
#define ___GFP_NOWARN		0x2000u
#define ___GFP_RETRY_MAYFAIL	0x4000u
#define ___GFP_NOFAIL		0x8000u
#define ___GFP_NORETRY		0x10000u
#define ___GFP_MEMALLOC		0x20000u
#define ___GFP_NOMEMALLOC	0x80000u
#define ___GFP_HARDWALL		0x100000u
#define ___GFP_THISNODE		0x200000u
#define ___GFP_ACCOUNT		0x400000u
#define ___GFP_ZEROTAGS		0x800000u


#define __GFP_IO	((gfp_t)___GFP_IO)
#define __GFP_FS	((gfp_t)___GFP_FS)
#define __GFP_RECLAIM ((gfp_t)(___GFP_DIRECT_RECLAIM|___GFP_KSWAPD_RECLAIM))
#define __GFP_COMP	((gfp_t)___GFP_COMP)
#if !defined GFP_KERNEL
#define GFP_KERNEL	(__GFP_RECLAIM | __GFP_IO | __GFP_FS)
#endif

#define __GFP_ATOMIC	((gfp_t)___GFP_ATOMIC)
#define __GFP_HIGH	((gfp_t)___GFP_HIGH)
#define __GFP_MEMALLOC	((gfp_t)___GFP_MEMALLOC)
#define __GFP_NOMEMALLOC ((gfp_t)___GFP_NOMEMALLOC)
#define __GFP_KSWAPD_RECLAIM	((gfp_t)___GFP_KSWAPD_RECLAIM) /* kswapd can wake */
#define GFP_ATOMIC	(__GFP_HIGH|__GFP_ATOMIC|__GFP_KSWAPD_RECLAIM)
/*linux/posion.h*/
#ifdef CONFIG_ILLEGAL_POINTER_VALUE
# define POISON_POINTER_DELTA _AC(CONFIG_ILLEGAL_POINTER_VALUE, UL)
#else
# define POISON_POINTER_DELTA 0
#endif

/*
 * These are non-NULL pointers that will result in page faults
 * under normal circumstances, used to verify that nobody uses
 * non-initialized list entries.
 */
#define LIST_POISON1  ((void *) 0x100 + POISON_POINTER_DELTA)
#define LIST_POISON2  ((void *) 0x122 + POISON_POINTER_DELTA)

/*linux/types.h*/
#if !defined BITS_PER_BYTE
#define BITS_PER_BYTE		8
#endif
#define __KERNEL_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))
#if !defined DIV_ROUND_UP
#define DIV_ROUND_UP __KERNEL_DIV_ROUND_UP
#endif
//#define BITS_PER_TYPE(type) (sizeof(type) * BITS_PER_BYTE)
//#define BITS_TO_LONGS(nr)	DIV_ROUND_UP(nr, BITS_PER_TYPE(long))


#ifndef __ASSEMBLY__

#define DECLARE_BITMAP(name, bits) \
	unsigned long name[BITS_TO_LONGS(bits)]

typedef unsigned short		umode_t;
typedef unsigned int gfp_t;
// typedef int64_t phys_addr_t;
typedef long ssize_t;
typedef unsigned long size_t;
typedef long long loff_t;

typedef struct { unsigned long pte; } pte_t;		/* page table entry */
typedef struct { unsigned long pgd; } pgd_t;		/* PGD table entry */
//typedef struct { unsigned long pgprot; } pgprot_t;
typedef unsigned long pgprot_t;

#if !defined unlikely
#define unlikely
#endif
#if !defined likely
#define likely
#endif

#endif //__ASSEMBLY__


#endif /* _INC_TYPE_CFG_H_ */

