//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Backtrace.h
/// @brief     interface for backtrace API, must be linked with "-lbacktrace"
/// @copyright Robert Bosch GmbH  2020

#ifndef BACKTRACE_H
#define BACKTRACE_H

#include <stdint.h>

#ifndef TRUE
    #define TRUE (0 == 0)
#endif

#ifndef FALSE
    #define FALSE (0 != 0)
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
uint32_t
collectAddresses(BacktraceEntry addresses[], const uint32_t numberOfAdresses);

/**
 * @brief interpret addresses that were collected by "collectAdresses"
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAdresses : number of addresses that can be hold
 * @param traceBuffer : char array for the callstack ASCII buffer
 * @param traceBufferLen : len of "traceBuffer"
 * @return TRUE means traceBuffer is valid
 *
 */
int
interpretAddresses(const BacktraceEntry addresses[],
                   const uint32_t numberOfAdresses,
                   char* traceBuffer,
                   uint32_t traceBufferLen);

#endif /* BACKTRACE_H */
