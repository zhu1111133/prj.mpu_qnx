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
/// @file      src/bosch/vrte/stm/osm/operationalstatemanagerproject.cpp
/// @brief     Operational State Manager Project functions implementation
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT OSM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/osm/ioperationalstateplugin.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

COperationalStateManagerProject::COperationalStateManagerProject(eh::CIEventHandler&             f_eh,
                                                                 pluginmanager::CIPluginManager& f_pluginManager,
                                                                 const ecucfg::CIConfigManager&  f_ecucfg,
                                                                 const std::string&              f_subsystemName)
    : COperationalStateManager(f_eh, f_pluginManager, f_ecucfg, f_subsystemName)
{
    static_cast<void>(LOG_DEBUG());
}

COperationalStateManagerProject::~COperationalStateManagerProject()
{
    static_cast<void>(LOG_DEBUG());
    m_events.stop();  // to avoid virtual method call exception, stop event processing here rather than in base class
}

void COperationalStateManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    if (EV_SH_ALIVE_TOKEN == f_event)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
    }
    else
    {
        if (auto plugin = m_plugin.lock())
        {
            plugin->acceptEvent(f_event, f_data);
        }
    }
}

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
