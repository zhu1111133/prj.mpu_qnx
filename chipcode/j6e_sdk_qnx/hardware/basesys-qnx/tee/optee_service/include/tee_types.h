#ifndef _TEE_TYPES_H
#define _TEE_TYPES_H

/* typedef signed char s8; */
/* typedef unsigned char u8; */

/* typedef signed short s16; */
/* typedef unsigned short u16; */

/* typedef signed int s32; */
/* typedef unsigned int u32; */

/* typedef signed long long s64; */
/* typedef unsigned long long u64; */

/* typedef unsigned char		u_char; */
/* typedef unsigned short		u_short; */
/* typedef unsigned int		u_int; */
/* typedef unsigned long		u_long; */

/* sysv */
typedef unsigned char		unchar;
/* typedef unsigned short		ushort; */
/* typedef unsigned int		uint; */
/* typedef unsigned long		ulong; */

/* typedef signed char s8; */
/* typedef unsigned char u8; */

/* typedef signed short s16; */
/* typedef unsigned short u16; */

/* typedef signed int s32; */
/* typedef unsigned int u32; */

/* typedef signed long long s64; */
/* typedef unsigned long long u64; */

typedef __signed__ char __s8;
typedef unsigned char __u8;

typedef __signed__ short __s16;
/* typedef unsigned short __u16; */

typedef __signed__ int __s32;
/* typedef unsigned int __u32; */
#ifdef __GNUC__
/* __extension__ typedef __signed__ long long __s64; */
/* __extension__ typedef unsigned long long __u64; */
#else
//typedef __signed__ long long __s64;
//typedef unsigned long long __u64;
#endif

/* typedef u64 phys_addr_t; */

#ifndef true
#define true 1
#endif

#ifndef false
#define false 0
#endif

//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
/* #undef BITS_PER_BYTE */
/* #define BITS_PER_BYTE		8 */
/* #define __KERNEL_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d)) */
/* #define DIV_ROUND_UP __KERNEL_DIV_ROUND_UP */
#define BITS_PER_TYPE(type) (sizeof(type) * BITS_PER_BYTE)
#define BITS_TO_LONGS(nr)	DIV_ROUND_UP(nr, BITS_PER_TYPE(long))

#define DECLARE_BITMAP(name, bits) \
	unsigned long name[BITS_TO_LONGS(bits)]

#define BIT(nr)             (1UL << (nr))

#endif /*_TEE_TYPES_H*/
