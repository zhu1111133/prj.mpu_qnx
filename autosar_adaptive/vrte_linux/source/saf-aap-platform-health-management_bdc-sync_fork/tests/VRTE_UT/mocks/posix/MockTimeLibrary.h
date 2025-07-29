//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKTIMELIBRARY_H_INCLUDED
#define MOCKTIMELIBRARY_H_INCLUDED

#include <time.h>

#define MOCKUNUSED(var) (void)(var)

static int mockReturnClockGetTime;
static time_t mockTimeSpecSec;
static long mockTimeSpecNanoSec;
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

#endif
