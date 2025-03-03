//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef BACKTRACE_H_INCLUDED
#define BACKTRACE_H_INCLUDED

#include <stdint.h>

#define MAX_BACKTRACE_ENTRIES 100U

/**
 * @brief size of the "call" command used by the processor. This must be substracked because
 *        the stack value points to the address after the call.
 */

#ifdef __x86_64__
#define CALL_SIZE 5
#else
#ifdef __aarch64__
#define CALL_SIZE 4
#else
#define CALL_SIZE 4 /* only a fallback */
#endif
#endif

/**
 * @brief type of a backtrace entry
 *
 */
typedef uintptr_t BacktraceEntry;

/**
 * @brief collect the addresses
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAdresses : number of addresses that can be hold
 * @return number of function entries used (<= numberOfAdresses)
 *
 */
uint32_t collectAddresses(BacktraceEntry addresses[], const uint32_t numberOfAdresses);

/**
 * @brief interpret addresses that were collected by "collectAdresses"
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAdresses : number of addresses that can be hold
 * @param traceBuffer : char array for the callstack ASCII buffer
 * @param traceBufferLen : len of "traceBuffer"
 *
 */
void interpretAddresses(const BacktraceEntry addresses[],
                        const uint32_t       numberOfAdresses,
                        char*                traceBuffer,
                        uint32_t             traceBufferLen);

#endif /* BACKTRACE_H_INCLUDED */
