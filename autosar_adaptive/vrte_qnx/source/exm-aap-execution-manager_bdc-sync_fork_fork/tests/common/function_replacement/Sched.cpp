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

/// @file       Sched.cpp
/// @brief      Replacements for scheduler functions
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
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
    int sched_setscheduler(pid_t thread_id, int policy, const struct sched_param* param)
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
    int sched_getparam(pid_t thread_id, struct sched_param* param)
    {
        if (auto fn = sched_getparam_data.GetFn<decltype(sched_getparam)>("sched_getparam"))
        {
            return fn(thread_id, param);
        }
        return -1;
    }
}

void SetInvalidScheduler(void)
{
    InvalidScheduler = -10;
}
void ClearScheduler(void)
{
    InvalidScheduler = 0;
}
void FailSetSchedulerIn(int callCount)
{
    sched_setscheduler_data.FailsIn(callCount);
}
void FailGetSchedulerIn(int callCount)
{
    sched_getscheduler_data.FailsIn(callCount);
}
void FailGetParamIn(int callCount)
{
    sched_getparam_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
