/**
 * @file        compiler_types.h
 * @brief       Provide common define
 * @details     Include macro define and so on
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef COMPILER_TYPES_H_
#define COMPILER_TYPES_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <compiler/compiler-gcc.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/* Indirect macros required for expanded argument pasting, eg. __LINE__. */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define ___PASTE(a, b) a##b
#define __PASTE(a, b) ___PASTE(a, b)

#endif // COMPILER_TYPES_H_
