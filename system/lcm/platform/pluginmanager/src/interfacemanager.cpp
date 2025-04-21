#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "ifm/interfacemanager.hpp"

#include "stringutils.hpp"
// For the external interfaces factory
#include "ecucfg/iconfigmanager.hpp"
#include "ecucfg/specificprojectconfig.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <future>
#include <new>
#include <thread>

namespace stm
{
namespace eh
{

InterfaceManager::InterfaceManager(pluginmanager::CIPluginManager&    f_pluginManager,
                                           ecucfg::CIConfigManager&           f_configManager,
                                           persistency::CIPersistencyHandler& f_persistency)
    : m_pluginManager(f_pluginManager)
    , m_configManager(f_configManager)
    , m_persistency(f_persistency)
{
}

void InterfaceManager::runExternalInterfaces()
{
    auto externalInterfaceDefaultPlugins =
        m_pluginManager.getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault);

    for (auto pluginHandleIter : externalInterfaceDefaultPlugins)
    {
        createInterface(pluginHandleIter);
    }

    // Create interfaces of type Config. Return value is only relevant during Update Session
    const auto ret = createConfigInterfaces({} /*empty list means create all*/);
    std::ignore = ret;
}

bool InterfaceManager::createConfigInterfaces(const std::vector<std::string>& f_fgs)
{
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
                const auto fgName = ToLower(fgInfo.m_fgName);

                const auto pluginName = EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX + fgName + EH_INTERFACE_PLUGIN_EXTENSION;
                auto externalInterfaceConfiguredPlugin = m_pluginManager.get(
                    pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceConfig, pluginName);

                if (!externalInterfaceConfiguredPlugin.expired())
                {
                    createInterface(externalInterfaceConfiguredPlugin);
                }
                else
                {
                    LOG_DEBUG << "Plugin not found for function group external interface plugin (" << quote(pluginName)
                               << ")";
                    ret = false;
                }
            }
            else
            {
                LOG_DEBUG << "TriggerInOut Interface is not configured for " << fgInfo.m_fgName;
            }
        }
    }

    // check if all given FGs are defind in ecucfg
    for (const auto& fgName : f_fgs)
    {
        const auto it = std::find_if(std::cbegin(fgInfoList), std::cend(fgInfoList),
                                [&fgName](const ecucfg::FunctionGroupInfo& fgInfo) -> bool { return fgInfo.m_fgName == fgName; });

        if (std::end(fgInfoList) == it)
        {
            LOG_WARN << "No ecucfg entry for requested FG: " << fgName;
            ret = false;
        } 
    }

    return ret;
}

void InterfaceManager::destroyExternalInterfaces()
{
    LOG_DEBUG;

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

void InterfaceManager::createInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin)       /*PRQA S 4283*/
{
    const auto plugin = f_plugin.lock();

    if (plugin != nullptr)
    {
        LOG_DEBUG << "Creating interface from plugin: " << quote(plugin->getName());
        const auto externalInterfacePlugin =
                std::dynamic_pointer_cast<pluginmanager::CIPluginExternalInterfaceBase>(plugin);
        if (externalInterfacePlugin != nullptr)
        {
            // Create and offer ARA::COM service interfaces
            externalInterfacePlugin->createExternalInterfaces(m_configManager, m_persistency);
        }
        else
        {
            LOG_FATAL << "Failed to cast external interface plugin";
        }
    }
    else
    {
        LOG_WARN << "Plugin is not valid anymore.";
    }
}

void InterfaceManager::destroyInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin)   /*PRQA S 4283*/
{
    const auto plugin = f_plugin.lock();
    if (plugin != nullptr)
    {
        const auto externalInterfacePlugin =
                std::dynamic_pointer_cast<pluginmanager::CIPluginExternalInterfaceBase>(plugin);
        if (externalInterfacePlugin != nullptr)
        {
            // stop ara::com interface and destroy proxy/skeleton object
            externalInterfacePlugin->destroyExternalInterfaces();
        }
        else
        {
            LOG_FATAL << "Failed to cast external interface plugin";
        }
    }
}

}  // namespace eh
}  // namespace stm

