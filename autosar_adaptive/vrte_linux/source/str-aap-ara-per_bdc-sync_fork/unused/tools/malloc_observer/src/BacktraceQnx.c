/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      BacktraceQnx.h
/// @brief     own implementation of  backtrace API
/// @copyright Robert Bosch GmbH  2020
*/

#include "Backtrace.h"
#include "mallocDb.h"

#include <backtrace.h>
#include <dlfcn.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unwind.h>

/**
 * @brief size of the "call" command used by the processor. This must be substraced because
 *        the stack value points to the address after the call.
 */

#ifdef __x86_64__
    #define CALL_SIZE 5
#else
    #ifdef __aarch64__
        #define CALL_SIZE 4
    #else
        #warning "port me !!!"
        #define CALL_SIZE 4 /* only a fallback */
    #endif
#endif

/**
 * @brief struture to hold the callstack information
 *
 */
struct unwindStruct
{
    uintptr_t ptrs[MAX_BACKTRACE_ENTRIES + MAX_BACKTRACE_ENTRIES]; /**< memory to hold backtrace */
    uint32_t backtrace_active;                                     /**< current number of active backtrace entries */
};

/**
 * @brief callback for "_Unwind_Backtrace
 * @param context : context for use of "_Unwind_GetIP"
 * @param data : void pointer to "unwindStruct"
 * @return _URC_NO_REASON to go on with backtracing
 *
 */
static _Unwind_Reason_Code
callstackCallback(struct _Unwind_Context* context, void* data)
{
    struct unwindStruct* uwstruct = (struct unwindStruct*)data;
    if (uwstruct->backtrace_active < MAX_BACKTRACE_ENTRIES + MAX_BACKTRACE_ENTRIES)
    {
        uwstruct->ptrs[uwstruct->backtrace_active++] = (uintptr_t)_Unwind_GetIP(context);
    }
    return _URC_NO_REASON;
}

/**
 * @brief collect the addresses
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAddresses : number of addresses that can be hold
 * @return number of function entries used (<= numberOfAddresses)
 *
 */
uint32_t
collectAddresses(BacktraceEntry addresses[], const uint32_t numberOfAddresses)
{
    struct unwindStruct uwstruct;
    uint32_t i = 0;

    if ((NULL == addresses) || (numberOfAddresses < 1))
    {
        /* cannot create any backtrace */
        return 0;
    }

    uwstruct.backtrace_active = 0;
    _Unwind_Backtrace(callstackCallback, (void*)&uwstruct);
    if (uwstruct.backtrace_active > BACKTRACE_ELIMINATE_TOP_ENTRIES)
    {
        for (i = 0; i < uwstruct.backtrace_active; ++i)
        {
            addresses[i] = uwstruct.ptrs[i] - CALL_SIZE;
        }
        return uwstruct.backtrace_active;
    }
    else
    {
        return 0;
    }
}

/**
 * @brief interpret addresses that were collected by "collectAdresses"
 * @param adresses : array to hold adresses for the callstack
 * @param numberOfAddresses : number of addresses that can be hold
 * @param traceBuffer : char array for the callstack ASCII buffer
 * @param traceBufferLen : len of "traceBuffer"
 * @return TRUE means traceBuffer is valid
 */
int
interpretAddresses(const BacktraceEntry addresses[],
                   const uint32_t numberOfAddresses,
                   char* traceBuffer,
                   uint32_t traceBufferLen)
{
    uint32_t i;
    traceBuffer[0] = 0;
    for (i = 0; i < numberOfAddresses; ++i)
    {
        Dl_info dl_info;
        uint32_t len;
        /* try to get more information about this pointer */
        if (dladdr((void*)addresses[i], &dl_info))
        {
            len = (uint32_t)snprintf(traceBuffer,
                                     traceBufferLen,
                                     "addr:0x%lx file=%s(base=0x%lx):offset=0x%lx\n",
                                     addresses[i],
                                     dl_info.dli_fname,
                                     (BacktraceEntry)dl_info.dli_fbase,
                                     addresses[i] - (BacktraceEntry)dl_info.dli_fbase);
        }
        else
        {
            len = (uint32_t)snprintf(traceBuffer, traceBufferLen, "cannot interpret address 0x%lx\n", addresses[i]);
        }
        if (traceBufferLen <= len + 1) /* +1 because string ends with a zero */
        {
            /* place for further tracing is not available */
            break;
        }
        traceBuffer += len;
        traceBufferLen -= len;
    }
    return TRUE;
}
