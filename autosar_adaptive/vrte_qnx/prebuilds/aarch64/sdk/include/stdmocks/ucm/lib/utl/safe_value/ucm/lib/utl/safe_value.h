//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/utl/safe_value/ucm/lib/utl/safe_value.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__SAFE_VALUE_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__SAFE_VALUE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/cpputils.h"

#include <array>
#include <cstdint>
#include <type_traits>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
class SafeValue final : virtual protected ucm::mock::Sequence
{
public:
    using value_type = T;

    // Nested class used to revert the counter to a previous state
    class Revert final
    {
    public:
        // Constructor that takes a pointer to the counter pair
        Revert(SafeValue<value_type>* value) noexcept
            : value_{value}
        {
            if (value_ != nullptr) {
                rev_value.vmax(value_->vmax());
                rev_value.vmin(value_->vmin());
                rev_value.cval(value_->cval());
            }
        }

        // Copy and move constructors and assignment operators are defaulted
        //Revert(Revert&)                  = default;

        // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Revert(Revert&&)                 = default;
        Revert(Revert const&)            = default;
        Revert& operator=(Revert&)       = default;
        Revert& operator=(Revert&&)      = default;
        Revert& operator=(const Revert&) = default;

        // Default destructor
        ~Revert()
        {
            if (value_ != nullptr) {
                value_->vmax(rev_value.vmax());
                value_->vmin(rev_value.vmin());
                value_->cval(rev_value.cval());
            }
        }

        // Commit the changes to the counter pair
        void commit() noexcept { value_ = nullptr; }

    private:
        SafeValue<value_type>* value_;
        SafeValue<value_type> rev_value{0, 0, 0};
    };

    constexpr static value_type min_value = std::numeric_limits<T>::min();
    constexpr static value_type max_value = std::numeric_limits<T>::max();

    // clang-format off
    template<typename A, typename B, typename C,
        std::enable_if_t<std::is_integral<A>::value &&
                         std::is_integral<B>::value &&
                         std::is_integral<C>::value, bool> = true>
    static bool is_sane(A, B, C) noexcept
    { return pop<bool>();  }
    // clang-format on

    SafeValue() noexcept {}

    explicit SafeValue(T) noexcept {}

    explicit SafeValue(T, T, T) noexcept {}

    T cval() const noexcept { return pop<T>(); }
    T vmin() const noexcept { return pop<T>(); }
    T vmax() const noexcept { return pop<T>(); }

    // clang-format off
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    void cval(A) noexcept { }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    void vmin(A) noexcept { }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    void vmax(A) noexcept { }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<(std::is_integral<A>::value), bool> = true>
    bool vmin_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_update(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_update(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_update(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_pp_check(A, T&) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_mm_check(A, T&) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_pp_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_mm_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_pp_safe(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_mm_safe(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_pp_check(A, T&) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_pp_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_mm_check(A, T&) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_mm_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_pp_safe(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_mm_safe(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_pp_check(A, T&) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_pp_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_mm_check(A, T&) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_mm_check(A) const noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_pp_safe(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_mm_safe(A) noexcept { return pop<bool>(); }
    // clang-format on
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__SAFE_VALUE_H_
