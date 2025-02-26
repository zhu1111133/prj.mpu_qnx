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

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"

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

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief Plugins information of Function Group Manager, eg: prefix, file extension ...
///        Naming convention : librb-sm-plugin-fgm-\<fg_plugin_name lowercase\>-.so
struct FunctionGroupPluginsInfo
{
    static constexpr const char* FGM_PLUGINS_PREFIX_NAME = "librb-sm-plugin-fgm-";
    static constexpr const char* FGM_PLUGINS_FILE_EXT    = ".so";
};

/// @brief The project class of FGM - FunctionGroupManagerProject
class CFunctionGroupManagerProject : public CFunctionGroupManager
{
public:
    /// @brief Parameterized Constructor
    ///
    /// @param [in] f_eh            Reference to EventHandler. It must be derived from base class CIEventHandler
    /// @param [in] f_pluginManager Reference to PluginManager. It must be derived from base class CIPluginManager
    /// @param [in] f_ecucfg        Reference to ConfigManager. It must be derived from base class CIConfigManager
    /// @param [in] f_subsystemName Unique name of the STM subsystem
    CFunctionGroupManagerProject(eh::CIEventHandler&             f_eh,
                                 pluginmanager::CIPluginManager& f_pluginManager,
                                 const ecucfg::CIConfigManager&  f_ecucfg,
                                 const std::string&              f_subsystemName);

    /// @brief Destructor
    ~CFunctionGroupManagerProject() override;

    /// @brief call back function of EXM state client
    ///
    /// @param [in] f_executionError Execution error when setting function group state
    void stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError);
    /// @brief Create function groups
    void run() override;

protected:
    /// @brief Handle project-specific events
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    void handleEvent(uint64_t f_event, const std::string& f_data = std::string()) override;

    /// @brief Create function groups list from the information of ecucfg
    void createFunctionGroups();

    /// @brief Create function group
    ///
    /// @param [in] f_name          FunctionGroup name
    /// @param [in] f_initialState  Initial state name
    /// @param [in] f_pluginName    Name of the FunctionGroup plugin
    void
    createFunctionGroup(const std::string& f_name, const std::string& f_initialState, const std::string& f_pluginName);

    /// @brief Check if every provided function group name exists.
    ///
    /// @param [in] f_fgNames   Function group names
    /// @return                 true if all function groups exists
    bool checkFunctionGroupsExist(const std::vector<std::string>& f_fgNames);

    /// @brief Handle a function group state change in the context of a running SOTA.
    ///
    /// @param [in] f_fgName    Name of function group that changed state.
    /// @param [in] f_state:    State that function group changed to.
    /// @param [in] f_success:  Whether the state change was successfull.
    void handleSotaStateChange(const std::string& f_fgName, const std::string& f_state, bool f_success);

    /// @brief Handle an execution error by reading a recovery action from the configuration
    ///        manager and sending a EV_EH_SET_FG_STATE event to the FGM with the function
    ///        group which is configured for the specific recovery action.
    ///
    /// @param [in] f_eh             Reference to the event handler.
    /// @param [in] f_ecucfg         Reference to the configuration manager.
    /// @param [in] f_executionError Reference to the execution error.
    void handleExecutionError(eh::CIEventHandler&                   f_eh,
                              const ecucfg::CIConfigManager&        f_ecucfg,
                              const ara::exec::ExecutionErrorEvent& f_executionError);

    /// @brief check if a state change request is allowed for the given FG
    ///
    /// @param [in] f_fgName             Function group name
    /// @param [in] f_state              Requested state
    /// @return                          true if state change request is possible
    bool isFgStateChangeRequestAllowed(const std::string& f_fgName, const std::string& f_state) const;

    /// @brief Add function groups to function group list for which update is on going
    ///
    /// @param [in] f_fgNames             List of function group names
    void addToSotaFgList(const std::vector<std::string>& f_fgNames);

    pluginmanager::CIPluginManager& m_pluginManager;

    // StateClient
    std::shared_ptr<ara::exec::IStateClient> m_client;

    const ecucfg::CIConfigManager& m_ecucfg;

    /// This struct is used for SOTA.
    /// The members tell us which function groups we are waiting for to
    /// switch into which state and what update state we are in.
    struct
    {
        ///< Names of all function groups being updated in current update session
        std::set<std::string> fgNamesInSession;

        ///< Names of function groups that are under update in current update step
        std::vector<std::string> fgNames;

        ///< State that is requested for all function groups in this update step.
        std::string requestState;

        ///< Current update state event (e.g. EV_EH_PREPARE_UPDATE_SET_FG_STATE)
        uint64_t updateState = EV_INVALID;
    } m_sota;

    struct UpdateStepConfig
    {
        uint64_t responseSuccess;
        uint64_t responseFailure;
    };
    std::map<uint64_t, UpdateStepConfig> m_sotaConfig;

    /// Structure which holds the FUNCTION-GROUP and the FUNCTION-GROUP-STATE
    /// which was used for the last handled recovery action.
    struct
    {
        std::string functionGroup;
        std::string functionGroupState;
    } m_previouslyHandledRecoveryAction;

    /// Flag showing if the initial machine state has been reached
    bool m_initialMachineStateReceived{false};

private:
    /// @brief Create Function Group from list of function group names.
    ///
    /// @param [in] f_fgNames   Function group names
    /// @return                 true if all function groups created
    bool createFunctionGroups(const std::vector<std::string>& f_fgNames);

    /// @brief Request new state for function groups
    ///
    /// @param [in] f_fgNames   Function group names
    /// @param [in] f_state:    State that function group changed to.
    void requestNewStateForFG(const std::vector<std::string>& f_fgNames, const std::string f_state);

    /// @brief Function to handle SOTA set function groups state event
    ///
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : Event payload
    void handleSotaSetFGStateEvent(uint64_t f_event, const std::string& f_data);
};  // class FunctionGroupManagerProject

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
