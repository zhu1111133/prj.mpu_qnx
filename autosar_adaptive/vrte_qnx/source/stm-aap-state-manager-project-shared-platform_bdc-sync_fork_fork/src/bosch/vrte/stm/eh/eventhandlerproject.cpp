//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/eh/eventhandlerproject.cpp
/// @brief     Class of project specific implementation for event handler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
// For the external interfaces factory
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <future>
#include <new>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// RULECHECKER_comment(1, 4, check_max_parameters, "see PWI #34512 (VRTE-Infastructure)", false)
CEventHandlerProject::CEventHandlerProject(pluginmanager::CIPluginManager&    f_pluginManager,
                                           ecucfg::CIConfigManager&           f_configManager,
                                           CIEventNames&                      f_eventNames,
                                           persistency::CIPersistencyHandler& f_persistency)
    : CEventHandler(f_eventNames,
                    f_configManager.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME,
                                                ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_interfaceFactory(nullptr)
    , m_pluginManager(f_pluginManager)
    , m_configManager(f_configManager)
    , m_persistency(f_persistency)
{
    static_cast<void>(LOG_DEBUG());
}

CEventHandlerProject::~CEventHandlerProject()
{
    static_cast<void>(LOG_DEBUG());
    m_interfaceFactory = nullptr;
}

void CEventHandlerProject::runExternalInterfaces()
{
    static_cast<void>(LOG_DEBUG());

    // Create a externalinterfacefactory to create interface objects
    m_interfaceFactory = stm_make_unique<CExternalInterfacesFactory>(*this);

    m_interfaceFactory->start();

    auto externalInterfaceDefaultPlugins{
        m_pluginManager.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault)};

    for (auto pluginHandleIter : externalInterfaceDefaultPlugins)
    {
        createInterface(pluginHandleIter);
    }
}

void CEventHandlerProject::destroyExternalInterfaces()
{
    static_cast<void>(LOG_DEBUG());

    // destroy default interfaces
    auto externalInterfaceDefaultPlugins{
        m_pluginManager.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault)};

    for (auto pluginHandleIter : externalInterfaceDefaultPlugins)
    {
        destroyInterface(pluginHandleIter);
    }
}

/* RULECHECKER_comment(2, 1, check_member_function_missing_const,
  "createExternalInterfaces() takes arguments by non-const reference, analyzed by PWI #39230", false); */
void CEventHandlerProject::createInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin)
{
    // PWI #51870 = Objects that do not outlive a function shall have automatic storage duration
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870
    if (auto plugin{f_plugin.lock()})
    {
        LOG_DEBUG() << "Creating interface from plugin: " << quote(plugin->getName());

        // PWI #51870 = Objects that do not outlive a function shall have automatic storage duration
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870
        if (auto externalInterfacePlugin{
                std::dynamic_pointer_cast<pluginmanager::CIPluginExternalInterfaceBase>(plugin)})
        {
            // Create and offer ARA::COM service interfaces
            externalInterfacePlugin->createExternalInterfaces(*this, m_configManager, m_persistency);
        }
        else
        {
            LOG_FATAL() << "Failed to cast external interface plugin";
        }
    }
    else
    {
        LOG_WARN() << "Plugin is not valid anymore.";
    }
}

void CEventHandlerProject::destroyInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin)
{
    // PWI #51870 = Objects that do not outlive a function shall have automatic storage duration
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870
    if (auto plugin{f_plugin.lock()})
    {
        // PWI #51870 = Objects that do not outlive a function shall have automatic storage duration
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #51870
        if (auto externalInterfacePlugin{
                std::dynamic_pointer_cast<pluginmanager::CIPluginExternalInterfaceBase>(plugin)})
        {
            // stop ara::com interface and destroy proxy/skeleton object
            externalInterfacePlugin->destroyExternalInterfaces();
        }
        else
        {
            LOG_FATAL() << "Failed to cast external interface plugin";
        }
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
