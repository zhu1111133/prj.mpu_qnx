#define STM_LOG_CONTEXT PLG

#include "logging.hpp"

#include "pluginmanager/pluginmanager.hpp"

#include <algorithm>
#include <cstring>  // std::strerror
#include <dirent.h>
#include <dlfcn.h>
#include <iostream>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

namespace stm
{
namespace pluginmanager
{

CPluginManager::CPluginManager()
: CIPluginManager()
, m_plugins()
, m_mutex()
, m_versionsMap()
, m_unloadTimeout{PLUGINMANAGER_CLEAR_WAIT_TIMEOUT}
{
    initVersionTable();
}

void CPluginManager::load(const std::string& f_path)
{
    const std::lock_guard<std::recursive_mutex> guard(m_mutex);
    LOG_INFO << "Load plugins from " << f_path;

    // use posix opendir / readdir to scan for "plugins" (e.g. state machines)
    DIR* const dir = opendir(f_path.c_str());
    if (nullptr != dir)
    {
        struct dirent* const ent = ::readdir(dir);          /*PRQA S 4741*/
        while (nullptr != ent)
        {
            //std::string filepath = f_path + '/' + std::string(ent->d_name);
            //TODO: this code will be delete, load function should not be used
            const std::string filepath = f_path + '/';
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
            if (pluginData.handle == nullptr)
            {
                continue;
            }

            // Create the plugin object by calling the createPlugin function.
            const plugin_init_func pluginInitFunc =
                reinterpret_cast<plugin_init_func>(dlsym(pluginData.handle, PLUGIN_INIT_SYMBOL));   /*PRQA S 3048*/
            if (pluginInitFunc == nullptr)
            {
                continue;
            }

            CIPlugin* const base = (*pluginInitFunc)();
            pluginData.ptr = std::shared_ptr<CIPlugin>(base);
            if (pluginData.ptr == nullptr)
            {
                continue;
            }

            LOG_INFO << "Plugin loaded (path: " << quote(filepath) << ", name: " << quote(pluginData.ptr->getName())
                       << ")";

            if (!checkVersion(pluginData.ptr))
            {
                continue;
            }

            m_plugins.push_back(pluginData);

        }

        const int ret = ::closedir(dir);
        if (ret != 0) {
            LOG_ERROR << "Unable to close directory " << f_path << ": " << std::strerror(errno);
        }
    }
    else
    {
        LOG_ERROR << "Unable to scan directory " << quote(f_path) << ": " << std::strerror(errno);        /*PRQA S 3224*/
    }
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, const std::string& f_name)     /*PRQA S 4283*/
{
    const std::lock_guard<std::recursive_mutex> guard(m_mutex);
    std::weak_ptr<CIPlugin>               ret;

    const auto& it = std::find_if(m_plugins.begin(), m_plugins.end(), [f_server, f_name, this](const PluginData& pluginData) -> bool {
        return pluginData.ptr->getServer() == f_server && pluginData.ptr->getName() == f_name;
    });

    if (m_plugins.end() == it)
    {
        LOG_DEBUG << "Cannot find plugin " << quote(f_name);
    }
    else
    {
        ret = it->ptr;
    }

    return ret;
}

std::weak_ptr<CIPlugin> CPluginManager::get(EServerPlugin f_server, EPluginType f_type, const std::string& f_name)  /*PRQA S 4283*/
{
    const std::lock_guard<std::recursive_mutex> guard(m_mutex);
    std::weak_ptr<CIPlugin>               ret;

    const auto& it = std::find_if(m_plugins.begin(), m_plugins.end(), [f_server, f_type, f_name, this](const PluginData& pluginData) -> bool {
        return pluginData.ptr->getServer() == f_server && pluginData.ptr->getType() == f_type &&
               pluginData.ptr->getName() == f_name;
    });

    if (m_plugins.end() == it)
    {
        LOG_DEBUG << "Cannot find plugin " << quote(f_name);
    }
    else
    {
        ret = it->ptr;
    }

    return ret;
}

bool CPluginManager::unload(EServerPlugin f_server, const std::string& f_name)  /*PRQA S 4283*/
{
    return unloadInternal(
        [f_server, f_name, this](PluginData& f_data)  -> bool { return f_data.ptr->getServer() == f_server && f_data.ptr->getName() == f_name; });   /*PRQA S 4126,4283*/
}

bool CPluginManager::unload(EServerPlugin f_server, EPluginType f_type) /*PRQA S 4283*/
{
    return unloadInternal(
        [f_server, f_type, this](PluginData& f_data)  -> bool { return f_data.ptr->getServer() == f_server && f_data.ptr->getType() == f_type; });    /*PRQA S 4126,4283*/
}

std::vector<std::weak_ptr<CIPlugin>> CPluginManager::getAll(EServerPlugin f_server, EPluginType f_type)
{
    std::vector<std::weak_ptr<CIPlugin>>  ret;
    const std::lock_guard<std::recursive_mutex> guard(m_mutex);

    for (auto& pluginData : m_plugins)
    {
        if (pluginData.ptr->getServer() == f_server && pluginData.ptr->getType() == f_type)
        {
            ret.push_back(pluginData.ptr);
        }
    }

    return ret;
}

void CPluginManager::loadPluginStatic(std::shared_ptr<CIPlugin> f_plugin)   /*PRQA S 2009*/
{
    if (f_plugin)
    {
        const std::lock_guard<std::recursive_mutex> guard(m_mutex);
        if (checkVersion(f_plugin))
        {
            PluginData pluginData;
            pluginData.ptr = f_plugin;
            m_plugins.push_back(pluginData);
        }
        else
        {
            LOG_ERROR << "Plugin version mismatch. Ignoring plugin " << quote(f_plugin->getName());
        }
    }
    else
    {
        LOG_ERROR << "Nullptr plugin";
    }
}

bool CPluginManager::UnloadAll()
{
    bool ret{true};

    const std::lock_guard<std::recursive_mutex> guard(m_mutex);

    m_versionsMap.clear();

    while (!m_plugins.empty())
    {
        auto& pluginData = m_plugins.back();
        if (clear(pluginData, m_unloadTimeout))
        {
            m_plugins.pop_back();
        }
        else
        {
            ret = false;
            break;
        }
    }

    return ret;
}

void* CPluginManager::dlopen(const std::string& f_path)
{
    LOG_DEBUG << "dlopen(" << quote(f_path) << ")";
    /* RULECHECKER_comment(2, 1, check_bitop_type,
    "SCA does not detect numbers which are defined in standard lib, see PWI #39222", false); */
    void* const ret = ::dlopen(f_path.c_str(), RTLD_NOW | RTLD_LOCAL);

    if (ret == nullptr)
    {
        LOG_ERROR << "dlopen(" << quote(f_path) << ") failed: " << dlerror();
    }

    return ret;
}

void* CPluginManager::dlsym(void* f_handle, const char* f_symbol)
{
    LOG_DEBUG << "dlsym(" << quote(f_symbol) << ")";
    void* ret{nullptr};

    if (f_handle != nullptr)
    {
        ret = ::dlsym(f_handle, f_symbol);
        if (ret == nullptr)
        {
            LOG_ERROR << "Cannot load symbol " << quote(f_symbol) << ": " << dlerror();
        }
    }
    else
    {
        LOG_ERROR << "No handle provided to dlsym()";
    }

    return ret;
}

bool CPluginManager::checkVersion(const std::shared_ptr<CIPlugin>& f_plugin) const
{

    if (f_plugin == nullptr)
    {
        LOG_ERROR << "Nullptr plugin";
        return false;
    }

    const auto& its_server = m_versionsMap.find(f_plugin->getServer());
    if (its_server == m_versionsMap.end())
    {
        LOG_ERROR << "No valid server configured for plugin " << quote(f_plugin->getName());
        return false;
    }


    const auto& its_type = its_server->second.find(f_plugin->getType());
    if (its_type == its_server->second.end())
    {
        LOG_ERROR << "No valid plugin type configured for plugin " << quote(f_plugin->getName());
        return false;
    }

    bool ret{false};

    const auto& version = its_type->second;
    if (version == f_plugin->getVersion())
    {
        ret = true;
    }
    else
    {
        LOG_ERROR << "Invalid version for plugin " << quote(f_plugin->getName())
                    << " (expected: " << version << ", actual: " << f_plugin->getVersion() << ")";
    }

    return ret;
}

void CPluginManager::initVersionTable()
{
    m_versionsMap[EServerPlugin::fgm][EPluginType::stateMachine]            = 1;
    m_versionsMap[EServerPlugin::eh][EPluginType::externalInterfaceDefault] = 1;
    m_versionsMap[EServerPlugin::eh][EPluginType::externalInterfaceConfig]  = 1;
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

bool CPluginManager::clear(PluginData& f_pluginData, const std::chrono::milliseconds& f_timeout)    /*PRQA S 4212*/
{
    LOG_DEBUG << f_pluginData.filepath;

    bool ret{true};

    {
        const std::shared_ptr<CIPlugin> ptrCopy{f_pluginData.ptr};
        f_pluginData.ptr.reset();

        const auto& end = std::chrono::steady_clock::now() + f_timeout;

        // Wait for the every other copy of the shared pointer to be destroyed.
        while (ptrCopy.use_count() > 1 && std::chrono::steady_clock::now() < end)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        if (ptrCopy.use_count() > 1)
        {
            LOG_ERROR << "A client has not removed its shared_ptr instance to plugin " << quote(ptrCopy->getName())
                        << ".";
            ret = false;

            // undo ptr.reset()
            f_pluginData.ptr = ptrCopy;
        }
    }

    if (ret && (f_pluginData.handle != nullptr))
    {
        LOG_DEBUG << "dlclose(" << quote(f_pluginData.filepath) << ")";
        if (0 != ::dlclose(f_pluginData.handle))
        {
            LOG_WARN << "dlclose() for " << quote(f_pluginData.ptr->getName()) << " failed: " << dlerror();
        }
        f_pluginData.handle = nullptr;
    }

    return ret;
}

bool CPluginManager::unloadInternal(std::function<bool(PluginData& f_data)> f_filter)   /*PRQA S 2009*/
{
    const std::lock_guard<std::recursive_mutex> guard(m_mutex);

    const auto& it = std::remove_if(m_plugins.begin(), m_plugins.end(), [f_filter, this](PluginData& f_data) -> bool
    {
        bool retInternal{false};

        if (f_filter(f_data))
        {
            if (clear(f_data, m_unloadTimeout))
            {
                retInternal = true;
            }
            else
            {
            }
        }

        return retInternal;
    });

    bool ret{true};

    if (it != m_plugins.end())
    {
        static_cast<void>(m_plugins.erase(it));
    }
    else
    {
        LOG_DEBUG << "Cannot find plugin to unload.";
        ret = false;
    }

    return ret;
}

}  // namespace pluginmanager
}  // namespace stm
