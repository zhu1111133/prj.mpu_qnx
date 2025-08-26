//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/ucm_state_machine/ucm/lib/fsm/ucm_state_machine.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__UCM_STATE_MACHINE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__UCM_STATE_MACHINE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"

#include "ucm/lib/fsm/state_machine.h"
#include "ucm/lib/fsm/types.h"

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
public:
    explicit UCMStateMachine() noexcept
        : UCMStateMachineBase(UCMStateMachineBase::StateTable_t{},
                              UCMStateName::kIdle, UCMStateName::kInvalid,
                              OpStatusCode::kInvalid)
    {}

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

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__UCM_STATE_MACHINE_H_
