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
#ifndef PIPC_QUEUE_MPMCQUEUE_HPP
#define PIPC_QUEUE_MPMCQUEUE_HPP

#include "internal/SlotWithSeqCnt.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Expect.hpp"

#include <atomic>
#include <cassert>
#include <cstddef> // offsetof
#include <limits>
#include <stdexcept>

namespace pipc
{
namespace queue
{
/**
 * @brief Bounded Multiple Producer Multiple Consumer Queue.
 *
 * The queue is statically allocated and uses a sequence counter for ABA
 * detection. The slot's turn variable consists of a 31-bit sequence counter and
 * the LSB indicates 0 for empty slot and 1 for a slot with data to be read.
 *
 * @todo
 * Make N max-size parameter and make the queue resizable for 'maxSamples'
 * support later.
 */
template<typename T, size_t N, bool CacheAligned = true>
class MpMcQueue final
{
private:
    static_assert(std::is_nothrow_copy_assignable<T>::value || std::is_nothrow_move_assignable<T>::value,
                  "T must be nothrow copy or move assignable");
    static_assert(std::is_nothrow_destructible<T>::value, "T must be nothrow destructible");
    static_assert(N >= 1U, "N must be at least 1");

public:
    /** @brief Constructor with basic initialization. */
    explicit MpMcQueue(size_t maxSize = N) noexcept : slots_(), head_(0U), tail_(0U), maxSize_(maxSize)
    {
        for (size_t i = 0U; i < maxSize_; i++)
        {
            slots_[i].turn_.store((i << 1U), std::memory_order_relaxed);
        }
    }

    ~MpMcQueue() noexcept = default;

    /** @brief Copy and move is not allowed. */
    MpMcQueue(const MpMcQueue&)             = delete;
    MpMcQueue& operator=(const MpMcQueue&)  = delete;
    MpMcQueue(const MpMcQueue&&)            = delete;
    MpMcQueue& operator=(const MpMcQueue&&) = delete;

    /** @brief Wrapper for calling a push on an object. */
    static ReturnCode Try_push(MpMcQueue& obj, T v)
    {
        return obj.try_push(v);
    }

    /** @brief Check if the queue is empty. */
    inline bool empty() const
    {
        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        return (head == tail);
    }

    /** @brief Check if the queue is full. */
    inline bool full() const
    {
        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        return (head == (tail + maxSize_));
    }

    /** @brief Report the current size of the queue. */
    inline size_t size() const
    {
        auto tail = tail_.load(std::memory_order_acquire);
        auto head = head_.load(std::memory_order_relaxed);
        return (head - tail);
    }

    /**
     * @brief Emplace an item
     * @return kQueueFull if Queue is full, otherwise kOk.
     * @remark T must be nothrow constructible with Args&&...
     */
    template<typename... Args>
    ReturnCode try_emplace(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");

        auto head = head_.load(std::memory_order_acquire);
        do
        {
            auto& slot = slots_[idx(head)];
            if (slot.turn_.load(std::memory_order_acquire) == (head << 1U))
            {
                if (head_.compare_exchange_strong(head, head + 1U))
                {
                    slot.construct(std::forward<Args>(args)...);
                    slot.turn_.store((head << 1U) + 1U, std::memory_order_release);
                    return ReturnCode::kOk;
                }
            }
            else
            {
                size_t lastHead = head;
                head            = head_.load(std::memory_order_acquire);
                if (lastHead == head)
                {
                    return ReturnCode::kQueueFull;
                }
            }
        } while (true);
    }

    /**
     * @brief Copy-push into the queue.
     * @return kQueueFull if Queue is full, otherwise kOk.
     * @remark T must be nothrow copy constructible
     */
    // clang-format off
    /* RULECHECKER_comment(3, 1, check_member_function_missing_static, "function cannot be static", false); */
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline ReturnCode try_push(const T& v) noexcept
    {
        static_assert(std::is_nothrow_copy_constructible<T>::value, "T must be nothrow copy constructible");
        return try_emplace(v);
    }

    /**
     * @brief Move-push into the queue.
     * @return kQueueFull if Queue is full, otherwise kOk.
     */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "function cannot be static", false); */
    template<typename P, typename = typename std::enable_if<std::is_nothrow_constructible<T, P&&>::value>::type>
    ReturnCode try_push(P&& v) noexcept
    {
        return try_emplace(std::forward<P>(v));
    }

    /**
     * @brief Pop from the queue.
     *
     * @return kQueueEmpty if Queue is empty, otherwise kOk.
     */
    inline ReturnCode try_pop(T& v) noexcept
    {
        auto tail = tail_.load(std::memory_order_acquire);
        do
        {
            auto& slot = slots_[idx(tail)];
            if (slot.turn_.load(std::memory_order_acquire) == (tail << 1U) + 1U)
            {
                if (tail_.compare_exchange_strong(tail, tail + 1U))
                {
                    v = slot.move();
                    // coverity[autosar_cpp14_a4_7_1_violation] wrapping is intended.
                    slot.turn_.store(((tail + maxSize_) << 1U), std::memory_order_release);
                    return ReturnCode::kOk;
                }
            }
            else
            {
                size_t lastTail = tail;
                tail            = tail_.load(std::memory_order_acquire);
                if (lastTail == tail)
                {
                    return ReturnCode::kQueueEmpty;
                }
            }
        } while (true);
    }

private:
    /** @brief Returns slot index in the queue. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, " using class members in this function", false); */
    constexpr size_t idx(size_t i) const noexcept
    {
        return i % maxSize_;
    }

    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "SCA warning triggered by std::aligned_storage in internal::SlotWithSeqCnt.", true) */
    // clang-format on
    internal::SlotWithSeqCnt<T, CacheAligned> slots_[N];
    /** @brief Head index. */
    alignas(utils::GetAlignment<size_t, CacheAligned>()) std::atomic<size_t> head_;
    /** @brief Tail index. */
    alignas(utils::GetAlignment<size_t, CacheAligned>()) std::atomic<size_t> tail_;
    /** @brief The maximum possible number of elements. */
    alignas(utils::GetAlignment<size_t, CacheAligned>()) std::atomic<size_t> maxSize_;
};
} // namespace queue
} // namespace pipc

#endif // PIPC_QUEUE_MPMCQUEUE_HPP
