//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/mem/select_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__SELECT_HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__SELECT_HANDLE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace mem {

class SelectHandle : public Handle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__SelectHandle, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__SelectHandle, Count);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__SelectHandle, Select);
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__SelectHandle, DoQuery);
#endif

public:
    explicit SelectHandle(Mutex& mutex, const Tuple& tuple,
                          fun::vector<IRecord>& irecords,
                          fun::vector<HRecord>& hrecords,
                          fun::vector<FRecord>& frecords,
                          fun::vector<SRecord>& srecords) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    SelectHandle(SelectHandle&&)      = default;
    SelectHandle(SelectHandle const&) = delete;

    SelectHandle& operator=(SelectHandle&&)      = delete;
    SelectHandle& operator=(SelectHandle const&) = delete;

    virtual ~SelectHandle() = default;

    lib::err::Error abort() noexcept override;

    lib::err::Error commit() noexcept override;

    UCMSResult<Result> do_query(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value) override;

protected:
    fun::vector<IRecord>& irecords_;
    fun::vector<HRecord>& hrecords_;
    fun::vector<FRecord>& frecords_;
    fun::vector<SRecord>& srecords_;

    explicit SelectHandle(bool wlock, Mutex& mutex, const Tuple& tuple,
                          fun::vector<IRecord>& irecords,
                          fun::vector<HRecord>& hrecords,
                          fun::vector<FRecord>& frecords,
                          fun::vector<SRecord>& srecords) noexcept;

    virtual UCMSResult<Result> count(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    virtual UCMSResult<Result> select(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);
};

}  // namespace mem
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__SELECT_HANDLE_H_
