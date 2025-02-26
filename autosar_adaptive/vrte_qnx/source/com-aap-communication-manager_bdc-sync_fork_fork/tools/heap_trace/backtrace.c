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
/// @file      Backtrace.c
/// @brief     backtrace implementation for QNX and Linux
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================
*/

#define _GNU_SOURCE
#include <dlfcn.h>
#include "backtrace.h"
#include "ldpreload.h"

void
interpretAddresses(const BacktraceEntry addresses[],
                   const uint32_t numberOfAddresses,
                   FILE* f_output)
{
    uint32_t i;
    for (i = 0; i < numberOfAddresses; ++i)
    {
        Dl_info dl_info;
        /* try to get more information about this pointer */
        if (dladdr((void*)addresses[i], &dl_info))
        {
            // coverity[cert_err33_c_violation] error status checking is unnecessary
            fprintf(f_output,
                "addr:0x%lx file=%s (base=0x%lx):offset=0x%lx\n",
                addresses[i],
                dl_info.dli_fname,
                (BacktraceEntry)dl_info.dli_fbase,
                addresses[i] - (BacktraceEntry)dl_info.dli_fbase);
        }
        else
        {
            // coverity[cert_err33_c_violation] error status checking is unnecessary
            fprintf(f_output, "cannot interpret address 0x%lx\n", addresses[i]);
        }
    }
}
