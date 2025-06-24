//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/directory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__DIRECTORY_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__DIRECTORY_H_

#include <dirent.h>

#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @class Directory directory.h ucm/lib/utl/directory.h
/// @ingroup bosch_vrte_ucm_lib_utl
/// @brief RAII style directory operations.
///
class Directory final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__Directory, close_dir);
    FRIEND_TEST(Test__ucm_lib_utl__Directory, ctor);
    FRIEND_TEST(Test__ucm_lib_utl__Directory, close);
    FRIEND_TEST(Test__ucm_lib_utl__Directory, rewind);
    FRIEND_TEST(Test__ucm_lib_utl__Directory, open);
    FRIEND_TEST(Test__ucm_lib_utl__Directory, walk);
#endif

    static void close_dir(DIR* dirp) noexcept;

    using unique_dir_t = std::unique_ptr<DIR, decltype(&close_dir)>;

public:
    explicit Directory() = default;

    explicit Directory(const fun::string& path) noexcept;

    Directory(Directory&&)      = default;
    Directory(Directory const&) = delete;

    Directory& operator=(Directory&&)      = delete;
    Directory& operator=(Directory const&) = delete;

    ~Directory() = default;

    void close() noexcept;

    void rewind() noexcept;

    lib::err::Error open() noexcept;

    lib::err::Error
    walk(const char* pattern,
         std::function<lib::err::Error(const char* path)> callback) noexcept;

private:
    fun::string path_{};
    unique_dir_t dirp_{nullptr, &close_dir};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__DIRECTORY_H_
