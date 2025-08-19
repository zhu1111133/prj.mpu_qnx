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
/// @file      src/bosch/vrte/stm/eh/eventhandlerproject.cpp
/// @brief     Class of project specific implementation for event handler
/// @copyright Robert Bosch GmbH 2018-2022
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
    , m_eventsExtIf(
          std::bind(&CEventHandlerProject::handleEventExtIf, this, std::placeholders::_1, std::placeholders::_2),
          CLogger::Context::EH,
          "EHexternalif",
          f_configManager.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME,
                                      ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
{
    static_cast<void>(LOG_DEBUG());

    // Start the thread to process events related to external interfaces.
    m_eventsExtIf.start();
}

CEventHandlerProject::~CEventHandlerProject()
{
    static_cast<void>(LOG_DEBUG());
    m_interfaceFactory = nullptr;

    // Stop thread to handle events for external interfaces.
    m_eventsExtIf.stop();
}

void CEventHandlerProject::runExternalInterfaces()
{
    static_cast<void>(LOG_DEBUG());

    // Create a externalinterfacefactory to create interface objects
    m_interfaceFactory =
        std::unique_ptr<CExternalInterfacesFactory>(new (std::nothrow) CExternalInterfacesFactory(*this));

    if (m_interfaceFactory == nullptr)
    {
        LOG_FATAL() << "Out of memory!";
        std::exit(EXIT_FAILURE);
    }

    m_interfaceFactory->start();

    auto externalInterfaceDefaultPlugins =
        m_pluginManager.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault);

    for (auto pluginHandleIter : externalInterfaceDefaultPlugins)
    {
        createInterface(pluginHandleIter);
    }

    // Create interfaces of type Config. Return value is only relevant during Update Session
    (void)createConfigInterfaces({} /*empty list means create all*/);
}

bool CEventHandlerProject::createConfigInterfaces(const std::vector<std::string>& f_fgs)
{
    static_cast<void>(LOG_DEBUG());

    bool        ret{true};
    const auto& fgInfoList = m_configManager.getFGDataInfoList();

    // Extract the configured function groups and derive the name of their respective interface plugins and load the
    // plugins
    for (const auto& fgInfo : fgInfoList)
    {
        // Check if this is one of the intended FGs, if any FG is given as input. Otherwise create all.
        if (f_fgs.empty() || InList(fgInfo.m_fgName, f_fgs))
        {
            if (fgInfo.m_hasTriggerInOutInterface)
            {
                // Interface is configured. Search for plugin and initialize
                auto fgName = ToLower(fgInfo.m_fgName);

                auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + fgName + EH_INTERFACE_PLUGIN_EXTENSION;
                auto externalInterfaceConfiguredPlugin = m_pluginManager.get(
                    pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName);

                if (!externalInterfaceConfiguredPlugin.expired())
                {
                    createInterface(externalInterfaceConfiguredPlugin);
                }
                else
                {
                    LOG_WARN() << "Plugin not found for function group external interface plugin (" << quote(pluginName)
                               << ")";
                    ret = false;
                }
            }
            else
            {
                LOG_WARN() << "TriggerInOut Interface is not configured for " << fgInfo.m_fgName;
                // this is not an error case from SOTA perspective
            }
        }
    }

    // check if all given FGs are defind in ecucfg
    for (const auto& fgName : f_fgs)
    {
        if (std::end(fgInfoList) == std::find_if(std::cbegin(fgInfoList), std::cend(fgInfoList),
                                                 [&fgName](const auto& fgInfo) { return fgInfo.m_fgName == fgName; }))
        {
            LOG_WARN() << "No ecucfg entry for requested FG: " << fgName;
            ret = false;
        }
    }

    return ret;
}

void CEventHandlerProject::destroyExternalInterfaces()
{
    static_cast<void>(LOG_DEBUG());

    // destroy default interfaces
    auto externalInterfaceDefaultPlugins =
        m_pluginManager.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault);

    for (auto pluginHandleIter : externalInterfaceDefaultPlugins)
    {
        destroyInterface(pluginHandleIter);
    }

    // destroy configured interfaces
    auto externalInterfaceConfiguredPlugins =
        m_pluginManager.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig);

    for (auto pluginHandleIter : externalInterfaceConfiguredPlugins)
    {
        destroyInterface(pluginHandleIter);
    }
}

void CEventHandlerProject::createInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin)
{
    if (auto plugin = f_plugin.lock())
    {
        LOG_DEBUG() << "Creating interface from plugin: " << quote(plugin->getName());

        if (auto externalInterfacePlugin =
                std::dynamic_pointer_cast<pluginmanager::CIPluginExternalInterfaceBase>(plugin))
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
    if (auto plugin = f_plugin.lock())
    {
        if (auto externalInterfacePlugin =
                std::dynamic_pointer_cast<pluginmanager::CIPluginExternalInterfaceBase>(plugin))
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

void CEventHandlerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    CEventHandler::handleEvent(f_event, f_data);

    // Send the event to the external interface event loop.
    m_eventsExtIf.push(f_event, f_data);
}

bool CEventHandlerProject::destroyFGInterfaces(const std::vector<std::string>& f_fgs)
{
    std::vector<std::pair<std::string, std::string>> fgPluginsToBeDestroyed;
    uint64_t                                         iSuccessCount = 0UL;
    uint64_t                                         iSkippedCount = 0UL;
    auto                                             fgDataInfo    = m_configManager.getFGDataInfoList();

    for (auto fg : f_fgs)
    {
        auto it = std::find_if(fgDataInfo.begin(), fgDataInfo.end(),
                               [&fg](const ecucfg::FunctionGroupInfo& obj) { return obj.m_fgName == fg; });
        if (it != fgDataInfo.end())
        {
            if ((*it).m_hasTriggerInOutInterface)
            {
                // Interface is configured. Search for plugin, stop and destroy it
                auto fgName = ToLower((*it).m_fgName);

                auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + fgName + EH_INTERFACE_PLUGIN_EXTENSION;
                auto externalInterfaceConfiguredPlugin = m_pluginManager.get(
                    pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName);

                if (!externalInterfaceConfiguredPlugin.expired())
                {
                    destroyInterface(externalInterfaceConfiguredPlugin);
                    fgPluginsToBeDestroyed.emplace_back(fgName, pluginName);
                }
                else
                {
                    LOG_ERROR() << "Plugin not found for external interface plugin of function group " << quote(fg);
                }
            }
            else
            {
                LOG_ERROR() << "TriggerInOut Interface is not configured for " << quote(fg);
                ++iSkippedCount;  // this is not an error case from SOTA perspective
            }
        }
        else
        {
            LOG_ERROR() << "Requested FG " << quote(fg) << " does not exist in ecucfg.";
        }
    }

    // Allow service discovery thread running in ara::com context to run at-least once so
    // that it can remove the reference to the deleted FindService handlers before the plugins are
    // unloaded and the references are invalidated. Else, it leads to undefined behaviour and eventually
    // segfault.
    LOG_DEBUG() << "Wait for external interface cleanup in ara::com ... sleep(" << m_destroyExtIfDelay.count() << ")";
    std::this_thread::sleep_for(m_destroyExtIfDelay);

    for (auto fgPlugin : fgPluginsToBeDestroyed)
    {
        if (m_pluginManager.unload(pluginmanager::EServerPlugin::eh, fgPlugin.second))
        {
            LOG_INFO() << "Interface destroyed and plugin unloaded for FG : " << quote(fgPlugin.first);
            iSuccessCount++;
        }
        else
        {
            LOG_ERROR() << "Interface destroyed but plugin unloaded unsuccessfully for FG : " << quote(fgPlugin.first);
        }
    }

    // Return true in case all requested interfaces are destroyed and plugins are unloaded.
    // Do not take the ones without interface into account.
    return (iSuccessCount + iSkippedCount) == f_fgs.size();
}

void CEventHandlerProject::handleEventExtIf(const uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_PREPARE_UPDATE:
    {
        // Make a the list of required Function Groups
        auto fgs = SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER);

        LOG_INFO() << "PrepareUpdate";
        LOG_DEBUG() << "Unload external interface plugins (fgs: " << f_data << ")";

        if (destroyFGInterfaces(fgs))
        {
            LOG_INFO() << "Continuing with EV_EH_PREPARE_UPDATE_SET_FG_STATE, " << quote(f_data);
            acceptEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, CreateFGRequestData(fgs, std::string("Off")));
        }
        else
        {
            acceptEvent(EV_EH_PREPARE_UPDATE_FAILURE);
        }
        break;
    }

    case EV_EH_VERIFY_UPDATE:
    {
        LOG_INFO() << "VerifyUpdate";

        // Reload plugings from file system
        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        if (envPluginsPath != nullptr)
        {
            LOG_INFO() << "Plugins will be loaded in: " << envPluginsPath << " (LOAD_STM_PLUGINS_PATH)";
            m_pluginManager.load(std::string(envPluginsPath));
        }
        else
        {
            LOG_INFO() << "Plugins will be loaded in: " << pluginmanager::DEFAULT_LOAD_PLUGINS_PATH << " (default)";
            m_pluginManager.load(std::string(pluginmanager::DEFAULT_LOAD_PLUGINS_PATH));
        }

        LOG_DEBUG() << "VerifyUpdate ... initialize interface plugins for function groups (" << f_data << ").";

        // Make a the list of required Function Groups
        auto fgs = SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER);

        // Create the new interfaces, PluginManager will automatically discard the plugins that were alredy loaded
        // First FG list is checked against emptiness before passing it to createConfigInterfaces because empty list
        // leads to creating all interfaces
        if (fgs.empty() || createConfigInterfaces(fgs))
        {
            LOG_INFO() << "New and updated interfaces loaded and started, proceed to load FG FSMs.";
            acceptEvent(EV_EH_VERIFY_UPDATE_RELOAD_FGS, f_data);
        }
        else
        {
            LOG_ERROR() << "New ara::com interfaces couldn't be loaded or run, VERIFY UPDATE failed.";
            acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
        }
        break;
    }

    case EV_EH_PREPARE_ROLLBACK:
    {
        // Make a the list of required Function Groups
        auto fgs = SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER);

        LOG_INFO() << "PrepareRollback";
        LOG_DEBUG() << "PrepareRollback ... unloading function group interfaces";

        if (destroyFGInterfaces(fgs))
        {
            acceptEvent(EV_EH_PREPARE_ROLLBACK_SET_FG_STATE, CreateFGRequestData(fgs, std::string("Off")));
        }
        else
        {
            acceptEvent(EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE);
        }
        break;
    }

    default:
        break;
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
