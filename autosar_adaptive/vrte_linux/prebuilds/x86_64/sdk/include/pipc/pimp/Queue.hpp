/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PIMP_QUEUE_HPP
#define PIPC_PIMP_QUEUE_HPP

#include "SeqAndCnt.hpp"
#include "pipc/Config.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/e2e/IntegralWrapper.hpp"
#include "pipc/e2e/TypeWrapper.hpp"
#include "pipc/utils/CacheLineSize.hpp"
#include "pipc/utils/Expect.hpp"

#include <atomic>
#include <cstddef> // offsetof
#include <limits>

namespace pipc
{
namespace pimp
{
namespace internal
{
/**
 * @brief A slot representing one item in the queue.
 *
 * Each slot has up to NBytes storage and a sequence counter.
 * The sequence counter can be instantiated with or without E2E protection.
 *
 * @tparam NBytes The size of the slot's storage.
 * @tparam QueueStateProtection Sets whether to use an
 *         unprotected integral or one with inverse storage for the sequence counter.
 *
 * @remark
 * The slot imposes the following requirements for data put into it:
 * - it must fit into the slot's storage
 * - it must be at least aligned to 8 Byte boundaries
 *   (because we pop unknown slot contents in 8 Byte chunks)
 * - it must be at most aligned to the slot's alignment
 */
template<size_t NBytes, e2e::E2EProtection QueueStateProtection>
struct Slot
{
    /** @brief IntegralWrapper used for queue state protection. */
    using IntegralWrapper = typename e2e::IntegralWrapper<uint16_t, QueueStateProtection>::type;
    /**
     * @brief SlotStorage used as anonymuous storage object.
     *
     * The SlotStorage can be used as a buffer when popping from the
     * queue, when the type is unknown. It represents the net size of the actual data
     * without its payload count.
     */
    using SlotStorage = typename std::aligned_storage<NBytes, 8U>::type;

    /** @brief Default constructor. */
    Slot() noexcept
    {
        static_assert(alignof(Slot) == cacheLineSize,
                      "Slot must be aligned to cache line boundary to prevent false sharing");
        static_assert(sizeof(Slot) % cacheLineSize == 0UL,
                      "Slot size must be a multiple of cache line size to prevent "
                      "false sharing between adjacent slots");
        static_assert((NBytes / 8U) <= static_cast<size_t>(UINT16_MAX),
                      "NBytes divided by 8 must fit into a uint16 variable");
    }

    /** @brief Construct an object in-place. */
    template<typename T, typename... Args>
    void construct(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        static_assert(sizeof(T) <= NBytes, "T must fit into the slot's storage.");
        static_assert(alignof(T) <= alignof(Slot), "T's alignment must be no more than the slot's alignment.");
        static_assert(alignof(T) >= 8UL, "T must be at least aligned to 8 Byte boundaries.");
        new (&storage) T(std::forward<Args>(args)...);

        // Round the size up to the next multiple of 8 Bytes
        payloadCnt = (static_cast<uint16_t>(((sizeof(T) + 7U) / 8U)));
    }

    /** @brief Copy a known type into the object reference. */
    template<typename T>
    bool copy(T& obj)
    {
        static_assert(sizeof(T) <= NBytes, "T must fit into the slot's storage.");
        static_assert(alignof(T) <= alignof(Slot), "T's alignment must be no more than the slot's alignment.");
        static_assert(alignof(T) >= 8UL, "T must be at least aligned to 8 Byte boundaries.");
        T* tmp = reinterpret_cast<T*>(&storage);
        obj    = *tmp;
        return true;
    }

    /** @brief Copy an unknown type into the object reference. */
    bool copy(SlotStorage& obj)
    {
        // The variable payloadCnt needs to be copied, in shared mem it could get corrupted at any time
        size_t tmpPayloadCnt = payloadCnt;
        if (EXPECT_UNLIKELY(tmpPayloadCnt > (NBytes / 8UL)))
        {
            return false;
        }

        uint64_t* src = reinterpret_cast<uint64_t*>(&storage);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&obj);
        for (size_t i = tmpPayloadCnt; i > 0UL; i--)
        {
            *dst++ = *src++;
        }
        return true;
    }

    /** @brief Sequence counter. */
    alignas(cacheLineSize) std::atomic<IntegralWrapper> seq = {0};
    /**
     * @brief Count of 8-Byte chunks of the payload.
     *
     * The count is used when copying an unknown type.
     */
    uint16_t payloadCnt;
    /** @brief Total storage required for the slot. */
    SlotStorage storage;
};

} // namespace internal

/**
 * @brief Queue for sending & receiving messages.
 *
 * The queue is based on a MPSC queue and extends it to provide
 * type-agnostic access to queue slots as well as E2E protection.
 *
 * E2E protection:
 * Queue state and payload can either be unprotected or configured with a
 * specific protection mode.
 *
 * Push extension:
 * Provides a templated push operation to push different types with
 * different sizes into the queue (limited up to the max slot size).
 *
 * Pop extension:
 * Provides a peek operation (e.g. to get a port no.) to defer the pop operation
 * to the receive callback, which knows the underlying type of the payload.
 *
 * @todo
 * try_emplace with in-place construction might not be valid, as the
 * slot is in untrusted space and reading values from it during construction
 * might be illegal!
 * How do we make sure this can never be done by the user?
 *
 * @todo
 * Discuss whether overflow flag requires E2E protection.
 */
template<size_t NMaxPayload, size_t NSlots, e2e::E2EProtection QueueStateProtection = e2e::E2EProtection::kInverse>
class Queue
{
    /** @brief Type of a single slot. */
    using Slot = internal::Slot<NMaxPayload, QueueStateProtection>;

    static_assert(NSlots >= 4UL, "N must be at least 4");
    static_assert(NSlots < static_cast<size_t>(UINT16_MAX), "N must be less than UINT16_MAX");
    static_assert(NSlots && !(NSlots & (NSlots - 1UL)), "N must be a power of 2");
    static_assert(ATOMIC_LLONG_LOCK_FREE == 2, "Hardware must support lock-free atomics on 64-bit variables");

public:
    /**
     * @brief Forward of SlotStorage, so the user gets the required buffer size.
     */
    using SlotStorage = typename Slot::SlotStorage;

    /** @brief Default constructor. */
    explicit Queue() noexcept : head_and_free_cnt_({0U, static_cast<uint16_t>(NSlots)}), tail_({0U, 0U})
    {
        static_assert(sizeof(Queue) % cacheLineSize == 0UL,
                      "Queue size must be a multiple of cache line size to "
                      "prevent false sharing between adjacent queues");
        static_assert(offsetof(Queue, tail_) - offsetof(Queue, head_and_free_cnt_) == cacheLineSize,
                      "Head and tail must be a cache line apart to prevent false sharing");
        // First seq must be initialized with something different from 0,
        // otherwise it looks like it already provides a value.
        slots_[0].seq.store(1U, std::memory_order_relaxed);
    }

    /** @brief Destructor. */
    ~Queue() noexcept = default;

    /* @brief Copy and move is not allowed. */
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    /**
     * @brief Get the overflow flag.
     *
     * The function returns the state of the overflow flag on the rx channel.
     * The overflow flag gets reset after reading.
     *
     * @param reset Whether to reset the flag to false, if it is true.
     * @return bool Whether an overflow has occurred.
     */
    bool getOverflowFlag(bool reset = false)
    {
        auto overflow = overflowFlag_.load(std::memory_order::memory_order_relaxed);
        if (overflow && reset)
        {
            overflowFlag_.store(false, std::memory_order::memory_order_relaxed);
        }
        return overflow;
    }

    /** @brief Try to emplace an item. */
    template<typename T, typename... Args>
    ReturnCode try_emplace(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        // TODO: Tuple used not to be trivially copyable, seems to be fixed now?
        static_assert(std::is_trivially_copyable<T>::value, "T must be trivially copyable");
        static_assert(std::is_trivially_destructible<T>::value, "T must be trivially destructible");

        auto head_and_free_cnt = head_and_free_cnt_.load(std::memory_order_relaxed);
        SeqAndCnt<QueueStateProtection> new_head_and_free_cnt;
        do
        {
            new_head_and_free_cnt = head_and_free_cnt;
            if (EXPECT_UNLIKELY(!head_and_free_cnt.check()))
            {
                return ReturnCode::kQueueStateCorrupt;
            }
            if (EXPECT_UNLIKELY(head_and_free_cnt.cnt() == 0U))
            {
                auto tail = tail_.load(std::memory_order_relaxed);
                if (!tail.check())
                {
                    return ReturnCode::kQueueStateCorrupt;
                }

                size_t freeSlots = NSlots
                                   - (static_cast<size_t>(head_and_free_cnt.seq()) - static_cast<size_t>(tail.seq()));
                new_head_and_free_cnt = head_and_free_cnt.inc_free_cnt(static_cast<uint16_t>(freeSlots));

                if (new_head_and_free_cnt.cnt() == 0U)
                {
                    overflowFlag_.store(true, std::memory_order_relaxed);
                    return ReturnCode::kQueueFull;
                }
            }
        } while (!head_and_free_cnt_.compare_exchange_weak(head_and_free_cnt,
                                                           new_head_and_free_cnt.next_head(),
                                                           std::memory_order_acq_rel,
                                                           std::memory_order_relaxed));

        auto& slot = slots_[idx(head_and_free_cnt.seq())];
        slot.template construct<T>(std::forward<Args>(args)...);
        // HINT:
        // We need release to make sure the slot is tagged written only after it is fully constructed.
        slot.seq.store(head_and_free_cnt.seq(), std::memory_order_release);
        return ReturnCode::kOk;
    }

    /** @brief Push a value into the queue. */
    template<typename T>
    ReturnCode try_push(const T& v) noexcept
    {
        return try_emplace<T>(v);
    }

    /** @brief Pop from the queue, return false if queue is empty. */
    template<typename T>
    ReturnCode try_pop(T& v) noexcept
    {
        auto tail = tail_.load(std::memory_order_relaxed);

        auto& slot = slots_[idx(tail.seq())];
        // HINT:
        // We need acquire to synchronize with the slot construction.
        auto turn = slot.seq.load(std::memory_order_acquire);
        if (EXPECT_UNLIKELY(!tail.check() || !turn.check()))
        {
            return ReturnCode::kQueueStateCorrupt;
        }

        if (EXPECT_UNLIKELY(turn.get() != tail.seq()))
        {
            return ReturnCode::kQueueEmpty;
        }

        ReturnCode ret = slot.copy(v) ? ReturnCode::kOk : ReturnCode::kQueuePayloadCorrupt;
        // HINT:
        // We need release to make sure the slot is fully copied before it can be overridden.
        tail_.store(tail.next_tail(), std::memory_order_release);
        return ret;
    }

    /**
     * @brief Peek into the queue's tail.
     *
     * Checks the tail and returns a pointer to its slot, if
     * there is something in the queue.
     *
     * Otherwise returns ReturnCode::kQueueEmpty.
     *
     * @remark
     * Can only be used if the queue's content can be trusted, since
     * the slot is not copied!
     */
    template<typename T>
    ReturnCode try_peek(T*& v) noexcept
    {
        auto tail  = tail_.load(std::memory_order_relaxed);
        auto& slot = slots_[idx(tail.seq())];
        // HINT:
        // We need acquire to synchronize with the slot construction.
        auto turn = slot.seq.load(std::memory_order_acquire);
        if (EXPECT_UNLIKELY(!tail.check() || !turn.check()))
        {
            return ReturnCode::kQueueStateCorrupt;
        }

        if (EXPECT_UNLIKELY(turn.get() != tail.seq()))
        {
            return ReturnCode::kQueueEmpty;
        }

        v = reinterpret_cast<T*>(&slot.storage);
        return ReturnCode::kOk;
    }

    /**
     * @brief Pop a value without further looking at it.
     *
     * Designed to be used together with try_peek, in case the tail's slot has
     * already been processed.
     *
     * @remark
     * Can only be used if the queue's content can be trusted, since
     * the slot is not copied!
     */
    ReturnCode try_pop()
    {
        auto tail = tail_.load(std::memory_order_relaxed);
        if (EXPECT_UNLIKELY(!tail.check()))
        {
            return ReturnCode::kQueueStateCorrupt;
        }

        // HINT:
        // We need release to make sure the slot is fully copied before it can be overridden.
        tail_.store(tail.next_tail(), std::memory_order_release);
        return ReturnCode::kOk;
    }

private:
    /** @brief Calculate the index in the slots_ array. */
    static constexpr size_t idx(size_t i) noexcept
    {
        return i % NSlots;
    }

private:
    /** @brief The slots for the payloads. */
    internal::Slot<NMaxPayload, QueueStateProtection> slots_[NSlots];
    /** @brief Head sequence and no. of free slots. */
    alignas(cacheLineSize) std::atomic<SeqAndCnt<QueueStateProtection>> head_and_free_cnt_;
    /**
     * @brief Tail sequence.
     *
     * @todo
     * Count is not used, one integer with IntegralWrapper is probably sufficient.
     * Check implementation of IntegralWrapper with optimized overflow handling.
     */
    alignas(cacheLineSize) std::atomic<SeqAndCnt<QueueStateProtection>> tail_;
    /**
     * @brief Flag used for overflow detection.
     *
     * The flag can be set by the provuder and reset by the consumer to
     * tell the consumer, that the producer failed to send a message
     * due to a queue overflow.
     */
    std::atomic<bool> overflowFlag_{false};
};

} // namespace pimp
} // namespace pipc

#endif // PIPC_PIMP_QUEUE_HPP
