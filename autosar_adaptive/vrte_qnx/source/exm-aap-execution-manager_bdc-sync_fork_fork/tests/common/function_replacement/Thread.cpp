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

/// @file       Thread.cpp
/// @brief      Replacements for pthread_thread_t
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#include "Thread.hpp"
#include "FunctionReplacement.hpp"
#include <pthread.h>
#ifndef __linux__
#include <sys/neutrino.h>
#endif

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement pthread_create_data;
    std::atomic_bool replace_arg_with_nullptr_instead{false};
    int pthread_create(pthread_t* newthread, const pthread_attr_t* attr, void* (*start_routine)(void*), void* arg)
    {
        auto fn = pthread_create_data.GetFnNoDecrement<decltype(pthread_create)>("pthread_create", "GLIBC_2.2.5");
        if (pthread_create_data.Decrement())
        {
            if (replace_arg_with_nullptr_instead.load())
            {
                replace_arg_with_nullptr_instead.store(false);
                if (fn)
                {
                    return fn(newthread, attr, start_routine, nullptr);
                }
            }
            return -1;
        }
        if (fn)
        {
            return fn(newthread, attr, start_routine, arg);
        }
        return -1;
    }

    FunctionReplacement pthread_join_data;
    int pthread_join(pthread_t th, void** thread_return)
    {
        if (auto fn = pthread_join_data.GetFn<decltype(pthread_join)>("pthread_join"))
        {
            return fn(th, thread_return);
        }
        return -1;
    }

    FunctionReplacement pthread_cancel_data;
    int pthread_cancel(pthread_t th)
    {
        if (auto fn = pthread_cancel_data.GetFn<decltype(pthread_cancel)>("pthread_cancel"))
        {
            return fn(th);
        }
        return -1;
    }

    FunctionReplacement pthread_setname_np_data;
    int pthread_setname_np(pthread_t th, const char* name)
    {
        if (auto fn = pthread_setname_np_data.GetFn<decltype(pthread_setname_np)>("pthread_setname_np"))
        {
            return fn(th, name);
        }
        return -1;
    }

    FunctionReplacement pthread_attr_init_data;
    int pthread_attr_init(pthread_attr_t* attr)
    {
        if (auto fn = pthread_attr_init_data.GetFn<decltype(pthread_attr_init)>("pthread_attr_init", "GLIBC_2.2.5"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_attr_destroy_data;
    int pthread_attr_destroy(pthread_attr_t* attr)
    {
        if (auto fn = pthread_attr_destroy_data.GetFn<decltype(pthread_attr_destroy)>("pthread_attr_destroy", "GLIBC_2.2.5"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_attr_setschedparam_data;
    int pthread_attr_setschedparam(pthread_attr_t* attr, const struct sched_param* param)
    {
        if (auto fn = pthread_attr_setschedparam_data.GetFn<decltype(pthread_attr_setschedparam)>(
                    "pthread_attr_setschedparam", "GLIBC_2.2.5"))
        {
            return fn(attr, param);
        }
        return -1;
    }

    FunctionReplacement pthread_attr_setschedpolicy_data;
    int pthread_attr_setschedpolicy(pthread_attr_t* attr, int policy)
    {
        if (auto fn = pthread_attr_setschedpolicy_data.GetFn<decltype(pthread_attr_setschedpolicy)>(
                    "pthread_attr_setschedpolicy", "GLIBC_2.2.5"))
        {
            return fn(attr, policy);
        }
        return -1;
    }

    FunctionReplacement pthread_attr_setstacksize_data;
    int pthread_attr_setstacksize(pthread_attr_t* attr, size_t ssize)
    {
        if (auto fn = pthread_attr_setstacksize_data.GetFn<decltype(pthread_attr_setstacksize)>("pthread_attr_setstacksize", "GLIBC_2.2.5"))
        {
            return fn(attr, ssize);
        }
        return -1;
    }

    FunctionReplacement pthread_attr_setinheritsched_data;
    int pthread_attr_setinheritsched(pthread_attr_t* attr, int inheritsched)
    {
        if (auto fn = pthread_attr_setinheritsched_data.GetFn<decltype(pthread_attr_setinheritsched)>(
                    "pthread_attr_setinheritsched", "GLIBC_2.2.5"))
        {
            return fn(attr, inheritsched);
        }
        return -1;
    }

    FunctionReplacement ThreadCtl_r_data;
    int ThreadCtl_r(int cmd, void* data)
    {
        if (auto fn = ThreadCtl_r_data.GetFn<decltype(ThreadCtl_r)>("ThreadCtl_r"))
        {
            return fn(cmd, data);
        }
        return -1;
    }

    // FunctionReplacement pthread_getschedparam_data;  // Disabled because it does not work with QNX
    // int pthread_getschedparam(pthread_t th, int policy, const struct sched_param * param)
    // {
    //     if (auto fn = pthread_getschedparam_data.GetFn<decltype(pthread_getschedparam)>("pthread_getschedparam"))
    //     {
    //         return fn(th, policy, param);
    //     }
    //     return -1;
    // }
}

void FailThreadCreateIn(int callCount)
{
    replace_arg_with_nullptr_instead.store(false);
    pthread_create_data.FailsIn(callCount);
}
void ReplaceThreadCreateArgWithNullptrIn(int callCount)
{
    replace_arg_with_nullptr_instead.store(true);
    pthread_create_data.FailsIn(callCount);
}
void FailThreadJoinIn(int callCount)
{
    pthread_join_data.FailsIn(callCount);
}
void FailThreadCancelIn(int callCount)
{
    pthread_cancel_data.FailsIn(callCount);
}
void FailThreadSetNameNpIn(int callCount)
{
    pthread_setname_np_data.FailsIn(callCount);
}
void FailThreadAttrInitIn(int callCount)
{
    pthread_attr_init_data.FailsIn(callCount);
}
void FailThreadAttrDestroyIn(int callCount)
{
    pthread_attr_destroy_data.FailsIn(callCount);
}
void FailThreadSetSchedParam(int callCount)
{
    pthread_attr_setschedparam_data.FailsIn(callCount);
}
void FailThreadSetStackSize(int callCount)
{
    pthread_attr_setstacksize_data.FailsIn(callCount);
}
void FailThreadSetSchedPolicy(int callCount)
{
    pthread_attr_setschedpolicy_data.FailsIn(callCount);
}
void FailThreadSetInheritSched(int callCount)
{
    pthread_attr_setinheritsched_data.FailsIn(callCount);
}
void FailThreadCtl_rIn(int callCount)
{
    ThreadCtl_r_data.FailsIn(callCount);
}
// void FailThreadGetSchedParam(int callCount) { pthread_getschedparam_data.FailsIn(callCount); }   // Disabled because it does not work
// with QNX

} // namespace testing
} // namespace exm
