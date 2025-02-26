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
/// @file      libs/common/include/bosch/vrte/stm/pluginmanager/pluginmanager.hpp
/// @brief     Plugin Manager Implementation of STM header file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_PLUGINMANAGER_PLUGINMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_PLUGINMANAGER_PLUGINMANAGER_HPP_INCLUDED

#include <chrono>
#include <cstdint>
#include <map>
#include <memory>  // std::shared_ptr
#include <mutex>

#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

// Timeout for waiting of all references to a plugin object to be removed.
constexpr std::chrono::milliseconds PLUGINMANAGER_CLEAR_WAIT_TIMEOUT{std::chrono::seconds(5)};

/// @brief Implementation of the PluginManager interface.
class CPluginManager : public CIPluginManager
{
public:
    CPluginManager();
    ~CPluginManager() override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPluginManager);

    // Please check CIPluginManager for documentation of overridden methods.
    void                            load(const String& f_path) override;
    std::weak_ptr<CIPlugin>         get(EServerPlugin f_server, const String& f_name) override;
    std::weak_ptr<CIPlugin>         get(EServerPlugin f_server, EPluginType f_type, const String& f_name) override;
    Vector<std::weak_ptr<CIPlugin>> getAll(EServerPlugin f_server, EPluginType f_type) override;
    void                            loadPluginStatic(std::shared_ptr<CIPlugin> f_plugin) override;
    bool                            unload(EServerPlugin f_server, const String& f_name) override;
    bool                            unload(EServerPlugin f_server, EPluginType f_type) override;
    void registerCallback(EServerPlugin f_server, const String& f_name, callback_t f_callback) override;

protected:
    /// @brief Check if the given plugin has the version configured
    ///        in the version table.
    ///
    /// @param [in] f_plugin    Plugin
    /// @return                 true, if the plugin version is correct.
    bool checkVersion(const std::shared_ptr<CIPlugin>& f_plugin) const;

    /// @brief  @brief Get list of all STM plugin files in given directory.
    /// @param f_dirPath        Directory to scan
    /// @return                 List of plugin filenames
    static Vector<String> listPlugins(const String& f_dirPath);

    /// @brief Call dlopen() on given file path.
    ///
    /// @param [in] f_path      plugin path
    static void* dlOpen(const String& f_path);

    /// @brief Load symbol
    /// @param [in] f_handle
    /// @param [in] f_symbolName
    /// @param [out] f_symbol
    /// @return      true on success
    static bool dlSym(void* f_handle, const char* f_symbolName, void** f_symbol);

    /// @brief Close handle received from dlopen()
    /// @param [in] f_handle
    /// @param [in] f_filename
    static void dlClose(void* f_handle, const String& f_filename);

    /// @brief Inform all callbacks that have been registered for given plugin.
    ///
    /// @param [in] f_plugin    Plugin, that has just been added.
    void informCallbacks(std::shared_ptr<CIPlugin> f_plugin);

    /// @brief  Unload all plugins
    /// @return true, when all plugins could be found and unload.
    bool unloadAll();

    /// @brief Init version of plugins for each stm-component
    void initVersionTable();

    /// @brief Check if a plugin with given path has already been loaded.
    ///
    /// @param [in] f_path      Plugin path
    /// @return                 true, if this plugin is already loaded
    bool isPluginLoaded(const String& f_path) const;

    struct PluginData
    {
        //! Shared pointer to the plugin.
        std::shared_ptr<CIPlugin> ptr{};

        //! Complete path to the plugin file (if its not a static plugin).
        String filepath{};

        //! Handle as returned by dlopen().
        void* handle = nullptr;
    };

    /// @brief Clear members of a PluginData struct.
    ///
    /// Will call dlclose() on handle if no more references to
    /// the plugin exist.
    ///
    /// Does not return an error when dlclose() fails, because
    /// there would be no way for the caller to repair the issue
    /// and the object could still be destroyed.
    ///
    /// @param[in] f_pluginData Struct to clear
    /// @param[in] f_timeout    Amount of time we wait for all references to
    ///                         be unlocked.
    /// @return                 false, when dlclose cannot be called due to
    ///                         other references to a plugin still exist.
    static bool clear(PluginData& f_pluginData, const std::chrono::milliseconds f_timeout);

    /// @brief Unload a plugin idefentified by given filter.
    ///
    /// @param[in] f_filter     f_filter(pluginData) shall return true on the
    ///                         plugin(s) that shall be unloaded.
    /// @return                 false, if no plugin has been unloaded
    bool unloadInternal(std::function<bool(PluginData& f_data)> f_filter);

    //! Map of server type to map of plugin name to plugin object.
    Vector<PluginData> m_plugins{};

    //! Mutex protecting access to member variables.
    std::recursive_mutex m_mutex{};

    //! Registered callbacks.
    Map<EServerPlugin, Map<String, callback_t>> m_callbacks{};

    //! Table of supported versions.
    Map<EServerPlugin, Map<EPluginType, uint32_t>> m_versionsMap{};

    //! Amount of time we wait for all references to be unloaded before calling dlclose()
    std::chrono::milliseconds m_unloadTimeout = PLUGINMANAGER_CLEAR_WAIT_TIMEOUT;
};

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PLUGINMANAGER_PLUGINMANAGER_HPP_INCLUDED
