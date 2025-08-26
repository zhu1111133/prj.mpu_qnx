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

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/eventhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"

#include <memory>
#include <string>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

class CExternalInterfacesFactory;
class CIEventNames;

/// Plugin extension
const std::string EH_INTERFACE_PLUGIN_EXTENSION = ".so";
/// Prefix of function group external interface plugin
const std::string EH_FG_EXTERNAL_INTERFACE_PLUGIN_PREFIX = "librb-sm-plugin-if-fg-";
/// Define delay duration used in SOTA prepare update sequence
constexpr std::chrono::milliseconds EH_DESTROY_EXTERNAL_IF_PLUGINS_DELAY{3000};

class CEventHandlerProject : public CEventHandler
{

public:
    /// @brief  Constructor of EventHandlerProject
    /// @param[in] f_pluginManager: Reference to Plugin Manager
    /// @param[in] f_configManager: Reference to configuration manager
    /// @param[in] f_eventNames:    Reference to Event Names
    /// @param[in] f_persistency:   Reference to Persistency Handler
    CEventHandlerProject(pluginmanager::CIPluginManager&    f_pluginManager,
                         ecucfg::CIConfigManager&           f_configManager,
                         CIEventNames&                      f_eventNames,
                         persistency::CIPersistencyHandler& f_persistency);

    /// @brief  Destructor
    ~CEventHandlerProject() override;

    /// @brief  Create and start external interfaces
    void runExternalInterfaces();

    /// @brief  Create and start external interfaces of config type
    /// @param[in] f_fgs : List of interfaces (empty list means create all)
    /// @return Result of the creation and start process
    bool createConfigInterfaces(const std::vector<std::string>& f_fgs);

    /// @brief Stop the external interfaces
    void destroyExternalInterfaces();

    /// @brief Handle received event.
    /// @param[in] f_event : Event to be handled
    /// @param[in] f_data  : Event payload
    void handleEvent(uint64_t f_event, const std::string& f_data) override;

    /// @brief: Callback function to handle events in EH. Here events will be processed and sent according to
    /// the different sessions during an update request. At the time it is only used for the SOTA update process.
    /// @param[in] f_event : Event to be handled
    /// @param[in] f_data  : Event payload
    void handleEventExtIf(const uint64_t f_event, const std::string& f_data);

    /// @brief: Function to destroy a list of interfaces. Stop ara::com service of interfaces of config type. The
    /// interface plugins will be unloaded and destroyed.
    /// @param[in] f_fgs : List of interfaces to be stopped & destroyed
    /// @return true, when all requested interaces are destroyed and plugins are unloaded successfully
    ///         false, when there is any error in interface destruction process. The process will not be able to
    ///         restored. So, ResetMachine request to restart the update session is needed in this case.
    bool destroyFGInterfaces(const std::vector<std::string>& f_fgs);

private:
    /// @brief: Function to create instance of external interface
    /// @param[in] f_plugin: Weak pointer of the plugin
    /// @param[in] f_cm: Reference to component manager
    void createInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin);

    /// @brief: Function to destroy instance of external interface
    /// @param[in] f_plugin: Weak pointer of the plugin
    static void destroyInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin);

protected:
    //! Pointer to external interface factory
    std::unique_ptr<CExternalInterfacesFactory> m_interfaceFactory;

    //! Delay duration for interface destruction
    std::chrono::milliseconds m_destroyExtIfDelay = EH_DESTROY_EXTERNAL_IF_PLUGINS_DELAY;

private:
    //! Reference to instance of plugin manager
    pluginmanager::CIPluginManager& m_pluginManager;

    //! Reference to instance of config manager
    ecucfg::CIConfigManager& m_configManager;

    //! Reference to instance of persistancy handler
    persistency::CIPersistencyHandler& m_persistency;

    //! Eventloop for external interface handling.
    CEventLoop m_eventsExtIf;
};  // class CEventHandlerProject

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED
