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
/// @file      include/bosch/vrte/stm/eh/eventhandlerproject.hpp
/// @brief     Header of project specific implementation for event handler
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED

#include "ecucfg/iconfigmanager.hpp"
#include "pluginmanager/ipluginmanager.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"

#include <memory>
#include <string>
#include <vector>

namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

/// Plugin extension
const std::string EH_INTERFACE_PLUGIN_EXTENSION = ".so";
/// Prefix of function group external interface plugin
const std::string EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX = "librb-sm-plugin-if-fg-";
/// Define delay duration used in SOTA prepare update sequence
constexpr std::chrono::milliseconds EH_DESTROY_EXTERNAL_IF_PLUGINS_DELAY{3000};

class InterfaceManager
{
public:
    /// @brief  Constructor of EventHandlerProject
    /// @param[in] f_pluginManager: Reference to Plugin Manager
    /// @param[in] f_configManager: Reference to configuration manager
    /// @param[in] f_persistency:   Reference to Persistency Handler
    InterfaceManager(pluginmanager::CIPluginManager&    f_pluginManager,
                         ecucfg::CIConfigManager&           f_configManager,
                         persistency::CIPersistencyHandler& f_persistency);

    /// @brief  Destructor
    ~InterfaceManager() noexcept = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(InterfaceManager);

    /// @brief  Create and start external interfaces
    void runExternalInterfaces();

    /// @brief  Create and start external interfaces of config type
    /// @param[in] f_fgs : List of interfaces (empty list means create all)
    /// @return Result of the creation and start process
    bool createConfigInterfaces(const std::vector<std::string>& f_fgs);

    /// @brief Stop the external interfaces
    void destroyExternalInterfaces();

private:
    /// @brief: Function to create instance of external interface
    /// @param[in] f_plugin: Weak pointer of the plugin
    /// @param[in] f_cm: Reference to component manager
    void createInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin);

    /// @brief: Function to destroy instance of external interface
    /// @param[in] f_plugin: Weak pointer of the plugin
    static void destroyInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin);

private:
    //! Reference to instance of plugin manager
    pluginmanager::CIPluginManager& m_pluginManager;

    //! Reference to instance of config manager
    ecucfg::CIConfigManager& m_configManager;

    //! Reference to instance of persistancy handler
    persistency::CIPersistencyHandler& m_persistency;
};  // class InterfaceManager

}  // namespace eh
}  // namespace stm

#endif  // BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED
