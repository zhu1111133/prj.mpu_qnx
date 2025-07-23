//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/fileset_srecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_SRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_SRECORD_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/bdb/fileset.h"
#include "ucm/lib/swc/db/bdb/srecord.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

// coverity[autosar_cpp14_a12_1_6_violation] #68777 - The constructor requires the construction of the "path" parameter.
class FileSet_SRecord : public FileSet
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Save);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Count);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Select);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Insert);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Update);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_SRecord, Remove);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* prefix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* suffix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* fsname{"srecord"};

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet_SRecord(bool wlock, const fun::string& path,
                             lib::rte::sec::Service& sec_service) noexcept;

    FileSet_SRecord(FileSet_SRecord&&)      = delete;
    FileSet_SRecord(FileSet_SRecord const&) = delete;

    FileSet_SRecord& operator=(FileSet_SRecord&&)      = delete;
    FileSet_SRecord& operator=(FileSet_SRecord const&) = delete;

    virtual ~FileSet_SRecord() = default;

    /// @brief Get the count of SRecords matching a query.
    /// @param[in] query Query object to get the SRecords.
    UCMSResult<Result> count(Query&& query) noexcept;

    /// @brief Get the SRecords matching a query.
    /// @param[in] query Query object to get the SRecords.
    UCMSResult<Result> select(Query&& query) noexcept;

    /// @brief Insert the SRecords.
    /// @param[in] query Query object to insert the SRecords.
    UCMSResult<Result> insert(Query&& query) noexcept;

    /// @brief Update the SRecords.
    /// @param[in] query Query object to update the SRecords.
    UCMSResult<Result> update(Query&& query) noexcept;

    /// @brief Remove the SRecords.
    /// @param[in] query Query object to remove the SRecords.
    UCMSResult<Result> remove(Query&& query) noexcept;

private:
    /// @brief Load the SRecord object.
    UCMSResult<swc::SRecord> load(utl::FIO_Cache& cache) noexcept;

    /// @brief Save the SRecord object.
    /// @param[in] obj SRecord object to save.
    lib::err::Error save(SRecord& obj) noexcept;

    /// @brief Save the SRecord object.
    /// @param[in] obj SRecord object to save.
    lib::err::Error save(const swc::SRecord& obj) noexcept;
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_SRECORD_H_
