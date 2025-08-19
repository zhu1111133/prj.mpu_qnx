/*
Copyright (c) 2020 Erik Rigtorp <erik@rigtorp.se>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.
*/

#ifndef BOUNDED_MPMC_QUEUE
#define BOUNDED_MPMC_QUEUE

#include <atomic>
#include <cassert>
#include <cstddef> // offsetof
#include <limits>
#include <memory>
#include <new> // std::hardware_destructive_interference_size
#include <stdexcept>

#ifdef __cpp_lib_hardware_interference_size
static constexpr size_t hardwareInterferenceSize = std::hardware_destructive_interference_size;
#else
static constexpr size_t hardwareInterferenceSize = 64;
#endif

#include "pipc/ReturnCode.hpp"

namespace rigtorp
{

/** @brief A slot representing one item in the queue. */
template<typename T>
struct Slot
{
    Slot() noexcept
    {
        static_assert(alignof(Slot<T>) == hardwareInterferenceSize,
                      "Slot must be aligned to cache line boundary to prevent false sharing");
        static_assert(sizeof(Slot<T>) % hardwareInterferenceSize == 0,
                      "Slot size must be a multiple of cache line size to prevent "
                      "false sharing between adjacent slots");
    }

    ~Slot() noexcept
    {
        // Destroy if an element is there
        if (turn & 1)
        {
            destroy();
        }
    }

    template<typename... Args>
    void construct(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        new (&storage) T(std::forward<Args>(args)...);
    }

    void destroy() noexcept
    {
        static_assert(std::is_nothrow_destructible<T>::value, "T must be nothrow destructible");
        reinterpret_cast<T*>(&storage)->~T();
    }

    T&& move() noexcept
    {
        return reinterpret_cast<T&&>(storage);
    }

    // Align to avoid false sharing between adjacent slots
    alignas(hardwareInterferenceSize) std::atomic<size_t> turn = {0};
    typename std::aligned_storage<sizeof(T), alignof(T)>::type storage;
};

} // namespace rigtorp

/**
 * @brief Rigtorp's original queue with some minor adaptions.
 *
 * The size in this version is a template parameter, which enables
 * further compiler optimizations.
 */
template<typename T, size_t N>
class RigtorpBoundedMpMcQueue
{
private:
    static_assert(std::is_nothrow_copy_assignable<T>::value || std::is_nothrow_move_assignable<T>::value,
                  "T must be nothrow copy or move assignable");
    static_assert(std::is_nothrow_destructible<T>::value, "T must be nothrow destructible");
    static_assert(N >= 1, "N must be at least 1");

public:
    explicit RigtorpBoundedMpMcQueue() noexcept : head_(0), tail_(0)
    {
        static_assert(sizeof(RigtorpBoundedMpMcQueue) % hardwareInterferenceSize == 0,
                      "Queue size must be a multiple of cache line size to "
                      "prevent false sharing between adjacent queues");
        static_assert(offsetof(RigtorpBoundedMpMcQueue, tail_) - offsetof(RigtorpBoundedMpMcQueue, head_)
                          == static_cast<std::ptrdiff_t>(hardwareInterferenceSize),
                      "Head and tail must be a cache line apart to prevent false sharing");
    }

    ~RigtorpBoundedMpMcQueue() noexcept = default;

    // non-copyable and non-movable
    RigtorpBoundedMpMcQueue(const RigtorpBoundedMpMcQueue&) = delete;
    RigtorpBoundedMpMcQueue& operator=(const RigtorpBoundedMpMcQueue&) = delete;

    /** @brief Emplace an item, block if queue is full. */
    template<typename... Args>
    void emplace(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        auto const head = head_.fetch_add(1);
        auto& slot      = slots_[idx(head)];
        // Wait until the slot we want to write to is consumed
        while (turn(head) * 2 != slot.turn.load(std::memory_order_acquire))
        {
        }
        slot.construct(std::forward<Args>(args)...);
        slot.turn.store(turn(head) * 2 + 1, std::memory_order_release);
    }

    /** @brief Emplace an item, return false if queue is full. */
    template<typename... Args>
    ReturnCode try_emplace(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        auto head = head_.load(std::memory_order_acquire);
        for (;;)
        {
            auto& slot = slots_[idx(head)];
            if (turn(head) * 2 == slot.turn.load(std::memory_order_acquire))
            {
                if (head_.compare_exchange_strong(head, head + 1))
                {
                    slot.construct(std::forward<Args>(args)...);
                    slot.turn.store(turn(head) * 2 + 1, std::memory_order_release);
                    return ReturnCode::kOk;
                }
            }
            else
            {
                auto const prevHead = head;
                head                = head_.load(std::memory_order_acquire);
                if (head == prevHead)
                {
                    return ReturnCode::kQueueFull;
                }
            }
        }
    }

    void push(const T& v) noexcept
    {
        static_assert(std::is_nothrow_copy_constructible<T>::value, "T must be nothrow copy constructible");
        emplace(v);
    }

    template<typename P, typename = typename std::enable_if<std::is_nothrow_constructible<T, P&&>::value>::type>
    void push(P&& v) noexcept
    {
        emplace(std::forward<P>(v));
    }

    ReturnCode try_push(const T& v) noexcept
    {
        static_assert(std::is_nothrow_copy_constructible<T>::value, "T must be nothrow copy constructible");
        return try_emplace(v);
    }

    template<typename P, typename = typename std::enable_if<std::is_nothrow_constructible<T, P&&>::value>::type>
    ReturnCode try_push(P&& v) noexcept
    {
        return try_emplace(std::forward<P>(v));
    }

    /** @brief Pop from the queue, block if queue is empty. */
    void pop(T& v) noexcept
    {
        auto const tail = tail_.fetch_add(1);
        auto& slot      = slots_[idx(tail)];
        while (turn(tail) * 2 + 1 != slot.turn.load(std::memory_order_acquire))
        {
        }
        v = slot.move();
        slot.destroy();
        slot.turn.store(turn(tail) * 2 + 2, std::memory_order_release);
    }

    /** @brief Pop from the queue, return false if queue is empty. */
    ReturnCode try_pop(T& v) noexcept
    {
        auto tail = tail_.load(std::memory_order_acquire);
        for (;;)
        {
            auto& slot = slots_[idx(tail)];
            if (turn(tail) * 2 + 1 == slot.turn.load(std::memory_order_acquire))
            {
                if (tail_.compare_exchange_strong(tail, tail + 1))
                {
                    v = slot.move();
                    slot.destroy();
                    slot.turn.store(turn(tail) * 2 + 2, std::memory_order_release);
                    return ReturnCode::kOk;
                }
            }
            else
            {
                auto const prevTail = tail;
                tail                = tail_.load(std::memory_order_acquire);
                if (tail == prevTail)
                {
                    return ReturnCode::kQueueEmpty;
                }
            }
        }
    }

private:
    constexpr size_t idx(size_t i) const noexcept
    {
        return i % N;
    }
    constexpr size_t turn(size_t i) const noexcept
    {
        return i / N;
    }

private:
    // Allocate one extra slot to prevent false sharing on the last slot
    rigtorp::Slot<T> slots_[N + 1U];
    // Align to avoid false sharing between head_ and tail_
    alignas(hardwareInterferenceSize) std::atomic<size_t> head_;
    alignas(hardwareInterferenceSize) std::atomic<size_t> tail_;
};

#endif // BOUNDED_MPMC_QUEUE
