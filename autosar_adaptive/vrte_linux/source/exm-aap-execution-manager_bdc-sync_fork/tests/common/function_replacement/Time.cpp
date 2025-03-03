//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Time.cpp
/// @brief      Replacements for time related functions
/// @copyright  Robert Bosch GmbH  2019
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
    int clock_gettime(clockid_t clock_id, struct timespec* tp)
    {
        if (auto fn = clock_gettime_data.GetFn<decltype(clock_gettime)>("clock_gettime"))
        {
            return fn(clock_id, tp);
        }
        return -1;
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
}

void FailGetTimeIn(int callCount) { clock_gettime_data.FailsIn(callCount); }
void FailNanosleepIn(int callCount) { nanosleep_data.FailsIn(callCount); }

} // namespace testing
} // namespace exm