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
/// @file      include/bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp
/// @brief     State Management subcomponent FunctionGroupManager, project class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED

#include "ecucfg/iconfigmanager.hpp"

#include "pluginmanager/ipluginmanager.hpp"

#include "EventHelper.hpp"
#include "evt/message_fgm.hpp"
#include "utilitymacros.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>

namespace ara
{
namespace exec
{
class IStateClient;

struct ExecutionErrorEvent;
}  // namespace exec
}  // namespace ara


namespace stm
{
namespace fgm
{

class CIFunctionGroup;

/// @brief The project class of FGM - FunctionGroupManagerProject
class CFunctionGroupManagerProject
{
public:
    /// @brief Parameterized Constructor
    ///
    /// @param [in] f_pluginManager Reference to PluginManager. It must be derived from base class CIPluginManager
    /// @param [in] f_ecucfg        Reference to ConfigManager. It must be derived from base class CIConfigManager
    CFunctionGroupManagerProject(pluginmanager::CIPluginManager& f_pluginManager,
                                 const ecucfg::CIConfigManager &ecucfg_mgr);

    /// @brief Destructor
    ~CFunctionGroupManagerProject() = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFunctionGroupManagerProject);

    /// @brief call back function of EXM state client
    ///
    /// @param [in] f_executionError Execution error when setting function group state
    void stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError);

    /// @brief Create function groups
    void Run();

    void Stop() const;
private:

    /// @brief Create function groups list from the information of ecucfg
    void createFunctionGroups();
#ifdef VRTE_R2408
    /// @brief Create function group
    ///
    /// @param [in] f_name          FunctionGroup name
    /// @param [in] f_initialState  Initial state name
    /// @param [in] f_pluginName    Name of the FunctionGroup plugin
    void createFunctionGroup(const std::string& f_name, const std::string& f_arpath, const std::string& f_initialState, const std::string& f_pluginName);
#else
    void createFunctionGroup(const std::string& f_name, const std::string& f_initialState, const std::string& f_pluginName);
#endif
    /// @brief Check if every provided function group name exists.
    ///
    /// @param [in] f_fgNames   Function group names
    /// @return                 true if all function groups exists
    bool checkFunctionGroupsExist(const std::vector<std::string>& f_fgNames);

    /// @brief Handle an execution error by reading a recovery action from the configuration
    ///        manager and sending a function group set event to the FGM with the function
    ///        group which is configured for the specific recovery action.
    ///
    /// @param [in] f_ecucfg         Reference to the configuration manager.
    /// @param [in] f_executionError Reference to the execution error.
    void handleExecutionError(const ecucfg::CIConfigManager&        f_ecucfg,
                              const ara::exec::ExecutionErrorEvent& f_executionError);

    /// @brief check if a state change request is allowed for the given FG
    ///
    /// @param [in] f_fgName             Function group name
    /// @param [in] f_state              Requested state
    /// @return                          true if state change request is possible
    bool isFgStateChangeRequestAllowed(const std::string& f_fgName, const std::string& f_state) const;

    /// Structure which holds the FUNCTION-GROUP and the FUNCTION-GROUP-STATE
    /// which was used for the last handled recovery action.
    struct PreviouslyHandledRecoveryAction
    {
        std::string functionGroup;
        std::string functionGroupState;
    }; // PRQA S 1102

    PreviouslyHandledRecoveryAction m_previouslyHandledRecoveryAction;

    /// Flag showing if the initial machine state has been reached
    bool m_initialMachineStateReceived{false};

    /// @brief Get function group by name.
    ///
    /// @param [in] f_fgName: Function group name
    ///
    /// @return               Invalid pointer when the function group does not exists.
    std::shared_ptr<CIFunctionGroup> getFunctionGroup(const std::string& f_fgName) const;

    void dispatchFGSetToPlugin(uint64_t, const std::string& f_data) const;

    
    ///< List of all FunctionGroup
    std::vector<std::shared_ptr<CIFunctionGroup>> m_functionGroups;

private:

    void requestNewStateForFG(const std::string& f_fgNames, const std::string& f_state) const;

    void handleInitialMachineStsReqMsg(Message &msg);
    void handleFGStateSetMsg(Message &msg);

private:
    msg_loop::EventHelper _event_helper;

    pluginmanager::CIPluginManager& m_pluginManager;

    // StateClient
    std::shared_ptr<ara::exec::IStateClient> _exm_state_client;

    const ecucfg::CIConfigManager &_ecucfg_mgr;

};  // class FunctionGroupManagerProject

}  // namespace fgm
}  // namespace stm

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
