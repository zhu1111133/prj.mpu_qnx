//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/fgm/functiongroupproject.hpp
/// @brief     State Management subcomponent FunctionGroup, project class
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED

// stdlib c++
#include <functional>
#include <memory>

#include "ara/exec/execution_error_event.h"

// fgm
#include "bosch/vrte/stm/fgm/functiongroup.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include "ara/exec/exec_error_domain.h"

namespace ara
{
namespace exec
{
class IStateClient;
class FunctionGroup;
class FunctionGroupState;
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

/// @brief The project class of FGM - CFunctionGroupProject
class CFunctionGroupProject : public CFunctionGroup
{
public:
    /// @brief Parameterized Constructor.
    ///
    /// @param [in] f_fgName         FunctionGroup name
    /// @param [in] f_fgARPath       Autosar path of FunctionGroup
    /// @param [in] f_initstate      Initial state of FunctionGroup
    /// @param [in] f_eh             Reference to EventHandler
    /// @param [in] f_fgm            Reference to FunctionGroupManager
    /// @param [in] f_client         StateClient object
    CFunctionGroupProject(const String&                                              f_fgName,
                          const String&                                              f_fgARPath,
                          const String&                                              f_initstate,
                          eh::CIEventHandler&                                        f_eh,
                          fgm::CIFunctionGroupManager&                               f_fgm,
                          std::shared_ptr<ara::exec::IStateClient>                   f_client,
                          std::function<void(const ara::exec::ExecutionErrorEvent&)> f_undefinedStateCallback);

    /// @brief Destructor
    ~CFunctionGroupProject() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFunctionGroupProject);

    /// @brief See documentation in CIFunctionGroup
    void setState(const String& f_state) override;

    /// @brief See documentation in CIFunctionGroup
    void stopEventHandling() override;

protected:
    /// @brief Handle project-specific events
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    void handleEvent(uint64_t f_event, const String& f_data = String()) override;

    /// @brief Create an ara::exec::FunctionGroupState from a state name.
    ///
    /// @param [out] f_error            Error code when return value is null
    /// @param [in]  f_state            State name
    /// @return                         pointer to ara::exec::FunctionGroupState or null
    UniquePtr<ara::exec::FunctionGroupState> createState(ara::core::ErrorDomain::CodeType& f_error,
                                                         const String&                     f_state) const;

    /// @brief Request state change on m_client.
    ///
    /// @param [in] f_state             Requested state
    /// @param [in] f_stateName         Name of the requested state
    /// @return                         0 on success, a value of ara::exec::ExecErrc on error
    ara::core::ErrorDomain::CodeType setStateInternal(UniquePtr<ara::exec::FunctionGroupState>& f_state,
                                                      const String&                             f_stateName) const;

    // AUTOSAR path
    String m_arpath;

    // StateClient
    std::shared_ptr<ara::exec::IStateClient>                   m_client;
    String                                                     m_initstate;
    String                                                     m_laststate;
    std::shared_ptr<ara::exec::FunctionGroup>                  m_fgroup;
    std::function<void(const ara::exec::ExecutionErrorEvent&)> m_undefinedStateCallback;
    String                                                     m_diagMonitorInstanceId;

    std::atomic<bool> m_stop;

private:
    /// @brief Function to be call when received EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT
    /// @param f_event
    /// @param f_data
    void handleEventSMGetInitialMachineTransitionResult(uint64_t f_event, const String& f_data);

};  // class CFunctionGroupProject

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED
