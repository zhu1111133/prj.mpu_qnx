/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      BacktraceLinux.h
/// @brief     linux implementation of backtrace API
/// @copyright Robert Bosch GmbH  2020
*/

#define _GNU_SOURCE

#include "Backtrace.h"

#include <errno.h>
#include <execinfo.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * @brief size of the "call" command used by the processor. This must be substraced because
 *        the stack value points to the address after the call.
 *
 */
#ifdef __x86_64__
    #define CALL_SIZE 5
#else
    #warning "port me !!!"
    #define CALL_SIZE 4 /* only a fallback */
#endif

/**
 * @brief collect the addresses
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAdresses : number of addresses that can be hold
 * @return number of function entries used (<= numberOfAdresses)
 *
 */
uint32_t
collectAddresses(BacktraceEntry addresses[], const uint32_t numberOfAdresses)
{
    int i;
    int result = backtrace((void**)(addresses), (int)(numberOfAdresses));
    for (i = 0; i < result; ++i)
    {
        /* adjust addresses */
        addresses[i] -= CALL_SIZE;
    }
    return (uint32_t)result;
}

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
                   uint32_t traceBufferLen)
{
    int i;
    char** buf = backtrace_symbols((void* const*)(addresses), (int)(numberOfAdresses));
    traceBuffer[0] = 0;
    for (i = 0; i < numberOfAdresses; ++i)
    {
        strncat(traceBuffer, buf[i], traceBufferLen - 2), /* why -2 ? : 1 byte for "\n", 1 byte for zero termination byte */
            strcat(traceBuffer, "\n");
        free(buf[i]);
    }
    return TRUE;
}
