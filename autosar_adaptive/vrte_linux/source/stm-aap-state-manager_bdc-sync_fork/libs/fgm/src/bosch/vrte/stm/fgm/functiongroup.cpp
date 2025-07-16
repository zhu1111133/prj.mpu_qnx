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
/// @file      libs/fgm/src/bosch/vrte/stm/fgm/functiongroup.cpp
/// @brief     State Management subcomponent FunctionGroupManager
///            Implementation of class CFunctionGroup
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include <vector>

// fgm
#include "bosch/vrte/stm/fgm/functiongroup.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp"

// plugin
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

CFunctionGroup::CFunctionGroup(const std::string&              f_name,
                               const std::string&              f_pluginName,
                               eh::CIEventHandler&             f_eh,
                               pluginmanager::CIPluginManager& f_pluginManager,
                               CIFunctionGroupManager&         f_fgm)
    : m_name(f_name)
    , m_pluginName(f_pluginName)
    , m_eh(f_eh)
    , m_pluginManager(f_pluginManager)
    , m_fgm(f_fgm)
{
    LOG_DEBUG() << f_name;

    if (auto abstractPlugin = f_pluginManager.get(pluginmanager::EServerPlugin::fgm, m_pluginName).lock())
    {
        m_plugin = std::dynamic_pointer_cast<CIFunctionGroupPlugin>(abstractPlugin);
        if (auto plugin = m_plugin.lock())
        {
            plugin->create(m_eh, *this);
        }
        else
        {
            LOG_ERROR() << "Could not cast plugin " << quote(m_pluginName) << " to CIFunctionGroupPlugin.";
        }
    }
    else
    {
        LOG_ERROR() << "Could not load plugin " << quote(m_pluginName);
    }
}

CFunctionGroup::~CFunctionGroup()
{
    LOG_DEBUG() << m_name;

    // unload FSM of FG
    if (!m_pluginManager.unload(pluginmanager::EServerPlugin::fgm, m_pluginName))
    {
        LOG_ERROR() << "Could not unload plugin " << quote(m_pluginName);
    }
}

const std::string& CFunctionGroup::getName() const
{
    return m_name;
}

void CFunctionGroup::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    if (auto plugin = m_plugin.lock())
    {
        plugin->acceptEvent(f_event, f_data);
    }
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
