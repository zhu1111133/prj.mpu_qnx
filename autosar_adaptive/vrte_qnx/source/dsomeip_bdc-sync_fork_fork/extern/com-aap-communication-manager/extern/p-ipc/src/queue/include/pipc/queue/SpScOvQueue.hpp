//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/*The MIT License (MIT)

Copyright (c) 2018 Erik Rigtorp erik@rigtorp.se

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.*/
#ifndef PIPC_QUEUE_SPSCOVQUEUE_HPP
#define PIPC_QUEUE_SPSCOVQUEUE_HPP

#include "internal/Slot.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace queue
{
/**
 * @brief Single Producer Single Consumer Queue with overflow support.
 *
 * This is FIFO which pops the oldest value when pushing to a full queue.
 * This means that calling try_push will always succeed.
 * Don't use this type of queue if you don't have to, the SPSC queue without
 * overflow support performs better.
 *
 * @todo
 * Only supports powers of 2 at the moment (see full queue check at
 * try_emplace). Might make sense to enhance this one to support any size.
 */
template<typename T, size_t N, bool CacheAligned = true>
class SpScOvQueue final
{
private:
    static_assert(std::is_nothrow_copy_assignable<T>::value || std::is_nothrow_move_assignable<T>::value,
                  "T must be nothrow copy or move assignable");
    static_assert(std::is_nothrow_destructible<T>::value, "T must be nothrow destructible");
    static_assert(N >= 1U, "N must be at least 1");

public:
    /** @brief Default constructor. */
    explicit constexpr SpScOvQueue() noexcept : head_(0), tail_(0)
    {
        // static_assert(sizeof(SpScOvQueue) % cacheLineSize == 0,
        //               "Queue size must be a multiple of cache line size to "
        //               "prevent false sharing between adjacent queues");
    }

    /** @brief Copy constructor not allowed. */
    SpScOvQueue(const SpScOvQueue&) = delete;

    /** @brief Move constructor not allowed. */
    SpScOvQueue(SpScOvQueue&&) = delete;

    /** @brief Explicit destructor to comply to rule of five. */
    ~SpScOvQueue() noexcept = default;

    /** @brief Copy assignment operator not allowed. */
    SpScOvQueue& operator=(const SpScOvQueue&) = delete;

    /** @brief Move assignment operator not allowed. */
    SpScOvQueue& operator=(SpScOvQueue&&) = delete;

    /** @brief Check if the queue is empty. */
    inline bool empty() const
    {
        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        return (head == tail);
    }

    /**
     * @brief Emplace an item
     * @return kOk.
     * @todo no need for the return as it's always overriding (or maybe check other error scenarios to report it)
     * @remark
     * In case the queue is not full, we increment only head.
     * In case we have a full queue, increment head as well as tail.
     */
    template<typename... Args>
    inline ReturnCode try_emplace(Args&&... args) noexcept
    {
        // TODO: We need to check if and why exactly we need this
        // static_assert(std::is_nothrow_constructible<T, Args &&...>::value,
        //               "T must be nothrow constructible with Args&&...");

        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        // If the queue is full, we need to try to increment
        // the tail before proceeding
        // coverity[autosar_cpp14_a4_7_1_violation] wrapping is intended.
        if (EXPECT_UNLIKELY(head == tail + N))
        {
            // No need to check for failure: If the CAS did not succeed,
            // the consumer has fetched the slot in the meantime
            static_cast<void>(tail_.compare_exchange_strong(tail, tail + 1U));
        }
        auto& slot = slots_[idx(head)];
        slot.construct(std::forward<Args>(args)...);
        head_.store(head + 1U, std::memory_order_release);
        return ReturnCode::kOk;
    }

    /**
     * @brief Copy-push into the queue.
     * @return kOk.
     * @remark T must be nothrow copy constructible
     */
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_member_function_missing_static, "function cannot be static.", false); */
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline ReturnCode try_push(const T& v) noexcept
    {
        static_assert(std::is_nothrow_copy_constructible<T>::value, "T must be nothrow copy constructible");
        return try_emplace(v);
    }

    /**
     * @brief Move-push into the queue.
     * @return kOk.
     */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "function cannot be static", false); */
    template<typename P, typename = typename std::enable_if<std::is_nothrow_constructible<T, P&&>::value>::type>
    inline ReturnCode try_push(P&& v) noexcept
    {
        return try_emplace(std::forward<P>(v));
    }

    /**
     * @brief Pop from the queue, return false if queue is empty.
     *
     * @remark
     * If the queue is not empty, we need to first buffer the slot and then try to
     * increment tail. If the increment is not successful, the slot could have
     * been overridden while we tried to get it.
     */
    ReturnCode try_pop(T& v) noexcept
    {
        auto tail = tail_.load(std::memory_order_relaxed);
        auto head = head_.load(std::memory_order_relaxed);
        // If the queue is empty, we need to exit early
        if (EXPECT_UNLIKELY(tail == head))
        {
            return ReturnCode::kQueueEmpty;
        }
        do
        {
            // Try to fetch the slot and update the tail, until we succeed
            auto& slot = slots_[idx(tail)];
            v          = slot.move();
        } while (!tail_.compare_exchange_weak(tail, tail + 1U));

        return ReturnCode::kOk;
    }

private:
    /** @brief Returns slot index in the queue. */
    constexpr static size_t idx(size_t i)
    {
        return i % N;
    }

    /** @brief Returns the alignment of size_t. */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
    constexpr static size_t size_t_align()
    {
        return ((CacheAligned) ? (cacheLineSize) : alignof(size_t));
    }

    /** @brief The slots for the payloads. */
    /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by std::aligned_storage in internal::Slot.", true) */
    internal::Slot<T, CacheAligned> slots_[N]{};
    /**
     * @brief Head and tail.
     *
     * @remark
     * Cache alignment can be enabled, but will not work well since
     * producer and consumer both access head & tail.
     */
    alignas(size_t_align()) std::atomic<size_t> head_;
    alignas(size_t_align()) std::atomic<size_t> tail_;
};
} // namespace queue
} // namespace pipc

#endif // PIPC_QUEUE_SPSCOVQUEUE_HPP
