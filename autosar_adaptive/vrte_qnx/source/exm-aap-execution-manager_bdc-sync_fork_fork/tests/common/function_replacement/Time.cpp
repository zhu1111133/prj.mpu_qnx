//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file       Time.cpp
/// @brief      Replacements for time related functions
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#include "Time.hpp"
#include "FunctionReplacement.hpp"
#include <time.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement clock_gettime_data;
    int clock_gettimeRet = -1;
    struct timespec changeTp={};
    int clock_gettime(clockid_t clock_id, struct timespec* tp)
    {
        if (auto fn = clock_gettime_data.GetFn<decltype(clock_gettime)>("clock_gettime"))
        {
            return fn(clock_id, tp);
        }
        *tp = changeTp;
        return clock_gettimeRet;
    }

    FunctionReplacement nanosleep_data;
    int nanosleep(const struct timespec* requested_time, struct timespec* remaining)
    {
        if (auto fn = nanosleep_data.GetFn<decltype(nanosleep)>("nanosleep"))
        {
            return fn(requested_time, remaining);
        }
        return -1;
    }

    FunctionReplacement clock_nanosleep_data;
    int clock_nanosleep(clockid_t clock_id, int flags, const struct timespec* requested_time, struct timespec* remaining)
    {
        if (auto fn = clock_nanosleep_data.GetFn<decltype(clock_nanosleep)>("clock_nanosleep"))
        {
            return fn(clock_id, flags, requested_time, remaining);
        }
        return -1;
    }
}

void FailGetTimeIn(int callCount)
{
    clock_gettime_data.FailsIn(callCount);
    clock_gettimeRet = -1;
}
void ChangeGetTimeIn(int callCount, int ret, long sec, long nsec)
{
    clock_gettime_data.FailsIn(callCount);
    clock_gettimeRet = ret;
    changeTp.tv_sec = sec;
    changeTp.tv_nsec = nsec;
}

void FailNanosleepIn(int callCount)
{
    nanosleep_data.FailsIn(callCount);
}
void FailClockNanosleepIn(int callCount)
{
    clock_nanosleep_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm