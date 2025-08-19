/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_FASTSEMAPHORE_HPP
#define PIPC_UTILS_FASTSEMAPHORE_HPP

#include "Semaphore.hpp"

#include <atomic>

namespace pipc
{
namespace utils
{
/** @brief Fast Semaphore.
 *
 * Optimized version of a semaphore with atomic fetch_x operations.
 * Only enters the posix call in case the semaphore is contested.
 *
 * @todo
 * Very high potential for faster semaphore handling, but if we want to use it
 * in shared space we also need a protection of cnt_.
 */
class FastSemaphore
{
public:
    /**
     * @brief Constructor.
     *
     * @param value Initialization value
     * @param shared Flag whether the semaphore shall be shared among processes
     */
    FastSemaphore(unsigned int value, bool shared = false) : semaphore_(0, shared), count_(static_cast<int>(value))
    {
    }

    /**
     * @brief Wait for the FastSemaphore to be posted.
     */
    void wait()
    {
        int count = count_.fetch_sub(1, std::memory_order_relaxed);
        // Check if we have to go sleep
        if (count < 1)
        {
            semaphore_.wait();
        }
        std::atomic_thread_fence(std::memory_order_acquire);
    }

    /**
     * @brief Post a FastSemaphore.
     */
    void post()
    {
        std::atomic_thread_fence(std::memory_order_release);
        int count = count_.fetch_add(1, std::memory_order_relaxed);
        // Check if someone is sleeping
        if (count < 0)
        {
            semaphore_.post();
        }
    }

private:
    /** @brief The Semphore. */
    Semaphore semaphore_;
    /** @brief The Semaphore count. */
    std::atomic<int> count_;
};

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_FASTSEMAPHORE_HPP
