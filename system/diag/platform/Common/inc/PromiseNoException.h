#ifndef PROMISE_NO_EXCEPTION
#define PROMISE_NO_EXCEPTION

#include <cstdint>

#include "ara/core/future.h"
#include "ara/core/promise.h"

template<typename T>
bool getFutureResult(T& value, ara::core::Future<T>&& future, uint32_t duration) /*PRQA S 4287 #RB_DEVIATION_PJ-W3_qacpp_4287*/ /*PRQA S 4678 #RB_DEVIATION_PJ-W3_qacpp_4678*/
{
    bool retVal{false};
    const auto f_status = future.wait_for(std::chrono::milliseconds(duration));
    if (f_status != ara::core::future_status::kTimeout)
    {
        const auto f_res = future.GetResult();
        if(f_res.HasValue())
        {
            value = f_res.Value();
            retVal = true;
        }
    }
    return retVal;
}

namespace Diag
{

template<typename _Res>
class PromiseNoException
{
public:
    PromiseNoException() = default;

    PromiseNoException(PromiseNoException&& rhs) noexcept
    : m_promise(std::move(rhs.m_promise))
    {
    };

    PromiseNoException& operator=(PromiseNoException&& rhs) & noexcept    /* PRQA S 4619 #RB_DEVIATION_PJ-W3_qacpp_4619 */
    {
        if (this != &rhs) {
            m_promise = std::move(rhs.m_promise);
        }
        return *this;
    };

    ~PromiseNoException() noexcept = default;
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

}   // end of namespace Diag
#endif // PROMISE_NO_EXCEPTION
