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

/// @file         ucm/lib/swc/db/bdb/fsileset_irecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_IRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_IRECORD_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/bdb/fileset.h"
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
class FileSet_IRecord : public FileSet
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Save);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Count);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Select);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Insert);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Update);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_IRecord, Remove);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* prefix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* suffix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* fsname{"irecord"};

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet_IRecord(bool wlock, const fun::string& path,
                             lib::rte::sec::Service& sec_service) noexcept;

    FileSet_IRecord(FileSet_IRecord&&)      = delete;
    FileSet_IRecord(FileSet_IRecord const&) = delete;

    FileSet_IRecord& operator=(FileSet_IRecord&&)      = delete;
    FileSet_IRecord& operator=(FileSet_IRecord const&) = delete;

    virtual ~FileSet_IRecord() = default;

    /// @brief Get the count of IRecords matching a query.
    /// @param[in] query Query object to get the IRecords.
    UCMSResult<Result> count(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Get the IRecords matching a query.
    /// @param[in] query Query object to get the IRecords.
    UCMSResult<Result> select(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Insert the IRecords.
    /// @param[in] query Query object to insert the IRecords.
    UCMSResult<Result> insert(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Update the IRecords.
    /// @param[in] query Query object to update the IRecords.
    UCMSResult<Result> update(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Remove the IRecords.
    /// @param[in] query Query object to remove the IRecords.
    UCMSResult<Result> remove(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

private:
    UCMSResult<swc::IRecord> load(utl::FIO_Cache& cache) noexcept;

    /// @brief Save the IRecord object.
    /// @param[in] obj IRecord object to save.
    lib::err::Error save(const swc::IRecord& obj) noexcept;
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_IRECORD_H_
