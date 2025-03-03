//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/cm/fsmexamplecomponent/fsmexamplecomponentimpl.cpp
/// @brief     State Management subcomponent ComponentManager
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
/// @image     html  ./plugins/cm/fsmexamplecomponent/fsmexamplecomponent.png "statemachine FlexSafety_testing"
/// @image     latex ./plugins/cm/fsmexamplecomponent/fsmexamplecomponent.png "statemachine FlexSafety_testing"
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "fsmexamplecomponentimpl.hpp"

#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <string>

#ifndef STM_USES_STATIC_LINKING
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::cm::CFsmExampleComponent)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

CFsmExampleComponent::CFsmExampleComponent()
    : CComponentPluginBase("ExampleComponent",
                           PLUGIN_VERSION,
                           pluginmanager::EPluginType::stateMachine,
                           pluginmanager::EServerPlugin::cm)
    , fsmexamplecomponent::FsmBehaviour()
{
    static_cast<void>(LOG_DEBUG());
    fsmexamplecomponent::Fsm* fsm{nullptr};

    if (fsmexamplecomponent::Fsm::createFSM(&fsm, this))
    {
        m_fsm.reset(fsm);
    }
    else
    {
        LOG_WARN() << "Failed to initialize FSM";
    }
}

void CFsmExampleComponent::acceptEvent(uint64_t f_event, const std::string& f_data)
{
    // @todo: Plugin should receive a reference to config in its constructor to allow
    //        fetching any configuration without having to send events around.
    if (f_event == EV_CM_SET_COMPONENT_RESPONSE_TIMEOUT)
    {
        uint32_t cmResponseTimeoutDuration = 0;
        if (ToUint32(f_data, cmResponseTimeoutDuration))
        {
            LOG_DEBUG() << "Loading cmResponseTimeoutDuration value from the configuration file "
                        << cmResponseTimeoutDuration << " seconds";
            m_cmResponseTimeoutDuration = std::chrono::milliseconds(cmResponseTimeoutDuration * 1000);
        }
        else
        {
            LOG_ERROR() << "Converting cmResponseTimeoutDuration value to uint32_t failed.";
        }
    }
    // Map external events (STM) to internal events (FSM).
    static const std::map<uint64_t, fsmexamplecomponent::FsmEvent> c_external2internal = {
        {EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF, fsmexamplecomponent::FsmEvent::evEhRequestOff},
        {EV_EH_EXAMPLE_COMPONENT_REQUEST_ON, fsmexamplecomponent::FsmEvent::evEhRequestOn},
        {EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE, fsmexamplecomponent::FsmEvent::evEhRequestUpdate},
        {EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST, fsmexamplecomponent::FsmEvent::evEhRequestMemory_Test},
        {EV_OSM_PREPARE_SHUTDOWN_ENTERED, fsmexamplecomponent::FsmEvent::evOsmPrepareShutdown}};

    auto it = c_external2internal.find(f_event);
    if (it != c_external2internal.end())
    {
        if (m_fsm)
        {
            LOG_DEBUG() << strevent(f_event) << " current state: " << quote(std::string(m_fsm->getStateName()));
            m_fsm->acceptEvent(it->second, 0);
        }
    }
}

void CFsmExampleComponent::requestCallback(const std::string& f_state, EStdReturnType f_status)
{
    if (EStdReturnType::NOT_OK == f_status)
    {
        LOG_ERROR() << "State change request failed (state: " << quote(f_state)
                    << ", status: " << static_cast<int>(f_status) << ").";
    }
}

void CFsmExampleComponent::entryInit(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
}

void CFsmExampleComponent::entryOn(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    requestState(
        std::string("kOn"), cm::ERequestMode::kVoluntary, REQUEST_RETRIES, m_cmResponseTimeoutDuration,
        callback_t(std::bind(&CFsmExampleComponent::requestCallback, std::placeholders::_1, std::placeholders::_2)),
        ABORT_RUNNING_REQUESTS);
}

void CFsmExampleComponent::entryOff(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    requestState(
        std::string("kOff"), cm::ERequestMode::kVoluntary, REQUEST_RETRIES, m_cmResponseTimeoutDuration,
        callback_t(std::bind(&CFsmExampleComponent::requestCallback, std::placeholders::_1, std::placeholders::_2)),
        ABORT_RUNNING_REQUESTS);
}

void CFsmExampleComponent::entryUpdate(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    requestState(
        std::string("kUpdate"), cm::ERequestMode::kVoluntary, REQUEST_RETRIES, m_cmResponseTimeoutDuration,
        callback_t(std::bind(&CFsmExampleComponent::requestCallback, std::placeholders::_1, std::placeholders::_2)),
        ABORT_RUNNING_REQUESTS);
}

void CFsmExampleComponent::entryMemory_Test(void* pArg)
{
    (void)pArg;
    static_cast<void>(LOG_DEBUG());
    requestState(
        std::string("kMemory_Test"), cm::ERequestMode::kVoluntary, REQUEST_RETRIES, m_cmResponseTimeoutDuration,
        callback_t(std::bind(&CFsmExampleComponent::requestCallback, std::placeholders::_1, std::placeholders::_2)),
        ABORT_RUNNING_REQUESTS);
}

void CFsmExampleComponent::exitInit(void* pArg)
{
    (void)pArg;
}

void CFsmExampleComponent::exitOn(void* pArg)
{
    (void)pArg;
}

void CFsmExampleComponent::exitOff(void* pArg)
{
    (void)pArg;
}

void CFsmExampleComponent::exitUpdate(void* pArg)
{
    (void)pArg;
}

void CFsmExampleComponent::exitMemory_Test(void* pArg)
{
    (void)pArg;
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
