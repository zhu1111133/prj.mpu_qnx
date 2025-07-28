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

#ifndef PIPC_QUEUE_INTERNAL_SLOTWITHSEQCNT_HPP
#define PIPC_QUEUE_INTERNAL_SLOTWITHSEQCNT_HPP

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
 * @brief Slot with a sequence counter.
 *
 * @tparam T the storage type.
 * @tparam CacheAligned true or false, aligns the storage or not.
 */
template<typename T, bool CacheAligned = true>
struct SlotWithSeqCnt final
{
    /** @brief Default constructor. */
    SlotWithSeqCnt() noexcept : turn_(0UL)
    {
    }

    /** @brief Copy constructor not allowed. */
    SlotWithSeqCnt(const SlotWithSeqCnt&) = delete;

    /** @brief Move constructor not allowed. */
    SlotWithSeqCnt(SlotWithSeqCnt&&) = delete;

    /** @brief Destructor. */
    ~SlotWithSeqCnt() noexcept
    {
        // Destroy if an element is still present
        if ((turn_ & 1UL) != 0U)
        {
            destroy();
        }
    }

    /** @brief Copy assignment operator not allowed. */
    SlotWithSeqCnt& operator=(const SlotWithSeqCnt&) = delete;

    /** @brief Move assignment operator not allowed. */
    SlotWithSeqCnt& operator=(SlotWithSeqCnt&&) = delete;

    /** @brief Construct an object in-place. */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "the placement new is a non-const operation", false) */
    // clang-format on
    template<typename... Args>
    void construct(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        new (&storage_) T(std::forward<Args>(args)...);
    }

    /** @brief Storage destructor. */
    void destroy() noexcept
    {
        static_assert(std::is_nothrow_destructible<T>::value, "T must be nothrow destructible");
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The variable 'storage_' contains a correctly aligned piece of memory for the type 'T', with the size of
        sizeof(T). Therefore, the reference of the '&storage_' variable can be reinterpreted as 'T*' without hesitation.
        It lies in the responsibility of the caller to have constructed the object first.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The storage_object is reinterpreted as a template-T object. See rationale.", true) */
        // clang-format on
        reinterpret_cast<T*>(&storage_)->~T();
    }

    /** @brief Move storage. */
    T&& move() noexcept
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The variable 'storage_' contains a correctly aligned piece of memory for the type 'T', with the size of
        sizeof(T). Therefore, the content of the 'storage_' variable can be reinterpreted as R-Value object 'T&&'
        without hesitation. It lies in the responsibility of the caller to have constructed the object first.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The storage-variable is converted to an R-value reference. See rationale.", true) */
        // clang-format on
        return reinterpret_cast<T&&>(storage_);
    }

    /** @brief Used as a sync mechanism between emplace and pop. */
    alignas(utils::GetAlignment<size_t, CacheAligned>()) std::atomic<size_t> turn_;
    // clang-format off
    // RULECHECKER_comment(3, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    // clang-format on
    /** @brief stores the values of the Queue. */
    typename std::aligned_storage<sizeof(T), alignof(T)>::type storage_{};
};
} // namespace internal
} // namespace queue
} // namespace pipc

#endif // PIPC_QUEUE_INTERNAL_SLOTWITHSEQCNT_HPP
