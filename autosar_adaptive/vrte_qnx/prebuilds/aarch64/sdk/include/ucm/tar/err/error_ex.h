// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/tar/err/error_ex.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR_ERR__ERROR_EX_H_
#define SAFE_TAR__UCM_TAR_ERR__ERROR_EX_H_

#include <thread>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/err/error.h"
#include "ucm/tar/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace err {

class ErrorEx final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar_err__ErrorEx, CTor);
#endif

    static void set_thread_name(ErrorEx& eobj) noexcept;

public:
    explicit ErrorEx(const Error& error) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    ErrorEx(ErrorEx&&)      = default;
    ErrorEx(const ErrorEx&) = delete;

    ErrorEx& operator=(ErrorEx&&)      = delete;
    ErrorEx& operator=(const ErrorEx&) = delete;

    ~ErrorEx() = default;

    explicit operator bool() const noexcept
    {
        return !(code_.value() == static_cast<value_type>(0));
    }

    Error error() const noexcept;

    value_type value() const noexcept { return code_.value(); }

    const Code& code() const noexcept { return code_; }

    const Location& location() const noexcept { return location_; }

    const ThreadID& threadid() const noexcept { return threadid_; }

    const char* text() const noexcept { return code_.message(); }

    const char* thr_name() const noexcept { return thr_name_.data(); }

    const char* message() const noexcept { return message_.c_str(); }

private:
    Code code_;          ///<< error_code
    Location location_;  ///<< source_location
    Facility facility_;  ///<< The Facility reporting the error
    ThreadID threadid_;  // thread generating the error
    ThreadName thr_name_{};
    fun::string message_{""};
};

}  // namespace err
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_ERR__ERROR_EX_H_
