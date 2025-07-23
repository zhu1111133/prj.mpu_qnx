//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/dbs/snapshot/ucm/lib/dbs/snapshot.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__SNAPSHOT_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__SNAPSHOT_H_

#include <cstddef>
#include <cstdint>
#include <functional>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/log/class_logger.h"

#include "ucm/lib/dbs/types.h"
#include "ucm/lib/dbs/fio_buffer.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

class Snapshot final : virtual protected ucm::mock::Sequence
                     , public log::ClassLogger
{
public:
    struct Config
    {
        bool circmode_{false};
    };

    static err::Error clone(Snapshot&, Snapshot&) noexcept
    { return pop<lib::err::Error>(); }

    explicit Snapshot(fun::string&&) noexcept {}

    Snapshot(Snapshot&&)      = delete;
    Snapshot(const Snapshot&) = delete;

    Snapshot& operator=(Snapshot&&)      = delete;
    Snapshot& operator=(const Snapshot&) = delete;

    ~Snapshot() = default;

    void dtor_remove() noexcept {}

    err::Error open() noexcept
    { return pop<err::Error>(); }

    err::Error close() noexcept
    { return pop<err::Error>(); }

    err::Error reset() noexcept
    { return pop<err::Error>(); }

    err::Error create() noexcept
    { return pop<err::Error>(); }

    fun::Result<off_t, err::Error> fsize() noexcept
    {
        using Error = err::Error;
        using Result = fun::Result<off_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<off_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    fun::Result<vcounter_type, err::Error> check() noexcept
    {
        using Error = err::Error;
        using Result = fun::Result<vcounter_type, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<vcounter_type>());
        }
        else {
            return Result(pop<Error>());
        }
    }


    fun::Result<vcounter_type, err::Error>
    append(vcounter_type, const void*, std::size_t) noexcept
    {
        using Error = lib::err::Error;
        using Result = lib::fun::Result<vcounter_type, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<vcounter_type>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    fun::Result<vcounter_type, lib::err::Error>
    update(vcounter_type, const void*, std::size_t) noexcept
    {
        using Error = lib::err::Error;
        using Result = lib::fun::Result<uint64_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<vcounter_type>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    lib::err::Error readall(rdcallback_t&) noexcept
    {
        return pop<lib::err::Error>();
    }
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__SNAPSHOT_H_
