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
/// @file      backtrace_qnx.c
/// @brief     backtrace implementation for QNX
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================
*/

#include "backtrace.h"
#include "ldpreload.h"

#include <unwind.h>
#include <stdlib.h>

/**
 * @brief structure to hold the callstack information
 *
 */
struct unwindStruct
{
    uintptr_t ptrs[NUM_BACKTRACES];                  /**< memory to hold backtrace */
    uint32_t backtrace_active;                       /**< current number of active backtrace entries */
};

/**
 * @brief callback for "_Unwind_Backtrace
 * @param context : context for use of "_Unwind_GetIP"
 * @param data : void pointer to "unwindStruct"
 * @return _URC_NO_REASON to go on with backtracing
 *
 */
// coverity[autosar_cpp14_a2_10_4_violation] The identifier name is not used in same process
static _Unwind_Reason_Code callstackCallback(struct _Unwind_Context* context, void* data)
{
    struct unwindStruct* uwstruct = (struct unwindStruct*)data;
    if (uwstruct->backtrace_active < NUM_BACKTRACES)
    {
        uwstruct->ptrs[uwstruct->backtrace_active++] = (uintptr_t)_Unwind_GetIP(context);
    }
    return _URC_NO_REASON;
}

uint32_t generateBacktrace(BacktraceEntry addresses[], const uint32_t numberOfAddresses)
{
    struct unwindStruct uwstruct;

    if ((NULL == addresses) || (numberOfAddresses < 1))
    {
        /* cannot create any backtrace */
        return 0;
    }

    uwstruct.backtrace_active = 0;
    _Unwind_Backtrace(callstackCallback, (void*)&uwstruct);
    if (uwstruct.backtrace_active > 2)
    {
        uint32_t i = 0;
        for (i = 0; i < uwstruct.backtrace_active; ++i)
        {
            addresses[i] = uwstruct.ptrs[i] - CALL_SIZE(uwstruct.ptrs[i]);
        }
        return uwstruct.backtrace_active;
    }
    else
    {
        return 0;
    }
}
