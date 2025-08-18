//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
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

#include "ucm/mock/sequence.h"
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

class SelectHandle : public Handle, virtual protected ucm::mock::Sequence
{
public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit SelectHandle(Mutex& mutex, const Tuple& tuple) noexcept
        : SelectHandle(false, mutex, tuple)
    {}

    SelectHandle(SelectHandle&&)      = default;
    SelectHandle(SelectHandle const&) = delete;

    SelectHandle& operator=(SelectHandle&&)      = default;
    SelectHandle& operator=(SelectHandle const&) = delete;

    virtual ~SelectHandle() = default;

    lib::err::Error abort() noexcept override { return pop<lib::err::Error>(); }

    lib::err::Error commit() noexcept override
    {
        return pop<lib::err::Error>();
    }

    UCMSResult<Result> do_query(Query&&) noexcept(
        std::is_nothrow_move_constructible<Query>::value) override
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }

protected:
    FileSet_IRecord fs_irecord_;
    FileSet_HRecord fs_hrecord_;
    FileSet_FRecord fs_frecord_;
    FileSet_SRecord fs_srecord_;
    lib::err::UCMCode begin_success_{lib::err::UCMCode::kSuccess};

    explicit SelectHandle(bool wlock, Mutex& mutex, const Tuple& tuple) noexcept
        : Handle(wlock, mutex, tuple)
        , fs_irecord_{wlock_, specs(), tuple.sec_service_}
        , fs_hrecord_{wlock_, specs(), tuple.sec_service_}
        , fs_frecord_{wlock_, specs(), tuple.sec_service_}
        , fs_srecord_{wlock_, specs(), tuple.sec_service_}
    {}

    virtual UCMSResult<Result>
    count(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<Result>::FromValue(pop<Result>());
        }

        return UCMSResult<Result>::FromError(pop<lib::err::Error>());
    }
    virtual UCMSResult<Result>
    select(Query&&) noexcept(std::is_nothrow_move_constructible<Query>::value)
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

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_BDB__SELECT_HANDLE_H_
