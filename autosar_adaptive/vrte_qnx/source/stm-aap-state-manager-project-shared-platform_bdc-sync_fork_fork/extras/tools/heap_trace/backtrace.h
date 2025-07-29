/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Backtrace.h
/// @brief     backtrace interface
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================
*/

#ifndef BACKTRACE_H_INCLUDED
#define BACKTRACE_H_INCLUDED

#include <stdint.h>
#include <stdio.h>

/**
 * @brief size of the "call" command used by the processor. This must be subtraced because
 *        the stack value points to the address after the call.
 */

/**
 * @brief type of a backtrace entry
 *
 */
typedef uintptr_t BacktraceEntry;

#ifdef __x86_64__
extern int call_size_x86(BacktraceEntry address_value);
#define CALL_SIZE(x) call_size_x86(x)
#else
#ifdef __aarch64__
#define CALL_SIZE(x) 4
#else
#warning "port me !!!"
#define CALL_SIZE 4 /* only a fallback */
#endif
#endif

/**
 * @brief generate backtrace
 * @param addresses : array to hold adresses for the callstack
 * @param numberOfAddresses : number of addresses that can be held
 * @return number of function entries used (<= numberOfAddresses)
 *
 */
uint32_t generateBacktrace(BacktraceEntry addresses[], const uint32_t numberOfAdresses);

/**
 * @brief interpret addresses that were collected by "generateBacktrace"
 * @param addresses : array to hold adresses for the callstack
 * @param numberOfAddresses : number of addresses that can be held
 * @param traceBuffer : char array for the callstack ASCII buffer
 * @param traceBufferLen : len of "traceBuffer"
 *
 */
void interpretAddresses(const BacktraceEntry addresses[], const uint32_t numberOfAddresses, FILE* f_output);

#endif /* BACKTRACE_H_INCLUDED */
