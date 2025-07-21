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

/// @file         ucm/lib/swc/db/bdb/select_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__SELECT_HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__SELECT_HANDLE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/handle.h"
#include "ucm/lib/swc/db/bdb/fileset_irecord.h"
#include "ucm/lib/swc/db/bdb/fileset_hrecord.h"
#include "ucm/lib/swc/db/bdb/fileset_frecord.h"
#include "ucm/lib/swc/db/bdb/fileset_srecord.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class SelectHandle : public Handle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__SelectHandle, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__SelectHandle, CTorFailure);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit SelectHandle(Mutex& mutex, const Tuple& tuple) noexcept;

    SelectHandle(SelectHandle&&)      = delete;
    SelectHandle(SelectHandle const&) = delete;

    SelectHandle& operator=(SelectHandle&&)      = delete;
    SelectHandle& operator=(SelectHandle const&) = delete;

    virtual ~SelectHandle() = default;

    /// @brief Abort transactions executed using the handle from
    ///        previous commit.
    lib::err::Error abort() noexcept override;

    /// @brief Commit the transactions to the backend
    ///        executed using the handle from previous commit.
    lib::err::Error commit() noexcept override;

    /// @brief Execute the query using the handle.
    /// @param[in] query Query with conditions to match the records.
    /// @return A result object with all the records matching the query.
    UCMSResult<Result> do_query(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value) override;

protected:
    FileSet_IRecord fs_irecord_;
    FileSet_HRecord fs_hrecord_;
    FileSet_FRecord fs_frecord_;
    FileSet_SRecord fs_srecord_;
    lib::err::UCMCode begin_success_{lib::err::UCMCode::kSuccess};

    explicit SelectHandle(bool wlock, Mutex& mutex,
                          const Tuple& tuple) noexcept;

    /// @brief Get the result object with count of the records matching the query
    /// @param[in] query Query with conditions to match the records.
    /// @return A result object with count of all the records matching the query.
    virtual UCMSResult<Result> count(Query&& query) noexcept;

    /// @brief Get the result object with records matching the query
    /// @param[in] query Query with conditions to match the records.
    /// @return A result object of all the records matching the query.
    virtual UCMSResult<Result> select(Query&& query) noexcept;
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__SELECT_HANDLE_H_
