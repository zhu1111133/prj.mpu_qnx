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

/// @file       CondVar.cpp
/// @brief      Replacements for pthread_cond*
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#include "CondVar.hpp"
#include "FunctionReplacement.hpp"
#include <pthread.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement pthread_condattr_init_data;
    int pthread_condattr_init(pthread_condattr_t* attr)
    {
        if (auto fn = pthread_condattr_init_data.GetFn<decltype(pthread_condattr_init)>("pthread_condattr_init"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_condattr_destroy_data;
    int pthread_condattr_destroy(pthread_condattr_t* attr)
    {
        if (auto fn = pthread_condattr_destroy_data.GetFn<decltype(pthread_condattr_destroy)>("pthread_condattr_destroy"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_condattr_setclock_data;
    int pthread_condattr_setclock(pthread_condattr_t* attr, clockid_t clock_id)
    {
        if (auto fn = pthread_condattr_setclock_data.GetFn<decltype(pthread_condattr_setclock)>("pthread_condattr_setclock"))
        {
            return fn(attr, clock_id);
        }
        return -1;
    }

    FunctionReplacement pthread_condattr_setpshared_data;
    int pthread_condattr_setpshared(pthread_condattr_t* attr, int pshared)
    {
        if (auto fn = pthread_condattr_setpshared_data.GetFn<decltype(pthread_condattr_setpshared)>("pthread_condattr_setpshared"))
        {
            return fn(attr, pshared);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_init_data;
    int pthread_cond_init(pthread_cond_t* cond, const pthread_condattr_t* cond_attr)
    {
        if (auto fn = pthread_cond_init_data.GetFn<decltype(pthread_cond_init)>("pthread_cond_init", "GLIBC_2.3.2"))
        {
            return fn(cond, cond_attr);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_destroy_data;
    int pthread_cond_destroy(pthread_cond_t* cond)
    {
        if (auto fn = pthread_cond_destroy_data.GetFn<decltype(pthread_cond_destroy)>("pthread_cond_destroy", "GLIBC_2.3.2"))
        {
            return fn(cond);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_broadcast_data;
    int pthread_cond_broadcast(pthread_cond_t* cond)
    {
        if (auto fn = pthread_cond_broadcast_data.GetFn<decltype(pthread_cond_broadcast)>("pthread_cond_broadcast", "GLIBC_2.3.2"))
        {
            return fn(cond);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_signal_data;
    int pthread_cond_signal(pthread_cond_t* cond)
    {
        if (auto fn = pthread_cond_signal_data.GetFn<decltype(pthread_cond_signal)>("pthread_cond_signal", "GLIBC_2.3.2"))
        {
            return fn(cond);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_timedwait_data;
    int pthread_cond_timedwait(pthread_cond_t* cond, pthread_mutex_t* mutex, const struct timespec* abstime)
    {
        if (auto fn = pthread_cond_timedwait_data.GetFn<decltype(pthread_cond_timedwait)>("pthread_cond_timedwait", "GLIBC_2.3.2"))
        {
            return fn(cond, mutex, abstime);
        }
        return -1;
    }
}

void FailCondAttrInitIn(int callCount)
{
    pthread_condattr_init_data.FailsIn(callCount);
}
void FailCondAttrDestroyIn(int callCount)
{
    pthread_condattr_destroy_data.FailsIn(callCount);
}
void FailCondAttrSetClockIn(int callCount)
{
    pthread_condattr_setclock_data.FailsIn(callCount);
}
void FailCondAttrSetPSharedIn(int callCount)
{
    pthread_condattr_setpshared_data.FailsIn(callCount);
}
void FailCondInitIn(int callCount)
{
    pthread_cond_init_data.FailsIn(callCount);
}
void FailCondDestroyIn(int callCount)
{
    pthread_cond_destroy_data.FailsIn(callCount);
}
void FailCondBroadcastIn(int callCount)
{
    pthread_cond_broadcast_data.FailsInAnyThread(callCount);
}
void FailCondSignalIn(int callCount)
{
    pthread_cond_signal_data.FailsIn(callCount);
}
void FailCondTimedWaitIn(int callCount)
{
    pthread_cond_timedwait_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
