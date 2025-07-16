//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

///  @file      FuncGroupManager.hpp
///  @brief     Function Group Manager Header
///  @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
///  @author    Christopher Schwager

#ifndef _FUNCGROUPMANAGER_HPP_INCLUDED
#define _FUNCGROUPMANAGER_HPP_INCLUDED

#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "fgm/IFuncGroup.hpp"
#include "fgm/FuncGroupContainer.hpp"
#include "fgm/AppInstanceController.hpp"
#include "apw/IAppInstanceWorker.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "rep/ICriticalError.hpp"

namespace exm
{

/// @class    FuncGroupManager
///  @brief    Handles function groups, their states and state transitions.

class FuncGroupManager : public IFuncGroup
{
public:
    /// @brief Default Constructor is deleted

    FuncGroupManager() = delete;

    /// @brief Construction using dependency injection
    /// @param[in]   funcGroupStaticDataAccessor   Instance of the IFuncGroupStaticDataAccessor interface
    /// @param[in]   appInstanceLauncher  Instance of the IAppInstanceWorker interface
    /// @param[in]   setErrorReporter     Instance of the ICriticalError interface to report critical errors.

    FuncGroupManager(
            fga::IFuncGroupStaticDataAccessor& funcGroupStaticDataAccessor,
            IAppInstanceWorker& appInstanceLauncher,
            rep::ICriticalError& setErrorReporter);

    /// @brief Destructor

    ~FuncGroupManager() override = default;

    /// @brief No copy constructor needed.

    FuncGroupManager(const FuncGroupManager&) = delete;

    /// @brief No copy assignment operator needed.

    FuncGroupManager& operator=(const FuncGroupManager&) = delete;

    // rule of five
    FuncGroupManager(FuncGroupManager&&) = delete;
    FuncGroupManager& operator=(FuncGroupManager&&) = delete;

    /// @brief Implementation of IFuncGroup Interface. Set the state of a function group.
    ///
    /// @traceid{SWS_EM_02241}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param[in]   group       Function Group Id
    /// @param[in]   state       Function Group State Id
    /// @param[in]   callback    Reference to the callback instance used for notification
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType SetState(const FuncGroupId& group, const FuncGroupStateId& state, IFuncGroupNotificator& callback) override;

    /// @brief Implementation of IFuncGroup Interface. Get the state of a function group
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  state       Pointer to the Id of the Function Group State
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType GetState(const FuncGroupId& group, FuncGroupStateId* const state) override;

    /// @brief Implementation for GetExecutionError.
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  processId     Pointer to the process which caused FG failure.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType GetExecutionError(const FuncGroupId& group, AppInstId& processId) override;

    /// @brief Implementation for GetTransitionErrorCause.
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  cause     Pointer to the cause of the transition failure.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType GetTransitionErrorCause(const FuncGroupId& group, ::bosch::vrte::exm::StateClientResult& cause);

    /// @brief Get the error Cause for Machine State initial transition
    /// @param[in]   group       Id of the Function Group(MachineFG is basically specified)
    /// @param[out]  cause       pointer to the error Cause
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  INVALID_STATE     Machine State initial transition not completed
    /// @retval  INVALID_ARGUMENTS Function Group is invalid
    StdReturnType GetMachineFGStartupErrorCause(FuncGroupId group, ::bosch::vrte::exm::StateClientResult& cause) override;

    /// @brief Set the error Cause for Machine State initial transition
    /// @param[in]   group       Id of the Function Group(MachineFG is basically specified)
    /// @param[in]   cause       the cause of the transition failure.
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    /// @retval  INVALID_ARGUMENTS Function Group is invalid
    StdReturnType SetMachineFGStartupResult(FuncGroupId group, ::bosch::vrte::exm::StateClientResult cause) override;

    /// @brief Set the properties accessor for application instances in FuncGroup
    /// @param[in]   processAccessor     Address of process accessor
    /// @param[in]   funcGroupId         Id of the Function Group(MachineFG is basically specified)
    /// @param[in]   funcGroupName       FuncGroup Name
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    StdReturnType SetAppPropertiesAccessor(
            apl::IAppInstPropertiesAccessor& processAccessor,
            const FuncGroupId funcGroupId,
            fga::IFuncGroupUniqueIdTranslator& translator) override;

private:
    /// @brief Instance of the applicatioin instance controller
    fgm::AppInstanceController appInstanceController;
    /// @brief Instance of the function group container
    fgm::FuncGroupContainer funcGroupContainer;

    rep::ICriticalError& errorReporter; ///< Reporter for critical errors.
};

} // namespace exm

#endif
