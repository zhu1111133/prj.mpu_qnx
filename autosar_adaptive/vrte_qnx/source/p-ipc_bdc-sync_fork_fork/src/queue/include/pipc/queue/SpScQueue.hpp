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
#ifndef PIPC_QUEUE_SPSCQUEUE_HPP
#define PIPC_QUEUE_SPSCQUEUE_HPP

#include "internal/Slot.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Expect.hpp"

#include <cstddef>

namespace pipc
{
namespace queue
{
/**
 * @brief Single Producer Single Consumer Queue.
 *
 * @tparam T Storage type.
 * @tparam N Number of storage slots.
 * @tparam CacheAligned true or false, aligns the storage or not.
 *
 * @remarks
 * The SpScQueue class has the following requirements:
 * - T must be nothrow copy or move assignable
 * - T must be nothrow destructible
 * - N must be at least 1
 * - Queue size must be a multiple of cache line size to prevent false sharing between adjacent queues
 */
template<typename T, size_t N, bool CacheAligned = true>
class SpScQueue final
{
private:
    static_assert(std::is_nothrow_copy_assignable<T>::value || std::is_nothrow_move_assignable<T>::value,
                  "T must be nothrow copy or move assignable");
    static_assert(std::is_nothrow_destructible<T>::value, "T must be nothrow destructible");
    static_assert(N >= 1U, "N must be at least 1");

public:
    /** @brief Default constructor. */
    explicit constexpr SpScQueue() noexcept : head_(0), tail_(0)
    {
        static_assert(sizeof(SpScQueue) % cacheLineSize == 0U,
                      "Queue size must be a multiple of cache line size to "
                      "prevent false sharing between adjacent queues");
    }

    /** @brief Copy constructor not allowed. */
    SpScQueue(const SpScQueue&) = delete;

    /** @brief Move constructor not allowed. */
    SpScQueue(SpScQueue&&) = delete;

    /** @brief Explicit destructor to comply to rule of five. */
    ~SpScQueue() noexcept = default;

    /** @brief Copy assignment operator not allowed. */
    SpScQueue& operator=(const SpScQueue&) = delete;

    /** @brief Move assignment operator not allowed. */
    SpScQueue& operator=(SpScQueue&&) = delete;

    /**
     * @brief Emplace an item
     * @return kQueueFull if Queue is full, otherwise kOk.
     * @remark T must be nothrow constructible with Args&&...
     */
    template<typename... Args>
    inline ReturnCode try_emplace(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");

        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        // Early exit if queue is full
        // coverity[autosar_cpp14_a4_7_1_violation] wrapping is intended.
        if (EXPECT_UNLIKELY(head == tail + N))
        {
            return ReturnCode::kQueueFull;
        }
        auto& slot = slots_[idx(head)];
        slot.construct(std::forward<Args>(args)...);
        head_.store(head + 1U, std::memory_order_release);
        return ReturnCode::kOk;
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
    /* RULECHECKER_comment(1, 2, check_member_function_missing_static, "functions cannot be static", false); */
    template<typename P, typename = typename std::enable_if<std::is_nothrow_constructible<T, P&&>::value>::type>
    inline ReturnCode try_push(P&& v) noexcept
    {
        return try_emplace(std::forward<P>(v));
    }

    /**
     * @brief Pop from the queue.
     *
     * @return kQueueEmpty if Queue is empty, otherwise kOk.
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
        auto& slot = slots_[idx(tail)];
        v          = slot.move();
        tail_.store(tail + 1U, std::memory_order_release);
        return ReturnCode::kOk;
    }

    /** @brief Check if the queue is empty. */
    inline bool empty() const
    {
        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        return (head == tail);
    }

    /** @brief Check if the queue is full. */
    inline bool full()
    {
        auto head = head_.load(std::memory_order_relaxed);
        auto tail = tail_.load(std::memory_order_relaxed);
        return (head == (tail + N));
    }

    /** @brief return size of the queue. */
    static constexpr size_t capacity()
    {
        return N;
    }

private:
    /** @brief returns slot index in the queue. */
    static inline size_t idx(size_t i)
    {
        return i % N;
    }

    /** @brief The slots for the payloads. */
    /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by std::aligned_storage in internal::Slot.", true) */
    internal::Slot<T, CacheAligned> slots_[N]{};
    /** @brief Head index. */
    alignas(utils::GetAlignment<size_t, CacheAligned>()) std::atomic<size_t> head_;
    /** @brief Tail index. */
    alignas(utils::GetAlignment<size_t, CacheAligned>()) std::atomic<size_t> tail_;
};
} // namespace queue
} // namespace pipc

#endif // PIPC_QUEUE_SPSCQUEUE_HPP
