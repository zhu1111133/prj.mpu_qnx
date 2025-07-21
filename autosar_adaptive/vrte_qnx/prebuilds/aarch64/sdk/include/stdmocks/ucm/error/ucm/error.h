//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/error.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM__ERROR_H_
#define UCM_AAP_LIBRARY__UCM__ERROR_H_

#include <type_traits>
#include <system_error>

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

public:
    using Code     = ErrorCode;
    using Value    = err::value_type;
    using Domain   = ErrorDomain;
    using Context  = std::uint64_t;
    using Message  = ::ara::core::StringView;
    using Location = lib::fun::source_location;

    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    constexpr explicit OldError(
        const _Value& evalue, const Message& message = Message{""},
        const Context& context   = 0,
        const Location& location = Location::current()) noexcept
        : code_{evalue}
        , message_{message}
        , context_{context}
        , location_{location}
    {}

    constexpr explicit OldError(
        int syserr, const Domain& domain = sys::UCM_ErrorDomainSystem(),
        const Message& message = Message{""}, const Context& context = 0,
        const Location& location = Location::current()) noexcept
        : code_{syserr, domain}
        , message_{message}
        , context_{context}
        , location_{location}
    {}

    constexpr explicit OldError(
        const Value& evalue, const Domain& domain,
        const Message& message = Message{""}, const Context& context = 0,
        const Location& location = Location::current()) noexcept
        : code_{evalue, domain}
        , message_{message}
        , context_{context}
        , location_{location}
    {}

    constexpr explicit OldError(
        const Code& code, const Message& message = Message{""},
        const Context& context   = 0,
        const Location& location = Location::current()) noexcept
        : code_{code}, message_{message}, context_{context}, location_{location}
    {}

    constexpr OldError(OldError&&) noexcept       = default;
    constexpr OldError(OldError const&) noexcept  = default;

    OldError& operator=(OldError&&) noexcept      = delete;
    OldError& operator=(const OldError&) noexcept = delete;

    ~OldError()                                = default;

    constexpr auto& code() const noexcept;
    constexpr auto& value() const noexcept;
    constexpr auto& message() const noexcept;
    constexpr auto& context() const noexcept;
    constexpr auto& location() const noexcept;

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

inline constexpr auto& OldError::code() const noexcept
{
    return code_;
}

inline constexpr auto& OldError::value() const noexcept
{
    return code_.value();
}

inline constexpr auto& OldError::message() const noexcept
{
    return message_;
}

inline constexpr auto& OldError::context() const noexcept
{
    return context_;
}

inline constexpr auto& OldError::location() const noexcept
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
