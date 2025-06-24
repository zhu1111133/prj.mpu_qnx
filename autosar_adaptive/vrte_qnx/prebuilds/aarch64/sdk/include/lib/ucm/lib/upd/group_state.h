//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/group_state.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__GROUP_STATE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__GROUP_STATE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fsm/ucmstate_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class GroupState group_state.h ucm/lib/dbs/group_state.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief A class to maintain Transactions group state.
/// Please, not that all state updates are meant to be done in a synchronised
/// context, so use of atomics and mutexes here is not needed.
///
class GroupState final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__GroupState, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__GroupState, update);
    FRIEND_TEST(Test__ucm_lib_upd__GroupState, stm_notify);
    FRIEND_TEST(Test__ucm_lib_upd__GroupState, scache_open);
    FRIEND_TEST(Test__ucm_lib_upd__GroupState, scache_recover);
#endif

public:
    using Type     = fsm::UCMState;
    using NameType = fsm::UCMStateName;
    using StepType = fsm::UCMStateStep;

    explicit GroupState(id_type key) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    GroupState(GroupState&&)      = default;
    GroupState(const GroupState&) = delete;

    GroupState& operator=(GroupState&&)      = delete;
    GroupState& operator=(const GroupState&) = delete;

    ~GroupState() = default;

    /// @brief Setup the object for autoclean.
    void autodel() noexcept;

    /// @brief Get the current state.
    Type get_curr() const noexcept;

    /// @brief Get the previous state.
    Type get_prev() const noexcept;

    /// @brief Set the current state.
    void set_both(Type cvalue, Type pvalue) noexcept;

    void set_both(NameType n1, StepType s1, NameType n2, StepType s2) noexcept;

    void update() noexcept;
    void update(Type nstate) noexcept;
    void update(NameType nname) noexcept;
    void update(NameType nname, StepType nstep) noexcept;

    void stm_notify() noexcept;

    lib::err::Error scache_open() noexcept;

    void doupdate(bool flag) noexcept;

private:
    Type prev_{Type{fsm::UCMStateName::kInvalid, fsm::UCMStateStep::kInvalid,
                    0U, fsm::OpStatusCode::kInvalid}};
    Type curr_{Type{fsm::UCMStateName::kIdle, fsm::UCMStateStep::kInitial, 0U,
                    fsm::OpStatusCode::kOk}};
    fun::string dbname_;
    bool doupdate_{false};
    std::unique_ptr<fsm::UCMStateCache> scache_{};

    void stm_notify(NameType state) noexcept;

    lib::err::Error scache_recover() noexcept;
};

inline void GroupState::doupdate(bool flag) noexcept
{
    doupdate_ = flag;
}

inline void GroupState::autodel() noexcept
{
    scache_->autodel();
}

inline GroupState::Type GroupState::get_curr() const noexcept
{
    return curr_;
}

inline GroupState::Type GroupState::get_prev() const noexcept
{
    return prev_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__GROUP_STATE_H_
