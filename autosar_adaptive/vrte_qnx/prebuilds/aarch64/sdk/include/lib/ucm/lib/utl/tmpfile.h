// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/tmpfile.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_TMPFILE_H_
#define UCM_AAP_LIBRARY_LIB_UTL_TMPFILE_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/file.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class TmpFile : public File
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_TmpFile, make);
    FRIEND_TEST(Test_ucm_lib_utl_TmpFile, ctor);
#endif

public:
    explicit TmpFile(const fun::string& templ, bool autodel = true);

    explicit TmpFile(off_t size, const fun::string& templ, bool autodel = true);

    TmpFile(const TmpFile&)            = delete;
    TmpFile& operator=(const TmpFile&) = delete;

    TmpFile(TmpFile&&) = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    TmpFile& operator=(TmpFile&&) = default;

    ~TmpFile() = default;

    static std::pair<int, fun::string>
    make(const fun::string& templ, off_t len = 0);

    std::size_t size_{0U};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_LIB_UTL_TMPFILE_H_ */
