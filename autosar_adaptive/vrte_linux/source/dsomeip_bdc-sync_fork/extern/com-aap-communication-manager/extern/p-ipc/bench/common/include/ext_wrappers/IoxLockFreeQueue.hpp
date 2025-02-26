#ifndef IOX_LOCKFREE_QUEUE_HPP
#define IOX_LOCKFREE_QUEUE_HPP

#include "iceoryx_utils/concurrent/lockfree_queue.hpp"
#include "pipc/ReturnCode.hpp"

/** @brief Wrapper for IOX lockfree queue. */
template<typename T, size_t N>
class IoxLockFreeQueue : private iox::concurrent::LockFreeQueue<T, N>
{
public:
    ReturnCode try_push(const T& v) noexcept
    {
        auto ret = iox::concurrent::LockFreeQueue<T, N>::tryPush(v);
        if (ret)
        {
            return ReturnCode::kOk;
        }
        else
        {
            return ReturnCode::kQueueFull;
        }
    }

    ReturnCode try_pop(T& v) noexcept
    {
        auto ret = iox::concurrent::LockFreeQueue<T, N>::pop();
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

#endif // IOX_LOCKFREE_QUEUE_HPP
