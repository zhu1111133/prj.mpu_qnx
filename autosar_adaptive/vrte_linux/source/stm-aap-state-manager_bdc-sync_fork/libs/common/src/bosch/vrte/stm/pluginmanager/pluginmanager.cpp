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
/// @file      libs/common/src/bosch/vrte/stm/pluginmanager/pluginmanager.cpp
/// @brief     Plugin Manager implementation of STM
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT PLG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

#include <algorithm>
#include <cstring>  // std::strerror
#include <dirent.h>
#include <dlfcn.h>
#include <iostream>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

CPluginManager::CPluginManager()
{
    static_cast<void>(LOG_DEBUG());
    initVersionTable();
}

CPluginManager::~CPluginManager()
{
    static_cast<void>(LOG_DEBUG());
    std::lock_guard<std::recursive_mutex> guard(m_mutex);
    m_callbacks.clear();
    m_versionsMap.clear();
    static_cast<void>(unloadAll());
}

void CPluginManager::load(const std::string& f_path)
{
    std::lock_guard<std::recursive_mutex> guard(m_mutex);
    LOG_INFO() << "Load plugins from " << f_path;

    // use posix opendir / readdir to scan for "plugins" (e.g. state machines)
    DIR* dir;
    if (nullptr != (dir = opendir(f_path.c_str())))
    {
        struct dirent* ent;
        while (nullptr != (ent = readdir(dir)))
        {
            std::string filepath = f_path + '/' + ent->d_name;

            // Check if the filename contains the required signature.
            if (filepath.find(PLUGIN_STM_SIGNATURE) == std::string::npos)
            {
                continue;
            }

            // Check if this plugin is already loaded.
            if (isPluginLoaded(filepath))
            {
                continue;
            }

            PluginData pluginData;
            pluginData.filepath = filepath;
            pluginData.handle   = dlopen(filepath);
            if (!pluginData.handle)
            {
                continue;
            }

            // Create the plugin object by calling the createPlugin function.
            plugin_init_func pluginInitFunc =
                reinterpret_cast<plugin_init_func>(dlsym(pluginData.handle, PLUGIN_INIT_SYMBOL));
            if (!pluginInitFunc)
            {
                continue;
            }

            CIPlugin* base = (*pluginInitFunc)();
            pluginData.ptr = std::shared_ptr<CIPlugin>(base);
            if (!pluginData.ptr)
            {
                continue;
            }

            LOG_INFO() << "Plugin loaded (path: " << quote(filepath) << ", name: " << quote(pluginData.ptr->getName())
                       << ")";

            if (!checkVersion(pluginData.ptr))
            {
                continue;
            }

            m_plugins.push_back(pluginData);

            informCallbacks(pluginData.ptr);
        }

        if (closedir(dir) < 0)
        {
            LOG_ERROR() << "Unable to close directory " << f_path;
        }
    }
    else
    {
        LOG_ERROR() << "Unable to scan directory " << quote(f_path) << ": " << std::strerror(errno);
    }
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, const std::string& f_name)
{
    std::lock_guard<std::recursive_mutex> guard(m_mutex);
    std::weak_ptr<CIPlugin>               ret;

    auto it = std::find_if(m_plugins.begin(), m_plugins.end(), [&](PluginData& pluginData) -> bool {
        return pluginData.ptr->getServer() == f_server && pluginData.ptr->getName() == f_name;
    });

    if (m_plugins.end() == it)
    {
        LOG_ERROR() << "Cannot find plugin " << quote(f_name);
    }
    else
    {
        ret = it->ptr;
    }

    return ret;
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, EPluginType f_type, const std::string& f_name)
{
    std::lock_guard<std::recursive_mutex> guard(m_mutex);
    std::weak_ptr<CIPlugin>               ret;

    auto it = std::find_if(m_plugins.begin(), m_plugins.end(), [&](PluginData& pluginData) -> bool {
        return pluginData.ptr->getServer() == f_server && pluginData.ptr->getType() == f_type &&
               pluginData.ptr->getName() == f_name;
    });

    if (m_plugins.end() == it)
    {
        // TODO: This warning should be reverted to Error after attribute FGStateInterfaceAvailable of a function group
        // is supported in configuration
        LOG_WARN() << "Cannot find plugin " << quote(f_name);
    }
    else
    {
        ret = it->ptr;
    }

    return ret;
}

bool CPluginManager::unload(EServerPlugin f_server, const std::string& f_name)
{
    return unloadInternal(
        [&](PluginData& f_data) { return f_data.ptr->getServer() == f_server && f_data.ptr->getName() == f_name; });
}

bool CPluginManager::unload(EServerPlugin f_server, EPluginType f_type)
{
    return unloadInternal(
        [&](PluginData& f_data) { return f_data.ptr->getServer() == f_server && f_data.ptr->getType() == f_type; });
}

std::vector<std::weak_ptr<CIPlugin>> CPluginManager::getAll(EServerPlugin f_server, EPluginType f_type)
{
    std::vector<std::weak_ptr<CIPlugin>>  ret;
    std::lock_guard<std::recursive_mutex> guard(m_mutex);

    for (auto& pluginData : m_plugins)
    {
        if (pluginData.ptr->getServer() == f_server && pluginData.ptr->getType() == f_type)
        {
            ret.push_back(pluginData.ptr);
        }
    }

    return ret;
}

void CPluginManager::loadPluginStatic(std::shared_ptr<CIPlugin> f_plugin)
{
    if (f_plugin)
    {
        std::lock_guard<std::recursive_mutex> guard(m_mutex);
        if (checkVersion(f_plugin))
        {
            PluginData pluginData;
            pluginData.ptr = f_plugin;
            m_plugins.push_back(pluginData);
        }
        else
        {
            LOG_ERROR() << "Plugin version mismatch. Ignoring plugin " << quote(f_plugin->getName());
        }
    }
    else
    {
        LOG_ERROR() << "Nullptr plugin";
    }
}

void CPluginManager::registerCallback(EServerPlugin f_server, const std::string& f_name, callback_t f_callback)
{
    std::lock_guard<std::recursive_mutex> guard(m_mutex);
    m_callbacks[f_server][f_name] = f_callback;
}

bool CPluginManager::unloadAll()
{
    static_cast<void>(LOG_DEBUG());

    bool ret{true};

    std::lock_guard<std::recursive_mutex> guard(m_mutex);

    while (!m_plugins.empty())
    {
        auto& pluginData = m_plugins.back();
        if (clear(pluginData, m_unloadTimeout))
        {
            m_plugins.pop_back();
        }
        else
        {
            LOG_ERROR() << "Could not unload plugin path " << pluginData.filepath;
            ret = false;
            break;
        }
    }

    return ret;
}

void* CPluginManager::dlopen(const std::string& f_path)
{
    LOG_DEBUG() << "dlopen(" << quote(f_path) << ")";
    /* RULECHECKER_comment(2, 1, check_bitop_type,
    "SCA does not detect numbers which are defined in standard lib, see PWI #39222", false); */
    void* ret = ::dlopen(f_path.c_str(), RTLD_NOW | RTLD_LOCAL);

    if (!ret)
    {
        LOG_ERROR() << "dlopen(" << quote(f_path) << ") failed: " << dlerror();
    }

    return ret;
}

void* CPluginManager::dlsym(void* f_handle, const char* f_symbol)
{
    LOG_DEBUG() << "dlsym(" << quote(f_symbol) << ")";
    void* ret{nullptr};

    if (f_handle != nullptr)
    {
        ret = ::dlsym(f_handle, f_symbol);
        if (!ret)
        {
            LOG_ERROR() << "Cannot load symbol " << quote(f_symbol) << ": " << dlerror();
        }
    }
    else
    {
        LOG_ERROR() << "No handle provided to dlsym()";
    }

    return ret;
}

bool CPluginManager::checkVersion(const std::shared_ptr<CIPlugin>& f_plugin) const
{
    bool ret{false};

    if (f_plugin)
    {
        auto its_server = m_versionsMap.find(f_plugin->getServer());
        if (its_server != m_versionsMap.end())
        {
            auto its_type = its_server->second.find(f_plugin->getType());
            if (its_type != its_server->second.end())
            {
                auto version = its_type->second;
                if (version == f_plugin->getVersion())
                {
                    ret = true;
                }
                else
                {
                    LOG_ERROR() << "Invalid version for plugin " << quote(f_plugin->getName())
                                << " (expected: " << version << ", actual: " << f_plugin->getVersion() << ")";
                }
            }
            else
            {
                LOG_ERROR() << "No valid plugin type configured for plugin " << quote(f_plugin->getName());
            }
        }
        else
        {
            LOG_ERROR() << "No valid server configured for plugin " << quote(f_plugin->getName());
        }
    }
    else
    {
        LOG_ERROR() << "Nullptr plugin";
    }

    return ret;
}

void CPluginManager::initVersionTable()
{
    m_versionsMap[EServerPlugin::osm][EPluginType::stateMachine]            = 1;
    m_versionsMap[EServerPlugin::fgm][EPluginType::stateMachine]            = 1;
    m_versionsMap[EServerPlugin::cm][EPluginType::stateMachine]             = 3;
    m_versionsMap[EServerPlugin::eh][EPluginType::externalInterfaceDefault] = 1;
    m_versionsMap[EServerPlugin::eh][EPluginType::externalInterfaceConfig]  = 1;
    m_versionsMap[EServerPlugin::stm][EPluginType::debug]                   = 1;
}

void CPluginManager::informCallbacks(std::shared_ptr<CIPlugin> f_plugin)
{
    auto its_server = m_callbacks.find(f_plugin->getServer());
    if (its_server != m_callbacks.end())
    {
        auto its_callback = its_server->second.find(f_plugin->getName());
        if (its_callback != its_server->second.end())
        {
            if (!its_callback->second)
            {
                LOG_ERROR() << "callback invalid";
            }
            else
            {
                (its_callback->second)(f_plugin);
            }
        }
    }
}

bool CPluginManager::isPluginLoaded(const std::string& f_path) const
{
    bool ret{false};

    for (const auto& pluginData : m_plugins)
    {
        if (pluginData.filepath == f_path)
        {
            ret = true;
            break;
        }
    }

    return ret;
}

bool CPluginManager::clear(PluginData& f_pluginData, const std::chrono::milliseconds& f_timeout)
{
    LOG_DEBUG() << f_pluginData.filepath;

    bool ret{true};

    {
        std::shared_ptr<CIPlugin> ptrCopy{f_pluginData.ptr};
        f_pluginData.ptr.reset();

        auto end = std::chrono::steady_clock::now() + f_timeout;

        // Wait for the every other copy of the shared pointer to be destroyed.
        while (ptrCopy.use_count() > 1 && std::chrono::steady_clock::now() < end)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        if (ptrCopy.use_count() > 1)
        {
            LOG_ERROR() << "A client has not removed its shared_ptr instance to plugin " << quote(ptrCopy->getName())
                        << ".";
            ret = false;

            // undo ptr.reset()
            f_pluginData.ptr = ptrCopy;
        }
    }

    if (ret && f_pluginData.handle)
    {
        LOG_DEBUG() << "dlclose(" << quote(f_pluginData.filepath) << ")";
        if (0 != ::dlclose(f_pluginData.handle))
        {
            LOG_WARN() << "dlclose() for " << quote(f_pluginData.ptr->getName()) << " failed: " << dlerror();
        }
        f_pluginData.handle = nullptr;
    }

    return ret;
}

bool CPluginManager::unloadInternal(std::function<bool(PluginData& f_data)> f_filter)
{
    bool ret{true};

    std::lock_guard<std::recursive_mutex> guard(m_mutex);

    auto it = std::remove_if(m_plugins.begin(), m_plugins.end(), [&](PluginData& f_data) -> bool {
        bool retInternal{false};

        if (f_filter(f_data))
        {
            if (clear(f_data, m_unloadTimeout))
            {
                retInternal = true;
            }
            else
            {
                ret = false;
            }
        }

        return retInternal;
    });

    if (ret)
    {
        if (it != m_plugins.end())
        {
            static_cast<void>(m_plugins.erase(it));
        }
        else
        {
            LOG_ERROR() << "Cannot find plugin to unload.";
            ret = false;
        }
    }

    return ret;
}

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
