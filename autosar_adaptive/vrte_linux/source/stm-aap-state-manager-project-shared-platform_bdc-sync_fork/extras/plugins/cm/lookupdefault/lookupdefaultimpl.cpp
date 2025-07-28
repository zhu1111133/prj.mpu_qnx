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
/// @file      extras/plugins/cm/lookupdefault/lookupdefaultimpl.cpp
/// @brief     Implementation of lookupdefault state machine
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "lookupdefaultimpl.hpp"

#ifndef STM_USES_STATIC_LINKING
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::cm::CLookUpDefaultImpl)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

// Timeout for state change requests.
static constexpr std::chrono::milliseconds REQUEST_TIMEOUT{5000};

// Retries for state change requests.
static constexpr uint32_t REQUEST_RETRIES{5};

// Extended components abort all current requests when a new request was triggered.
static constexpr bool ABORT_RUNNING_REQUESTS{true};

CLookUpDefaultImpl::CLookUpDefaultImpl()
    : CComponentPluginBase(CM_COMP_NAME_DEFAULT,
                           PLUGIN_VERSION,
                           pluginmanager::EPluginType::stateMachine,
                           pluginmanager::EServerPlugin::cm)
{
    static_cast<void>(LOG_DEBUG());

    (void)m_events2states.insert({EV_OSM_RUN_ENTERED, "kOn"});
    (void)m_events2states.insert({EV_OSM_PREPARE_SHUTDOWN_ENTERED, "kOff"});
    (void)m_events2states.insert({EV_OSM_SHUTDOWN_ENTERED, "kOff"});
}

void CLookUpDefaultImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    (void)f_data;
    // find component config and connect it with component
    auto it = m_events2states.find(f_event);
    if (it != m_events2states.end())
    {
        LOG_DEBUG() << strevent(f_event);

        requestState(
            it->second, cm::ERequestMode::kVoluntary, REQUEST_RETRIES, REQUEST_TIMEOUT,
            [](const std::string& f_state, EStdReturnType f_status) {
                if (EStdReturnType::NOT_OK == f_status)
                {
                    LOG_ERROR() << "State change request failed (state: " << quote(f_state)
                                << ", status: " << static_cast<int>(f_status) << ").";
                }
            },
            ABORT_RUNNING_REQUESTS);
    }
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
