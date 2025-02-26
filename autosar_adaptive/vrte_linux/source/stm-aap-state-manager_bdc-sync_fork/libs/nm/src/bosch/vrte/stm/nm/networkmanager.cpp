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
/// @file      libs/nm/src/bosch/vrte/stm/nm/networkmanager.cpp
/// @brief     Class of Network Subcomponent Manager
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT NMS
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/nm/networkmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace nm
{

CNetworkManager::CNetworkManager(eh::CIEventHandler&       f_eh,
                                 const std::string&        f_subsystemName,
                                 std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_eh(f_eh)
    , m_events(std::bind(&CNetworkManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::STM_LOG_CONTEXT,
               "NMS",
               f_eventLoopPushTimeout)
    , m_subsystemName(f_subsystemName)
{
    static_cast<void>(LOG_DEBUG());
}
CNetworkManager::~CNetworkManager()
{
    static_cast<void>(LOG_DEBUG());
    // Stop handling events.
    m_events.stop();
}

void CNetworkManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    // Event received here will be handled on networkManagerProject side
    m_events.push(f_event, f_data);
}

void CNetworkManager::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_FGM_SET_FG_STATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        break;
    }
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
        break;
    }
    default:
        // no op
        break;
    }
}

void CNetworkManager::run()
{
    static_cast<void>(LOG_DEBUG());
    m_events.start();
}

}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
