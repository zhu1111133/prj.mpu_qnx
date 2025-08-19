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

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace mem {

class SelectHandle : public Handle, virtual protected ucm::mock::Sequence
{
public:
    explicit SelectHandle(Mutex& mutex, const Tuple& tuple,
                          fun::vector<IRecord>& irecords,
                          fun::vector<HRecord>& hrecords,
                          fun::vector<FRecord>& frecords,
                          fun::vector<SRecord>& srecords) noexcept
        : SelectHandle(false, mutex, tuple, irecords, hrecords, frecords,
                       srecords)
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
    fun::vector<IRecord>& irecords_;
    fun::vector<HRecord>& hrecords_;
    fun::vector<FRecord>& frecords_;
    fun::vector<SRecord>& srecords_;

    explicit SelectHandle(bool wlock, Mutex& mutex, const Tuple& tuple,
                          fun::vector<IRecord>& irecords,
                          fun::vector<HRecord>& hrecords,
                          fun::vector<FRecord>& frecords,
                          fun::vector<SRecord>& srecords) noexcept
        : Handle(wlock, mutex, tuple)
        , irecords_{irecords}
        , hrecords_{hrecords}
        , frecords_{frecords}
        , srecords_{srecords}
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

}  // namespace mem
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__SELECT_HANDLE_H_
