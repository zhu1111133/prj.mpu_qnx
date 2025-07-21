//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/ucmstate_cache/ucm/lib/fsm/ucmstate_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__UCMSTATE_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__UCMSTATE_CACHE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/dbs/database.h"
#include "ucm/lib/dbs/file_pair.h"

#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fsm/dbs/types.h"
#include "ucm/lib/fsm/dbs/entry.h"
#include "ucm/lib/fsm/dbs/record.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

class UCMStateCache : public dbs::Record
                    , virtual protected ucm::mock::Sequence
{
public:
    using Error        = lib::err::Error;
    using UCMCode      = lib::err::UCMCode;
    using Entry        = dbs::Entry<dbs::XState>;
    using GetResult    = lib::fun::Result<UCMState, Error>;
    using GetIdxResult = lib::fun::Result<uint32_t, Error>;

    explicit UCMStateCache(
            std::unique_ptr<lib::dbs::FilePair>&& filepair) noexcept
        : dbs::Record{std::move(filepair)}
    {}

    UCMStateCache(UCMStateCache&&)      = delete;
    UCMStateCache(UCMStateCache const&) = delete;

    UCMStateCache& operator=(UCMStateCache&&)      = delete;
    UCMStateCache& operator=(UCMStateCache const&) = delete;

    ~UCMStateCache() = default;

    lib::err::Error dbopen() noexcept
    { return pop<lib::err::Error>(); }

    GetResult get() const noexcept
    {
        bool eflag = pop<bool>();
        if (eflag) {
            return GetResult(pop<Error>());
        }
        else {
            return GetResult(pop<UCMState>());
        }
    }

    GetResult get(std::uint32_t) const noexcept
    {
        bool eflag = pop<bool>();
        if (eflag) {
            return GetResult(pop<Error>());
        }
        else {
            return GetResult(pop<UCMState>());
        }
    }

    GetIdxResult get_curridx() const noexcept
    {
        bool eflag = pop<bool>();
        if (eflag) {
            return GetIdxResult(pop<Error>());
        }
        else {
            return GetIdxResult(pop<uint32_t>());
        }
    }

    GetIdxResult get_previdx(std::uint32_t) const noexcept
    {
        bool eflag = pop<bool>();
        if (eflag) {
            return GetIdxResult(pop<Error>());
        }
        else {
            return GetIdxResult(pop<uint32_t>());
        }
    }

    lib::err::Error set(const UCMState&) noexcept
    { return pop<lib::err::Error>(); }

protected:
    lib::err::Error reset() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error fetch() noexcept override
    { return pop<lib::err::Error>(); }

    lib::err::Error check() const noexcept override
    { return pop<lib::err::Error>(); }

    dbs::Header& header() & noexcept override
    { return pop<dbs::Header&>(); }

    const dbs::Header& header() const& noexcept override
    { return pop<const dbs::Header&>(); }

    void* record_buff() & noexcept override
    { return pop<void*>(); }

    const void* record_buff() const& noexcept override
    { return pop<const void*>(); }

    std::uint32_t record_size() const noexcept override
    { return pop<std::uint32_t>(); }

    std::uint32_t record_items() const noexcept override
    { return pop<std::uint32_t>(); }
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__UCMSTATE_CACHE_H_
