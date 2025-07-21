//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/update_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__UPDATE_HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__UPDATE_HANDLE_H_

#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/swc/db/bdb/select_handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class UpdateHandle : public SelectHandle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Count);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Select);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Insert);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Update);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Remove);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, DoQuery);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Commit);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Abort);
#endif

public:
    explicit UpdateHandle(Mutex& mutex, const Tuple& tuple) noexcept;

    UpdateHandle(UpdateHandle&&)      = delete;
    UpdateHandle(UpdateHandle const&) = delete;

    UpdateHandle& operator=(UpdateHandle&&)      = delete;
    UpdateHandle& operator=(UpdateHandle const&) = delete;

    virtual ~UpdateHandle();

    /// @brief Abort transactions executed using the handle from
    ///        previous commit.
    virtual lib::err::Error abort() noexcept override;

    /// @brief Commit the transactions to the backend
    ///        executed using the handle from previous commit.
    virtual lib::err::Error commit() noexcept override;

    /// @brief Execute the query using the handle.
    /// @param[in] query Query with conditions to match the records.
    /// @return A result object with all the records matching the query.
    virtual UCMSResult<Result> do_query(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value) override;

protected:
    /// @brief Execute the query to insert records.
    /// @param[in] query Query with the records.
    /// @return A result object with all the records inserted using the query.
    virtual UCMSResult<Result> insert(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Execute the query to update records.
    /// @param[in] query Query with the records.
    /// @return A result object with all the records updated using the query.
    virtual UCMSResult<Result> update(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    /// @brief Execute the query to remove records.
    /// @param[in] query Query with the records.
    /// @return A result object with all the records removed using the query.
    virtual UCMSResult<Result> remove(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__UPDATE_HANDLE_H_
