//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmBH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dbs/file_pair.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__FILE_PAIR_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__FILE_PAIR_H_

#include <cstddef>
#include <cstdint>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/lock_file.h"
#include "ucm/lib/log/class_logger.h"

#include "ucm/lib/dbs/types.h"
#include "ucm/lib/dbs/snapshot.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @class FilePair file_pair.h ucm/lib/dbs/file_pair.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief
///
class FilePair final : public log::ClassLogger
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, mk_log_prefix);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, voids);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, reset1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, reset2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, reset3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_size1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_size2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_size3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_size4);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_size5);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_size6);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_open1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_open2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_open3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_open4);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_open5);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, snapshots_open6);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check_integrity1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check_integrity2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check_integrity3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check_integrity4);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check_integrity5);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, check4);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, append1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, append2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, append3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, append4);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, update1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, update2);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, update3);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, update4);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, readall1);
    FRIEND_TEST(Test__ucm_lib_dbs__FilePair, readall2);
#endif

    using LockFile = utl::LockFile;

public:
    explicit FilePair(const fun::string& name,
                      utl::LockFile&& lckfile) noexcept;

    FilePair(FilePair&&)      = delete;
    FilePair(const FilePair&) = delete;

    FilePair& operator=(FilePair&&)      = delete;
    FilePair& operator=(const FilePair&) = delete;

    ~FilePair() = default;

    void dtor_remove() noexcept;

    err::Error close() noexcept;

    err::Error check() noexcept;

    err::Error reset() noexcept;

    err::Error append(const void* data, std::size_t size) noexcept;

    err::Error update(const void* data, std::size_t size) noexcept;

    lib::err::Error readall(rdcallback_t& callback) noexcept;

private:
    bool sn0dirty_{true};
    bool sn1dirty_{true};
    LockFile lckfile_;
    Snapshot snapshot0_;
    Snapshot snapshot1_;
    vcounter_type vcounter_{};
    vcounter_type vcounter0_{};
    vcounter_type vcounter1_{};

private:

    err::Error snapshots_open() noexcept;

    err::Error snapshots_size() noexcept;

    err::Error check_integrity() noexcept;

    err::Error check_vcounters() noexcept;

    static fun::string mk_log_prefix(const fun::string& name) noexcept;
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__FILE_PAIR_H_
