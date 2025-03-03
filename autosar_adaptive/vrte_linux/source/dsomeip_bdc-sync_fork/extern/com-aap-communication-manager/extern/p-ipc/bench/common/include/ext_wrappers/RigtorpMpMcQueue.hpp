#ifndef ETL_BLOCKING_MPMC_QUEUE_HPP
#define ETL_BLOCKING_MPMC_QUEUE_HPP

#include "pipc/ReturnCode.hpp"
#include "rigtorp/MPMCQueue.h"

/**
 * @brief Wrapper for Rigtorp's MPMC queue.
 *
 * @remark
 * This version is a wrapper around the original code, it's a little slower
 * than a version with hard-coded size since the seq and idx require divisions.
 */
template<typename T, size_t N>
class RigtorpMpMcQueue : private rigtorp::mpmc::Queue<T>
{
public:
    RigtorpMpMcQueue() : rigtorp::mpmc::Queue<T>::Queue(N)
    {
    }

    constexpr inline ReturnCode try_push(const T& v) noexcept
    {
        auto ret = rigtorp::mpmc::Queue<T>::try_push(v);
        if (ret)
            return ReturnCode::kOk;
        else
            return ReturnCode::kQueueFull;
    }

    constexpr inline ReturnCode try_pop(T& v) noexcept
    {
        auto ret = rigtorp::mpmc::Queue<T>::try_pop(v);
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

#endif // ETL_BLOCKING_MPMC_QUEUE_HPP
