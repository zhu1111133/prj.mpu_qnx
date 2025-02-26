//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmChannel.h>
#include <NmChannelConfig.h>
#include <NmExclusiveControlObject.h>
#include <mutex>

namespace nm
{
CNmChannel::CNmChannel(const CNmChannelConfig& f_config, CNmMessage& f_msg)
    : CNmStateMachine{},
      m_cnConfig(f_config),
      m_sleepMode(),
      m_prepareSleepMode(f_config.m_nmWaitBusSleepTime),
      m_networkMode(f_config, f_msg),
      m_modeFsm(FsmStatesArray{{&m_sleepMode, &m_prepareSleepMode, &m_networkMode}}, ENetworkMode::busSleep),
      m_internalRequestedState(ENmStateType::noCom),
      m_nmMessageSent(false),
      m_nmMessageCame(false),
      m_nmMessage(f_msg),
      m_nmMessageReceivedHandler(std::make_shared<CNmMessageReceivedHandler>(*this)),
      m_nmMessageSentHandler(std::make_shared<CNmMessageSentHandler>(*this)),
      m_nmMessageReceivedHandlerList{}
{
}

CNmChannel::~CNmChannel()
{
}

void CNmChannel::initialize()
{
    m_modeFsm.initialize();
    m_nmMessage.addNmMessageReceivedHandler(m_nmMessageReceivedHandler);
    m_nmMessage.addNmMessageSentHandler(m_nmMessageSentHandler);
}

void CNmChannel::terminate()
{
    m_nmMessage.removeNmMessageReceivedHandler(m_nmMessageReceivedHandler);
    m_nmMessage.removeNmMessageSentHandler(m_nmMessageSentHandler);
    m_modeFsm.terminate();
    removeNmMessageReceivedHandler();
}

/* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
void CNmChannel::addNmMessageReceivedHandler(const std::function<void(const CNmMessageData&)>& f_handler)
{
    m_nmMessageReceivedHandlerList.push_back(f_handler);
}

void CNmChannel::removeNmMessageReceivedHandler()
{
    m_nmMessageReceivedHandlerList.clear();
}

ENmStateType CNmChannel::getCurrentState()
{
    return convertStateType(m_modeFsm.getCurrentMode());
}
void CNmChannel::setRequestedState(ENmStateType f_requestedState)
{
    m_internalRequestedState = f_requestedState;
}

ENmStateType CNmChannel::updateState()
{
    bool isMessageSent = false;
    {
        std::lock_guard<std::mutex> lk(s_sentCallbackMutex);
        isMessageSent   = m_nmMessageSent;
        m_nmMessageSent = false;
    }
    bool isMessageCame = false;
    {
        std::lock_guard<std::mutex> lk(s_receivedCallbackMutex);
        isMessageCame   = m_nmMessageCame;
        m_nmMessageCame = false;
    }

    bool isRequested = (m_internalRequestedState == ENmStateType::fullCom);
    m_modeFsm.process(isRequested, isMessageCame);

    // apply NM message sent state
    if (isMessageSent)
    {
        m_modeFsm.onNmMessageSent();
    }

    return convertStateType(m_modeFsm.getCurrentMode());
}

void CNmChannel::getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers)
{
    if (m_cnConfig.m_hasNmNodeId)
    {
        f_identifiers.push_back(static_cast<uint8_t>(m_cnConfig.m_nmNodeId));
    }
}

void CNmChannel::onNmMessageReceived(const CNmMessageData& f_message)
{
    m_nmMessageCame = true;

    for (const auto& handler : m_nmMessageReceivedHandlerList)
    {
        handler(f_message);
    }
}

// unused parameter should be unnamed.
// See also AUTOSAR_RS_CPP14Guidelines.pdf(Release 19-03): Rule A0-1-5
void CNmChannel::onNmMessageSent(const CNmMessageData&)
{
    m_nmMessageSent = true;
}

void CNmChannel::requestedStateUpdateCallback(const bool f_requestedState)
{
    m_modeFsm.onNmPnRequestedStateUpdate(f_requestedState);
}

void CNmChannel::CNmMessageReceivedHandler::onNotified(const CNmMessageData& f_message)
{
    m_sm.onNmMessageReceived(f_message);
}

void CNmChannel::CNmMessageSentHandler::onNotified(const CNmMessageData& f_message)
{
    m_sm.onNmMessageSent(f_message);
}

ENmStateType CNmChannel::convertStateType(ENetworkMode f_stateType)
{
    ENmStateType result = ENmStateType::noCom;
    if ((f_stateType == ENetworkMode::network) || (f_stateType == ENetworkMode::prepareBusSleep))
    {
        result = ENmStateType::fullCom;
    }
    else
    {
        result = ENmStateType::noCom;
    }
    return result;
}

} // namespace nm
