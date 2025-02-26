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

#ifdef __x86_64__

/**
 * @brief This function tries to get the offset where the caller code is in memory.
 *        This is done with looking at the memory for "call" obcode.
 *        X64_64 only, ARM does not need a function like this.
 * @param address_value : adress of memory of the code
 * @return size to subtract to get correct address of call
 *
 */

int call_size_x86(BacktraceEntry address_value)
{
    if (address_value)
    {
        const unsigned char *address = (const unsigned char *)address_value;
        if (address[-5] == 0xe8)
        {
            /* long absolute call */
            return 5;
        }
        if (address[-6] == 0xff)
        {
            /* long relative call */
            return 6;
        }
        if (address[-3] == 0xff)
        {
            /* call based on register with 2 byte offset*/
            return 3;
        }
        if (address[-2] == 0xff)
        {
            /* call based on register with 1 byte offset*/
            return 2;
        }
        /* take 5 as default */
        return 5;
    }
    else
    {
        /* address is zero, do not change */
        return 0;
    }
}

#endif
