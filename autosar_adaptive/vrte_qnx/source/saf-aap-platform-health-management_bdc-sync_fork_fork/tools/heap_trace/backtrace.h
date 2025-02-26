//==================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------
// Copyright (c) 2023-2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==================================================================================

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
#    define CALL_SIZE(x) call_size_x86(x)
#else
#    ifdef __aarch64__
#        define CALL_SIZE(x) 4
#    else
#        warning "port me !!!"
#        define CALL_SIZE 4 /* only a fallback */
#    endif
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

#endif
