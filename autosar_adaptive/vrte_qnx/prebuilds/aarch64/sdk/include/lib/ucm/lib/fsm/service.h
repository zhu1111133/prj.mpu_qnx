//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmBH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmBH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fsm/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__SERVICE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/service.h"
#include "ucm/lib/dbs/service.h"

#include "ucm/lib/fsm/ucmstate_cache.h"
#include "ucm/lib/fsm/ucm_state_machine.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fsm__Service, ctor);
    FRIEND_TEST(Test__ucm_lib_fsm__Service, setup_nolock);
    FRIEND_TEST(Test__ucm_lib_fsm__Service, startoff_nolock);
    FRIEND_TEST(Test__ucm_lib_fsm__Service, shutdown_nolock);
#endif

    using Base = app::Service;

public:
    explicit Service(lib::dbs::Service& dbs) noexcept;

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    UCMStateMachine& ucm_state_machine() noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    lib::dbs::Service& dbs_;
    UCMStateMachine ucm_sm_;
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__SERVICE_H_
