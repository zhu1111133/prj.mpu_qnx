//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_PIMP_QUEUE_HPP
#define PIPC_SA_PIMP_QUEUE_HPP

#include "SeqAndCnt.hpp"
#include "pipc_sa/Config.hpp"
#include "pipc_sa/ReturnCode.hpp"
#include "pipc_sa/e2e/IntegralWrapper.hpp"
#include "pipc_sa/e2e/TypeWrapper.hpp"
#include "pipc_sa/utils/CacheLineSize.hpp"
#include "pipc_sa/utils/Expect.hpp"

#include <atomic>
#include <cstddef> // offsetof
#include <limits>

namespace pipc_sa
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

    /** @brief Constructor. */
    Slot() noexcept : payloadCnt_(0)
    {
        static_assert(alignof(Slot) == cacheLineSize,
                      "Slot must be aligned to cache line boundary to prevent false sharing");
        static_assert(sizeof(Slot) % cacheLineSize == 0UL,
                      "Slot size must be a multiple of cache line size to prevent "
                      "false sharing between adjacent slots");
        static_assert((NBytes / 8U) <= static_cast<size_t>(UINT16_MAX),
                      "NBytes divided by 8 must fit into a uint16 variable");
    }

    /**
     * @brief Construct an object in-place.
     *
     * @remark
     * T and Args have the following restrictions:
     * - T must be nothrow constructible with Args&&
     * - sizeof(T) <= NBytes (must fit into the slot's storage)
     * - T's alignment must be no more than the slot's alignment
     * - T must be at least aligned to 8 Byte boundaries
     */
    template<typename T, typename... Args>
    void construct(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        static_assert(sizeof(T) <= NBytes, "T must fit into the slot's storage.");
        static_assert(alignof(T) <= alignof(Slot), "T's alignment must be no more than the slot's alignment.");
        static_assert(alignof(T) >= 8UL, "T must be at least aligned to 8 Byte boundaries.");
        new (&storage_) T(std::forward<Args>(args)...);

        // Round the size up to the next multiple of 8 Bytes
        payloadCnt_ = (static_cast<uint16_t>(((sizeof(T) + 7U) / 8U)));
    }

    /**
     * @brief Copy a known type into the object reference.
     *
     * @return true if copying was successful, otherwise false.
     */
    template<typename T>
    bool copy(T& obj)
    {
        static_assert(sizeof(T) <= NBytes, "T must fit into the slot's storage.");
        static_assert(alignof(T) <= alignof(Slot), "T's alignment must be no more than the slot's alignment.");
        static_assert(alignof(T) >= 8UL, "T must be at least aligned to 8 Byte boundaries.");
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The variable storage_ is of type "std::aligned_storage<NBytes, 8U>:type", the size of type T must not exceed the
        number of bytes "NBytes". This is checked above by a static_assert, if this fails, the compiler would complain.
        Therefore, the following reinterpret-cast is well defined.
        */

        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The extended memory after storage_ is interpreted as type T. See rationale.", true)
        T* tmp = reinterpret_cast<T*>(&storage_);
        obj    = *tmp;
        return true;
    }

    /**
     * @brief Copy an unknown type into the object reference.
     *
     * @return true if copying was successful, otherwise false.
     */
    bool copy(SlotStorage& obj)
    {
        // The variable payloadCnt needs to be copied, in shared mem it could get corrupted at any time
        size_t tmpPayloadCnt = payloadCnt_;
        if (EXPECT_UNLIKELY(tmpPayloadCnt > (NBytes / 8UL)))
        {
            return false;
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        Here the cast is done to optimize the copy of data. We don't have alignment problems or implicit object creation
        since the instances already exist (as storage_ and obj) and we do not interpret or use the resulting uint64_t in
        any other way but for copying.
        */

        // RULECHECKER_comment(1, 2, check_reinterpret_cast, "For optimization, a reinterpret_cast is carried out here. See rationale.", true)
        copy_(reinterpret_cast<uint64_t*>(&storage_), reinterpret_cast<uint64_t*>(&obj), tmpPayloadCnt);
        return true;
    }

    static void copy_(uint64_t src[], uint64_t dst[], size_t tmpPayloadCnt)
    {
        for (size_t i = tmpPayloadCnt; i > 0UL; i--)
        {
            *dst++ = *src++;
        }
    }

    /** @brief Sequence counter. */
    alignas(cacheLineSize) std::atomic<IntegralWrapper> seq_ = {0U};
    /**
     * @brief Count of 8-Byte chunks of the payload.
     *
     * The count is used when copying an unknown type.
     */
    uint16_t payloadCnt_;
    /** @brief Total storage required for the slot. */

    // RULECHECKER_comment(1, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    SlotStorage storage_{};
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
 * @tparam NMaxPayload Max Payload Bytes per slot.
 * @tparam NSlots Number of Queue Slots.
 * @tparam QueueStateProtection type of the queue state protection (e.g. kInverse or kNone).
 *
 * @remark
 * The Queue class has the following requirements:
 * - NSlots must be at least 4
 * - NSlots must be less than UINT16_MAX
 * - NSlots must be a power of 2
 * - Hardware must support lock-free atomics on 64-bit variables
 */
template<size_t NMaxPayload,
         size_t NSlots,
         size_t SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD,
         e2e::E2EProtection QueueStateProtection = e2e::E2EProtection::kInverse>
class Queue final
{
    /** @brief Type of a single slot. */
    using Slot = internal::Slot<NMaxPayload, QueueStateProtection>;

    static_assert(NSlots >= 4UL, "NSlots must be at least 4");
    static_assert(NSlots < static_cast<size_t>(UINT16_MAX), "NSlots must be less than UINT16_MAX");
    static_assert(NSlots && !(NSlots & (NSlots - 1UL)), "NSlots must be a power of 2");
    static_assert(ATOMIC_LLONG_LOCK_FREE == 2, "Hardware must support lock-free atomics on 64-bit variables");

public:
    /**
     * @brief Forward of SlotStorage, so the user gets the required buffer size.
     */
    using SlotStorage = typename Slot::SlotStorage;

    /**
     * @brief Queue Constructor.
     * @remarks
     * The Queue constructor has the following restrictions:
     * - Queue size must be a multiple of cache line size to prevent false sharing between adjacent queues
     * - Head and tail must be a cache line apart to prevent false sharing
     */
    explicit Queue() noexcept : slots_(), head_and_free_cnt_({0U, static_cast<uint16_t>(NSlots)}), tail_({0U, 0U})
    {
        static_assert(sizeof(Queue) % cacheLineSize == 0UL,
                      "Queue size must be a multiple of cache line size to "
                      "prevent false sharing between adjacent queues");
        static_assert(offsetof(Queue, tail_) - offsetof(Queue, head_and_free_cnt_) == cacheLineSize,
                      "Head and tail must be a cache line apart to prevent false sharing");
        // First seq must be initialized with something different from 0,
        // otherwise it looks like it already provides a value.
        slots_[0].seq_.store(1U, std::memory_order_relaxed);
    }

    /** @brief Copy constructor not allowed. */
    Queue(const Queue&) = delete;

    /** @brief Move constructor not allowed. */
    Queue(Queue&&) = delete;

    /** @brief Destructor. */
    ~Queue() noexcept = default;

    /** @brief Copy assignment operator not allowed. */
    Queue& operator=(const Queue&) = delete;

    /** @brief Move assignment operator not allowed. */
    Queue& operator=(Queue&&) = delete;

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

    /**
     * @brief Try to emplace an item.
     *
     * @return ReturnCode
     * kOk: successful
     * kQueueFull: Queue is full
     * kQueueStateCorrupt: tail or head is corrupted (protection check)
     */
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

                uint16_t freeSlots{static_cast<uint16_t>(
                    static_cast<uint16_t>(NSlots) - static_cast<uint16_t>(head_and_free_cnt.seq() - tail.seq()))};
                new_head_and_free_cnt = head_and_free_cnt.inc_free_cnt(freeSlots);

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

        auto& slot = slots_[idx(static_cast<std::size_t>(head_and_free_cnt.seq()))];
        slot.template construct<T>(std::forward<Args>(args)...);
        // HINT:
        // We need release to make sure the slot is tagged written only after it is fully constructed.
        slot.seq_.store(static_cast<typename Slot::IntegralWrapper>(head_and_free_cnt.seq()), std::memory_order_release);

        if (SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD < PIPC_SA_DEFAULT_SOCKET_CAPACITY)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] no data loss because multiplying by PIPC_SA_DEFAULT_SOCKET_CAPACITY does not overflow.
            if ((getUsed() * PIPC_SA_DEFAULT_SOCKET_CAPACITY) >= (NSlots * SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD))
            {
                return ReturnCode::kQueueAlmostFull;
            }
        }

        return ReturnCode::kOk;
    }

    /** @brief Push a value into the queue. wrapper to try_emplace(). */
    // RULECHECKER_comment(1, 2, check_member_function_missing_static, "function cannot be static", false);
    template<typename T>
    ReturnCode try_push(const T& v) noexcept
    {
        return try_emplace<T>(v);
    }

    /**
     * @brief Pop from the queue
     *
     * @return ReturnCode
     * kOk: successful
     * kQueueEmpty: Queue is empty
     * kQueueStateCorrupt: tail or head is corrupted (protection check)
     */
    template<typename T>
    ReturnCode try_pop(T& v) noexcept
    {
        auto tail = tail_.load(std::memory_order_relaxed);

        auto& slot = slots_[idx(static_cast<std::size_t>(tail.seq()))];
        // HINT:
        // We need acquire to synchronize with the slot construction.
        auto turn = slot.seq_.load(std::memory_order_acquire);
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
     * @return ReturnCode
     * kOk: successful
     * kQueueEmpty: Queue is empty
     * kQueuePayloadCorrupt: slot copying failed
     *
     * @remark
     * Can only be used if the queue's content can be trusted, since
     * the slot is not copied!
     */
    template<typename T>
    ReturnCode try_peek(T*& v) noexcept
    {
        static_assert(sizeof(T) <= NMaxPayload, "The size of T must not be greater than the size of a slot.");
        // slot.storage_. Otherwise problems may arise when accessing v later.
        auto tail  = tail_.load(std::memory_order_relaxed);
        auto& slot = slots_[idx(tail.seq())];
        // HINT:
        // We need acquire to synchronize with the slot construction.
        auto turn = slot.seq_.load(std::memory_order_acquire);
        if (EXPECT_UNLIKELY(!tail.check() || !turn.check()))
        {
            return ReturnCode::kQueueStateCorrupt;
        }

        if (EXPECT_UNLIKELY(turn.get() != tail.seq()))
        {
            return ReturnCode::kQueueEmpty;
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The static_assert ensures that the size of type T does not exceed the size of the slot.storage_.
        Therefore, the following reinterpret-cast is well defined.
        */

        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "A storage pointer is converted into a pointer of T. See rationale.", true)
        v = reinterpret_cast<T*>(&slot.storage_);
        return ReturnCode::kOk;
    }

    /**
     * @brief Pop a value without further looking at it.
     *
     * Designed to be used together with try_peek, in case the tail's slot has
     * already been processed.
     *
     * @return ReturnCode
     * kOk: successful
     * kQueueStateCorrupt: tail is corrupted (protection check)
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

    /**
     * @brief Returns an approximation of the Queue fill level.
     *
     * @return True if the queue is approximately half full.
     */
    bool isHalfFull() const
    {
        return getUsed() > NSlots / 2U;
    }

    /**
     * @brief Gets the number of used slots.
     *
     * @return The number of used slots.
     */
    uint16_t getUsed() const
    {
        auto headIdx = idx(static_cast<std::size_t>(head_and_free_cnt_.load(std::memory_order_relaxed).seq()));
        auto tailIdx = idx(static_cast<std::size_t>(tail_.load(std::memory_order_relaxed).seq()));
        if (tailIdx > headIdx)
        {
            return static_cast<uint16_t>((NSlots - tailIdx) + headIdx);
        }
        // coverity[autosar_cpp14_a4_7_1_violation] no data loss because we check if headIdx > tailIdx before as a precondition for the current branch.
        return static_cast<uint16_t>(headIdx - tailIdx);

    }

    /** @brief Function to reset the Queue. */
    void reset()
    {
        overflowFlag_      = false;
        head_and_free_cnt_ = SeqAndCnt<QueueStateProtection>{0U, static_cast<uint16_t>(NSlots)};
        tail_              = SeqAndCnt<QueueStateProtection>{0U, 0U};
        // First seq must be initialized with something different from 0,
        // otherwise it looks like it already provides a value.
        slots_[0U].seq_.store(1U, std::memory_order_relaxed);
    }

private:
    /**
     * @brief Calculate the index in the slots_ array.
     * @return size_t the slot index
     */
    static constexpr size_t idx(size_t i) noexcept
    {
        return i % NSlots;
    }

    // RULECHECKER_comment(2, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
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
     * The flag can be set by the provider and reset by the consumer to
     * tell the consumer, that the producer failed to send a message
     * due to a queue overflow.
     */
    std::atomic<bool> overflowFlag_{false};
};

} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_QUEUE_HPP
