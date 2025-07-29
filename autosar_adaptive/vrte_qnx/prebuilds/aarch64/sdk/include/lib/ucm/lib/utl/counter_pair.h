//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/counter_pair.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/safe_value.h"

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__COUNTER_PAIR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__COUNTER_PAIR_H_

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @class CounterPair counter_pair.h ucm/lib/utl/counter_pair.h
/// @ingroup bosch_vrte_ucm_lib_utl
/// @brief The class binds a tuple of \ref SafeValue objects to represent
/// items/bytes/blocks.
///
/// The functionality provides a mechanism to keep together the counters for
/// items/bytes/blocks which is used throughout UCMS for keeping track of
/// various operations. It is left to the \ref SafeValue logic to perform
/// boundary/sanity checks for the requested arithmetic and assignment
/// operations.
///
template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
class CounterPair final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__CounterPair, ctor);
#endif

    /// @brief Index of the \ref SafeValue for items within the values array.
    constexpr static std::size_t items_idx{0U};

    /// @brief Index of the \ref SafeValue for bytes within the values array.
    constexpr static std::size_t bytes_idx{1U};

    /// @brief Index of the \ref SafeValue for blocks within the values array.
    constexpr static std::size_t blocks_idx{2U};

public:
    using value_type = T;

    /// @brief Deleted default constructor.
    explicit CounterPair() = delete;

    /// @brief Construct a data counter with initial maximum values.
    /// The CounterPair constructed sets the minumum and current values to zero,
    /// and the maximum values to the given arguments.
    /// @param items Inial maximum value for the items.
    /// @param bytes Inial maximum value for the bytes.
    /// @param blocks Inial maximum value for the blocks.
    explicit CounterPair(value_type items,
                         value_type bytes,
                         value_type blocks) noexcept
        : values_{{SafeValue<T>{0, 0, items},
                   SafeValue<T>{0, 0, bytes},
                   SafeValue<T>{0, 0, blocks}}}
    {}
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    CounterPair(CounterPair&&) noexcept = default;
    CounterPair(const CounterPair&) noexcept = default;

    CounterPair& operator=(CounterPair&&) noexcept = default;
    CounterPair& operator=(const CounterPair&) noexcept = default;

    ~CounterPair() = default;

    /// @brief Read accessor for the current value of the items variable.
    /// @return The current value held in the items variable.
    T cur_items() const noexcept { return values_[items_idx].cval(); }

    /// @brief Read accessor for the maximum value of the items variable.
    /// @return The maximum value held in the items variable.
    T max_items() const noexcept { return values_[items_idx].vmax(); }

    /// @brief Read accessor for the current value of the bytes variable.
    /// @return The current value held in the bytes variable.
    T cur_bytes() const noexcept { return values_[bytes_idx].cval(); }

    /// @brief Read accessor for the maximum value of the bytes variable.
    /// @return The maximum value held in the bytes variable.
    T max_bytes() const noexcept { return values_[bytes_idx].vmax(); }

    /// @brief Read accessor for the maximum value of the blocks variable.
    /// @return The maximum value held in the blocks variable.
    T cur_blocks() const noexcept { return values_[blocks_idx].cval(); }

    /// @brief Read accessor for the maximum value of the blocks variable.
    /// @return The maximum value held in the blocks variable.
    T max_blocks() const noexcept { return values_[blocks_idx].vmax(); }

    // clang-format off

    /// @brief Write accessor for the current value of the items variable.
    /// @param value The new value for the current value of the items variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items(A value) noexcept
    { return values_[items_idx].cval_update(std::forward<A>(value)); }

    /// @brief Check if the current value of the items could be written.
    /// @param value The new value for the current value of the items variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_check(A value) noexcept
    { return values_[items_idx].cval_check(std::forward<A>(value)); }

    /// @brief Write accessor for the maximum value of the items variable.
    /// @param value The new value for the maximum value of the items variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items(A value) noexcept
    { return values_[items_idx].vmax_update(std::forward<A>(value)); }

    /// @brief Check if the maximum value of the items could be written.
    /// @param value The new value for the maximum value of the items variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_check(A value) noexcept
    { return values_[items_idx].vmax_check(std::forward<A>(value)); }

    /// @brief Write accessor for the current value of the bytes variable.
    /// @param value The new value for the current value of the bytes variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes(A value) noexcept
    { return values_[bytes_idx].cval_update(std::forward<A>(value)); }

    /// @brief Check if the current value of the bytes could be written.
    /// @param value The new value for the current value of the bytes variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_check(A value) noexcept
    { return values_[bytes_idx].cval_check(std::forward<A>(value)); }

    /// @brief Write accessor for the maximum value of the bytes variable.
    /// @param value The new value for the maximum value of the bytes variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes(A value) noexcept
    { return values_[bytes_idx].vmax_update(std::forward<A>(value)); }

    /// @brief Check if the maximum value of the bytes could be written.
    /// @param value The new value for the maximum value of the bytes variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_check(A value) noexcept
    { return values_[bytes_idx].vmax_check(std::forward<A>(value)); }

    /// @brief Write accessor for the current value of the blocks variable.
    /// @param value The new value for the current value of the blocks variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks(A value) noexcept
    { return values_[blocks_idx].cval_update(std::forward<A>(value)); }

    /// @brief Check if the current value of the blocks could be written.
    /// @param value The new value for the current value of the blocks variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_check(A value) noexcept
    { return values_[blocks_idx].cval_check(std::forward<A>(value)); }

    /// @brief Write accessor for the maximum value of the blocks variable.
    /// @param value The new value for the maximum value of the blocks variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks(A value) noexcept
    { return values_[blocks_idx].vmax_update(std::forward<A>(value)); }

    /// @brief Check if the maximum value of the blocks could be written.
    /// @param value The new value for the maximum value of the blocks variable.
    /// @return true If the new value is accepted, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_check(A value) noexcept
    { return values_[blocks_idx].vmax_check(std::forward<A>(value)); }

    /// @brief Add a value to the current value of the items variable.
    /// @param value The value to be added.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_pp(A value) noexcept
    { return values_[items_idx].cval_pp_safe(std::forward<A>(value)); }

    /// @brief Add a value to the current value of the bytes variable.
    /// @param value The value to be added.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_pp(A value) noexcept
    { return values_[bytes_idx].cval_pp_safe(std::forward<A>(value)); }

    /// @brief Add a value to the current value of the blocks variable.
    /// @param value The value to be added.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_pp(A value) noexcept
    { return values_[blocks_idx].cval_pp_safe(std::forward<A>(value)); }

    /// @brief Subtract a value from the current value of the items variable.
    /// @param value The value to be subtracted.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_mm(A value) noexcept
    { return values_[items_idx].cval_mm_safe(std::forward<A>(value)); }

    /// @brief Subtract a value from the current value of the bytes variable.
    /// @param value The value to be subtracted.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_mm(A value) noexcept
    { return values_[bytes_idx].cval_mm_safe(std::forward<A>(value)); }

    /// @brief Subtract a value from the current value of the blocks variable.
    /// @param value The value to be subtracted.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_mm(A value) noexcept
    { return values_[blocks_idx].cval_mm_safe(std::forward<A>(value)); }

    /// @brief Add a value to the maximum value of the items variable.
    /// @param value The value to be added.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_pp(A value) noexcept
    { return values_[items_idx].vmax_pp_safe(std::forward<A>(value)); }

    /// @brief Add a value to the maximum value of the bytes variable.
    /// @param value The value to be added.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_pp(A value) noexcept
    { return values_[bytes_idx].vmax_pp_safe(std::forward<A>(value)); }

    /// @brief Add a value to the maximum value of the blocks variable.
    /// @param value The value to be added.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_pp(A value) noexcept
    { return values_[blocks_idx].vmax_pp_safe(std::forward<A>(value)); }

    /// @brief Subtract a value from the maximum value of the items variable.
    /// @param value The value to be subtracted.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_mm(A value) noexcept
    { return values_[items_idx].vmax_mm_safe(std::forward<A>(value)); }

    /// @brief Subtract a value from the maximum value of the bytes variable.
    /// @param value The value to be subtracted.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_mm(A value) noexcept
    { return values_[bytes_idx].vmax_mm_safe(std::forward<A>(value)); }

    /// @brief Subtract a value from the maximum value of the blocks variable.
    /// @param value The value to be subtracted.
    /// @return true If the operations is success, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_mm(A value) noexcept
    { return values_[blocks_idx].vmax_mm_safe(std::forward<A>(value)); }

    /// @brief Check if adding a value to the current value of the items
    /// variable will succeed.
    /// @param value The value to be added.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_pp_check(A value) const noexcept
    { return values_[items_idx].cval_pp_check(std::forward<A>(value)); }

    /// @brief Check if adding a value to the current value of the bytes
    /// variable will succeed.
    /// @param value The value to be added.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_pp_check(A value) const noexcept
    { return values_[bytes_idx].cval_pp_check(std::forward<A>(value)); }

    /// @brief Check if adding a value to the current value of the blocks
    /// variable will succeed.
    /// @param value The value to be added.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_pp_check(A value) const noexcept
    { return values_[blocks_idx].cval_pp_check(std::forward<A>(value)); }

    /// @brief Check if subtracting a value from the current value of the items
    /// variable will succeed.
    /// @param value The value to be subtracted.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_mm_check(A value) const noexcept
    { return values_[items_idx].cval_mm_check(std::forward<A>(value)); }

    /// @brief Check if subtracting a value from the current value of the bytes
    /// variable will succeed.
    /// @param value The value to be subtracted.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_mm_check(A value) const noexcept
    { return values_[bytes_idx].cval_mm_check(std::forward<A>(value)); }

    /// @brief Check if subtracting a value from the current value of the blocks
    /// variable will succeed.
    /// @param value The value to be subtracted.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_mm_check(A value) const noexcept
    { return values_[blocks_idx].cval_mm_check(std::forward<A>(value)); }

    /// @brief Check if adding a value to the maximum value of the items
    /// variable will succeed.
    /// @param value The value to be added.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_pp_check(A value) const noexcept
    { return values_[items_idx].vmax_pp_check(std::forward<A>(value)); }

    /// @brief Check if adding a value to the maximum value of the bytes
    /// variable will succeed.
    /// @param value The value to be added.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_pp_check(A value) const noexcept
    { return values_[bytes_idx].vmax_pp_check(std::forward<A>(value)); }

    /// @brief Check if adding a value to the maximum value of the blocks
    /// variable will succeed.
    /// @param value The value to be added.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_pp_check(A value) const noexcept
    { return values_[blocks_idx].vmax_pp_check(std::forward<A>(value)); }

    /// @brief Check if subtracting a value from the maximum value of the items
    /// variable will succeed.
    /// @param value The value to be subtracted.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_mm_check(A value) const noexcept
    { return values_[items_idx].vmax_mm_check(std::forward<A>(value)); }

    /// @brief Check if subtracting a value from the maximum value of the bytes
    /// variable will succeed.
    /// @param value The value to be subtracted.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_mm_check(A value) const noexcept
    { return values_[bytes_idx].vmax_mm_check(std::forward<A>(value)); }

    /// @brief Check if subtracting a value from the maximum value of the bytes
    /// variable will succeed.
    /// @param value The value to be subtracted.
    /// @return true If the operations will succeed, false - otherwise.
    /// @note The operation is performed by the underlying \ref SafeValue.
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_mm_check(A value) const noexcept
    { return values_[blocks_idx].vmax_mm_check(std::forward<A>(value)); }
    // clang-format on

    /// @brief Calculate and return the ratio (curvalue * 100) / maxvalue for
    /// the items variable.
    /// @return The calculated value.
    /// @note Zero is returned if maxvalue == 0.
    unsigned items_percentage() const noexcept
    {
        return percentage(cur_items(), max_items());
    }

    /// @brief Calculate and return the ratio (curvalue * 100) / maxvalue for
    /// the bytes variable.
    /// @return The calculated value.
    /// @note Zero is returned if maxvalue == 0.
    unsigned bytes_percentage() const noexcept
    {
        return percentage(cur_bytes(), max_bytes());
    }

    /// @brief Calculate and return the ratio (curvalue * 100) / maxvalue for
    /// the blocks variable.
    /// @return The calculated value.
    /// @note Zero is returned if maxvalue == 0.
    unsigned blocks_percentage() const noexcept
    {
        return percentage(cur_blocks(), max_blocks());
    }

private:
    std::array<SafeValue<T>, 3> values_;

    /// @brief Calculate and return the ratio (cur_val * 100) / max_val for
    /// the input arguments.
    /// @note Zero is returned if max_val == 0.
    static unsigned percentage(T cur_val, T max_val) noexcept
    {
        unsigned res{0U};
        if (max_val == static_cast<T>(0)) {
            return 0U;
        }
        if (not fun::mul_overflow(cur_val, 100U, &res)) {
            static_cast<void>(fun::safe_cast(res, res / max_val));
        }
        return res;
    }

};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__COUNTER_PAIR_H_
