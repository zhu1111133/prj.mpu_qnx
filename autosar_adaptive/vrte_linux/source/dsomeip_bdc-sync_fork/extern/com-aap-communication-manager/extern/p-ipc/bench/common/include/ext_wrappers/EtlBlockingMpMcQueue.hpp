#ifndef ETL_BLOCKING_MPMC_QUEUE_HPP
#define ETL_BLOCKING_MPMC_QUEUE_HPP

#include "etl/queue_mpmc_mutex.h"
#include "pipc/ReturnCode.hpp"

/** @brief Wrapper for ETL Blocking MPMC queue. */
template<typename T, size_t N>
class EtlBlockingMpMcQueue : private etl::queue_mpmc_mutex<T, N>
{
public:
    constexpr inline ReturnCode try_push(const T& v) noexcept
    {
        auto ret = etl::queue_mpmc_mutex<T, N>::push(v);
        if (ret)
            return ReturnCode::kOk;
        else
            return ReturnCode::kQueueFull;
    }

    constexpr inline ReturnCode try_pop(T& v) noexcept
    {
        auto ret = etl::queue_mpmc_mutex<T, N>::pop(v);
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
