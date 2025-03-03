//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      FuncGroupManager.hpp
///  @brief     Function Group Manager Header
///  @copyright Robert Bosch GmbH  2018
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

class FuncGroupManager: public IFuncGroup
{
public:
    /// @brief Default Constructor is deleted

    FuncGroupManager() = delete;

    /// @brief Construction using dependency injection
    /// @param[in]   staticDataAccessor   Instance of the IFuncGroupStaticDataAccessor interface
    /// @param[in]   appInstanceLauncher  Instance of the IAppInstanceWorker interface
    /// @param[in]   setErrorReporter     Instance of the ICriticalError interface to report critical errors.

    FuncGroupManager(fga::IFuncGroupStaticDataAccessor &staticDataAccessor,
            IAppInstanceWorker &appInstanceLauncher, rep::ICriticalError &setErrorReporter);

    /// @brief Destructor

    ~FuncGroupManager() override;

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

    StdReturnType GetTransitionErrorCause(const FuncGroupId &group,
            ::bosch::vrte::exm::StateClientResult& cause);

    /// @brief Get the error Cause for Machine State initial transition
    /// @param[in]   group       Id of the Function Group(MachineFG is basically specified)
    /// @param[out]  cause       pointer to the error Cause
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  INVALID_STATE     Machine State initial transition not completed
    /// @retval  INVALID_ARGUMENTS Function Group is invalid

    StdReturnType GetMachineFGStartupErrorCause(FuncGroupId group,
            ::bosch::vrte::exm::StateClientResult& cause) override;

    /// @brief Set the error Cause for Machine State initial transition
    /// @param[in]   group       Id of the Function Group(MachineFG is basically specified)
    /// @param[in]   cause       the cause of the transition failure.
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    /// @retval  INVALID_ARGUMENTS Function Group is invalid

    StdReturnType SetMachineFGStartupResult(FuncGroupId group,
            ::bosch::vrte::exm::StateClientResult cause) override;

private:
    /// @brief Instance of the applicatioin instance controller
    fgm::AppInstanceController appInstanceController;
    /// @brief Instance of the function group container
    fgm::FuncGroupContainer funcGroupContainer;

    rep::ICriticalError &errorReporter; ///< Reporter for critical errors.
};

} // namespace exm

#endif
