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

/// @file         ucm/lib/swc/db/bdb/fileset_hrecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_HRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_HRECORD_H_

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
class FileSet_HRecord : public FileSet
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Load);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Save);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Count);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Select);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Insert);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Update);
    FRIEND_TEST(Test_ucm_lib_swc_bdb__FileSet_HRecord, Remove);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* prefix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* suffix{""};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const char* fsname{"hrecord"};

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet_HRecord(bool wlock, const fun::string& path,
                             lib::rte::sec::Service& sec_service) noexcept;

    FileSet_HRecord(FileSet_HRecord&&)      = delete;
    FileSet_HRecord(FileSet_HRecord const&) = delete;

    FileSet_HRecord& operator=(FileSet_HRecord&&)      = delete;
    FileSet_HRecord& operator=(FileSet_HRecord const&) = delete;

    virtual ~FileSet_HRecord() = default;

    /// @brief Get the count of HRecords matching a query.
    /// @param[in] query Query object to get the HRecords.
    UCMSResult<Result> count(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Get the HRecords matching a query.
    /// @param[in] query Query object to get the HRecords.
    UCMSResult<Result> select(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Insert the HRecords.
    /// @param[in] query Query object to insert the HRecords.
    UCMSResult<Result> insert(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Update the HRecords.
    /// @param[in] query Query object to update the HRecords.
    UCMSResult<Result> update(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Remove the HRecords.
    /// @param[in] query Query object to remove the HRecords.
    UCMSResult<Result> remove(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

private:
    /// @brief Load the HRecord object.
    UCMSResult<swc::HRecord> load(utl::FIO_Cache& cache) noexcept;

    /// @brief Save the HRecord object.
    /// @param[in] obj HRecord object to save.
    lib::err::Error save(const swc::HRecord& obj) noexcept;
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_HRECORD_H_
