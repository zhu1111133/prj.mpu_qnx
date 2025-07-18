/**
 * @file        compiler-gcc.h
 * @brief       Provides gcc compiler attribute macro definitions
 * @details     Provides gcc compiler attribute macro definitions
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef COMPILER_GCC_H_
#define COMPILER_GCC_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define __UNIQUE_ID(prefix) __PASTE(__PASTE(__UNIQUE_ID_, prefix), __COUNTER__)

#define __inline__		inline
#define __inline 		inline
#define __always_inline	inline  __attribute__((always_inline))
#define  noinline		__attribute__((noinline))

#define __deprecated	__attribute__((deprecated))
#define __packed	__attribute__((packed))
#define __weak		__attribute__((weak))
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define __alias(symbol)	__attribute__((alias(#symbol)))
#define __noreturn	__attribute__((noreturn))

/*
 * From the GCC manual:
 *
 * Many functions have no effects except the return value and their
 * return value depends only on the parameters and/or global
 * variables.  Such a function can be subject to common subexpression
 * elimination and loop optimization just as an arithmetic operator
 * would be.
 * [...]
 */
#define __pure			__attribute__((pure))
#define __aligned(x)		__attribute__((aligned(x)))
#define __aligned_largest	__attribute__((aligned))
#define __attribute_const__	__attribute__((__const__))
#define __maybe_unused		__attribute__((unused))
#define __always_unused		__attribute__((unused))
#define __mode(x)		__attribute__((mode(x)))

#endif // COMPILER_GCC_H_
