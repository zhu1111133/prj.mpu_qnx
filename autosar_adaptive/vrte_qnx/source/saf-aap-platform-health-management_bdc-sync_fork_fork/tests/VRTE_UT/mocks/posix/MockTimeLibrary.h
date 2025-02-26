//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) 2020 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCKTIMELIBRARY_H_INCLUDED
#define MOCKTIMELIBRARY_H_INCLUDED

#include <time.h>

#define MOCKUNUSED(var) (void)(var)

static int mockReturnClockGetTime{0};
static time_t mockTimeSpecSec{0};
static long mockTimeSpecNanoSec{1};
int clock_gettime(clockid_t clock_id, struct timespec* tp)
{
    MOCKUNUSED(clock_id);
    tp->tv_sec = mockTimeSpecSec;
    tp->tv_nsec = mockTimeSpecNanoSec;
    return mockReturnClockGetTime;
}

static int mockClockGetResReturn;
static time_t mockClockGetResTimeSpecSec;
static long mockClockGetResTimeSpecNanoSec;
int clock_getres(clockid_t clock_id, struct timespec* res)
{
    MOCKUNUSED(clock_id);
    res->tv_sec = mockClockGetResTimeSpecSec;
    res->tv_nsec = mockClockGetResTimeSpecNanoSec;
    return mockClockGetResReturn;
}

static int mockClockNanoSleepReturn;
int clock_nanosleep(clockid_t clock_id, int flags, const struct timespec* req, struct timespec* rem)
{
    MOCKUNUSED(clock_id);
    MOCKUNUSED(flags);
    MOCKUNUSED(req);
    MOCKUNUSED(rem);
    return mockClockNanoSleepReturn;
}

#endif
