#ifndef IOX_LOCKFREE_QUEUE_HPP
#define IOX_LOCKFREE_QUEUE_HPP

#include "iceoryx_utils/internal/concurrent/sofi.hpp"
#include "pipc/ReturnCode.hpp"

/** @brief Wrapper for IOX SoFi queue. */
template<typename T, size_t N>
class IoxSoFiQueue : private iox::concurrent::SoFi<T, N>
{
public:
    ReturnCode try_push(const T& v) noexcept
    {
        T tmp;
        auto ret = iox::concurrent::SoFi<T, N>::push(v, tmp);
        // SoFi returns false if we have an overflow,
        // doesn't matter for the wrapper
        static_cast<void>(ret);
        return ReturnCode::kOk;
    }

    ReturnCode try_pop(T& v) noexcept
    {
        auto ret = iox::concurrent::SoFi<T, N>::pop(v);
        if (ret)
        {
            return ReturnCode::kOk;
        }
        else
        {
            return ReturnCode::kQueueEmpty;
        }
    }
};

#endif // IOX_LOCKFREE_QUEUE_HPP
