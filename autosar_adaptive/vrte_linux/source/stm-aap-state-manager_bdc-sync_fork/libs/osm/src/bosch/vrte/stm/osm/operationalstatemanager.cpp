//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/osm/src/bosch/vrte/stm/osm/operationalstatemanager.cpp
/// @brief     Operational State Manager functions implementation
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT OSM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/osm/ioperationalstateplugin.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanager.hpp"
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"

#include <cstdlib>
#include <utility>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

COperationalStateManager::COperationalStateManager(eh::CIEventHandler&             f_eh,
                                                   pluginmanager::CIPluginManager& f_pluginManager,
                                                   const ecucfg::CIConfigManager&  f_ecucfg,
                                                   const std::string&              f_subsystemName,
                                                   std::chrono::milliseconds       f_eventLoopPushTimeout)
    : m_events(std::bind(&COperationalStateManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::STM_LOG_CONTEXT,
               "OSM",
               f_eventLoopPushTimeout)
    , m_eh(f_eh)
    , m_subsystemName(f_subsystemName)
{
    LOG_DEBUG();

    for (auto abstractPluginWeak :
         f_pluginManager.getAll(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine))
    {
        if (auto abstractPlugin = abstractPluginWeak.lock())
        {
            m_plugin = std::dynamic_pointer_cast<CIOperationalStatePlugin>(abstractPlugin);
            if (auto plugin = m_plugin.lock())
            {
                plugin->create(m_eh, *this, f_ecucfg);
            }
            else
            {
                LOG_ERROR() << "Could not cast plugin " << quote(abstractPlugin->getName())
                            << " to CIOperationalStatePlugin.";
            }
        }
    }
}

COperationalStateManager::~COperationalStateManager()
{
    static_cast<void>(LOG_DEBUG());

    // Stop handling events.
    m_events.stop();
}

void COperationalStateManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void COperationalStateManager::run()
{
    static_cast<void>(LOG_DEBUG());
    m_events.start();
}

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
