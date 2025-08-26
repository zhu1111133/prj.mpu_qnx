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
/// @file      include/bosch/vrte/stm/fgm/functiongroupproject.hpp
/// @brief     State Management subcomponent FunctionGroup, project class
/// @copyright Robert Bosch GmbH 2018-2022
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
    /// @param [in] f_initstate      Initial state of FunctionGroup
    /// @param [in] f_pluginName     Plugin name
    /// @param [in] f_eh             Reference to EventHandler
    /// @param [in] f_pluginManager  Reference to PluginManager
    /// @param [in] f_fgm            Reference to FunctionGroupManager
    /// @param [in] f_client         StateClient object
    CFunctionGroupProject(const std::string&                                         f_fgName,
                          const std::string&                                         f_initstate,
                          const std::string&                                         f_pluginName,
                          eh::CIEventHandler&                                        f_eh,
                          pluginmanager::CIPluginManager&                            f_pluginManager,
                          fgm::CIFunctionGroupManager&                               f_fgm,
                          std::shared_ptr<ara::exec::IStateClient>                   f_client,
                          std::function<void(const ara::exec::ExecutionErrorEvent&)> f_undefinedStateCallback);

    /// @brief Destructor
    ~CFunctionGroupProject() override = default;

    /// @brief See documentation in CIFunctionGroup
    void setState(const std::string& f_state) override;

protected:
    /// @brief Create an ara::exec::FunctionGroupState from a state name.
    ///
    /// @param [out] f_error            Error code when return value is null
    /// @param [in]  f_state            State name
    /// @return                         pointer to ara::exec::FunctionGroupState or null
    std::unique_ptr<ara::exec::FunctionGroupState> createState(ara::core::ErrorDomain::CodeType& f_error,
                                                               const std::string&                f_state);

    /// @brief Request state change on m_client.
    ///
    /// @param [in] f_state             Requested state
    /// @param [in] f_stateName         Name of the requested state
    /// @return                         0 on success, a value of ara::exec::ExecErrc on error
    ara::core::ErrorDomain::CodeType setStateInternal(std::unique_ptr<ara::exec::FunctionGroupState>& f_state,
                                                      const std::string&                              f_stateName);

    // StateClient
    std::shared_ptr<ara::exec::IStateClient>                   m_client;
    std::string                                                m_initstate;
    std::string                                                m_laststate;
    std::shared_ptr<ara::exec::FunctionGroup>                  m_fgroup;
    std::function<void(const ara::exec::ExecutionErrorEvent&)> m_undefinedStateCallback;
};  // class CFunctionGroupProject

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPPROJECT_HPP_INCLUDED
