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

/// @file         ucm/lib/utl/tmpdir.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_TMPDIR_H_
#define UCM_AAP_LIBRARY_LIB_UTL_TMPDIR_H_

#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/file.h"
#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class TmpDir : public File
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_TmpDir, CTor);
    FRIEND_TEST(Test_ucm_lib_utl_TmpDir, Make);
    FRIEND_TEST(Test_ucm_lib_utl_TmpDir, Make2);
#endif

public:
    TmpDir(const TmpDir&)            = delete;
    TmpDir& operator=(const TmpDir&) = delete;

    // move semantic
    TmpDir(TmpDir&&) noexcept(true) = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    TmpDir& operator=(TmpDir&&) noexcept(true) = default;

    explicit TmpDir(const fun::string& templ,
                    bool autodel = true);
    virtual ~TmpDir() = default;

    static fun::string make(const fun::string& templ);

private:
    fun::string maketemp(char* path);
    fun::string maketemp(const fun::string& path);
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_LIB_UTL_TMPDIR_H_ */
