//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/eh/eventhandlerproject.hpp
/// @brief     Header of project specific implementation for event handler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/eventhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <memory>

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
                         const CIEventNames&                f_eventNames,
                         persistency::CIPersistencyHandler& f_persistency);

    /// @brief  Destructor
    ~CEventHandlerProject() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CEventHandlerProject);

    /// @brief  Create and start external interfaces
    void runExternalInterfaces();

    /// @brief Stop the external interfaces
    void destroyExternalInterfaces();

private:
    /// @brief Function to create instance of external interface
    /// @param[in] f_plugin: Weak pointer of the plugin
    void createInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin);

    /// @brief Function to destroy instance of external interface
    /// @param[in] f_plugin: Weak pointer of the plugin
    static void destroyInterface(std::weak_ptr<pluginmanager::CIPlugin>& f_plugin);

protected:
    //! Pointer to external interface factory
    UniquePtr<CExternalInterfacesFactory> m_interfaceFactory;

private:
    //! Reference to instance of plugin manager
    pluginmanager::CIPluginManager& m_pluginManager;

    //! Reference to instance of config manager
    ecucfg::CIConfigManager& m_configManager;

    //! Reference to instance of persistancy handler
    persistency::CIPersistencyHandler& m_persistency;
};  // class CEventHandlerProject

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_EVENTHANDLERPROJECT_HPP_INCLUDED
