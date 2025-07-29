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

/// @file         ucm/lib/utl/dir.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_DIR_H_
#define UCM_AAP_LIBRARY_LIB_UTL_DIR_H_

#include "ucm/ucm-config.h"

#include <sys/stat.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class Dir final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_Dir, CTor);
    FRIEND_TEST(Test_ucm_lib_utl_Dir, CTor2);
    FRIEND_TEST(Test_ucm_lib_utl_Dir, Filescount);
    FRIEND_TEST(Test_ucm_lib_utl_Dir, ScanFiles);
#endif

public:
    explicit Dir(mode_t mode, fun::string&& path);
    explicit Dir(mode_t mode, const fun::string& path);

    Dir(const Dir&)            = delete;
    Dir& operator=(const Dir&) = delete;

    // move semantic
    Dir(Dir&&) noexcept(true)            = default;
    Dir& operator=(Dir&&) noexcept(true) = default;

    ~Dir() = default;

    const fun::string& path() const noexcept;

    std::size_t files_count(const fun::string& pattern);

    fun::vector<fun::string> scan_files(const fun::string& pattern);

private:
    fun::string path_{};
    fun::vector<fun::string> files_{};

    void create(const fun::string& path, mode_t mode);
};

inline const fun::string& Dir::path() const noexcept
{
    return path_;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_LIB_UTL_DIR_H_ */
