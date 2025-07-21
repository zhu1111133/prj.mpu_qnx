// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/err/error.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__ERROR_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__ERROR_H_

#include <thread>
#include <cstring>
#include <iostream>
#include <functional>
#include <type_traits>
#include <system_error>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/err/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/sys_error.h"
#include "ucm/lib/err/ucm_error.h"
#include "ucm/lib/err/ara_error.h"
#include "ucm/lib/mem/stream_buf.h"
#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

class Error final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_err__Error, CTor);
    FRIEND_TEST(Test__ucm_lib_err__Error, translate1);
    FRIEND_TEST(Test__ucm_lib_err__Error, translate2);
#endif

public:
    using Printer = std::function<void(Error&)>;

    static void set_printer(Printer&& printer) noexcept;

    /// @brief Create an error from create_tuple.
    /// The method is meant to be used by ErrorEx.
    constexpr explicit Error(Code code, Location location,
                             Facility facility) noexcept
        : code_{code}
        , location_{location}
        , facility_{facility}
    {}

    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    constexpr explicit Error(
        _Value value, Facility facility = Facility::kGeneral,
        const Location& lcurrent = Location::current()) noexcept
        : code_{value}
        , location_{lcurrent}
        , facility_{facility}
    {}

    template <typename _Value,
              std::enable_if_t<std::is_integral<_Value>::value, bool> = true>
    constexpr explicit Error(
        _Value value, Facility facility = Facility::kGeneral,
        const Location& lcurrent = Location::current()) noexcept
        : code_{value, domain_sys_object_get()}
        , location_{lcurrent}
        , facility_{facility}
    {}

    explicit Error(const std::system_error& err,
                   Facility facility        = Facility::kGeneral,
                   const Location& lcurrent = Location::current()) noexcept
        : code_{err.code().value(), domain_sys_object_get()}
        , location_{lcurrent}
        , facility_{facility}

    {}

    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    constexpr explicit Error(Error&& other, _Value value) noexcept
        : code_{value}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    template <typename _Value,
              std::enable_if_t<std::is_integral<_Value>::value, bool> = true>
    constexpr explicit Error(Error&& other, _Value value) noexcept
        : code_{value, domain_sys_object_get()}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    constexpr explicit Error(Error&& other, const Code& code) noexcept
        : code_{code}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    constexpr explicit Error(Error&& other, Facility facility) noexcept
        : code_{other.code_}
        , location_{other.location_}
        , facility_{facility}
    {}

    constexpr explicit Error(Error&& other, const Code& code,
                             Facility facility) noexcept
        : code_{code}
        , location_{other.location_}
        , facility_{facility}
    {}

    explicit Error(Error&& other, const std::system_error& err) noexcept
        : code_{err.code().value(), domain_sys_object_get()}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    Error(Error&& other) noexcept
        : logf_{std::exchange(other.logf_, false)}
        , code_{std::move(other.code_)}
        , location_{std::move(other.location_)}
        , facility_{std::move(other.facility_)}
    {}

    Error(const Error& other) noexcept
        : logf_{false}
        , code_(other.code_)
        , location_(other.location_)
        , facility_(other.facility_)
    {}

    Error& operator=(Error&& other) noexcept
    {
        if (this != &other) {
            logf_     = std::exchange(other.logf_, false);
            code_     = std::move(other.code_);
            location_ = std::move(other.location_);
            facility_ = std::move(other.facility_);
        }
        return *this;
    }

    Error& operator=(const Error&) noexcept = default;

    ~Error() noexcept
    {
        if (logf_ && code_.value() != value_type{0}) {
            error_printer(*this);
        }
    }

    /// @brief Evaluate the Error in boolean context.
    /// @return true if there is Error condition.
    /// @return false if there is no Error codition.
    explicit operator bool() const noexcept;

    /// @brief Return type erased error value.
    constexpr value_type value() const noexcept;

    /// @brief Return the error Code object for this Error.
    constexpr const Code& code() const noexcept;

    /// @brief Return the Facility which reported the Error.
    constexpr Facility facility() const noexcept;

    /// @brief Set the Facility which reported the Error.
    void facility(Facility facility) noexcept;

    /// @brief Return the location at which the Error was created.
    constexpr const Location& location() const noexcept;

    /// @brief Return the text message associated with the error value.
    const char* text() const noexcept;

    void suppress_logging() const noexcept;

private:
    mutable bool logf_{true};
    Code code_;
    Location location_;
    Facility facility_;

private:
    static Printer error_printer;
};

inline Error::operator bool() const noexcept
{
    return value() != static_cast<value_type>(0);
}

inline constexpr const Code& Error::code() const noexcept
{
    return code_;
}

inline constexpr const Location& Error::location() const noexcept
{
    return location_;
}

inline constexpr Facility Error::facility() const noexcept
{
    return facility_;
}

inline void Error::facility(Facility facility) noexcept
{
    facility_ = facility;
}

inline constexpr value_type Error::value() const noexcept
{
    return code().value();
}

inline const char* Error::text() const noexcept
{
    return code().message();
}

inline void Error::suppress_logging() const noexcept 
{
    logf_ = false;
}

inline Error
no_ucm_error(Facility facility        = Facility::kGeneral,
             const Location& location = Location::current()) noexcept
{
    return Error{UCMCode::kSuccess, facility, location};
}

inline Error
no_ara_error(Facility facility        = Facility::kGeneral,
             const Location& location = Location::current()) noexcept
{
    return Error{ARACode::Ok, facility, location};
}

inline Error
no_sys_error(Facility facility        = Facility::kGeneral,
             const Location& location = Location::current()) noexcept
{
    return Error{0, facility, location};
}

/// @brief Convert the legacy error code from ucm/lib/types.h to Error.
Error tr(ara_error_type err, Facility facility = Facility::kGeneral,
         const Location& location = Location::current()) noexcept;

/// @brief Convert the new ARACode to the ara error code from ucm/lib/types.h.
ara_error_type tr(const Error& err) noexcept;

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__ERROR_H_
