//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/transaction.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__TRANSACTION_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__TRANSACTION_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/backend.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Transaction
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, Abort);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, Commit);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery1);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery2);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery3);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery4);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery5);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery6);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, DoQuery7);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, IRecords_Count);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, HRecords_Count);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, FRecords_Count);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SRecords_Count);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, IRecords_Select);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, HRecords_Select);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, FRecords_Select);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SRecords_Select);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_SelectLast1);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Resolve);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Replace1);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Replace2);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Replace3);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Create_irec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Create_irec_frec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Create_irec_frec_srec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Create_srec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Create_hrec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Create_frec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Remove_srec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Remove_irec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Remove_frec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Remove_frec_srec);
    FRIEND_TEST(Test_ucm_lib_swc_db__Transaction, SwC_Update);
#endif

public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit Transaction(
        bool wlock, fun::vector<std::unique_ptr<Backend>>& backends) noexcept;

    Transaction(Transaction&&)      = default;
    Transaction(Transaction const&) = delete;

    Transaction& operator=(Transaction&&)      = default;
    Transaction& operator=(Transaction const&) = delete;

    virtual ~Transaction() noexcept;

    lib::err::Error abort() noexcept;

    lib::err::Error commit() noexcept;

    UCMSResult<Result> do_query(Query&& query) noexcept(
        std::is_nothrow_move_constructible<Query>::value);

    UCMSResult<Result> irecords_select() noexcept;
    UCMSResult<Result> frecords_select() noexcept;
    UCMSResult<Result> hrecords_select() noexcept;
    UCMSResult<Result> srecords_select() noexcept;
    UCMSResult<Result> irecords_select(fun::string&& name) noexcept;
    UCMSResult<Result>
    irecords_select(fun::string&& name, Version&& version) noexcept;
    UCMSResult<Result> hrecords_select(fun::string&& name) noexcept;
    UCMSResult<Result>
    hrecords_select(fun::string&& name, Version&& version) noexcept;
    UCMSResult<Result> hrecords_select(const action_type& astate,
                                       const aerror_type& aerror) noexcept;
    UCMSResult<Result> hrecords_select(const action_type& astate) noexcept;

    /// @brief Selects all hrecords with timestamp in the interval
    ///        [timestamp_ge, timestamp_lt)
    /// @param timestamp_lt Earliest timestamp (inclusive)
    /// @param timestamp_lt Latest timestamp (exclusive)
    /// @return The hrecords with timestamp in the given interval sorted by timestamp
    UCMSResult<Result> hrecords_select(tstamp_type timestamp_ge,
                                       tstamp_type timestamp_lt) noexcept;
    UCMSResult<Result>
    frecords_select(fun::string&& name, Version&& version) noexcept;
    UCMSResult<Result> frecords_select(fun::string&& name, Version&& version,
                                       FRecord::Type&& type) noexcept;

    UCMSResult<Result> srecords_select(fun::string&& name) noexcept;
    UCMSResult<Result>
    srecords_select(fun::string&& name, Version&& version) noexcept;

    UCMSResult<unique_type> irecords_count() noexcept;
    UCMSResult<unique_type> frecords_count() noexcept;
    UCMSResult<unique_type> hrecords_count() noexcept;
    UCMSResult<unique_type> srecords_count() noexcept;
    UCMSResult<unique_type> irecords_count(const fun::string& name) noexcept;
    UCMSResult<unique_type>
    irecords_count(const fun::string& name, const Version& version) noexcept;
    UCMSResult<unique_type>
    frecords_count(const fun::string& name, const Version& version) noexcept;
    UCMSResult<unique_type>
    frecords_count(const fun::string& name, const Version& version,
                   const FRecord::Type& type) noexcept;
    UCMSResult<unique_type> srecords_count(const fun::string& name) noexcept;
    UCMSResult<unique_type>
    srecords_count(const fun::string& name, const Version& version) noexcept;

    UCMSResult<unique_type> hrecords_count(const fun::string& name) noexcept;
    UCMSResult<unique_type>
    hrecords_count(const fun::string& name, const Version& version) noexcept;
    UCMSResult<unique_type> hrecords_count(const action_type& action,
                                           const aerror_type& aerror) noexcept;
    UCMSResult<unique_type> hrecords_count(const action_type& action) noexcept;
    UCMSResult<unique_type>
    hrecords_count(tstamp_type timestamp_ge, tstamp_type timestamp_lt) noexcept;

    UCMSResult<Result>
    swc_select_last(const fun::string& swname, const Version& version) noexcept;
    UCMSResult<Result> swc_select_last(const fun::string& swname,
                                       const action_type& action) noexcept;
    UCMSResult<Result>
    swc_select_last(const fun::string& swname, const action_type& action,
                    const aerror_type& aerror) noexcept;

    UCMSResult<Result> swc_replace(FRecord&& frec) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value);
    UCMSResult<Result>
    swc_replace(FRecord&& frec, const FRecord::Type& type) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value);
    UCMSResult<Result> swc_replace(SRecord&& srec) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value);

    UCMSResult<Result> swc_resolve(const IRecord& irec) noexcept;

    lib::err::Error swc_update(DepUnit&& unit, astate_type&& astate,
                               aerror_type&& aerror) noexcept;
    lib::err::Error
    swc_create(IRecord&& irec, FRecord&& frec, SRecord&& srec) noexcept;
    lib::err::Error swc_create(IRecord&& irec, FRecord&& frec) noexcept;
    lib::err::Error swc_create(IRecord&& irec) noexcept;
    lib::err::Error swc_create(FRecord&& frec) noexcept;
    lib::err::Error swc_create(SRecord&& srec) noexcept;
    lib::err::Error swc_create(HRecord&& hrec) noexcept;
    lib::err::Error swc_remove(FRecord&& frec, SRecord&& srec) noexcept;
    lib::err::Error swc_remove(SRecord&& srec) noexcept;
    lib::err::Error swc_remove(FRecord&& frec) noexcept;
    /// @brief Function removes SwC IRecord.
    /// \param [IN] IRecord object
    lib::err::Error swc_remove(IRecord&& irec) noexcept;

protected:
    bool wlock_{false};
    fun::vector<std::unique_ptr<Handle>> handles_{};
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__TRANSACTION_H_
