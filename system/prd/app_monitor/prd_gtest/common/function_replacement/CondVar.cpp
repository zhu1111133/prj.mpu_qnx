#include <pthread.h>
#include <sys/types.h>
#include "CondVar.hpp"
#include "FunctionReplacement.hpp"

namespace prd
{
namespace testing
{

extern "C"
{
    FunctionReplacement pthread_condattr_init_data;
    int pthread_condattr_init(pthread_condattr_t* attr)
    {
        if (auto fn = pthread_condattr_init_data.GetFn<decltype(pthread_condattr_init)>(
                "pthread_condattr_init"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_condattr_deinit_data;
    int pthread_condattr_destroy(pthread_condattr_t* attr)
    {
        if (auto fn = pthread_condattr_deinit_data.GetFn<decltype(pthread_condattr_destroy)>(
                "pthread_condattr_destroy"))
        {
            return fn(attr);
        }
        return -1;
    }

    FunctionReplacement pthread_condattr_setclock_data;
    int pthread_condattr_setclock(pthread_condattr_t* attr, clockid_t clock_id)
    {
        if (auto fn = pthread_condattr_setclock_data.GetFn<decltype(pthread_condattr_setclock)>(
                "pthread_condattr_setclock"))
        {
            return fn(attr, clock_id);
        }
        return -1;
    }

    FunctionReplacement pthread_condattr_setpshared_data;
    int pthread_condattr_setpshared(pthread_condattr_t* attr, int pshared)
    {
        if (auto fn = pthread_condattr_setpshared_data.GetFn<decltype(pthread_condattr_setpshared)>(
                "pthread_condattr_setpshared"))
        {
            return fn(attr, pshared);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_init_data;
    int pthread_cond_init(pthread_cond_t* cond, const pthread_condattr_t* cond_attr)
    {
        if (auto fn = pthread_cond_init_data.GetFn<decltype(pthread_cond_init)>(
                "pthread_cond_init", "GLIBC_2.3.2"))
        {
            return fn(cond, cond_attr);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_broadcast_data;
    int pthread_cond_broadcast(pthread_cond_t* cond)
    {
        if (auto fn = pthread_cond_broadcast_data.GetFn<decltype(pthread_cond_broadcast)>(
                "pthread_cond_broadcast", "GLIBC_2.3.2"))
        {
            return fn(cond);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_signal_data;
    int pthread_cond_signal(pthread_cond_t* cond)
    {
        if (auto fn = pthread_cond_signal_data.GetFn<decltype(pthread_cond_signal)>(
                "pthread_cond_signal", "GLIBC_2.3.2"))
        {
            return fn(cond);
        }
        return -1;
    }

    FunctionReplacement pthread_cond_timedwait_data;
    std::atomic<int32_t> pthread_cond_timedwait_ret_val{ -1 };
    int pthread_cond_timedwait(
        pthread_cond_t* cond, pthread_mutex_t* mutex, const struct timespec* abstime)
    {
        if (auto fn = pthread_cond_timedwait_data.GetFn<decltype(pthread_cond_timedwait)>(
                "pthread_cond_timedwait", "GLIBC_2.3.2"))
        {
            return fn(cond, mutex, abstime);
        }
        return pthread_cond_timedwait_ret_val.load();
    }

    FunctionReplacement pthread_cond_wait_data;
    int pthread_cond_wait_data_return_value;
    int pthread_cond_wait(
        pthread_cond_t* cond, pthread_mutex_t* mutex)
    {
        if (auto fn = pthread_cond_wait_data.GetFn<decltype(pthread_cond_wait)>(
                "pthread_cond_wait", "GLIBC_2.3.2"))
        {
            return fn(cond, mutex);
        }
        return pthread_cond_wait_data_return_value;
    }
    
}

void FailCondAttrInitIn(int callCount) { pthread_condattr_init_data.FailsIn(callCount); }
void FailCondAttrDeInitIn(int callCount) { pthread_condattr_deinit_data.FailsIn(callCount); }
void FailCondAttrSetClockIn(int callCount) { pthread_condattr_setclock_data.FailsIn(callCount); }
void FailCondAttrSetPSharedIn(int callCount)
{
    pthread_condattr_setpshared_data.FailsIn(callCount);
}
void FailCondInitIn(int callCount) { pthread_cond_init_data.FailsIn(callCount); }
void FailCondBroadcastIn(int callCount) { pthread_cond_broadcast_data.FailsIn(callCount); }
void FailCondSignalIn(int callCount) { pthread_cond_signal_data.FailsIn(callCount); }
void FailCondTimedWaitIn(int callCount, int32_t returnValue)
{
    pthread_cond_timedwait_ret_val.store(returnValue);
    pthread_cond_timedwait_data.FailsIn(callCount);
}
void FailCondWaitIn(int callCount, int return_value) 
{ 
    pthread_cond_wait_data.FailsIn(callCount);
    pthread_cond_wait_data_return_value = return_value;
}

} // namespace testing
} // namespace prd
