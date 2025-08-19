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
/// @file      src/bosch/vrte/stm/nm/networkmanagerproject.cpp
/// @brief     Network management subcomponent source file
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT NMS
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/nm/networkmanagerproject.hpp"
// eh
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace nm
{

CNetworkManagerProject::CNetworkManagerProject(eh::CIEventHandler&            f_eh,
                                               ecucfg::CConfigManagerProject& f_ecucfg,
                                               const std::string&             f_subsystemName)
    : CNetworkManager(
          f_eh,
          f_subsystemName,
          f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_ecucfg(f_ecucfg)
    , m_configStorage(m_ecucfg.getNmConfig())

{
    static_cast<void>(LOG_DEBUG());
}

CNetworkManagerProject::~CNetworkManagerProject()
{
    static_cast<void>(LOG_DEBUG());
    // to avoid virtual method call exception, stop event processing here rather than in base class
    m_events.stop();
}

void CNetworkManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_SET_FG_STATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_previousFunctionGroup = f_data;
        auto dataParts          = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        if (dataParts.size() != 2)
        {
            LOG_ERROR() << "Invalid data field: " << quote(f_data);
        }
        else
        {
            auto functionGroup     = dataParts[0];
            auto networkHandle     = m_configStorage->getNetworkHandleByFunctionGroup(functionGroup);
            m_currentNetworkStatus = m_configStorage->getNetworkStatusFromFunctionGroup(f_data, networkHandle);
            int32_t instanceId     = m_configStorage->getInstanceIdByNetworkHandle(networkHandle);
            // Broadcast event only if we find an instanceID that is mapped to a network handle
            if (instanceId > 0)
            {
                std::string event =
                    std::to_string(instanceId) + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentNetworkStatus;
                m_eh.acceptEvent(EV_NM_SET_NMH_STATE, event);
            }
        }
    }
    break;

    case EV_FGM_SET_FG_STATE_FAIL:
    case EV_FGM_SET_FG_STATE_INVALID:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        // Prepare rollback bacause FG state transition failed
        auto dataParts = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        if (dataParts.size() != 2)
        {
            LOG_ERROR() << "Invalid data field: " << quote(f_data);
        }
        else
        {
            auto functionGroup = dataParts[0];
            auto networkHandle = m_configStorage->getNetworkHandleByFunctionGroup(functionGroup);
            // In case we receive a failed transition state, send back an NM request with the opposite NM state.
            std::string oppositeNetworkStatus = (m_currentNetworkStatus == "kFullCom") ? "kNoCom" : "kFullCom";
            int32_t     instanceId            = m_configStorage->getInstanceIdByNetworkHandle(networkHandle);
            std::string event = std::to_string(instanceId) + FUNCTION_GROUP_STATE_ADD_DELIMITER + oppositeNetworkStatus;
            m_eh.acceptEvent(EV_NM_SET_NMH_STATE, event);
        }
    }
    break;

    case EV_NM_SET_NMH_STATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
    }
    break;

    case EV_NM_NOTIFY_NMH_STATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        if (m_previousFunctionGroup != f_data)
        {
            m_eh.acceptEvent(EV_EH_SET_FG_STATE, f_data);
        }
        else
        {
            LOG_DEBUG() << "Skip: Trying to request the same FG state that you are in: " << m_previousFunctionGroup;
        }
    }
    break;

    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
    }
    break;

    default:
        break;  // no op
    }
}

}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
