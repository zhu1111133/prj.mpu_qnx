//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/lock_file.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__LOCK_FILE_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__LOCK_FILE_H_

#include <fcntl.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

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

/// @class LockFile lock_file.h ucm/lib/dbs/lock_file.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief Create a RAII lock file.
///
class LockFile final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__LockFile, create1);
    FRIEND_TEST(Test__ucm_lib_utl__LockFile, create2);
    FRIEND_TEST(Test__ucm_lib_utl__LockFile, create3);
    FRIEND_TEST(Test__ucm_lib_utl__LockFile, truncate);
    FRIEND_TEST(Test__ucm_lib_utl__LockFile, write);
#endif

private:
    static fun::Result<int, lib::err::Error>
    create_lockfile(const char* file) noexcept;

protected:
    explicit LockFile(int fd) noexcept;
    explicit LockFile(int fd, fun::string&& file) noexcept;

public:
    static fun::Result<LockFile, lib::err::Error>
    create(const char* file) noexcept;

    static fun::Result<LockFile, lib::err::Error>
    create(fun::string&& file) noexcept;

    static fun::Result<LockFile, lib::err::Error>
    create(const char* file, struct flock& fl) noexcept;

    LockFile(LockFile&& other) noexcept;
    LockFile(const LockFile&) = delete;

    LockFile& operator=(LockFile&& other) = delete;
    LockFile& operator=(const LockFile&)  = delete;

    ~LockFile();

    bool truncate() noexcept;
    bool write(const fun::string& text) noexcept;

private:
    int fd_{-1};
    fun::string file_{};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__LOCK_FILE_H_
