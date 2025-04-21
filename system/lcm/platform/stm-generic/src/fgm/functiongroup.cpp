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

#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include <vector>

// fgm
#include "fgm/functiongroup.hpp"
#include "fgm/ifunctiongroupplugin.hpp"

// plugin
#include "pluginmanager/ipluginmanager.hpp"


namespace stm
{
namespace fgm
{

CFunctionGroup::CFunctionGroup(const std::string&              f_name,
                               const std::string&              f_pluginName,
                               msg_loop::EventHelper &event_helper,
                               pluginmanager::CIPluginManager& f_pluginManager)
    : CIFunctionGroup()
    , _event_helper{event_helper}
    , m_name{f_name}
    , m_pluginName{f_pluginName}
    , m_pluginManager{f_pluginManager}
    , m_plugin()
{
    LOG_DEBUG << f_name;

    const auto abstractPlugin = f_pluginManager.get(pluginmanager::EServerPlugin::fgm, m_pluginName).lock();
    if (abstractPlugin != nullptr)
    {
        m_plugin = std::dynamic_pointer_cast<CIFunctionGroupPlugin>(abstractPlugin);
        const auto plugin = m_plugin.lock();
        if (plugin != nullptr)
        {
            plugin->create(event_helper, *this);
        }
        else
        {
            LOG_ERROR << "Could not cast plugin " << quote(m_pluginName) << " to CIFunctionGroupPlugin.";
        }
    }
    else
    {
        LOG_ERROR << "Could not load plugin " << quote(m_pluginName);
    }
}

CFunctionGroup::~CFunctionGroup()
{
    //LOG_DEBUG << m_name;
    unload();
}

void CFunctionGroup::unload() noexcept
{
    try {
        // unload FSM of FG
        if (!m_pluginManager.unload(pluginmanager::EServerPlugin::fgm, m_pluginName))
        {
            LOG_ERROR << "Could not unload plugin " << quote(m_pluginName);
        }
    }
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }

}

const std::string& CFunctionGroup::getName() const
{
    return m_name;
}

void CFunctionGroup::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    const auto plugin = m_plugin.lock();

    if (plugin != nullptr)
    {
        plugin->acceptEvent(f_event, f_data);
    }
}

}  // namespace fgm
}  // namespace stm
