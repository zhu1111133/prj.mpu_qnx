// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/utl/safe_value.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#include <array>
#include <cstdint>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__SAFE_VALUE_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__SAFE_VALUE_H_

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @class SafeValue safe_value.h ucm/lib/utl/safe_value.h
/// @ingroup bosch_vrte_ucm_lib_utl
/// @brief The class keeps together a value and its limits.
///
/// The class provides a mechanism to store a value and its minimum and maximum
/// limits together. Furthermore the class provides methods for setting these
/// values while always keeping the rule minvalue <= value <= maxvalue true.
/// Addition and subtraction arithmetic operations are defined, performing
/// checks, so that the rule minvalue <= value <= maxvalue is always true.
/// Checks for overflow/underrun are also performed. The operands must always
/// be non-negative. The class is implemented as a template, valid for any
/// integral type. No subsequent casts are required while performing operations
/// on the SafeValue.
///
template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
class SafeValue final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__Counter, ctor);
    FRIEND_TEST(Test__ucm_lib_utl__Counter, accessors);
    FRIEND_TEST(Test__ucm_lib_utl__Counter, op_check);
#endif

    /// @brief Index of the value within the values array.
    constexpr static std::size_t cval_idx{0U};

    /// @brief Index of the minimum value within the values array.
    constexpr static std::size_t vmin_idx{1U};

    /// @brief Index of the maximum value within the values array.
    constexpr static std::size_t vmax_idx{2U};

    /// @brief Adjust the values to obey minvalue <= value <= maxvalue rule.
    /// @note The mechanism provided is to gurantee that the rules are followed,
    /// but the user of the class should always take care that these rules are
    /// not violated during construction anyway. This is just a last resort
    /// operation.
    static void ctor_adjust(std::array<T, 3>& data) noexcept
    {
        if (data[vmin_idx] > data[vmax_idx]) {
            data[vmin_idx] = data[vmax_idx];
        }
        if (data[cval_idx] > data[vmax_idx]) {
            data[cval_idx] = data[vmax_idx];
        }
        if (data[cval_idx] < data[vmin_idx]) {
            data[cval_idx] = data[vmin_idx];
        }
    }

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

    /// @brief Minimum value for the underlying type.
    constexpr static value_type min_value{std::numeric_limits<T>::min()};

    /// @brief Maximum value for the underlying type.
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static value_type max_value{std::numeric_limits<T>::max()};

    // clang-format off
    /// @brief Check if a tripplet of values is sane.
    template<typename A, typename B, typename C,
        std::enable_if_t<std::is_integral<A>::value &&
                         std::is_integral<B>::value &&
                         std::is_integral<C>::value, bool> = true>
    static bool is_sane(A v_min, B c_val, C v_max) noexcept
    {
        if (fun::gt(v_min, v_max)) {
            return false;
        }
        if (fun::lt(c_val, v_min)) {
            return false;
        }
        if (fun::gt(c_val, v_max)) {
            return false;
        }
        return true;
    }
    // clang-format on

    /// @brief Construct an object with zero value and max/min values for the
    /// type as limits.
    SafeValue() noexcept
    {
        data_[cval_idx] = 0;
        data_[vmin_idx] = min_value;
        data_[vmax_idx] = max_value;
        ctor_adjust(data_);
    }

    /// @brief Construct an object with  max/min values for the type as limits.
    /// @param value The initial value stored in the container.
    explicit SafeValue(T value) noexcept
    {
        data_[cval_idx] = value;
        data_[vmin_idx] = min_value;
        data_[vmax_idx] = max_value;
        ctor_adjust(data_);
    }

    /// @brief Construct an object for a value with limits.
    /// @param value The initial value stored in the container.
    /// @param minval The minimum value for the container.
    /// @param maxval The maximum value for the container.
    explicit SafeValue(T value, T minval, T maxval) noexcept
    {
        data_[cval_idx] = value;
        data_[vmin_idx] = minval;
        data_[vmax_idx] = maxval;
        ctor_adjust(data_);
    }

    /// @brief Read accessor for the current value.
    /// @return The current value hold in the container.
    T cval() const noexcept { return data_[cval_idx]; }

    /// @brief Read accessor for the minimum value.
    /// @return The minimum value hold in the container.
    T vmin() const noexcept { return data_[vmin_idx]; }

    /// @brief Read accessor for the maximum value.
    /// @return The maximum value hold in the container.
    T vmax() const noexcept { return data_[vmax_idx]; }

    // clang-format off
    /// @brief Check if a tripplet of values is sane.
    template<typename U,
        std::enable_if_t<std::is_integral<U>::value, bool> = true>
    bool check_range(U value) const noexcept
    { return not fun::gt(value, vmax()) and not fun::lt(value, vmin()); }

    // clang-format off
    /// @brief Write accessor for the current value.
    /// @param value The new value to be assigned.
    /// @note The method bypasses the safety checks. It's merely provided for
    /// flexibility/speed optimisation and the user should always take care not
    /// to violate the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    void cval(A value) noexcept { data_[cval_idx] = static_cast<T>(value); }

    /// @brief Write accessor for the minimum value.
    /// @param value The new value to be assigned.
    /// @note The method bypasses the safety checks. It's merely provided for
    /// flexibility/speed optimisation and the user should always take care not
    /// to violate the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    void vmin(A value) noexcept { data_[vmin_idx] = static_cast<T>(value); }

    /// @brief Write accessor for the maximum value.
    /// @param value The new value to be assigned.
    /// @note The method bypasses the safety checks. It's merely provided for
    /// flexibility/speed optimisation and the user should always take care not
    /// to violate the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    void vmax(A value) noexcept { data_[vmax_idx] = static_cast<T>(value); }

    /// @brief Check if the new current value will not violate the
    /// minval <= value <= maxval rule.
    /// @param value The new value to be assigned.
    /// @return, true If the new value fits, false - otherwise.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_check(A value) const noexcept
    {
        if (fun::lt(value, vmin()) or fun::gt(value, vmax())) {
            return false;
        }
        return true;
    }

    /// @brief Check if the new minimum value will not violate the
    /// minval <= value <= maxval rule.
    /// @param value The new value to be assigned.
    /// @return, true If the new value fits, false - otherwise.
    template<typename A,
        std::enable_if_t<(std::is_integral<A>::value), bool> = true>
    bool vmin_check(A value) const noexcept
    {
        if (fun::lt(value, 0) or fun::gt(value, vmax())) {
            return false;
        }
        if (fun::gt(value, cval())) {
            return false;
        }
        return true;
    }

    /// @brief Check if the new maximum value will not violate the
    /// minval <= value <= maxval rule.
    /// @param value The new value to be assigned.
    /// @return, true If the new value fits, false - otherwise.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_check(A value) const noexcept
    {
        if (fun::gt(value, max_value) or fun::lt(value, vmin())) {
            return false;
        }
        if (fun::lt(value, cval())) {
            return false;
        }
        return true;
    }

    /// @brief Update the current value.
    /// @param value The new value to be assigned.
    /// @return, true If the new value is accepted, false - otherwise.
    /// @note Check is performed to assure new value does not violate the
    /// minval <= value <= maxval rule.4
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_update(A value) noexcept
    {
        if (not cval_check(value)) {
            return false;
        }
        cval(static_cast<T>(value));
        return true;
    }

    /// @brief Update the minimum value.
    /// @param value The new value to be assigned.
    /// @return, true If the new value is accepted, false - otherwise.
    /// @note Check is performed to assure new value does not violate the
    /// minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_update(A value) noexcept
    {
        if (not vmin_check(value)) {
            return false;
        }
        vmin(static_cast<T>(value));
        return true;
    }

    /// @brief Update the maximum value.
    /// @param value The new value to be assigned.
    /// @return, true If the new value is accepted, false - otherwise.
    /// @note Check is performed to assure new value does not violate the
    /// minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_update(A value) noexcept
    {
        if (not vmax_check(value)) {
            return false;
        }
        vmax(static_cast<T>(value));
        return true;
    }

    /// @brief Check if adding to the current value is possible.
    /// @param value The new value to be added.
    /// @param temp Temporary storage for the result of the addition.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_pp_check(A value, T &temp) const noexcept
    {
        if (value >= static_cast<A>(0)) {
            if (fun::add_overflow(cval(), value, &temp)) {
                return false;
            }
            if (temp > vmax()) {
                return false;
            }
            return true;
        }
        return false;
    }

    /// @brief Check if subtracting from the current value is possible.
    /// @param value The new value to be added.
    /// @param temp Temporary storage for the result of the addition.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_mm_check(A value, T &temp) const noexcept
    {
        if (value >= static_cast<A>(0)) {
            if (fun::sub_overflow(cval(), value, &temp)) {
                return false;
            }
            if (temp < vmin()) {
                return false;
            }
            return true;
        }
        return false;
    }

    /// @brief Check if adding to the current value is possible.
    /// @param value The new value to be added.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_pp_check(A value) const noexcept
    {
        T temp{0};
        return cval_pp_check(std::forward<A>(value), temp);
    }

    /// @brief Check if subtracting from the current value is possible.
    /// @param value The new value to be added.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_mm_check(A value) const noexcept
    {
        T temp{0};
        return cval_mm_check(std::forward<A>(value), temp);
    }

    /// @brief Add to the current value if possible.
    /// @param value The new value to be added.
    /// @return true If the operation is successful, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_pp_safe(A value) noexcept
    {
        T temp{static_cast<T>(0)};
        if (cval_pp_check(std::forward<A>(value), temp)) {
            cval(temp);
            return true;
        }
        return false;
    }

    /// @brief Subtract from the current value if possible.
    /// @param value The new value to be subtracted.
    /// @return true If the operation is successful, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cval_mm_safe(A value) noexcept
    {
        T temp{0U};
        if (cval_mm_check(std::forward<A>(value), temp)) {
            cval(temp);
            return true;
        }
        return false;
    }

    /// @brief Check if adding to the minimum value is possible.
    /// @param value The new value to be added.
    /// @param temp Temporary storage for the result of the addition.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_pp_check(A value, T &temp) const noexcept
    {
        if (value >= 0) {
            if (fun::add_overflow(vmin(), value, &temp)) {
                return false;
            }
            if (temp > vmax() or fun::gt(temp, cval())) {
                return false;
            }
            return true;
        }
        return false;
    }

    /// @brief Check if subtracting from the minimum value is possible.
    /// @param value The new value to be added.
    /// @param temp Temporary storage for the result of the addition.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_mm_check(A value, T &temp) const noexcept
    {
        if (value >= 0) {
            if (fun::sub_overflow(vmin(), value, &temp)) {
                return false;
            }
            return true;
        }
        return false;
    }

    /// @brief Check if adding to the minimum value is possible.
    /// @param value The new value to be added.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_pp_check(A value) const noexcept
    {
        T temp{0};
        return vmin_pp_check(std::forward<A>(value), temp);
    }

    /// @brief Check if subtracting from the minimum value is possible.
    /// @param value The new value to be added.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_mm_check(A value) const noexcept
    {
        T temp{0};
        return vmin_mm_check(std::forward<A>(value), temp);
    }

    /// @brief Add to the minimum value if possible.
    /// @param value The new value to be added.
    /// @return true If the operation is successful, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_pp_safe(A value) noexcept
    {
        T temp{0};
        if (vmin_pp_check(value, temp)) {
            vmin(temp);
            return true;
        }
        return false;
    }

    /// @brief Subtract from the minimum value if possible.
    /// @param value The new value to be subtracted.
    /// @return true If the operation is successful, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmin_mm_safe(A value) noexcept
    {
        T temp{0};
        if (vmin_mm_check(value, temp)) {
            vmin(temp);
            return true;
        }
        return false;
    }

    /// @brief Check if adding to the maximum value is possible.
    /// @param value The new value to be added.
    /// @param temp Temporary storage for the result of the addition.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_pp_check(A value, T &temp) const noexcept
    {
        if (value >= 0U) {
            if (fun::add_overflow(vmax(), value, &temp)) {
                return false;
            }
            return true;
        }
        return false;
    }

    /// @brief Check if subtracting from the maximum value is possible.
    /// @param value The new value to be added.
    /// @param temp Temporary storage for the result of the addition.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_mm_check(A value, T &temp) const noexcept
    {
        if (value >= 0) {
            if (fun::sub_overflow(vmax(), value, &temp)) {
                return false;
            }
            if (temp < vmin() or fun::lt(temp, cval())) {
                return false;
            }
            return true;
        }
        return false;
    }

    /// @brief Check if adding to the maximum value is possible.
    /// @param value The new value to be added.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_pp_check(A value) const noexcept
    {
        T temp{0};
        return vmax_pp_check(std::forward<A>(value), temp);
    }

    /// @brief Check if subtracting from the maximum value is possible.
    /// @param value The new value to be added.
    /// @return true If the operation will succeed, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_mm_check(A value) const noexcept
    {
        T temp{0};
        return vmax_mm_check(std::forward<A>(value), temp);
    }

    /// @brief Add to the maximum value if possible.
    /// @param value The new value to be added.
    /// @return true If the operation is successful, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_pp_safe(A value) noexcept
    {
        T temp{0U};
        if (vmax_pp_check(value, temp)) {
            vmax(temp);
            return true;
        }
        return false;
    }

    /// @brief Subtract from the maximum value if possible.
    /// @param value The new value to be subtracted.
    /// @return true If the operation is successful, false - otherwise.
    /// @note Check is performed to assure that the operation does not violate
    /// the minval <= value <= maxval rule.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool vmax_mm_safe(A value) noexcept
    {
        T temp{0};
        if (vmax_mm_check(value, temp)) {
            vmax(temp);
            return true;
        }
        return false;
    }
    // clang-format on

private:
    std::array<value_type, 3> data_{};
};

/// @}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__SAFE_VALUE_H_
