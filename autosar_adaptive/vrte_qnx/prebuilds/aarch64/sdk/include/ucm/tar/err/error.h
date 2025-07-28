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

/// @file         ucm/tar/err/error.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR__TAR__ERR__ERROR_H_
#define SAFE_TAR__TAR__ERR__ERROR_H_

#include <thread>
#include <cstring>
#include <iostream>
#include <type_traits>
#include <system_error>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/fun/string.h"
#include "ucm/tar/types.h"
#include "ucm/tar/err/sys_error.h"
#include "ucm/tar/err/tar_error.h"
#include "ucm/tar/mem/stream_buf.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace err {

class Error final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar_err__Error, CTor);
    FRIEND_TEST(Test__ucm_tar_err__Error, translate1);
    FRIEND_TEST(Test__ucm_tar_err__Error, translate2);
#endif

    static const char* category_name(const std::system_error& err) noexcept
    {
        return err.code().category().name();
    }

public:
    using stream_buf   = mem::StreamBuf<1023, true, false>;
    using create_tuple = std::tuple<Code, Location, Facility, const char*>;

    /// @brief Create an error from create_tuple.
    /// The method is meant to be used by ErrorEx.
    explicit Error(create_tuple args) noexcept
        : code_{std::move(std::get<0>(args))}
        , location_{std::move(std::get<1>(args))}
        , facility_{std::move(std::get<2>(args))}
    {
        rststream();
        ostream() << std::get<3>(args);
    }

    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    explicit Error(_Value value, Facility facility = Facility::kGeneral,
                   const Location& lcurrent = Location::current()) noexcept
        : code_{value}, location_{lcurrent}, facility_{facility}
    {}

    template <typename _Value,
              std::enable_if_t<std::is_integral<_Value>::value, bool> = true>
    explicit Error(_Value value, Facility facility = Facility::kGeneral,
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

    {
        rststream();
        ostream() << "[" << category_name(err) << "] '" << err.what() << "' ";
    }

    template <typename _Value,
              std::enable_if_t<std::is_enum<_Value>::value, bool> = true>
    explicit Error(Error&& other, _Value value) noexcept
        : srst_{other.srst_}
        , code_{value}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    template <typename _Value,
              std::enable_if_t<std::is_integral<_Value>::value, bool> = true>
    explicit Error(Error&& other, _Value value) noexcept
        : srst_{other.srst_}
        , code_{value, domain_sys_object_get()}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    explicit Error(Error&& other, const Code& code) noexcept
        : srst_{other.srst_}
        , code_{code}
        , location_{other.location_}
        , facility_{other.facility_}
    {}

    explicit Error(Error&& other, Facility facility) noexcept
        : srst_{other.srst_}
        , code_{other.code_}
        , location_{other.location_}
        , facility_{facility}
    {}

    explicit Error(Error&& other, const Code& code, Facility facility) noexcept
        : srst_{other.srst_}
        , code_{code}
        , location_{other.location_}
        , facility_{facility}
    {}

    explicit Error(Error&& other, const std::system_error& err) noexcept
        : srst_{other.srst_}
        , code_{err.code().value(), domain_sys_object_get()}
        , location_{other.location_}
        , facility_{other.facility_}
    {
        ostream() << "[" << category_name(err) << "] '" << err.what() << "' ";
    }

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Error(Error&&) noexcept      = default;
    Error(const Error&) noexcept = default;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Error& operator=(Error&&) noexcept      = default;
    Error& operator=(const Error&) noexcept = default;

    ~Error() noexcept = default;

    /// @brief Evaluate the Error in boolean context.
    /// @return true if there is Error condition.
    /// @return false if there is no Error codition.
    explicit operator bool() const noexcept;

    /// @brief Return type erased error value.
    value_type value() const noexcept;

    /// @brief Return the error Code object for this Error.
    const Code& code() const noexcept;

    /// @brief Return the Facility which reported the Error.
    Facility facility() const noexcept;

    /// @brief Set the Facility which reported the Error.
    void facility(Facility facility) noexcept;

    /// @brief Return the location at which the Error was created.
    const Location& location() const noexcept;

    /// @brief Return the text message associated with the error value.
    const char* text() const noexcept;

    /// @brief Return the messsage contained in the TLS StreamBuf.
    const char* message() const noexcept;

    /// @brief Return the associated with the Error TLS std::ostream.
    std::ostream& ostream() noexcept;

    /// @brief Return the associated with the Error TLS StreamBuf.
    stream_buf& streambuf() noexcept;

    /// @brief Return the stream reset flag.
    /// The stream reset flag shows if this error needs to reset the TLS
    /// std::ostream and the associated TLS StreamBuf.
    bool streamrst() const noexcept;

    /// @brief Reset the TLS std::ostream and StreamBuf and set srst_ to false.
    void rststream() noexcept;

private:
    bool srst_{true};  ///< Stream needs reset
    Code code_;
    Location location_;
    Facility facility_;
};

inline Error::operator bool() const noexcept
{
    return value() != static_cast<value_type>(0);
}

inline const Code& Error::code() const noexcept
{
    return code_;
}

inline const Location& Error::location() const noexcept
{
    return location_;
}

inline Facility Error::facility() const noexcept
{
    return facility_;
}

inline void Error::facility(Facility facility) noexcept
{
    facility_ = facility;
}

inline value_type Error::value() const noexcept
{
    return code().value();
}

inline const char* Error::text() const noexcept
{
    return code().message();
}

inline bool Error::streamrst() const noexcept
{
    return srst_;
}

template <typename T>
Error& operator<<(Error& error, const T& obj) noexcept
{
    if (error.streamrst()) {
        error.rststream();
    }
    error.ostream() << obj;
    return error;
}

inline Error
no_tar_error(Facility facility        = Facility::kGeneral,
             const Location& location = Location::current()) noexcept
{
    return Error{TARCode::kNoError, facility, location};
}

inline Error
no_sys_error(Facility facility        = Facility::kGeneral,
             const Location& location = Location::current()) noexcept
{
    return Error{0, facility, location};
}

}  // namespace err

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_ERR__ERROR_H_
