//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmExclusiveControlObject.h>
#include <NmNetworkHandleStateProvider.h>
#include <algorithm>
#include <functional>

namespace nm
{
CNmNetworkHandleStateProvider::CNmNetworkHandleStateProvider(
    const ara::core::Vector<std::shared_ptr<CNmStateMachine>>& stateMachineList)
    : m_stateMachineList(stateMachineList),
      m_currentState(NetworkStateType::kNoCom),
      m_requestedState(NetworkStateType::kNoCom),
      m_currentStateUpdateCallback(nullptr),
      m_nmMessageReceivedCallback(nullptr)
{
}
CNmNetworkHandleStateProvider::~CNmNetworkHandleStateProvider()
{
}

void CNmNetworkHandleStateProvider::initialize()
{
    for (const auto& sm : m_stateMachineList)
    {
        sm->addNmMessageReceivedHandler(
            [this](const CNmMessageData& f_message) -> void { onNmMessageReceived(f_message); });
        sm->initialize();
    }
}

void CNmNetworkHandleStateProvider::terminate()
{
    for (const auto& sm : m_stateMachineList)
    {
        sm->terminate();
    }
}

NetworkStateType CNmNetworkHandleStateProvider::getCurrentState() const
{
    return m_currentState;
}

NetworkStateType CNmNetworkHandleStateProvider::getRequestedState() const
{
    return m_requestedState;
}

NetworkStateType CNmNetworkHandleStateProvider::updateState()
{
    // update Vlan/PN StateMachine
    bool isFullcom = true;
    {
        std::lock_guard<std::mutex> serviceInterfaceLock(s_serviceInterfaceUpdateMutex);
        std::lock_guard<std::mutex> timerLock(s_timerUpdateMutex);
        if (!m_stateMachineList.empty())
        {
            for (const auto& sm : m_stateMachineList)
            {
                if (ENmStateType::noCom == sm->updateState())
                {
                    isFullcom = false;
                }
            }
        }
        else
        {
            isFullcom = false;
        }
    }

    // send state update notification
    NetworkStateType prevState = m_currentState;
    /* RULECHECKER_comment(1, 1, check_enum_usage, "Enum value is not used in operand of operation.", false) */
    m_currentState = isFullcom ? NetworkStateType::kFullCom : NetworkStateType::kNoCom;

    if (prevState != m_currentState)
    {
        if (m_currentStateUpdateCallback)
        {
            /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum value is not used in overloaded operator.", false) */
            m_currentStateUpdateCallback(m_currentState);
        }
    }

    return m_currentState;
}

void CNmNetworkHandleStateProvider::setRequestedState(NetworkStateType f_requestedState)
{
    /* RULECHECKER_comment(1, 2, check_enum_usage, "Enum value is not used in operand of operation.", false) */
    ENmStateType requestedState = (f_requestedState == NetworkStateType::kFullCom) ? ENmStateType::fullCom
                                                                                   : ENmStateType::noCom;

    for (const auto& sm : m_stateMachineList)
    {
        sm->setRequestedState(requestedState);
    }
    m_requestedState = f_requestedState;
}

void CNmNetworkHandleStateProvider::getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers)
{
    for (const auto& sm : m_stateMachineList)
    {
        sm->getLocalNodeIdentifier(f_identifiers);
    }

    // Remove duplicate values
    std::sort(f_identifiers.begin(), f_identifiers.end());
    static_cast<void>(f_identifiers.erase(std::unique(f_identifiers.begin(), f_identifiers.end()), f_identifiers.end()));
}

/* RULECHECKER_comment(2, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
void CNmNetworkHandleStateProvider::registerCurrentStateUpdateCallback(
    const std::function<void(NetworkStateType)>& f_callback)
{
    m_currentStateUpdateCallback = f_callback;
}

void CNmNetworkHandleStateProvider::unregisterCurrentStateUpdateCallback()
{
    m_currentStateUpdateCallback = nullptr;
}

/* RULECHECKER_comment(2, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
void CNmNetworkHandleStateProvider::registerNmMessageReceivedCallback(
    const std::function<void(const CNmMessageData&)>& f_callback)
{
    m_nmMessageReceivedCallback = f_callback;
}

void CNmNetworkHandleStateProvider::unregisterNmMessageReceivedCallback()
{
    m_nmMessageReceivedCallback = nullptr;
}

void CNmNetworkHandleStateProvider::onNmMessageReceived(const CNmMessageData& f_message) const
{
    if (m_nmMessageReceivedCallback)
    {
        m_nmMessageReceivedCallback(f_message);
    }
}

} // namespace nm
