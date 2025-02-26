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
/// @file      extras/plugins/osm/fsmmanagerosm/fsmmanagerosmplugin.cpp
/// @brief     Plugin file for OSM plugin (implementation)
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT OSM
#include "bosch/vrte/stm/logging.hpp"

#include "fsmmanagerosmimpl.hpp"
#include "fsmmanagerosmplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::osm::CFsmManagerOsmPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

CFsmManagerOsmPlugin::CFsmManagerOsmPlugin()
    : CPlugin(OSM_FSM_VERSION,
              OSM_FSM_LIB_NAME,
              pluginmanager::EPluginType::stateMachine,
              pluginmanager::EServerPlugin::osm)
{
}

void CFsmManagerOsmPlugin::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    if (m_impl)
    {
        m_impl->acceptEvent(f_event, f_data);
    }
}

void CFsmManagerOsmPlugin::create(eh::CIEventHandler&            f_eh,
                                  CIOperationalStateManager&     f_osm,
                                  const ecucfg::CIConfigManager& f_ecucfg)
{
    static_cast<void>(LOG_INFO());
    m_impl = std::make_unique<CFsmManagerOsmImpl>(f_eh, f_osm, f_ecucfg);
}

void CFsmManagerOsmPlugin::destroy()
{
    m_impl.reset();
}

std::string CFsmManagerOsmPlugin::getCurrentState() const
{
    std::string ret;

    if (m_impl)
    {
        ret = m_impl->getCurrentState();
    }

    return ret;
}

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
