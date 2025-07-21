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

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/mem/select_handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace mem {

class UpdateHandle : public SelectHandle, virtual protected ucm::mock::Sequence
{

public:
    explicit UpdateHandle(Mutex& mutex, const Tuple& tuple,
                          fun::vector<IRecord>& irecords,
                          fun::vector<HRecord>& hrecords,
                          fun::vector<FRecord>& frecords,
                          fun::vector<SRecord>& srecords, unique_type& iunique,
                          unique_type& hunique, unique_type& funique,
                          unique_type& sunique) noexcept
        : SelectHandle(true, mutex, tuple, irecords, hrecords, frecords,
                       srecords)
        , iunique_{iunique}
        , hunique_{hunique}
        , funique_{funique}
        , sunique_{sunique}
    {}

    UpdateHandle(UpdateHandle&&)      = default;
    UpdateHandle(UpdateHandle const&) = delete;

    UpdateHandle& operator=(UpdateHandle&&)      = default;
    UpdateHandle& operator=(UpdateHandle const&) = delete;

    virtual ~UpdateHandle() = default;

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
    unique_type& iunique_;
    unique_type& hunique_;
    unique_type& funique_;
    unique_type& sunique_;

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

    fun::vector<unique_type> insert(fun::vector<IRecord>&&) noexcept(
        std::is_nothrow_move_constructible<fun::vector<IRecord>>::value)
    {
        return pop<fun::vector<unique_type>>();
    }

    void
    insert(fun::vector<HRecord>&&, const fun::vector<unique_type>&) noexcept(
        std::is_nothrow_move_constructible<fun::vector<HRecord>>::value)
    {
        pop<void>();
    }

    void
    insert(fun::vector<FRecord>&&, const fun::vector<unique_type>&) noexcept(
        std::is_nothrow_move_constructible<fun::vector<FRecord>>::value)
    {
        pop<void>();
    }

    void insert(fun::vector<SRecord>&&) noexcept(
        std::is_nothrow_move_constructible<fun::vector<SRecord>>::value)
    {
        pop<void>();
    }
};

}  // namespace mem
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__UPDATE_HANDLE_H_
