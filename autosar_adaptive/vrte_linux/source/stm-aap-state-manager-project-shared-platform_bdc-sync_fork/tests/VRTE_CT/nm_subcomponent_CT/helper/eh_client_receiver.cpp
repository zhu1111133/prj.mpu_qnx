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
/// @file      tests/VRTE_CT/nm_subcomponent_CT/helper/eh_client_receiver.cpp
/// @brief     Helper class needed for the CTs
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#include "eh_client_receiver.hpp"

NetworkStateProxyImplHelper::NetworkStateProxyImplHelper(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_events(std::bind(&NetworkStateProxyImplHelper::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_NetworkStateProxyImplHelper")
    , m_requested_event(0)
    , m_ehRegistration(false)
    , m_sendInvalidEvent(false)
    , m_event_data("")
{
}

void NetworkStateProxyImplHelper::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void NetworkStateProxyImplHelper::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_NM_SET_NMH_STATE:
    {
        m_requested_event = f_event;
        m_event_data      = f_data;
        if (m_sendInvalidEvent)
        {
            m_sendInvalidEvent = false;
            std::string event  = "PlatformFG;On";
            // Dellay that allows us to test pozitive scenario before sending the invalid event
            // that should rollback the NM activation.
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
            m_eh.acceptEvent(EV_FGM_SET_FG_STATE_FAIL, event);
        }
        break;
    }
    default:
        break;  // no op
    }
}

void NetworkStateProxyImplHelper::registerToEh()
{
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_NETWORK_STATE_CT", false))
    {
        m_ehRegistration = true;
    }
    m_events.start();
}
