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

#define _GNU_SOURCE

#include <execinfo.h>

#include "backtrace.h"
#include "ldpreload.h"

uint32_t generateBacktrace(BacktraceEntry addresses[], const uint32_t numberOfAddresses)
{
    int i;
    int result = backtrace((void**)(addresses), (int)(numberOfAddresses));
    for (i = 0; i < result; ++i)
    {
        /* adjust addresses */
        addresses[i] -= (unsigned long)CALL_SIZE(addresses[i]);
    }
    return (uint32_t)result;
}
