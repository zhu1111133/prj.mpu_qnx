#ifndef COMMON_FUNCTION_REPLACEMENT_FUNCTIONREPLACEMENT_HPP_
#define COMMON_FUNCTION_REPLACEMENT_FUNCTIONREPLACEMENT_HPP_
#include <iostream>
#include <atomic>
#include <dlfcn.h>

namespace stm
{
namespace testing
{

class FunctionReplacement
{
    std::atomic_int failIn{ 0 };
    std::atomic<void*> cachedFn{ nullptr };

public:
    bool IsCached() { return cachedFn.load(std::memory_order_relaxed); }

    void FailsIn(int callCount) { failIn.store(callCount, std::memory_order_relaxed); }

    bool Decrement()
    {
        int oldValue = failIn.load(std::memory_order_relaxed);
        
        while (oldValue > 0)
        {
            if (failIn.compare_exchange_strong(oldValue, oldValue - 1, std::memory_order_relaxed))
            {
                if (oldValue == 1)
                {
                    return true;
                }
                break;
            }
        }
        return false;
    }

    template <typename T>
    T* GetFnNoDecrement(const char* name)
    {
        void* fn = cachedFn.load(std::memory_order_relaxed);
        if (nullptr == fn)
        {
            fn = dlsym(RTLD_NEXT, name);
            cachedFn.store(fn, std::memory_order_relaxed);
        }

        return reinterpret_cast<T*>(fn);
    }

    template <typename T>
    T* GetFnNoDecrement(const char* name, const char* version)
    {
        void* fn = cachedFn.load(std::memory_order_relaxed);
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
            cachedFn.store(fn, std::memory_order_relaxed);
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
} // namespace stm
#endif
