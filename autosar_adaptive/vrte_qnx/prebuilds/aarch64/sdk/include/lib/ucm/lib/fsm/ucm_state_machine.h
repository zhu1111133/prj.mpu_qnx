// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/fsm/ucm_state_machine.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__UCM_STATE_MACHINE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__UCM_STATE_MACHINE_H_

#include "ucm/lib/fsm/state_machine.h"
#include "ucm/lib/fsm/types.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

using UCMStateMachineBase =
    StateMachine<UCMStateName, UCMStateInput, OpStatusCode, UCMStateInput_sz,
                 UCMStateName_sz>;

class UCMStateMachine : public UCMStateMachineBase
{

#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fsm__ucm_state_machine_CT, StateSwitching);
    FRIEND_TEST(Test__ucm_lib_fsm__ucm_state_machine_CT, StateSwitchingAsync);
    FRIEND_TEST(Test__ucm_lib_fsm__UCMStateMachine, StateSwitching);
#endif

public:
    explicit UCMStateMachine() noexcept;

    UCMStateMachine(UCMStateMachine&&) noexcept            = delete;
    UCMStateMachine& operator=(UCMStateMachine&&) noexcept = delete;

    UCMStateMachine(const UCMStateMachine&) noexcept            = delete;
    UCMStateMachine& operator=(const UCMStateMachine&) noexcept = delete;

    ~UCMStateMachine() noexcept = default;
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCMS_PLATFORM__UCM_LIB_FSM__UCM_STATE_MACHINE_H_
