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

/// @file         ucm/error.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM__ERROR_H_
#define UCM_AAP_LIBRARY__UCM__ERROR_H_

#include <type_traits>
#include <system_error>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ara/core/result.h"
#include "ara/core/string_view.h"

#include "ucm/error_code.h"
#include "ucm/system_error.h"
#include "ucm/generic_error.h"
#include "ucm/lib/fun/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {

/// @brief UCM error class.
class OldError
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm__Error, CTor);
#endif

public:
    using Code     = ErrorCode;
    using Value    = err::value_type;
    using Domain   = ErrorDomain;
    using Context  = std::uint64_t;
    using Message  = ::ara::core::StringView;
    using Location = lib::fun::source_location;

    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    constexpr explicit OldError(
        const _Value& evalue, const Message& message = Message{""},
        const Context& context   = 0U,
        const Location& location = Location::current()) noexcept
        : code_{evalue}
        , message_{message}
        , context_{context}
        , location_{location}
    {}
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    constexpr explicit OldError(
        int syserr, const Domain& domain = sys::UCM_ErrorDomainSystem(),
        const Message& message = Message{""}, const Context& context = 0U,
        const Location& location = Location::current()) noexcept
        : code_{syserr, domain}
        , message_{message}
        , context_{context}
        , location_{location}
    {}
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    constexpr explicit OldError(
        const Value& evalue, const Domain& domain,
        const Message& message = Message{""}, const Context& context = 0U,
        const Location& location = Location::current()) noexcept
        : code_{evalue, domain}
        , message_{message}
        , context_{context}
        , location_{location}
    {}
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    constexpr explicit OldError(
        const Code& code, const Message& message = Message{""},
        const Context& context   = 0U,
        const Location& location = Location::current()) noexcept
        : code_{code}, message_{message}, context_{context}, location_{location}
    {}
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    constexpr OldError(OldError&&) noexcept       = default;
    constexpr OldError(OldError const&) noexcept  = default;

    OldError& operator=(OldError&&) noexcept      = delete;
    OldError& operator=(const OldError&) noexcept = delete;

    ~OldError()                                = default;

    constexpr const Code& code() const noexcept;
    constexpr const err::value_type& value() const noexcept;
    constexpr const Message& message() const noexcept;
    constexpr const Context& context() const noexcept;
    constexpr const Location& location() const noexcept;

    constexpr explicit operator bool() const noexcept
    {
        return !(code_.value() == 0);
    }

private:
    Code code_;          // error_code
    Message message_;    // prefix clause
    Context context_;    // execution context
    Location location_;  // source_location
};

inline constexpr const OldError::Code& OldError::code() const noexcept
{
    return code_;
}

inline constexpr const err::value_type& OldError::value() const noexcept
{
    return code().value();
}

inline constexpr const OldError::Message& OldError::message() const noexcept
{
    return message_;
}

inline constexpr const OldError::Context& OldError::context() const noexcept
{
    return context_;
}

inline constexpr const OldError::Location& OldError::location() const noexcept
{
    return location_;
}

inline bool operator==(const OldError& lhs, const OldError& rhs)
{
    return lhs.code() == rhs.code();
}

inline bool operator!=(const OldError& lhs, const OldError& rhs)
{
    return !(lhs == rhs);
}

inline bool operator==(const OldError& lhs, const ErrorCode& rhs)
{
    return lhs.code() == rhs;
}

inline bool operator!=(const OldError& lhs, const ErrorCode& rhs)
{
    return !(lhs == rhs);
}

inline bool operator==(const ErrorCode& lhs, const OldError& rhs)
{
    return lhs == rhs.code();
}

inline bool operator!=(const ErrorCode& lhs, const OldError& rhs)
{
    return !(lhs == rhs);
}

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM__ERROR_H_
