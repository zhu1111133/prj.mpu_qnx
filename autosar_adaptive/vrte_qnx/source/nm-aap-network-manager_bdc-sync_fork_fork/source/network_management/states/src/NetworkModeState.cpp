//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NetworkModeState.h>

namespace nm
{
CNetworkModeState::CNetworkModeState(const CNmChannelConfig& f_config, CNmMessage& f_message)
    : CState{},
      m_readyToSleep(f_config.m_nmNetworkTimeout, NM_NETWORK_TIMER_NAME),
      m_normal(f_config.m_nmMsgCycleTime, f_message),
      m_repeatMsg(f_config.m_nmRepeatMessageTime,
                  f_config.m_nmImmediateNmCycleTime,
                  f_config.m_nmImmediateNmTransmissions,
                  f_message),
      m_stateIsNormal(false),
      m_stateIsRepeat(true),
      m_nmMessage(f_message),
      m_pnHandleMultipleNetworkRequests(f_config.m_nmPnHandleMultipleNetworkRequests),
      m_networkRequested(false)
{
}

void CNetworkModeState::initialize()
{
    m_repeatMsg.initialize();
}

void CNetworkModeState::terminate()
{
    m_repeatMsg.terminate();
}

/* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
ENetworkMode CNetworkModeState::onEntry(const bool f_networkRequested)
{
    // Output the log of the parent state as DEBUG instead of INFO.
    // (Output INFO level log on the Sub state side)
    nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Network Mode";
    m_stateIsRepeat                 = true;
    m_stateIsNormal                 = true;
    m_normal.m_requestedState       = true;
    m_readyToSleep.m_requestedState = true;
    m_networkRequested              = f_networkRequested;
    nm::s_logManager.getLogger()->LogInfo()
        << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Repeat Message State";
    m_readyToSleep.onEntry();
    m_repeatMsg.onEntry();
    m_normal.onEntry();
    return ENetworkMode::network;
}

ENetworkMode CNetworkModeState::process(const bool f_networkRequested, const bool f_messageAppears)
{
    ENmNetworkModeSubStateType beforeState = getCurrentState();

    ENetworkMode returnValue = ENetworkMode::network;

    // Check if the transition to RepeatMessageState is triggered by the requested.
    if (isValidRepeatMessageStateTransitionCnRequested(f_networkRequested))
    {
        onEntryRepeatMessageState();
        static_cast<void>(m_readyToSleep.process(f_messageAppears));
        m_networkRequested = f_networkRequested;

        return returnValue;
    }

    if (m_repeatMsg.process(f_messageAppears))
    {
        m_readyToSleep.m_requestedState     = f_networkRequested;
        m_readyToSleep.m_receivedNewMessage = f_messageAppears;
        m_normal.m_requestedState           = f_networkRequested;
        if (f_networkRequested && !m_stateIsNormal)
        {
            nm::s_logManager.getLogger()->LogInfo()
                << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Normal Operation State";
            m_normal.onEntry();
            m_stateIsNormal = true;
            m_stateIsRepeat = false;
        }
        else
        {
            if (f_networkRequested)
            {
                // guard for transition from repeat msg state -> normal operation state
                // m_stateIsRepeat flag is only used for logging
                if (m_stateIsRepeat)
                {
                    nm::s_logManager.getLogger()->LogInfo()
                        << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Normal Operation State";
                    m_stateIsRepeat = false;
                }
                if (m_normal.process(f_messageAppears))
                {
                    m_readyToSleep.onEntry();
                }
                else
                {
                    static_cast<void>(m_readyToSleep.process(f_messageAppears));
                }
            }
            else
            {
                if (m_stateIsNormal)
                {
                    nm::s_logManager.getLogger()->LogInfo()
                        << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Ready Sleep State";
                    if (!m_normal.process(f_messageAppears))
                    {
                        m_normal.onTimeOutExpiry();
                    }
                }
                if (m_readyToSleep.process(f_messageAppears))
                {
                    returnValue = ENetworkMode::prepareBusSleep;
                }
            }
            m_stateIsNormal = f_networkRequested;
        }
    }
    else
    {
        static_cast<void>(m_readyToSleep.process(f_messageAppears));
    }

    m_networkRequested = f_networkRequested;

    // control message transmission after updating state
    ENmNetworkModeSubStateType afterState = getCurrentState();
    bool isReEntry                        = false;
    processMsgCycleTimerControl(beforeState, afterState, isReEntry);

    return returnValue;
}

void CNetworkModeState::onNmMessageSent()
{
    m_readyToSleep.onMessageSent();
}

void CNetworkModeState::onNmPnRequestedStateUpdate(const bool f_requestedState)
{
    if (isValidRepeatMessageStateTransitionPnRequested(f_requestedState))
    {
        onEntryRepeatMessageState();
    }
}

ENmNetworkModeSubStateType CNetworkModeState::getCurrentState() const
{
    ENmNetworkModeSubStateType ret = ENmNetworkModeSubStateType::none;
    if (m_stateIsRepeat && m_stateIsNormal)
    {
        ret = ENmNetworkModeSubStateType::repeatMessageState;
    }
    else if (!m_stateIsRepeat && m_stateIsNormal)
    {
        ret = ENmNetworkModeSubStateType::normalState;
    }
    else
    {
        ret = ENmNetworkModeSubStateType::readyToSleepState;
    }

    return ret;
}

bool CNetworkModeState::isValidRepeatMessageStateTransitionCnRequested(const bool f_networkRequested) const
{
    bool ret = false;

    if (m_pnHandleMultipleNetworkRequests)
    {
        if ((!m_networkRequested) && (f_networkRequested))
        {
            if (getCurrentState() != ENmNetworkModeSubStateType::normalState)
            {
                ret = true;
            }
        }
    }
    return ret;
}

bool CNetworkModeState::isValidRepeatMessageStateTransitionPnRequested(const bool f_requestedState) const
{
    bool ret = false;

    if (m_pnHandleMultipleNetworkRequests)
    {
        if (f_requestedState)
        {
            ret = true;
        }
    }
    return ret;
}

void CNetworkModeState::onEntryRepeatMessageState()
{
    nm::s_logManager.getLogger()->LogInfo()
        << nm::CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Repeat Message State";
    ENmNetworkModeSubStateType beforeState = getCurrentState();

    m_repeatMsg.onEntry();

    m_stateIsRepeat                     = true;
    m_stateIsNormal                     = true;
    m_normal.m_requestedState           = true;
    m_readyToSleep.m_requestedState     = true;
    m_readyToSleep.m_receivedNewMessage = true;

    // control message transmission after updating state
    ENmNetworkModeSubStateType afterState = getCurrentState();
    bool isReEntry                        = (beforeState == ENmNetworkModeSubStateType::repeatMessageState);
    processMsgCycleTimerControl(beforeState, afterState, isReEntry);
}

void CNetworkModeState::processMsgCycleTimerControl(const ENmNetworkModeSubStateType f_beforeState,
                                                    const ENmNetworkModeSubStateType f_afterState,
                                                    bool f_isReEntry)
{
    if (f_afterState == ENmNetworkModeSubStateType::normalState)
    {
        if (f_beforeState == ENmNetworkModeSubStateType::readyToSleepState)
        {
            m_normal.startMsgCycleTimer();
        }
        else
        {
            if (!m_normal.isMessageCycleTimerStarted() && m_repeatMsg.isImmediateSendingCompleted())
            {
                m_normal.startMsgCycleTimer();
            }
        }
    }
    else if (f_afterState == ENmNetworkModeSubStateType::repeatMessageState)
    {
        if (f_isReEntry)
        {
            if (m_repeatMsg.getImmediateSendCounts() > 0U)
            {
                // Stop MsgCycleTimer before sending immediate NM message.
                m_normal.stopMsgCycleTimer();
            }
        }
        else if (f_beforeState == ENmNetworkModeSubStateType::normalState)
        {
            // When transitioning from CNormalSubState to CRepeatMsgSubState, MsgCycleTimer must be restarted
            // (SWS_ANM_00011). The timer is stopped once, and the timer is started again after immediate transmission
            // is completed.
            m_normal.stopMsgCycleTimer();
        }
        else
        {
            if (!m_normal.isMessageCycleTimerStarted() && m_repeatMsg.isImmediateSendingCompleted())
            {
                m_normal.startMsgCycleTimer();
            }
        }
    }
    else if (f_afterState == ENmNetworkModeSubStateType::readyToSleepState)
    {
        if (f_beforeState != ENmNetworkModeSubStateType::readyToSleepState)
        {
            m_normal.stopMsgCycleTimer();
        }
    }
    else
    {
        // do nothing
    }
}

} // namespace nm
