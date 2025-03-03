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

#ifndef PIPC_QUEUE_INTERNAL_SLOT_HPP
#define PIPC_QUEUE_INTERNAL_SLOT_HPP

#include "pipc/utils/CacheLineSize.hpp"

#include <atomic>
#include <memory>
#include <new> // std::hardware_destructive_interference_size

namespace pipc
{
namespace queue
{
namespace internal
{
/**
 * @brief Slot without a sequence counter.
 *
 * @tparam T Storage type.
 * @tparam CacheAligned true or false, aligns the storage or not.
 */
template<typename T, bool CacheAligned = true>
struct Slot
{
    /** @brief Construct an object in-place. */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "the placement new is a non-const operation", false) */
    // clang-format on
    template<typename... Args>
    inline void construct(Args&&... args) noexcept
    {
        new (&storage_) T(std::forward<Args>(args)...);
    }

    /** @brief Move storage. */
    inline T&& move() noexcept
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The variable 'storage_' contains a properly aligned piece of memory with the size of sizeof(T). Therefore, the
        content of the 'storage_' variable can be reinterpreted as R-Value object 'T&&' without hesitation.
        It lies in the responsibility of the caller to have constructed the object first.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The memory is reinterpreted as R-Value. See rationale.", true) */
        // clang-format on
        return reinterpret_cast<T&&>(storage_);
    }

    /** @brief stores the values of the Queue. */
    // clang-format off
    // RULECHECKER_comment(2, 2, check_union_object, "No possible workaround for not using this type of struct.", true)
    // clang-format on
    alignas(utils::GetAlignment<T, CacheAligned>())
        typename std::aligned_storage<sizeof(T), alignof(T)>::type storage_{};
};
} // namespace internal
} // namespace queue
} // namespace pipc

#endif // PIPC_QUEUE_INTERNAL_SLOT_HPP
