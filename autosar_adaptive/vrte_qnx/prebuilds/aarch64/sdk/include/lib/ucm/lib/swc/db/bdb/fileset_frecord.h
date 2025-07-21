//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
/// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/fileset_frecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_FRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_FRECORD_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/bdb/fileset.h"
#include "ucm/lib/swc/db/bdb/frecord.h"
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
class FileSet_FRecord : public FileSet
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Save);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Count);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Select);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Insert);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Update);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_FRecord, Remove);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* prefix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* suffix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* fsname{"frecord"};

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet_FRecord(bool wlock, const fun::string& path,
                             lib::rte::sec::Service& sec_service) noexcept;

    FileSet_FRecord(FileSet_FRecord&&)      = delete;
    FileSet_FRecord(FileSet_FRecord const&) = delete;

    FileSet_FRecord& operator=(FileSet_FRecord&&)      = delete;
    FileSet_FRecord& operator=(FileSet_FRecord const&) = delete;

    virtual ~FileSet_FRecord() = default;

    /// @brief Get the count of FRecords matching a query.
    /// @param[in] query Query object to get the FRecords.
    UCMSResult<Result> count(Query&& query) noexcept;

    /// @brief Get the FRecords matching a query.
    /// @param[in] query Query object to get the FRecords.
    UCMSResult<Result> select(Query&& query) noexcept;

    /// @brief Insert the FRecords.
    /// @param[in] query Query object to insert the FRecords.
    UCMSResult<Result> insert(Query&& query) noexcept;

    /// @brief Update the FRecords.
    /// @param[in] query Query object to update the FRecords.
    UCMSResult<Result> update(Query&& query) noexcept;

    /// @brief Remove the FRecords.
    /// @param[in] query Query object to remove the FRecords.
    UCMSResult<Result> remove(Query&& query) noexcept;

private:
    /// @brief Load the FRecord object.
    UCMSResult<swc::FRecord> load(utl::FIO_Cache& cache) noexcept;

    /// @brief Save the FRecord object.
    /// @param[in] obj FRecord object to save.
    lib::err::Error save(FRecord& obj) noexcept;

    /// @brief Save the FRecord object.
    /// @param[in] obj FRecord object to save.
    lib::err::Error save(const swc::FRecord& obj) noexcept;
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_FRECORD_H_
