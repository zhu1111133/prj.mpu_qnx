/**
 * @file        sys_common.h
 * @brief       Provide common define
 * @details     Include macro define and so on
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef SYS_COMMON_H_
#define SYS_COMMON_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <compiler/compiler_types.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define likely(x) __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)

/**
 * Indirect stringification. Doing two levels allows the parameter to be a
 * macro itself.
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define __stringify_1(x...)  #x
#define __stringify(x...)    __stringify_1(x)

#define BIT(nr) (1ul << (nr))

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif

#define BIT_MASK(val, width) ((val) & (BIT(width) - 1))

#define ASSERT   1
#define DEASSERT 0
#define ENABLE   1
#define DISABLE  0
#define ENTRY    1
#define EXIT     0
#define SET      1
#define UNSET    0
#define CLEAR    0
#define TRUE     1
#define FALSE    0
#define LOCK     1
#define UNLOCK   0
#define PASS     0
#define FAIL     1
#define IDLE     0
#define BUSY     1
#define RESUME   0
#define SUSPEND  1
#define INITED   1
#define UNINIT   0

/**
 * is x a power of 2?
 */
#define is_power_of_2(x)       ((x) > 0 && (((x) & ((x) - 1)) == 0))

/**
 * out of range
 */
#define OUT_OF_RANGE    -1

/*
 * min()/max() macros that also do
 * strict type-checking.. See the
 * "unnecessary" pointer comparison.
 */
#define __min(t1, t2, min1, min2, x, y) ({		\
	t1 min1 = (x);					\
	t2 min2 = (y);					\
	(void) (&min1 == &min2);			\
	min1 < min2 ? min1 : min2; })

/**
 * min - return minimum of two values of the same or compatible types
 * @x: first value
 * @y: second value
 */
#define min(x, y)					\
	__min(typeof(x), typeof(y),			\
	      __UNIQUE_ID(min1_), __UNIQUE_ID(min2_),	\
	      x, y)

#define __max(t1, t2, max1, max2, x, y) ({		\
	t1 max1 = (x);					\
	t2 max2 = (y);					\
	(void) (&max1 == &max2);			\
	max1 > max2 ? max1 : max2; })

/**
 * max - return maximum of two values of the same or compatible types
 * @x: first value
 * @y: second value
 */
#define max(x, y)					\
	__max(typeof(x), typeof(y),			\
	      __UNIQUE_ID(max1_), __UNIQUE_ID(max2_),	\
	      x, y)

/**
 * max4 - return maximum of four values of the same or compatible types
 */
#define max4(a, b, c, d) max(max(a, b), max(c, d))

#define IS_ALIGNED(x, a)		(((x) & ((typeof(x))(a) - 1)) == 0)
#define TO_ALIGNED(x, a)		(((x) + (a - 1)) & a)

/**
 * rounded up to the next integer value that align y.
 */
#define ROUNDUP(x, y) ({                       \
		const typeof(y) __y = y;		       \
		(((x) + (__y - 1)) / __y) * __y;	   \
	})

/**
 * rounded up to the next integer value after div d.
 */
#define DIV_ROUNDUP(n, d) (((n) + (d) - 1) / (d))

/**
 * get absolute value
 */
#define ABS(x)		((x) < 0 ? (-x) : (x))

/**
 * set timeout times
 */
#define TIMEOUT_TIMES(x) (x)


/**
 * Determine the number of bits of the long data type
 */
#ifdef __aarch64__
#define BITS_PER_LONG 64
#define UL_LEN        64
#else
#define BITS_PER_LONG 32
#define UL_LEN        32
#endif

/**
 * Instruction/Memory Isolation Barrier
 */
#define ISB       asm volatile("isb sy" : : : "memory")
#define DSB       asm volatile("dsb sy" : : : "memory")
#define DMB       asm volatile("dmb sy" : : : "memory")
#define isb()     ISB
#define dsb()     DSB
#define dmb()     DMB

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * common struct, include id and str member variables
 */
struct id_string_pair {
	uint32_t id;
	const char *str;
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif  // SYS_COMMON_H_
