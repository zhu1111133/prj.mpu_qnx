//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NETWORKMODESTATE_H_INCLUDED
#define NETWORKMODESTATE_H_INCLUDED

#include <LogManager.h>
#include <NormalSubState.h>
#include <ReadyToSleepSubState.h>
#include <RepeatMessageSubState.h>
#include <State.h>
#include <nm_timer.h>

namespace nm
{
///@brief sub state type definition for NetworkModeState
enum class ENmNetworkModeSubStateType : uint8_t
{
    none,
    repeatMessageState,
    normalState,
    readyToSleepState,
};

/// @brief: Network Mode
class CNetworkModeState : public CState
{
public:
    void initialize() override;
    void terminate() override;
    ENetworkMode onEntry(const bool) override;
    ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears) override;
    void onNmMessageSent() override;
    void onNmPnRequestedStateUpdate(const bool f_requestedState) override;
    CNetworkModeState(const CNmChannelConfig& f_config, CNmMessage& f_message);

    // rule of five
    CNetworkModeState()                                    = delete;
    ~CNetworkModeState() override                          = default;
    CNetworkModeState(const CNetworkModeState&)            = delete;
    CNetworkModeState(CNetworkModeState&&)                 = delete;
    CNetworkModeState& operator=(const CNetworkModeState&) = delete;
    CNetworkModeState& operator=(CNetworkModeState&&)      = delete;

protected:
    /* RULECHECKER_comment(1, 7, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    CReadyToSleepSubState m_readyToSleep;
    CNormalSubState m_normal;
    CRepeatMsgSubState m_repeatMsg;
    // A flag that determines if the current state is in Normal Operation State.
    bool m_stateIsNormal;
    // A flag that determines if the current state is in Repeat Message State.
    bool m_stateIsRepeat;

private:
    ENmNetworkModeSubStateType getCurrentState() const;
    bool isValidRepeatMessageStateTransitionCnRequested(const bool f_networkRequested) const;
    bool isValidRepeatMessageStateTransitionPnRequested(const bool f_requestedState) const;
    void onEntryRepeatMessageState();

    /// Control the start/stop of nmMsgCycleTimer associated with state transitions.
    /// @param f_beforeState substate of NetorkMode before state transition
    /// @param f_afterState  substate of NetorkMode before state transition
    /// @param f_isReEntry flag indicating whether re-entry has occurred
    void processMsgCycleTimerControl(const ENmNetworkModeSubStateType f_beforeState,
                                     const ENmNetworkModeSubStateType f_afterState,
                                     bool f_isReEntry);

private:
    CNmMessage& m_nmMessage;
    bool m_pnHandleMultipleNetworkRequests;
    // True for the latest SM request, false otherwise.
    bool m_networkRequested;
};
} // namespace nm

#endif
