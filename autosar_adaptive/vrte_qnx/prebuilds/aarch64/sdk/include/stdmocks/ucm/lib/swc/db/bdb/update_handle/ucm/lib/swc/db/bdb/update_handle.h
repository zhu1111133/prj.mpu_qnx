//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/update_handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__UPDATE_HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__UPDATE_HANDLE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/bdb/select_handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class UpdateHandle : public SelectHandle, virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Count);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Select);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Insert);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Update);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, Remove);
    FRIEND_TEST(Test_ucm_lib_swc_db_bdb__UpdateHandle, DoQuery);
#endif

public:
    explicit UpdateHandle(Mutex& mutex, const Tuple& tuple) noexcept
        : SelectHandle(true, mutex, tuple)
    {}

    UpdateHandle(UpdateHandle&&)      = default;
    UpdateHandle(UpdateHandle const&) = delete;

    UpdateHandle& operator=(UpdateHandle&&)      = default;
    UpdateHandle& operator=(UpdateHandle const&) = delete;

    virtual ~UpdateHandle() noexcept {};

    virtual lib::err::Error abort() noexcept override
    {
        return pop<lib::err::Error>();
    }

    virtual lib::err::Error commit() noexcept override
    {
        return pop<lib::err::Error>();
    }

    virtual UCMSResult<Result> do_query(Query&&) noexcept(
        std::is_nothrow_move_constructible<Query>::value) override
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

protected:
    virtual UCMSResult<Result>
    insert(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    virtual UCMSResult<Result>
    update(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

    virtual UCMSResult<Result>
    remove(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
};

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__UPDATE_HANDLE_H_
