//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MODEFSM_H_INCLUDED
#define MODEFSM_H_INCLUDED

#include <LogManager.h>
#include <NmChannelConfig.h>
#include <State.h>
#include <ara/core/array.h>

namespace nm
{
using FsmStatesArray = ara::core::Array<CState*, static_cast<int32_t>(ENetworkMode::size)>;

/// @brief: Represents FSM for one channel
class CModeFsm
{
public:
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
    CModeFsm(FsmStatesArray f_states, const ENetworkMode f_initialState);

    /// Initialize StateMachines
    void initialize();

    /// Terminate StateMachines
    void terminate();

    /// Initiates the processing of FSM state.
    /// @param f_networkRequested NetworkRequestedState status
    /// @param f_messageCame Status of whether nmMessage is received.
    void process(const bool f_networkRequested, const bool f_messageCame);

    /// Gets the current mode of the state machine.
    /// @return Current mode of the state machine
    ENetworkMode getCurrentMode() const
    {
        return m_currentMode;
    }
    /// Triggers the transition between Network Mode, Prepare Bus Sleep Mode and Bus Sleep Mode.
    /// @param f_newMode New network mode to be transitioned to
    /// @param f_networkRequested NetworkRequestedState status
    void changeState(ENetworkMode f_newMode, const bool f_networkRequested);

    /// Performs processing when sending message.
    void onNmMessageSent();

    /// Performs processing when the Requested State of the related PN changes.
    /// @param f_requestedState Requested state of related PN
    void onNmPnRequestedStateUpdate(const bool f_requestedState);

private:
    FsmStatesArray m_internalStates;
    ENetworkMode m_currentMode;
};
} // namespace nm

#endif
