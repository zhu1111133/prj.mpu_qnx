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

/// @file         ucm/lib/rte/stm/fg_state.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_STATE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_STATE_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/system_error.h"
#include "ucm/generic_error.h"
#include "ucm/lib/log/ref_logger.h"

/// @defgroup bosch_vrte_ucm_lib_rte_stm__FG_State__ut Function group state
/// @ingroup bosch_vrte_ucm_lib_rte_stm__ut
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

/// @brief State for a function group.
///
/// The state for a FG is currently represented as a string. In contrast to an
/// enum this gives a better flexibility in future - one does not need to
/// change the state type, but make the transformation at the actual call
/// to STM.
class FG_State final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_stm__FG_State, CTor);
    FRIEND_TEST(Test__ucm_lib_stm__FG_State, Operator);
#endif
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static bool constructible{
        std::is_nothrow_constructible<fun::string>::value};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static bool move_assignable{
        std::is_nothrow_move_assignable<fun::string>::value};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static bool copy_assignable{
        std::is_nothrow_copy_assignable<fun::string>::value};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static bool move_constructible{
        std::is_nothrow_move_constructible<fun::string>::value};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static bool copy_constructible{
        std::is_nothrow_copy_constructible<fun::string>::value};

public:
    /// @brief Construct a function group state object.
    explicit FG_State() noexcept(constructible) = default;

    /// @brief Construct a function group state object
    /// @param value The initial value for the state
    explicit FG_State(fun::string&& value) noexcept(move_constructible)
        : value_(std::move(value))
    {}

    /// @brief Construct a function group state object
    /// @param value The initial value for the state
    explicit FG_State(const fun::string& value) noexcept(copy_constructible)
        : value_{value}
    {}

    FG_State(FG_State&&) noexcept(move_constructible)      = default;
    FG_State(FG_State const&) noexcept(copy_constructible) = default;

    FG_State& operator=(FG_State&&) noexcept(move_assignable)      = default;
    FG_State& operator=(FG_State const&) noexcept(copy_assignable) = default;

    ~FG_State() = default;

    /// @brief Evaluate FG_State in boolean context.
    /// The operator is helper to check if the state value is valid.
    explicit operator bool() const noexcept;

    /// @brief Set value for the state object.
    /// @param value The new value for the state.
    void value(fun::string&& value) noexcept(move_assignable);

    /// @brief Accessor for the value of the state object.
    const fun::string& value() const noexcept;

private:
    fun::string value_{};  ///< Value of the state object.
};

inline FG_State::operator bool() const noexcept
{
    return not value_.empty();
}

inline void FG_State::value(fun::string&& newval) noexcept(move_assignable)
{
    value_ = std::move(newval);
}

inline const fun::string& FG_State::value() const noexcept
{
    return value_;
}

inline bool operator==(const FG_State& lhs, const FG_State& rhs)
{
    return lhs.value() == rhs.value();
}

inline bool operator!=(const FG_State& lhs, const FG_State& rhs)
{
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const FG_State& state) noexcept;

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::stm::FG_State>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::stm::FG_State& state) const noexcept
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        return std::hash<std::string>{}(std::string{state.value().c_str()});
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct equal_to<bosch::vrte::ucm::lib::rte::stm::FG_State>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_State& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_State& rhs) const
    {
        return lhs == rhs;
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct less<bosch::vrte::ucm::lib::rte::stm::FG_State>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_State& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_State& rhs) const
    {
        return lhs.value() < rhs.value();
    }
};
}  // namespace std

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_STATE_H_
