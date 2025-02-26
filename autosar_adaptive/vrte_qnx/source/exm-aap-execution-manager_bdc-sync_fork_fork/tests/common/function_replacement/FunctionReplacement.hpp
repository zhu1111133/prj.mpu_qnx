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

/// @file       FunctionReplacement.hpp
/// @brief      Helper for replacing already existing functions.
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_FUNCTIONREPLACEMENT_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_FUNCTIONREPLACEMENT_HPP_INCLUDED

#include <atomic>
#include <climits>
#include <dlfcn.h>
#include <pthread.h>

namespace exm
{
namespace testing
{

class FunctionReplacement
{
    /// A count of the number of times the function can be called before it fails
    std::atomic_int m_failIn{0};
    /// The function to be called
    std::atomic<void*> m_cachedFn{nullptr};
    /// The thread ID that must match the current thread ID when counting down to failure (if the corresponding boolean is true)
    std::atomic<pthread_t> m_failureId{};
    /// Because pthread_t is opaque and there is no guarantee it will be a number, a separate bool must be used to track the logic
    std::atomic_bool m_mustMatchThreadId{true};

public:
    bool IsCached()
    {
        return m_cachedFn.load(std::memory_order_relaxed);
    }

    void FailsIn(int callCount)
    {
        m_failIn.store(callCount, std::memory_order_relaxed);
        m_failureId.store(pthread_self());
        m_mustMatchThreadId.store(true);
    }

    void FailsInAnyThread(int callCount)
    {
        m_failIn.store(callCount, std::memory_order_relaxed);
        m_mustMatchThreadId.store(false);
    }

    bool Decrement()
    {
        int oldValue = m_failIn.load(std::memory_order_relaxed);
        pthread_t thisId = pthread_self();

        if ((false == m_mustMatchThreadId.load(std::memory_order_relaxed)) || (m_mustMatchThreadId.load(std::memory_order_relaxed) && pthread_equal(m_failureId, thisId)))
        {
            while (oldValue > 0)
            {
                if (m_failIn.compare_exchange_strong(oldValue, oldValue - 1, std::memory_order_relaxed))
                {
                    if (oldValue == 1)
                    {
                        return true;
                    }
                    break;
                }
            }
        }
        return false;
    }

    template <typename T>
    T* GetFnNoDecrement(const char* name)
    {
        void* fn = m_cachedFn.load(std::memory_order_relaxed);
        if (nullptr == fn)
        {
            fn = dlsym(RTLD_NEXT, name);
            m_cachedFn.store(fn, std::memory_order_relaxed);
        }

        return reinterpret_cast<T*>(fn);
    }

    template <typename T>
    T* GetFnNoDecrement(const char* name, const char* version)
    {
        void* fn = m_cachedFn.load(std::memory_order_relaxed);
        if (nullptr == fn)
        {
#ifdef __QNX__
            // dlvsym is not a thing on QNX, but it does not seem like we need
            // it anyway.
            (void)version;
            fn = dlsym(RTLD_NEXT, name);
#else
            fn = dlvsym(RTLD_NEXT, name, version);
#endif
            m_cachedFn.store(fn, std::memory_order_relaxed);
        }

        return reinterpret_cast<T*>(fn);
    }

    template <typename T>
    T* GetFn(const char* name)
    {
        if (Decrement())
        {
            return nullptr;
        }
        return GetFnNoDecrement<T>(name);
    }

    template <typename T>
    T* GetFn(const char* name, const char* version)
    {
        if (Decrement())
        {
            return nullptr;
        }
        return GetFnNoDecrement<T>(name, version);
    }
};

} // namespace testing
} // namespace exm
#endif
