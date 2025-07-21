//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fsm/swpstate_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__SWPSTATE_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__SWPSTATE_CACHE_H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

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

class SWPStateCache final : public dbs::Record
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, ctor);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, xstate_log);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, record_dump);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, dbopen);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, get1);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, get2);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, get_curridx);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, get_previdx);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, set);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, counters_m_update);
    FRIEND_TEST(Test__ucm_lib_fsm__SWPStateCache, counters_c_update);
#endif

    using Base     = dbs::Record;
    using Mutex    = std::mutex;
    using FilePair = lib::dbs::FilePair;

public:
    using Error   = lib::err::Error;
    using UCMCode = lib::err::UCMCode;
    using Entry   = dbs::Entry<dbs::TState>;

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

    explicit SWPStateCache(std::unique_ptr<FilePair>&& filepair) noexcept;

    SWPStateCache(SWPStateCache&&)      = delete;
    SWPStateCache(SWPStateCache const&) = delete;

    SWPStateCache& operator=(SWPStateCache&&)      = delete;
    SWPStateCache& operator=(SWPStateCache const&) = delete;

    ~SWPStateCache() = default;

    lib::err::Error dbopen() noexcept;

    GetResult get() const noexcept;

    GetResult get(std::uint32_t idx) const noexcept;

    GetIdxResult get_curridx() const noexcept;

    GetIdxResult get_previdx(std::uint32_t idx) const noexcept;

    lib::err::Error set(const SWPState& values) noexcept;

    lib::err::Error transfer_counter_update(
        const TransferCounterPair& transfer_counter) noexcept;

    TransferCounterPair transfer_counters() const noexcept;

protected:
    lib::err::Error reset() noexcept override;

    lib::err::Error fetch() noexcept override;

    lib::err::Error check() const noexcept override;

    dbs::Header& header() & noexcept override;

    const dbs::Header& header() const& noexcept override;

    void* record_buff() & noexcept override;

    const void* record_buff() const& noexcept override;

    std::uint32_t record_size() const noexcept override;

    std::uint32_t record_items() const noexcept override;

private:
    Entry entry_{};
    TransferCounterPair transfer_counter_{0, 0, 0};
    mutable Mutex mutex_{};

    void record_dump() const noexcept;

    void xstate_log(const char* msg, const dbs::TState& xstate) const noexcept;
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__SWPSTATE_CACHE_H_
