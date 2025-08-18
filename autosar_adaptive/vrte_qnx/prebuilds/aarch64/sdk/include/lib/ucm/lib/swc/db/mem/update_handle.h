//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/mem/update_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__UPDATE_HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__UPDATE_HANDLE_H_

#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/swc/db/mem/select_handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace mem {

class UpdateHandle : public SelectHandle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Insert1);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Insert2);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Insert3);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Insert4);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Update1);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Update2);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Update3);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Remove1);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, Remove2);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, DoQuery1);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, DoQuery2);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, DoQuery3);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__UpdateHandle, DoQuery4);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit UpdateHandle(Mutex& mutex, const Tuple& tuple,
                          fun::vector<IRecord>& irecords,
                          fun::vector<HRecord>& hrecords,
                          fun::vector<FRecord>& frecords,
                          fun::vector<SRecord>& srecords, unique_type& iunique,
                          unique_type& hunique, unique_type& funique,
                          unique_type& sunique) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    UpdateHandle(UpdateHandle&&)      = default;
    UpdateHandle(UpdateHandle const&) = delete;

    UpdateHandle& operator=(UpdateHandle&&)      = delete;
    UpdateHandle& operator=(UpdateHandle const&) = delete;

    virtual ~UpdateHandle() = default;

    lib::err::Error abort() noexcept override;

    lib::err::Error commit() noexcept override;

    UCMSResult<Result> do_query(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value) override;

protected:
    unique_type& iunique_;
    unique_type& hunique_;
    unique_type& funique_;
    unique_type& sunique_;

    virtual UCMSResult<Result> insert(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);
    virtual UCMSResult<Result> update(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);
    virtual UCMSResult<Result> remove(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    fun::vector<unique_type> insert(fun::vector<IRecord>&& recs) noexcept(
        std::is_nothrow_move_constructible<fun::vector<IRecord>>::value);
    void insert(fun::vector<HRecord>&& recs,
                const fun::vector<unique_type>&
                    uniqvec) noexcept(std::
                                          is_nothrow_move_constructible<
                                              fun::vector<HRecord>>::value);
    void insert(fun::vector<FRecord>&& recs,
                const fun::vector<unique_type>&
                    uniqvec) noexcept(std::
                                          is_nothrow_move_constructible<
                                              fun::vector<FRecord>>::value);
    void insert(fun::vector<SRecord>&& recs) noexcept(
        std::is_nothrow_move_constructible<fun::vector<SRecord>>::value);
};

}  // namespace mem
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__UPDATE_HANDLE_H_
