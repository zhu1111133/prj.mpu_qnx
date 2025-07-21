//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/transaction_state.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_STATE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_STATE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fsm/swpstate_cache.h"
#include "ucm/lib/app/core_context.h"

#include <memory>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class TransactionState transaction_state.h ucm/lib/dbs/transaction_state.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief A class to maintain Transaction State.
/// Please, not that all state updates are meant to be done in a synchroinized
/// context, so use of atomics and mutexes here is not needed. The state
/// object is private for the Transaction, so any access to it is via a
/// Transaction adapter method.
///
class TransactionState final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, set_both);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, update);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, create);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, swp_scache_open);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, swp_scache_recover);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, get_recover_prev1);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, get_recover_prev2);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionState, transfer_counter_update);
#endif

private:
    explicit TransactionState(id_type key, uint64_t persist_frequency) noexcept;

public:
    using Type                = fsm::SWPStateName;
    using Step                = fsm::SWPStateStep;
    using TransferCounterPair = utl::CounterPair<usize_type>;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    TransactionState(TransactionState&&)      = default;
    TransactionState(const TransactionState&) = delete;

    TransactionState& operator=(TransactionState&&)      = delete;
    TransactionState& operator=(const TransactionState&) = delete;

    ~TransactionState() = default;

    /// @brief Setup the object for autoclean.
    void autodel() noexcept;

    /// @brief Return the streaming flag.
    bool streaming() const noexcept;

    /// @brief Get the current state.
    Type get_curr() const noexcept;
    Step get_curr_step() const noexcept;

    /// @brief Get the previous state.
    Type get_prev() const noexcept;
    Step get_prev_step() const noexcept;

    /// @brief Set the current state.
    void set_both(Type cvalue, Type pvalue) noexcept;
    void set_both_step(Step cvalue, Step pvalue) noexcept;

    void update(Type nstate, Step nstep) noexcept;
    void update(Type nstate) noexcept;
    void update(Step nstep) noexcept;

    lib::err::Error swp_scache_open() noexcept;

    TransferCounterPair transfer_counter() const noexcept;

    lib::err::Error transfer_counter_update(const TransferCounterPair& counter,
                                            bool force_update = false) noexcept;

    static std::unique_ptr<TransactionState>
    create(id_type key, uint64_t persist_frequency) noexcept;

private:
    id_type key_;
    Type prev_{Type::kInvalid};
    Type curr_{Type::kInvalid};
    Step prev_step_{Step::kNone};
    Step curr_step_{Step::kNone};
    bool streaming_{false};
    std::unique_ptr<fsm::SWPStateCache> swp_scache_{};
    uint64_t persist_frequency_{0U};

    lib::err::Error swp_scache_recover() noexcept;

    /// @brief Get and analyze the current recovery state.
    fsm::SWPStateCache::GetIdxResult get_recover_curr() noexcept;

    /// @brief Get and analyze the previous recovery state.
    fsm::SWPStateCache::GetIdxResult
    get_recover_prev(std::uint32_t idx) noexcept;
};

inline void TransactionState::autodel() noexcept
{
    swp_scache_->autodel();
}

inline bool TransactionState::streaming() const noexcept
{
    return streaming_;
}

inline TransactionState::Type TransactionState::get_curr() const noexcept
{
    return curr_;
}

inline TransactionState::Type TransactionState::get_prev() const noexcept
{
    return prev_;
}

inline TransactionState::Step TransactionState::get_curr_step() const noexcept
{
    return curr_step_;
}

inline TransactionState::Step TransactionState::get_prev_step() const noexcept
{
    return prev_step_;
}

inline TransactionState::TransferCounterPair
TransactionState::transfer_counter() const noexcept
{
    return swp_scache_->transfer_counters();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_STATE_H_
