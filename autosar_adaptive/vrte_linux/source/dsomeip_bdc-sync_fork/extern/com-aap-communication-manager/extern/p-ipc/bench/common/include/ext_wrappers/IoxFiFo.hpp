#ifndef IOX_FIFO_HPP
#define IOX_FIFO_HPP

#include "iceoryx_utils/internal/concurrent/fifo.hpp"
#include "pipc/ReturnCode.hpp"

/** @brief Wrapper for IOX FIFO queue. */
template<typename T, size_t N>
class IoxFiFoQueue : private iox::concurrent::FiFo<T, N>
{
public:
    ReturnCode try_push(const T& v) noexcept
    {
        auto ret = iox::concurrent::FiFo<T, N>::push(v);
        if (ret)
            return ReturnCode::kOk;
        else
            return ReturnCode::kQueueFull;
    }

    ReturnCode try_pop(T& v) noexcept
    {
        auto ret = iox::concurrent::FiFo<T, N>::pop();
        if (ret.has_value())
        {
            v = ret.value();
            return ReturnCode::kOk;
        }
        else
        {
            return ReturnCode::kQueueEmpty;
        }
    }
};

#endif // IOX_FIFO_HPP
