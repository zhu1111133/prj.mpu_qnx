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
/// @file      libs/common/src/bosch/vrte/stm/pluginmanager/pluginmanager.cpp
/// @brief     Plugin Manager implementation of STM
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT PLG
#include "bosch/vrte/stm/logging.hpp"

#include "ara/core/steady_clock.h"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

#include <algorithm>
#include <cstring>  // std::strerror
#include <dirent.h>
#include <dlfcn.h>
#include <iostream>
#include <map>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

CPluginManager::CPluginManager()
    : CIPluginManager()
{
    static_cast<void>(LOG_DEBUG());
    initVersionTable();
}

CPluginManager::~CPluginManager()
{
    static_cast<void>(LOG_DEBUG());
    std::lock_guard<std::recursive_mutex> guard{m_mutex};
    m_callbacks.clear();
    m_versionsMap.clear();
    static_cast<void>(unloadAll());
}

void CPluginManager::load(const String& f_path)
{
    std::lock_guard<std::recursive_mutex> guard{m_mutex};
    LOG_INFO() << "Load plugins from " << f_path;

    auto filenames{listPlugins(f_path)};

    for (const auto& filename : filenames)
    {
        String filepath{f_path + '/' + filename};

        // Check if this plugin is already loaded.
        if (isPluginLoaded(filepath))
        {
            continue;
        }

        PluginData pluginData{};
        pluginData.filepath = filepath;
        pluginData.handle   = dlOpen(filepath);
        if (nullptr == pluginData.handle)
        {
            continue;
        }

        // Create the plugin object by calling the createPlugin function.
        plugin_init_func pluginInitFunc;

        /* RULECHECKER_comment(2, 1, check_reinterpret_cast,
        "Exception for reinterpret_cast: cast to void*", true); */
        if (!dlSym(pluginData.handle, PLUGIN_INIT_SYMBOL, reinterpret_cast<void**>(&pluginInitFunc)))
        {
            dlClose(pluginData.handle, filepath);
            continue;
        }

        {
            CIPlugin* base{(*pluginInitFunc)()};
            // CERT MEM56-CPP : Do not store an already-owned pointer value
            //                  in an unrelated smart pointer.
            //
            // Intentional : The API of the plugins init function is only able
            //               to operate with raw pointers. We avoid the potential
            //               error of a double-free of the "base" raw pointer
            //               by putting to following two expressions into
            //               on own and thereby limited scope.
            //
            // coverity[cert_mem56_cpp_violation]
            pluginData.ptr = std::shared_ptr<CIPlugin>(base);
        }

        if (nullptr == pluginData.ptr)
        {
            dlClose(pluginData.handle, filepath);
            continue;
        }

        LOG_INFO() << "Plugin loaded (path: " << quote(filepath) << ", name: " << quote(pluginData.ptr->getName())
                   << ")";

        if (!checkVersion(pluginData.ptr))
        {
            dlClose(pluginData.handle, filepath);
            continue;
        }

        m_plugins.push_back(pluginData);

        informCallbacks(pluginData.ptr);
    }
}

Vector<String> CPluginManager::listPlugins(const String& f_dirPath)
{
    Vector<String> ret{};

    // use posix opendir / readdir to scan for "plugins" (e.g. state machines)
    DIR* dir{opendir(f_dirPath.c_str())};
    if (nullptr != dir)
    {
        struct dirent* ent{readdir(dir)};
        while (nullptr != ent)
        {
            String filename{ent->d_name};
            if (filename.find(PLUGIN_STM_SIGNATURE) != std::string::npos)
            {
                ret.push_back(filename);
            }
            ent = readdir(dir);
        }

        std::sort(ret.begin(), ret.end());

        if (closedir(dir) < 0)
        {
            LOG_ERROR() << "Unable to close directory " << f_dirPath;
        }
    }
    else
    {
        LOG_ERROR() << "Unable to scan directory " << quote(f_dirPath) << ": " << std::strerror(errno);
    }

    return ret;
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, const String& f_name)
{
    std::lock_guard<std::recursive_mutex> guard{m_mutex};
    std::weak_ptr<CIPlugin>               ret{};

    auto it{std::find_if(m_plugins.begin(), m_plugins.end(), [&f_server, &f_name](PluginData& pluginData) -> bool {
        return ((pluginData.ptr->getServer() == f_server) && (pluginData.ptr->getName() == f_name));
    })};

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

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, EPluginType f_type, const String& f_name)
{
    std::lock_guard<std::recursive_mutex> guard{m_mutex};
    std::weak_ptr<CIPlugin>               ret{};

    auto it{
        std::find_if(m_plugins.begin(), m_plugins.end(), [&f_server, &f_type, &f_name](PluginData& pluginData) -> bool {
            return ((pluginData.ptr->getServer() == f_server) && (pluginData.ptr->getType() == f_type) &&
                    (pluginData.ptr->getName() == f_name));
        })};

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

bool CPluginManager::unload(EServerPlugin f_server, const String& f_name)
{
    return unloadInternal([&f_server, &f_name](PluginData& f_data) -> bool {
        return ((f_data.ptr->getServer() == f_server) && (String(f_data.ptr->getName()) == f_name));
    });
}

bool CPluginManager::unload(EServerPlugin f_server, EPluginType f_type)
{
    return unloadInternal([&f_server, &f_type](PluginData& f_data) -> bool {
        return ((f_data.ptr->getServer() == f_server) && (f_data.ptr->getType() == f_type));
    });
}

Vector<std::weak_ptr<CIPlugin>> CPluginManager::getAll(EServerPlugin f_server, EPluginType f_type)
{
    Vector<std::weak_ptr<CIPlugin>>       ret{};
    std::lock_guard<std::recursive_mutex> guard{m_mutex};

    for (auto& pluginData : m_plugins)
    {
        if ((pluginData.ptr->getServer() == f_server) && (pluginData.ptr->getType() == f_type))
        {
            ret.push_back(pluginData.ptr);
        }
    }

    return ret;
}

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
//
// False/positive : It is not correct that the lifetime of the smart
//                  pointer "f_plugin" is not affected. The smart
//                  pointer f_plugin is copied to pluginData.ptr which
//                  affects its lifetime. So we rate this finding as
//                  "False/positive".
//
// coverity[autosar_cpp14_a8_4_11_violation:FALSE]
void CPluginManager::loadPluginStatic(std::shared_ptr<CIPlugin> f_plugin)
{
    if (nullptr != f_plugin)
    {
        std::lock_guard<std::recursive_mutex> guard{m_mutex};
        if (checkVersion(f_plugin))
        {
            PluginData pluginData{};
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

void CPluginManager::registerCallback(EServerPlugin f_server, const String& f_name, callback_t f_callback)
{
    std::lock_guard<std::recursive_mutex> guard{m_mutex};
    m_callbacks[f_server][f_name] = f_callback;
}

bool CPluginManager::unloadAll()
{
    static_cast<void>(LOG_DEBUG());

    bool ret{true};

    std::lock_guard<std::recursive_mutex> guard{m_mutex};

    while (!m_plugins.empty())
    {
        auto& pluginData{m_plugins.back()};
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

void* CPluginManager::dlOpen(const String& f_path)
{
    LOG_DEBUG() << "dlopen(" << quote(f_path) << ")";
    /* RULECHECKER_comment(2, 1, check_bitop_type,
    "SCA does not detect numbers which are defined in standard lib, see PWI #39222", false); */
    void* ret{::dlopen(f_path.c_str(), RTLD_NOW | RTLD_LOCAL)};

    if (nullptr == ret)
    {
        char* err{dlerror()};
        LOG_ERROR() << "dlopen(" << quote(f_path) << ") failed: " << ((err == nullptr) ? "no-error" : err);
    }

    return ret;
}

bool CPluginManager::dlSym(void* f_handle, const char* f_symbolName, void** f_symbol)
{
    LOG_DEBUG() << "dlsym(" << quote(f_symbolName) << ")";
    if (nullptr != f_handle)
    {
        static_cast<void>(dlerror());  // clear any already set error
        if (nullptr != f_symbol)
        {
            *f_symbol = ::dlsym(f_handle, f_symbolName);
            if (char* err{dlerror()})
            {
                LOG_ERROR() << "Cannot load symbol " << quote(f_symbolName) << ": " << err;
                return false;
            }
        }
        else
        {
            LOG_ERROR() << "Target address for plugin init symbol is nullptr";
            return false;
        }
    }
    else
    {
        LOG_ERROR() << "No handle provided to dlsym()";
        return false;
    }

    return true;
}

void CPluginManager::dlClose(void* f_handle, const String& f_filename)
{
    LOG_DEBUG() << "dlclose(" << quote(f_filename) << ")";

    if (nullptr != f_handle)
    {
        if (0 != ::dlclose(f_handle))
        {
            char* err{dlerror()};
            LOG_WARN() << "dlclose() for " << quote(f_filename) << " failed: " << ((err == nullptr) ? "" : err);
        }
    }
}

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
//
// Intentional : In this method the lifetime of the smart pointer
//               "f_plugin" is not affected as it is only accessed
//               and not assigned. From this perspective this
//               is a violation of the rule. But the stay consistent
//               with the many other methods of this class we keep
//               the parameter "f_plugin" as a smart pointer and
//               rate the finding as "Intentional".
//
// coverity[autosar_cpp14_a8_4_11_violation]
bool CPluginManager::checkVersion(const std::shared_ptr<CIPlugin>& f_plugin) const
{
    bool ret{false};

    if (nullptr != f_plugin)
    {
        auto its_server{m_versionsMap.find(f_plugin->getServer())};
        if (its_server != m_versionsMap.end())
        {
            auto its_type{its_server->second.find(f_plugin->getType())};
            if (its_type != its_server->second.end())
            {
                uint32_t version{its_type->second};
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
    m_versionsMap[EServerPlugin::fgm][EPluginType::stateMachine]            = 1U;
    m_versionsMap[EServerPlugin::cm][EPluginType::stateMachine]             = 3U;
    m_versionsMap[EServerPlugin::eh][EPluginType::externalInterfaceDefault] = 1U;
    m_versionsMap[EServerPlugin::eh][EPluginType::externalInterfaceConfig]  = 1U;
    m_versionsMap[EServerPlugin::stm][EPluginType::debug]                   = 1U;
}

// A8-4-11 : A smart pointer shall only be used as a parameter type if
//           it expresses lifetime semantics.
//
// False/positive : It is not correct that the lifetime of the smart
//                  pointer "f_plugin" is not affected. The smart
//                  pointer f_plugin is passed as a parameter at
//                  the call of "its_callback->second)(f_plugin)".
//                  With inside the callback the lifetime of the
//                  shared pointer "f_plugin" could be affected.
//                  So we rate this finding as "False/positive".
//
// coverity[autosar_cpp14_a8_4_11_violation:FALSE]
void CPluginManager::informCallbacks(std::shared_ptr<CIPlugin> f_plugin)
{
    auto its_server{m_callbacks.find(f_plugin->getServer())};
    if (its_server != m_callbacks.end())
    {
        auto its_callback{its_server->second.find(f_plugin->getName())};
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

bool CPluginManager::isPluginLoaded(const String& f_path) const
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

bool CPluginManager::clear(PluginData& f_pluginData, const std::chrono::milliseconds f_timeout)
{
    LOG_DEBUG() << f_pluginData.filepath;
    bool   ret{true};
    String pluginName{"None"};
    if (nullptr != f_pluginData.ptr)
    {
        pluginName = f_pluginData.ptr->getName();
    }

    {
        std::shared_ptr<CIPlugin> ptrCopy{f_pluginData.ptr};
        f_pluginData.ptr.reset();

        auto end{ara::core::SteadyClock::now() + f_timeout};

        // Wait for the every other copy of the shared pointer to be destroyed.
        while ((ptrCopy.use_count() > 1) && (ara::core::SteadyClock::now() < end))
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

    if (ret && (nullptr != f_pluginData.handle))
    {
        dlClose(f_pluginData.handle, f_pluginData.filepath);
        f_pluginData.handle = nullptr;
    }

    return ret;
}

bool CPluginManager::unloadInternal(std::function<bool(PluginData& f_data)> f_filter)
{
    bool ret{true};

    std::lock_guard<std::recursive_mutex> guard{m_mutex};

    auto const it{
        std::remove_if(m_plugins.begin(), m_plugins.end(), [&f_filter, &ret, this](PluginData& f_data) -> bool {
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
        })};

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
