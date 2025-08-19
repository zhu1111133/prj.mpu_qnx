//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      IFuncGroup.hpp
///  @brief     Interface Definition: FGC <-> FGM FuncGroup
///  @copyright Robert Bosch GmbH  2018
///  @author    Christopher Schwager


#ifndef _IFUNCGROUP_HPP_INCLUDED
#define _IFUNCGROUP_HPP_INCLUDED

#include <stdint.h>
#include "fgm/IFuncGroupNotificator.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"

namespace exm
{

/// @class    IFuncGroup
///  @brief    Abstract class which defines the Interface between the FGC and the FGM

class IFuncGroup
{
public:
    /// Destructor

    virtual ~IFuncGroup()
    {
    };

    // rule of five
    IFuncGroup() = default;
    IFuncGroup(const IFuncGroup&) = delete;
    IFuncGroup(IFuncGroup&&) = delete;
    IFuncGroup& operator=(const IFuncGroup&) = delete;
    IFuncGroup& operator=(IFuncGroup&&) = delete;

    /// @brief Set the state of a function group
    ///
    /// @param[in]   group       Id of the Function Group
    /// @param[in]   state       Id of the Function Group State
    /// @param[in]   callback    Reference to the IFuncGroupNotificator instance to be notified
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    virtual StdReturnType SetState(
            const FuncGroupId &group,
            const FuncGroupStateId &state,
            IFuncGroupNotificator& callback) = 0;

    /// @brief Get the state of a function group
    ///
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  state       Pointer to the Id of the Function Group State
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    virtual StdReturnType GetState(
            const FuncGroupId &group,
            FuncGroupStateId * const state) = 0;

    /// @brief Get failed process of function group.
    /// @param[in]   group       Id of the Function Group
    /// @param[out]  processId     Pointer to the process which caused FG failure.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    virtual StdReturnType GetExecutionError(const FuncGroupId &group, AppInstId &processId) = 0; 

    /// @brief Get the error Cause for Machine State initial transition
    /// @param[in]   group       Id of the Function Group(MachineFG is basically specified)
    /// @param[out]  cause       pointer to the error Cause
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  INVALID_STATE     Machine State initial transition not completed
    /// @retval  INVALID_ARGUMENTS Function Group is invalid

    virtual StdReturnType GetMachineFGStartupErrorCause(FuncGroupId group,
            ::bosch::vrte::exm::StateClientResult& cause) = 0;

    /// @brief Set the error Cause for Machine State initial transition
    /// @param[in]   group       Id of the Function Group(MachineFG is basically specified)
    /// @param[in]   cause       the cause of the transition failure.
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    /// @retval  INVALID_ARGUMENTS Function Group is invalid

    virtual StdReturnType SetMachineFGStartupResult(FuncGroupId group,
            ::bosch::vrte::exm::StateClientResult cause)  = 0;
};
}

#endif
