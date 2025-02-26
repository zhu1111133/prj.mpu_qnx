/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#define _GNU_SOURCE

#include "backtrace.h"
#include <stdlib.h>
#include <execinfo.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

/* eliminate at least this top number of entries, this is used by the backtrace calculation itself */

#define BACKTRACE_ELIMINATE_TOP_ENTRIES 3

/**
 * @brief collect the addresses
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAdresses : number of addresses that can be hold
 * @return number of function entries used (<= numberOfAdresses)
 *
 */
uint32_t collectAddresses(BacktraceEntry addresses[], const uint32_t numberOfAdresses)
{
    int i;
    int result = backtrace((void**)(addresses), (int)(numberOfAdresses));
    if (result <= BACKTRACE_ELIMINATE_TOP_ENTRIES)
    {
        return 0U;
    }
    for(i=BACKTRACE_ELIMINATE_TOP_ENTRIES; i < result; ++i)
    {
        /* adjust addresses */
        addresses[i-BACKTRACE_ELIMINATE_TOP_ENTRIES] = addresses[i] - CALL_SIZE;
    }
    return ((uint32_t)result) - BACKTRACE_ELIMINATE_TOP_ENTRIES;
}

/**
 * @brief interpret addresses that were collected by "collectAdresses"
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAdresses : number of addresses that can be hold
 * @param traceBuffer : char array for the callstack ASCII buffer
 * @param traceBufferLen : len of "traceBuffer"
 *
 */
void interpretAddresses(const BacktraceEntry addresses[], const uint32_t numberOfAdresses,
                                   char* traceBuffer, uint32_t traceBufferLen)
{
    uint32_t i;
    char **buf = backtrace_symbols((void* const*)(addresses), (int)(numberOfAdresses));
    traceBuffer[0] = 0;
    for(i=0U; i < numberOfAdresses; ++i)
    {
        strncat(traceBuffer, buf[i], traceBufferLen-2), /* why -2 ? : 1 byte for "\n", 1 byte for zero termination byte */
        strcat(traceBuffer, "\n");
    }
    free(buf);
}
