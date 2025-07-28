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

/// @file         ucm/lib/err/code.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__CODE_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__CODE_H_

#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/types.h"
#include "ucm/lib/err/domain.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

/// @brief Encapsulation of an error code.
/// An Code contains a raw error code value and an error domain.
/// The raw error code value is specific to this error domain.
class Code final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_err__Code, CTor);
#endif

public:
    /// @brief Constructs a new Code instance with parameters.
    /// This constructor does not participate in overload resolution unless
    /// @a _Value is an enum type.
    /// @tparam _Value  an enum type that contains error code values
    /// @param  errc  a domain-specific error code value
    // RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    constexpr Code(_Value errc) noexcept : Code(make_error_code(errc))
    {}

    /// @brief Constructs a new Code instance with parameters.
    /// @param value  a domain-specific error code value
    /// @param domain  the ErrorDomain associated with @a value
    constexpr Code(value_type value, const Domain& domain) noexcept
        : domain_{&domain}, value_{value}
    {}

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    constexpr Code(Code&&)      = default;
    constexpr Code(const Code&) = default;

    constexpr Code& operator=(Code&&)      = default;
    constexpr Code& operator=(const Code&) = default;

    ~Code() = default;

    constexpr void value(value_type newval) noexcept { value_ = newval; }

    /// @brief Returns the raw error code value.
    /// @returns the raw error code value
    constexpr value_type value() const noexcept { return value_; }

    /// @brief Returns the domain with which this Code is associated.
    /// @returns the ErrorDomain
    constexpr const Domain& domain() const noexcept { return *domain_; }

    /// @brief Returns a textual representation of this Code.
    /// @returns the error message text
    const char* message() const noexcept { return domain().message(value()); }

private:
    const Domain* domain_;
    value_type value_;
};

inline bool operator==(const Code& lhs, const Code& rhs)
{
    return (lhs.value() == rhs.value()) && (lhs.domain() == rhs.domain());
}

inline bool operator!=(const Code& lhs, const Code& rhs)
{
    return !(lhs == rhs);
}

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__CODE_H_
