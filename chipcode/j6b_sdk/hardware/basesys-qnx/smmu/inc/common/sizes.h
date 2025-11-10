/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * include/linux/sizes.h
 */
#ifndef __LINUX_SIZES_H__
#define __LINUX_SIZES_H__

#ifdef __ASSEMBLY__
#define _AC(X,Y)	X
#define _AT(T,X)	X
#else
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define __AC(X,Y)	(X##Y)
#define _AC(X,Y)	__AC(X,Y)
#define _AT(T,X)	((T)(X))
#endif

#define SZ_1				0x00000001UL
#define SZ_2				0x00000002UL
#define SZ_4				0x00000004UL
#define SZ_8				0x00000008UL
#define SZ_16				0x00000010UL
#define SZ_32				0x00000020UL
#define SZ_64				0x00000040UL
#define SZ_128				0x00000080UL
#define SZ_256				0x00000100UL
#define SZ_512				0x00000200UL

#define SZ_1K				0x00000400UL
#define SZ_2K				0x00000800UL
#define SZ_4K				0x00001000UL
#define SZ_8K				0x00002000UL
#define SZ_16K				0x00004000UL
#define SZ_32K				0x00008000UL
#define SZ_64K				0x00010000UL
#define SZ_128K				0x00020000UL
#define SZ_256K				0x00040000UL
#define SZ_512K				0x00080000UL

#define SZ_1M				0x00100000UL
#define SZ_2M				0x00200000UL
#define SZ_4M				0x00400000UL
#define SZ_8M				0x00800000UL
#define SZ_16M				0x01000000UL
#define SZ_32M				0x02000000UL
#define SZ_64M				0x04000000UL
#define SZ_128M				0x08000000UL
#define SZ_256M				0x10000000UL
#define SZ_512M				0x20000000UL

#define SZ_1G				0x40000000UL
#define SZ_2G				0x80000000UL

#define SZ_4G				_AC(0x100000000, ULL)
#define SZ_8G				_AC(0x200000000, ULL)
#define SZ_16G				_AC(0x400000000, ULL)
#define SZ_32G				_AC(0x800000000, ULL)

#define SZ_1T				_AC(0x10000000000, ULL)
#define SZ_64T				_AC(0x400000000000, ULL)

#endif /* __LINUX_SIZES_H__ */
