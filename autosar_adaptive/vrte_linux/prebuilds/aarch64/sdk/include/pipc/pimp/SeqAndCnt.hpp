/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PIMP_SEQANDCNT_HPP
#define PIPC_PIMP_SEQANDCNT_HPP

#include "pipc/e2e/Trusted.hpp"

#include <cstdint>
#include <stdint.h>

namespace pipc
{
namespace pimp
{
/**
 * @brief Sequence and Counter, summarized in a struct for atomic access.
 *
 * The same class is used for both head_seq|free_cnt and tail_seq_read_cnt in
 * some of the queue implementations. It contains methods for both of the
 * variables.
 *
 * @remark
 * This class is hand-crafted to reduce the no. of required instructions for
 * increments and decrements, as they are done in a critical path in case of
 * high contention.
 * It makes use of the fact, that only the index can overflow
 * but not the count variable.
 * Both seq and cnt are stored in a 32-bit variable, seq being in the upper
 * 16-bit and cnt in the lower 16-bit.
 *
 */
template<e2e::E2EProtection Trust>
class SeqAndCnt;

template<>
class SeqAndCnt<e2e::E2EProtection::kNone>
{
public:
    /** @brief Default constructor. */
    constexpr SeqAndCnt(uint32_t index = 0U, uint32_t count = 0U) noexcept : storage_(static_cast<uint32_t>(static_cast<uint32_t>(index << 16U) | count))
    {
    }

    /** @brief Get the Sequence value. */
    uint16_t seq()
    {
        return static_cast<uint16_t>(storage_ >> 16U);
    }

    /** @brief Get the Count value. */
    uint16_t cnt()
    {
        return static_cast<uint16_t>(storage_ & 0xFFFFU);
    }

    /** @brief Calculate & return the next head index and free count. */
    SeqAndCnt next_head()
    {
        auto tmp = *this;
        // Add one to head index, subtract one from free cnt
        tmp.storage_ -= 0xFFFF0001;
        return tmp;
    }

    /** @brief Calculate & return the next tail index and read count. */
    SeqAndCnt next_tail()
    {
        auto tmp = *this;
        // Add one to tail index
        tmp.storage_ += 0x00010000U;
        return tmp;
    }

    /** @brief Calculate & return higher free count. */
    SeqAndCnt inc_free_cnt(uint16_t n)
    {
        auto tmp = *this;
        // Add only to free count
        tmp.storage_ += n;
        return tmp;
    }

    /** @brief Check if the size of this class is maximum 8 Byte. */
    constexpr bool check()
    {
        return true;
        static_assert(sizeof(SeqAndCnt) <= 8UL, "Must be 8 Byte or less to support lock-free atomics.");
    }

private:
    /** @brief The storage for the Sequence and Counter values.
     *
     * The high 2 bytes from the storage represents the Sequence value and the low 2 bytes represents the Count value.
     */
    uint32_t storage_;
};

template<>
class SeqAndCnt<e2e::E2EProtection::kInverse>
{
public:
    /** @brief Default constructor. */
    constexpr SeqAndCnt(uint32_t index = 0U, uint32_t count = 0U) noexcept
        : storage_(static_cast<uint32_t>(static_cast<uint32_t>(index << 16U) | count)), inverse_(~storage_)
    {
    }

    /** @brief Get the Sequence value. */
    uint16_t seq()
    {
        return static_cast<uint16_t>(storage_ >> 16U);
    }

    /** @brief Get the Count value. */
    uint16_t cnt()
    {
        return static_cast<uint16_t>(storage_ & 0xFFFFU);
    }

    /** @brief Calculate & return the next head index and free count. */
    SeqAndCnt next_head()
    {
        auto tmp = *this;
        // Add one to head index, subtract one from free cnt
        tmp.storage_ -= 0xFFFF0001;
        tmp.inverse_ = ~tmp.storage_;
        return tmp;
    }

    /** @brief Calculate & return the next tail index and read count. */
    SeqAndCnt next_tail()
    {
        auto tmp = *this;
        // Add one to tail index
        tmp.storage_ += 0x00010000U;
        tmp.inverse_ = ~tmp.storage_;
        return tmp;
    }

    /** @brief Calculate & return higher free count. */
    SeqAndCnt inc_free_cnt(uint16_t n)
    {
        auto tmp = *this;
        // Add only to free count
        tmp.storage_ += n;
        tmp.inverse_ = ~tmp.storage_;
        return tmp;
    }

    /** @brief Check for storage corruption. */
    bool check()
    {
        return (storage_ == ~inverse_);
    }

private:
    /** @brief The storage for the Sequence and Counter values.
     *
     * The high 2 bytes from the storage represents the Sequence value and the low 2 bytes represents the Count value.
     */
    uint32_t storage_;
    /** @brief The inverse storage for the Sequence and Counter values.
     *
     * The inverse is used to compare against the actual storage, to have some protection in case of storage corruption.
     */
    uint32_t inverse_;
};

} // namespace pimp
} // namespace pipc

#endif // PIPC_PIMP_SEQANDCNT_HPP
