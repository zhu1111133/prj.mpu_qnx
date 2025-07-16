//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/network_state_CT/helper/eh_client_receiver.cpp
/// @brief     Helper class needed for the CTs
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#include "eh_client_receiver.hpp"

NetworkManagerProjectHelper::NetworkManagerProjectHelper(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_events(std::bind(&NetworkManagerProjectHelper::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_NetworkStateProxyImplHelper")
    , m_requested_event(0)
    , m_ehRegistration(false)
    , m_sendInvalidEvent(false)
    , m_event_data("")
{
}

void NetworkManagerProjectHelper::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void NetworkManagerProjectHelper::notifyCondition()
{
    std::unique_lock<std::mutex> lock(m_mut);
    m_isDone = true;
    lock.unlock();
    m_condVar.notify_all();
}

void NetworkManagerProjectHelper::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_NM_SET_NMH_STATE_SUCCESS:
    case EV_NM_SET_NMH_STATE_FAILED:
    {
        m_requested_event = f_event;
        m_event_data      = f_data;
        notifyCondition();
        break;
    }
    default:
        break;  // no op
    }
}

bool NetworkManagerProjectHelper::waitForCondition(std::chrono::milliseconds f_timeout)
{
    m_isDone = false;

    std::unique_lock<std::mutex> lock(m_mut);
    return m_condVar.wait_for(lock, f_timeout, [this]() { return m_isDone; });
}

void NetworkManagerProjectHelper::registerToEh()
{
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_NETWORK_STATE_CT", false))
    {
        m_ehRegistration = true;
    }
    m_events.start();
}
