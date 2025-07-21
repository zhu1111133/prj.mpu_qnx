//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
/// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

/// @file         ucm/lib/utl/pidfile.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///

#ifndef UCM_AAP_LIBRARY_LIB_UTL_PIDFILE_H_
#define UCM_AAP_LIBRARY_LIB_UTL_PIDFILE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/lock_file.h"
#include "ucm/lib/mem/aligned_object.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

///
/// @brief RAI style pidfile
///
class PidFile final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, ctor);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, lock);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, closefd1);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, closefd2);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, daemonize1);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, daemonize2);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, daemonize3);
    FRIEND_TEST(Test_ucm_lib_utl_PidFile, daemonize4);
#endif

public:
    // copy semantics
    PidFile(const PidFile&)            = delete;
    PidFile& operator=(const PidFile&) = delete;

    // move semantic
    PidFile(PidFile&&)            = delete;
    PidFile& operator=(PidFile&&) = delete;

    explicit PidFile(const char* file) noexcept;
    explicit PidFile(const fun::string& file) noexcept;

    ~PidFile() = default;

    bool lock() noexcept;
    void unlock() noexcept;

    void closefd() noexcept;
    void daemonize() noexcept;

    bool isdaemon() const noexcept;
    bool stdioclosed() const noexcept;

private:
    bool isdaemon_{false};
    bool stdioclosed_{false};
    const fun::string file_;
    mem::AlignedObject<LockFile> lock_{};
};

inline bool PidFile::isdaemon() const noexcept
{
    return isdaemon_;
}

inline bool PidFile::stdioclosed() const noexcept
{
    return stdioclosed_;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_PIDFILE_H_
