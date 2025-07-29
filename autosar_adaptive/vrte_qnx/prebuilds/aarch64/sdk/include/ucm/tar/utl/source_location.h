//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/utl/source_location.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR_LIBRARY_TAR_UTL_SOURCE_LOCATION_H_
#define SAFE_TAR_LIBRARY_TAR_UTL_SOURCE_LOCATION_H_

#include "ucm/tar/fun/string.h"
#include <cstddef>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace utl {

class source_location final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_tar_utl_SourceLocation, SourceLocation);
#endif

public:
    using line_type = decltype(__builtin_LINE());
    using file_type = decltype(__builtin_FILE());
    using func_type = decltype(__builtin_FUNCTION());

    static constexpr source_location
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    current(file_type file   = __builtin_FILE(),
            func_type func   = __builtin_FUNCTION(),
            line_type line   = __builtin_LINE(),
            line_type column = static_cast<line_type>(0)) noexcept
    {
        return source_location{file, func, line, column};
    }
    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    constexpr source_location(file_type file_name     = __builtin_FILE(),
                              func_type function_name = __builtin_FUNCTION(),
                              line_type line          = __builtin_LINE(),
                              line_type column        = 0U) noexcept
        : line_(line)
        , column_{column}
        , filename_{file_name}
        , function_{function_name}
    {}
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 -The members initialization is not required with default constructor.", false);
    source_location(source_location&&)      = default;
    source_location(const source_location&) = default;

    source_location& operator=(source_location&&)      = default;
    source_location& operator=(const source_location&) = default;

    ~source_location() = default;

    constexpr line_type line() const noexcept { return line_; }
    constexpr line_type column() const noexcept { return column_; }
    constexpr file_type file_name() const noexcept { return filename_; }
    constexpr func_type function_name() const noexcept { return function_; }

private:
    line_type line_;
    line_type column_;
    file_type filename_;
    func_type function_;
};

}  // namespace utl
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR_LIBRARY_TAR_UTL_SOURCE_LOCATION_H_
