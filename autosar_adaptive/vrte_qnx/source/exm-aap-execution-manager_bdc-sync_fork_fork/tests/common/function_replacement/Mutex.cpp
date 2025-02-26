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

/// @file       Mutex.cpp
/// @brief      Replacements for pthread_mutex_t
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#include "Mutex.hpp"
#include "FunctionReplacement.hpp"
#include <pthread.h>
#include <unistd.h>

namespace exm
{
namespace testing
{

/// For QNX replacing all the functions isn't as straightforward as it is on
/// Linux. That is because we use dlsym for calling the original functions if
/// the function isn't marked to be failing at that point in time. However dlsym
/// is quite problematic on QNX as it uses pthread mutexes itself to manage its
/// internal state. So we would end up with an endless recursion where we use
/// dlsym to lock up the mutex locking and unlocking functions and dlsym then
/// calls our own functions again. In order to break that endless recursion we
/// need to fake locking and unlocking while dlsym is calling us. The fake
/// locking needs to be the same for both locking and unlocking - either both
/// need to be fake or both need to be real. Therefore once one of the functions
/// is properly initialized, it still needs to be faked for the other one's
/// dlsym call.
///
///   first caller
///     |
///     |<-> Our Lock
///     |        |
///     |        |<-> dlsym("pthread_mutex_lock")
///     |        |            |
///     |        |            |<-> Our Lock [Fake]
///     |        |            |<-> Our Unlock [Fake]
///     |        |
///     |        |<-> pthread_mutex_lock
///     |
///    ...
///     |
///     |<-> Our Unlock
///              |
///              |<-> dlsym("pthread_mutex_unlock")
///              |            |
///              |            |<-> Our Lock [Fake]
///              |            |<-> Our Unlock [Fake]
///              |
///              |<-> pthread_mutex_unlock
///

extern "C"
{
    std::atomic_bool IsInDlsym{false};

    FunctionReplacement pthread_mutex_lock_data;
    std::atomic_bool pthread_mutex_lock_has_thread_to_fail_on{false};
    std::atomic<pthread_t> pthread_mutex_lock_thread_to_fail_on{{}};
    int pthread_mutex_lock(pthread_mutex_t* mutex)
    {
        if (IsInDlsym.load())
        {
            return 0;
        }

        if (!pthread_mutex_lock_data.IsCached())
        {
            IsInDlsym.store(true);
            pthread_mutex_lock_data.GetFn<decltype(pthread_mutex_lock)>("pthread_mutex_lock");
            IsInDlsym.store(false);
        }

        bool shouldDecrement = !pthread_mutex_lock_has_thread_to_fail_on.load()
                               || pthread_equal(pthread_mutex_lock_thread_to_fail_on.load(), pthread_self());
        if (shouldDecrement && pthread_mutex_lock_data.Decrement())
        {
            pthread_mutex_lock_has_thread_to_fail_on.store(false);
            return -1;
        }

        if (auto fn = pthread_mutex_lock_data.GetFnNoDecrement<decltype(pthread_mutex_lock)>("pthread_mutex_lock"))
        {
            return fn(mutex);
        }
        return -1;
    }

    FunctionReplacement pthread_mutex_unlock_data;
    std::atomic_bool pthread_mutex_unlock_has_thread_to_fail_on{false};
    std::atomic<pthread_t> pthread_mutex_unlock_thread_to_fail_on{{}};
    int pthread_mutex_unlock(pthread_mutex_t* mutex)
    {
        if (IsInDlsym.load())
        {
            return 0;
        }

        if (!pthread_mutex_unlock_data.IsCached())
        {
            IsInDlsym.store(true);
            pthread_mutex_unlock_data.GetFn<decltype(pthread_mutex_unlock)>("pthread_mutex_unlock");
            IsInDlsym.store(false);
        }

        bool shouldDecrement = !pthread_mutex_unlock_has_thread_to_fail_on.load()
                               || pthread_equal(pthread_mutex_unlock_thread_to_fail_on.load(), pthread_self());
        if (shouldDecrement && pthread_mutex_unlock_data.Decrement())
        {
            pthread_mutex_unlock_has_thread_to_fail_on.store(false);
            return -1;
        }

        if (auto fn = pthread_mutex_unlock_data.GetFnNoDecrement<decltype(pthread_mutex_unlock)>("pthread_mutex_unlock"))
        {
            return fn(mutex);
        }
        return -1;
    }

    FunctionReplacement pthread_mutex_init_data;
    int pthread_mutex_init(pthread_mutex_t* mutex, const pthread_mutexattr_t* mutexattr)
    {
        if (auto fn = pthread_mutex_init_data.GetFn<decltype(pthread_mutex_init)>("pthread_mutex_init"))
        {
            return fn(mutex, mutexattr);
        }
        return -1;
    }

    FunctionReplacement pthread_mutex_destroy_data;
    int pthread_mutex_destroy(pthread_mutex_t* mutex)
    {
        if (auto fn = pthread_mutex_destroy_data.GetFn<decltype(pthread_mutex_destroy)>("pthread_mutex_destroy"))
        {
            return fn(mutex);
        }
        return -1;
    }
    FunctionReplacement pthread_mutex_trylock_data;
    int pthread_mutex_trylock(pthread_mutex_t* mutex)
    {
        if (auto fn = pthread_mutex_trylock_data.GetFn<decltype(pthread_mutex_trylock)>("pthread_mutex_trylock"))
        {
            return fn(mutex);
        }
        return -1;
    }
    FunctionReplacement pthread_mutexattr_init_data;
    int pthread_mutexattr_init(pthread_mutexattr_t* attr)
    {
        if (auto fn = pthread_mutexattr_init_data.GetFn<decltype(pthread_mutexattr_init)>("pthread_mutexattr_init"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_mutexattr_settype_data;
    int pthread_mutexattr_settype(pthread_mutexattr_t* attr, int kind)
    {
        if (auto fn = pthread_mutexattr_settype_data.GetFn<decltype(pthread_mutexattr_settype)>("pthread_mutexattr_settype"))
        {
            return fn(attr, kind);
        }
        return -1;
    }

    FunctionReplacement pthread_mutexattr_destroy_data;
    int pthread_mutexattr_destroy(pthread_mutexattr_t* attr)
    {
        if (auto fn = pthread_mutexattr_destroy_data.GetFn<decltype(pthread_mutexattr_destroy)>("pthread_mutexattr_destroy"))
        {
            return fn(attr);
        }
        return -1;
    }
}

void FailLockingIn(int callCount)
{
    pthread_mutex_lock_data.FailsInAnyThread(callCount);
}
void FailLockingInThreadLocal(int callCount)
{
    pthread_mutex_lock_thread_to_fail_on.store(pthread_self());
    pthread_mutex_lock_has_thread_to_fail_on.store(true);
    pthread_mutex_lock_data.FailsIn(callCount);
}
void FailUnlockingIn(int callCount)
{
    pthread_mutex_unlock_data.FailsInAnyThread(callCount);
}
void FailUnlockingInThreadLocal(int callCount)
{
    pthread_mutex_unlock_thread_to_fail_on.store(pthread_self());
    pthread_mutex_unlock_has_thread_to_fail_on.store(true);
    pthread_mutex_unlock_data.FailsIn(callCount);
}
void FailMutexInitIn(int callCount)
{
    pthread_mutex_init_data.FailsInAnyThread(callCount);
}
void FailMutexDestroyIn(int callCount)
{
    pthread_mutex_destroy_data.FailsInAnyThread(callCount);
}
void FailMutexAttrInitIn(int callCount)
{
    pthread_mutexattr_init_data.FailsInAnyThread(callCount);
}
void FailMutexAttrSetTypeIn(int callCount)
{
    pthread_mutexattr_settype_data.FailsInAnyThread(callCount);
}
void FailMutexAttrDestroyIn(int callCount)
{
    pthread_mutexattr_destroy_data.FailsInAnyThread(callCount);
}
void FailTryLockIn(int callCount)
{
    pthread_mutex_trylock_data.FailsInAnyThread(callCount);
}

} // namespace testing
} // namespace exm
