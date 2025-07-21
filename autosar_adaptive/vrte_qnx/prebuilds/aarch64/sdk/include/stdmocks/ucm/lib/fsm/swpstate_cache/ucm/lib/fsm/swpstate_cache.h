//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/swpstate_cache/ucm/lib/fsm/swpstate_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__SWPSTATE_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__SWPSTATE_CACHE_H_

#include <mutex>
#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/dbs/database.h"
#include "ucm/lib/dbs/file_pair.h"
#include "ucm/lib/utl/counter_pair.h"

#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fsm/dbs/types.h"
#include "ucm/lib/fsm/dbs/entry.h"
#include "ucm/lib/fsm/dbs/record.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

class SWPStateCache final
    : public dbs::Record
    , virtual protected ucm::mock::Sequence
{
public:
    using Error   = lib::err::Error;
    using UCMCode = lib::err::UCMCode;

    using TransferCounterPair = utl::CounterPair<usize_type>;

    struct Counter
    {
        usize_type items_;
        usize_type bytes_;
        usize_type blocks_;
    };

    struct StateInfo
    {
        explicit StateInfo(const SWPState& state,
                           const Counter& transfer_m_counter,
                           const Counter& transfer_c_counter)
            : state_{state}
            , transfer_m_counter_{transfer_m_counter}
            , transfer_c_counter_{transfer_c_counter}
        {}

        SWPState state_;
        Counter transfer_m_counter_;
        Counter transfer_c_counter_;
    };

    using GetResult    = lib::fun::Result<StateInfo, Error>;
    using GetIdxResult = lib::fun::Result<uint32_t, Error>;

    explicit SWPStateCache(
        std::unique_ptr<lib::dbs::FilePair>&& filepair) noexcept
        : dbs::Record{std::move(filepair)}
    {}

    SWPStateCache(SWPStateCache&&)      = delete;
    SWPStateCache(SWPStateCache const&) = delete;

    SWPStateCache& operator=(SWPStateCache&&)      = delete;
    SWPStateCache& operator=(SWPStateCache const&) = delete;

    ~SWPStateCache() = default;

    lib::err::Error dbopen() noexcept { return pop<lib::err::Error>(); }

    GetResult get() const noexcept
    {
        bool eflag = pop<bool>();
        if (eflag) {
            return GetResult(pop<Error>());
        }
        else {
            return GetResult(pop<StateInfo>());
        }
    }

    GetResult get(std::uint32_t) const noexcept
    {
        bool eflag = pop<bool>();
        if (eflag) {
            return GetResult(pop<Error>());
        }
        else {
            return GetResult(pop<StateInfo>());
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

    lib::err::Error set(const SWPState&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error transfer_counter_update(const TransferCounterPair&) noexcept
    {
        return pop<lib::err::Error>();
    }

    TransferCounterPair transfer_counters() const noexcept
    {
        return pop<TransferCounterPair>();
    }

protected:
    lib::err::Error reset() noexcept override { return pop<lib::err::Error>(); }

    lib::err::Error fetch() noexcept override { return pop<lib::err::Error>(); }

    lib::err::Error check() const noexcept override
    {
        return pop<lib::err::Error>();
    }

    dbs::Header& header() & noexcept override { return pop<dbs::Header&>(); }

    const dbs::Header& header() const& noexcept override
    {
        return pop<const dbs::Header&>();
    }

    void* record_buff() & noexcept override { return pop<void*>(); }

    const void* record_buff() const& noexcept override
    {
        return pop<const void*>();
    }

    std::uint32_t record_size() const noexcept override
    {
        return pop<std::uint32_t>();
    }

    std::uint32_t record_items() const noexcept override
    {
        return pop<std::uint32_t>();
    }
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__SWPSTATE_CACHE_H_
