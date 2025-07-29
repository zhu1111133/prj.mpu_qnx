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
/// @file      backtrace_linux.c
/// @brief     backtrace implementation for Linux
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================
*/

#define _GNU_SOURCE

#include "backtrace.h"
#include "ldpreload.h"

#include <execinfo.h>

uint32_t generateBacktrace(BacktraceEntry addresses[], const uint32_t numberOfAddresses)
{
    int i;
    int result = backtrace((void**)(addresses), (int)(numberOfAddresses));
    for (i = 0; i < result; ++i)
    {
        /* adjust addresses */
        addresses[i] -= CALL_SIZE(addresses[i]);
    }
    return (uint32_t)result;
}

