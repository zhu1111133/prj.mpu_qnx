//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_impl.cpp
/// @brief     TriggerOut State Machine interface implementation file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "trigger_out_state_machine_impl.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CTriggerOutStateMachineImpl::CTriggerOutStateMachineImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events(std::bind(&CTriggerOutStateMachineImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_TriggerOutStateMachineImpl")
    , m_skeletons{}
    , m_stmStateMachineNotifications{}
{
    static_cast<void>(LOG_DEBUG());
    m_stmStateMachineNotifications = m_ecucfg.getStateMachineNotifications();
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_TRIGGER_OUT_SMS", false))
    {
        LOG_DEBUG() << "CTriggerOutStateMachineImpl registered at EH";
    }
    else
    {
        LOG_ERROR() << "CTriggerOutStateMachineImpl failed to register at EH";
    }

    m_events.start();

    offerTriggerOutServices();
}

CTriggerOutStateMachineImpl::~CTriggerOutStateMachineImpl()
{
    static_cast<void>(LOG_DEBUG());

    // deregister at EH, since we're already dead, can't do much if deregistration fail
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, "PLUGIN_TRIGGER_OUT_SMS", false));
    // to avoid virtual method call exception, stop event processing here rather than in base class
    m_events.stop();

    m_skeletons.clear();
}

/// accept events from stm context
void CTriggerOutStateMachineImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CTriggerOutStateMachineImpl::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_SM_STATE_NOTIFICATION:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
        if (dataParts.size() != 2U)
        {
            LOG_ERROR() << "Invalid data EV_EH_SM_STATE_NOTIFICATION: " << quote(f_data);
            break;
        }
        auto skeletonIter{m_skeletons.find(dataParts[0U])};
        if (skeletonIter != m_skeletons.end())
        {
            skeletonIter->second->notifyUpdate(dataParts[1U]);
        }
        else
        {
            LOG_WARN() << "There is no skeleton mapped for state machine name: " << dataParts[0U];
        }
        break;
    }
    default:
        break;
    }
}

void CTriggerOutStateMachineImpl::offerTriggerOutServices()
{
    for (const auto& serviceInstance : m_stmStateMachineNotifications)
    {
        auto skeleton{std::make_unique<CTriggerOutServiceSkelImpl>(
            serviceInstance.m_specifier_path, serviceInstance.m_stateMachineName, serviceInstance.m_serviceId)};
        m_skeletons.emplace(serviceInstance.m_stateMachineName, std::move(skeleton));
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
