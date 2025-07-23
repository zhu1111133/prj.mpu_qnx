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
/// @file      include/bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp
/// @brief     State Management subcomponent FunctionGroupManager, project class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <map>
#include <mutex>
#include <set>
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

/// @brief The project class of FGM - FunctionGroupManagerProject
class CFunctionGroupManagerProject : public CFunctionGroupManager
{
public:
    using setShutdownFlagCallback_t = std::function<void(bool)>;

    /// @brief Parameterized Constructor
    ///
    /// @param [in] f_eh            Reference to EventHandler. It must be derived from base class CIEventHandler
    /// @param [in] f_ecucfg        Reference to ConfigManager. It must be derived from base class CIConfigManager
    /// @param [in] f_subsystemName Unique name of the STM subsystem
    CFunctionGroupManagerProject(eh::CIEventHandler&            f_eh,
                                 const ecucfg::CIConfigManager& f_ecucfg,
                                 const String&                  f_subsystemName);

    /// @brief Destructor
    ~CFunctionGroupManagerProject() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFunctionGroupManagerProject);

    /// @brief call back function of EXM state client
    ///
    /// @param [in] f_executionError Execution error when setting function group state
    void stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError);

    /// @brief Create function groups
    void run() override;

    /// @brief set received shutdown flag callback
    void setReceivedShutdownFlagCallback(setShutdownFlagCallback_t f_function);

protected:
    /// @brief Handle project-specific events
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    void handleEvent(uint64_t f_event, const String& f_data = String()) override;

    /// @brief Create function groups list from the information of ecucfg
    void createFunctionGroups();

    /// @brief Create function group
    ///
    /// @param [in] f_name          FunctionGroup name
    /// @param [in] f_arpath        Autosar path of FunctionGroup
    /// @param [in] f_initialState  Initial state name
    void createFunctionGroup(const String& f_name, const String& f_arpath, const String& f_initialState);

    /// @brief Check if every provided function group name exists.
    ///
    /// @param [in] f_fgNames   Function group names
    /// @return                 true if all function groups exists
    bool checkFunctionGroupsExist(const Vector<String>& f_fgNames);

    /// @brief check if a state change request is allowed for the given FG
    ///
    /// @param [in] f_fgName             Function group name
    /// @param [in] f_state              Requested state
    /// @return                          true if state change request is possible
    bool isFgStateChangeRequestAllowed(const String& f_fgName, const String& f_state) const;

    // StateClient
    std::shared_ptr<ara::exec::IStateClient> m_client{};

    const ecucfg::CIConfigManager& m_ecucfg;

    /// Flag showing if the initial machine state has been reached
    bool m_initialMachineStateReceived{false};

    /// Callback method will be called when receiving shutdown request
    setShutdownFlagCallback_t m_setShutdownRequestFlagCallback{};

    std::mutex m_fg_mutex{};

    /// Shutdown request states
    const Set<String> m_shutdownRequestStates{"Shutdown",  "Restart",          "ShutdownOS",
                                              "RestartOS", "Shutdown_Entered", "Shutdown_Reached"};

private:
    /// @brief
    /// @param f_event
    /// @param f_data
    void handleEventResponse(uint64_t f_event, const String& f_data);

    /// @brief Function to be executed when FGM receive EV_EH_SET_FG_STATE
    /// @param f_event
    /// @param f_data
    void handleEventSetFGState(uint64_t f_event, const String& f_data);

};  // class FunctionGroupManagerProject

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGERPROJECT_HPP_INCLUDED
