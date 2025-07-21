//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/transaction_fsdir.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FSDIR_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FSDIR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_dir.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class TransactionFsdir transaction_fsdir.h ucm/lib/dbs/transaction_fsdir.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief A class to maintain Transaction directories and files.
///
class TransactionFsdir final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, path_exists1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, path_exists2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, path_remove);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, path_create);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, create_root);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, create_pkgdir);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, reset_pkgdir);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, create);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, reset);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFsdir, verify_paths);
#endif

private:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is used at least once at another location
    constexpr static mode_t st_mode{static_cast<mode_t>(S_IRWXU)};

    static lib::err::Error path_exists(const char* path) noexcept;

    static lib::err::Error path_remove(const fun::string& path) noexcept;

    static lib::err::Error path_exists(const char* path, mode_t mode) noexcept;

    static lib::err::Error path_create(const char* path, mode_t mode) noexcept;

public:
    explicit TransactionFsdir(fun::string&& root) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    TransactionFsdir(TransactionFsdir&&)      = default;
    TransactionFsdir(const TransactionFsdir&) = delete;

    TransactionFsdir& operator=(TransactionFsdir&&)      = delete;
    TransactionFsdir& operator=(const TransactionFsdir&) = delete;

    ~TransactionFsdir() = default;

    const fun::string& root() const noexcept;

    const fun::string& pkgdir() const noexcept;

    lib::err::Error reset() noexcept;

    lib::err::Error create() noexcept;

    lib::err::Error reset_pkgdir() noexcept;

    bool verify_paths() noexcept;

private:
    fun::string root_;
    fun::string pkgdir_{};

    lib::err::Error create_root() noexcept;
    lib::err::Error create_pkgdir() noexcept;
};

inline const fun::string& TransactionFsdir::root() const noexcept
{
    return root_;
}

inline const fun::string& TransactionFsdir::pkgdir() const noexcept
{
    return pkgdir_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FSDIR_H_
