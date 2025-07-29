//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Sched.cpp
/// @brief      Replacements for scheduler functions
/// @copyright  Robert Bosch GmbH  2019
/// @author     Yohan Pistor

#include "Sched.hpp"
#include "FunctionReplacement.hpp"
#include <sched.h>

namespace exm
{
namespace testing
{

extern "C"
{

    int InvalidScheduler = 0;

    FunctionReplacement sched_setscheduler_data;
    int sched_setscheduler(pid_t thread_id, int policy, const struct sched_param *param)
    {
        if (auto fn = sched_setscheduler_data.GetFn<decltype(sched_setscheduler)>("sched_setscheduler"))
        {
            return fn(thread_id, policy, param);
        }
        return -1;
    }
    
    FunctionReplacement sched_getscheduler_data;
    int sched_getscheduler(pid_t thread_id)
    {
        if (auto fn = sched_getscheduler_data.GetFn<decltype(sched_getscheduler)>("sched_getscheduler"))
        {
            
            if (InvalidScheduler != 0)
            {
                return InvalidScheduler;
            }
            else
            {
                return fn(thread_id);
        }
            }
        return -1;
    }

    FunctionReplacement sched_getparam_data;
    int sched_getparam(pid_t thread_id, struct sched_param *param)
    {
        if (auto fn = sched_getparam_data.GetFn<decltype(sched_getparam)>("sched_getparam"))
        {
            return fn(thread_id, param);
        }
        return -1;
    }
}

void SetInvalidScheduler (void) { InvalidScheduler = -10; }
void ClearScheduler(void) { InvalidScheduler = 0; }
void FailSetSchedulerIn(int callCount) { sched_setscheduler_data.FailsIn(callCount); }
void FailGetSchedulerIn(int callCount) { sched_getscheduler_data.FailsIn(callCount); }
void FailGetParamIn(int callCount) { sched_getparam_data.FailsIn(callCount); }

} // namespace testing
} // namespace exm
