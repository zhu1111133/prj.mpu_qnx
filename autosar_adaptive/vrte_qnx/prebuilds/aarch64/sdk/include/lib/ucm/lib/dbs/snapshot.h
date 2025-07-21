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

/// @file         ucm/lib/dbs/snapshot.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__SNAPSHOT_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__SNAPSHOT_H_

#include <cstddef>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/log/class_logger.h"

#include "ucm/lib/dbs/types.h"
#include "ucm/lib/dbs/fio_buffer.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @class Snapshot snapshot.h ucm/lib/dbs/snapshot.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief
///
class Snapshot final : public log::ClassLogger
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, mk_log_prefix);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, clone);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, voids);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot,reset_header);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, load_header);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, load_record1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, load_record2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, load_record3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, save_header);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, save_record);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_header);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record5);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record6);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, make_record7);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, open1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, open2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, open3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, open4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, close);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, reset1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, reset2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, reset3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, reset4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, reset5);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, reset6);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_header1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_header2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_header3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_header4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_header5);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_records1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_records2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_records3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_records4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check_records5);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, check3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, append1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, append2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, append3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, append4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, append5);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, append6);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update4);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update5);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update6);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, update7);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, readall1);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, readall2);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, readall3);
    FRIEND_TEST(Test__ucm_lib_dbs__Snapshot, readall4);
#endif

private:
    using hdrdata_t = void*;
    using recdata_t = void*;
    using hdrmeta_t = vclock_t*;
    using recmeta_t = record_t*;

private:
    /// @brief Create a log prefix for log::ClassLogger.
    static fun::string mk_log_prefix(const fun::string& file) noexcept;

public:
    struct Config
    {
        bool circmode_{false};
    };

    static err::Error clone(Snapshot& dst, Snapshot& src) noexcept;

    explicit Snapshot(const fun::string& file) noexcept;

    Snapshot(Snapshot&&)      = delete;
    Snapshot(const Snapshot&) = delete;

    Snapshot& operator=(Snapshot&&)      = delete;
    Snapshot& operator=(const Snapshot&) = delete;

    ~Snapshot() = default;

    void dtor_remove() noexcept;

    err::Error open() noexcept;

    err::Error close() noexcept;

    err::Error reset() noexcept;

    err::Error create() noexcept;

    fun::Result<off_t, err::Error> fsize() noexcept;

    fun::Result<vcounter_type, err::Error> check() noexcept;

    fun::Result<vcounter_type, err::Error>
    append(vcounter_type vcounter, const void* data, std::size_t size) noexcept;

    fun::Result<vcounter_type, err::Error>
    update(vcounter_type vcounter, const void* data, std::size_t size) noexcept;

    lib::err::Error readall(rdcallback_t& callback) noexcept;

private:
    Config config_{};
    hdrmeta_t hdrmeta_{};  ///< Header metadata (vlock_t*)
    hdrdata_t hdrdata_{};  ///< Header payload (void*)
    recmeta_t recmeta_{};  ///< Record metadata (record_t*)
    recdata_t recdata_{};  ///< Record payload (void*)
    FIOBuffer fio_header_;
    FIOBuffer fio_record_;

    void reset_header() noexcept;
    void reset_record() noexcept;

    err::Error load_header() noexcept;
    err::Error load_record(vcmember_type offset) noexcept;
    err::Error save_header() noexcept;
    err::Error save_record() noexcept;
    err::Error make_header() noexcept;
    err::Error make_record(std::size_t size) noexcept;

    lib::err::Error check_header() noexcept;
    lib::err::Error check_records() noexcept;

    err::Error fastsync_header() noexcept;
    err::Error fastsync_record() noexcept;
    err::Error slowsync_header() noexcept;
    err::Error slowsync_record() noexcept;
};

inline fun::Result<off_t, err::Error> Snapshot::fsize() noexcept
{
    return fio_header_.fsize<off_t>();
}
// coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
inline err::Error Snapshot::slowsync_header() noexcept
{
    return fio_header_.fsync();
}
// coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
inline err::Error Snapshot::slowsync_record() noexcept
{
    return fio_record_.fsync();
}

inline err::Error Snapshot::fastsync_header() noexcept
{
    return fio_header_.fdatasync();
}

inline err::Error Snapshot::fastsync_record() noexcept
{
    return fio_record_.fdatasync();
}

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__SNAPSHOT_H_
