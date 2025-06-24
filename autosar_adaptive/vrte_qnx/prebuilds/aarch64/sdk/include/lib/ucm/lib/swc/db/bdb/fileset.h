//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/fileset.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/dir.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/swc/db/sec_proxy.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class FileSet
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Close);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Begin);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Abort);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Commit);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, RDOpen);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, WROpen);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Remove);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, WRFlush);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Recover);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, Cleanup);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, FileExists);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, DATFileCreate);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, BAKFileCreate);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, TMPFileCreate);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, BAKFileRename);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, TMPFileRename);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, update_checksum);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__FileSet, validate_file_checksum);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet(bool wlock, const fun::string& name,
                     rte::sec::Service& sec_service) noexcept;

    FileSet(FileSet&&)      = delete;
    FileSet(FileSet const&) = delete;

    FileSet& operator=(FileSet&&)      = delete;
    FileSet& operator=(FileSet const&) = delete;

    virtual ~FileSet() noexcept;

    /// @brief Get the reference to a Header object.
    Header& header() & noexcept;

    /// @brief Get the Header object.
    Header header() && noexcept;

    /// @brief Get the const reference to a Header object.
    const Header& header() const& noexcept;

    /// @brief Delete fileset files.
    void drop() noexcept;

    /// @brief Begin the fileset.
    lib::err::Error begin() noexcept;

    /// @brief Abort the fileset.
    lib::err::Error abort() noexcept;

    /// @brief Commit the fileset.
    lib::err::Error commit() noexcept;

    /// @brief Recover the fileset.
    lib::err::Error recover() noexcept;

    /// @brief Cleanup the fileset.
    lib::err::Error cleanup() noexcept;

protected:
    bool wlock_;
    bool begin_;
    Header header_;
    fun::string datfile_;
    fun::string bakfile_;
    fun::string tmpfile_;
    fun::string pkpfile_;
    rte::sec::Service& sec_service_;

    lib::utl::PosixFIO rdfile_{};
    lib::utl::PosixFIO wrfile_{};

    /// @brief Open fileset to read.
    lib::err::Error rd_open() noexcept;

    /// @brief Open fileset to write.
    lib::err::Error wr_open() noexcept;

    /// @brief Flush the writes to a fileset.
    lib::err::Error wr_flush() noexcept;

private:
    /// @brief Create dat file.
    lib::err::Error datfile_create() noexcept;

    /// @brief Create bak file.
    lib::err::Error bakfile_create() noexcept;

    /// @brief Create tmp file.
    lib::err::Error tmpfile_create() noexcept;

    /// @brief Rename bak file.
    lib::err::Error bakfile_rename() noexcept;

    /// @brief Create tmp file.
    lib::err::Error tmpfile_rename() noexcept;

    /// @brief Close the file.
    /// param[in] file PosixFIO object of the file to be closed.
    lib::err::Error close(lib::utl::PosixFIO& file) noexcept;

    /// @brief Remove the file.
    /// param[in] file Path of the file to be removed.
    lib::err::Error remove(const fun::string& file) noexcept;

    /// @brief Check if the file exists.
    /// param[in] filename Path of the file.
    static UCMSResult<bool> file_exists(const fun::string& filename) noexcept;

    lib::err::Error update_checksum(lib::utl::PosixFIO& file) noexcept;

    lib::err::Error
    validate_file_checksum(const fun::string& file_path) noexcept;
};

inline Header& FileSet::header() & noexcept
{
    return header_;
}

inline Header FileSet::header() && noexcept
{
    return header_;
}

inline const Header& FileSet::header() const& noexcept
{
    return header_;
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_H_
