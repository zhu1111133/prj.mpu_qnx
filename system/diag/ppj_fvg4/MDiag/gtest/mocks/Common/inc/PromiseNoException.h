#ifndef _PROMISE_NO_EXCEPTION_
#define _PROMISE_NO_EXCEPTION_  /*PRQA S 5003 ++*/

#include <cstdint>

#include "ara/core/future.h"
#include "ara/core/promise.h"

template<typename T>
bool getFutureResult(T& value, ara::core::Future<T>&& future, uint32_t duration) noexcept
{
    bool retVal{false};
    auto f_status = future.wait_for(std::chrono::milliseconds(duration));
    if (f_status != ara::core::future_status::kTimeout)
    {
        auto f_res = future.GetResult();
        if(f_res.HasValue())
        {
            value = f_res.Value();
            retVal = true;
        }
    }
    return retVal;
}

template<typename _Res>
class PromiseNoException
{
public:
    PromiseNoException()
    :m_promise()
    {
    };

    PromiseNoException(PromiseNoException&& rhs) noexcept
    {
        m_promise(std::move(rhs.m_promise));
    };

    PromiseNoException& operator=(PromiseNoException&& rhs) noexcept
    {
        m_promise = std::move(rhs.m_promise);
        return *this;
    };

    ~PromiseNoException() = default;
    PromiseNoException(const PromiseNoException&) = delete;
    PromiseNoException& operator=(const PromiseNoException&) = delete;

    void set_value(const _Res& _r) noexcept
    {
        try{
            m_promise.set_value(_r);
        }catch(...){
            // do nothing
        }
    };
    ara::core::Future<_Res> get_future()
    {
        return m_promise.get_future();
    };


private:
    ara::core::Promise<_Res> m_promise;
};


#endif // _PROMISE_NO_EXCEPTION_
