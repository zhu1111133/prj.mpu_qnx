//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fsm/ucmstate_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__UCMSTATE_CACHE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__UCMSTATE_CACHE_H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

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

class UCMStateCache final : public dbs::Record
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, ctor);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, xstate_log);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, record_dump);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, dbopen);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, get1);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, get2);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, get_curridx);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, get_previdx);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateCache, set);
#endif

    using Base     = dbs::Record;
    using Mutex    = std::mutex;
    using FilePair = lib::dbs::FilePair;

public:
    using Error        = lib::err::Error;
    using UCMCode      = lib::err::UCMCode;
    using Entry        = dbs::Entry<dbs::XState>;
    using GetResult    = lib::fun::Result<UCMState, Error>;
    using GetIdxResult = lib::fun::Result<uint32_t, Error>;

    explicit UCMStateCache(std::unique_ptr<FilePair>&& filepair) noexcept;

    UCMStateCache(UCMStateCache&&)      = delete;
    UCMStateCache(UCMStateCache const&) = delete;

    UCMStateCache& operator=(UCMStateCache&&)      = delete;
    UCMStateCache& operator=(UCMStateCache const&) = delete;

    ~UCMStateCache() = default;

    lib::err::Error dbopen() noexcept;

    GetResult get() const noexcept;

    GetResult get(std::uint32_t idx) const noexcept;

    GetIdxResult get_curridx() const noexcept;

    GetIdxResult get_previdx(std::uint32_t idx) const noexcept;

    lib::err::Error set(const UCMState& values) noexcept;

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
    mutable Mutex mutex_{};

    void record_dump() const noexcept;

    void xstate_log(const char* msg, const dbs::XState& xstate) const noexcept;
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__UCMSTATE_CACHE_H_
