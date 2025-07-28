//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IExecutor.hpp
/// @brief     Interface Definition: IExecutor
/// @copyright Robert Bosch GmbH  2018
/// @author

#ifndef _IEXECUTOR_HPP_INCLUDED
#define _IEXECUTOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace apl
{

/// @brief    Abstract class which defines the Executor Interface
class IExecutor
{
public:
    /// Virtual destructor
    virtual ~IExecutor()
    {
    } // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IExecutor() = default;
    IExecutor(const IExecutor&) = delete;
    IExecutor(IExecutor&&) = delete;
    IExecutor& operator=(const IExecutor&) = delete;
    IExecutor& operator=(IExecutor&&) = delete;

    /// @brief Kill a process
    /// @param[in]   app_id        Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @traceid{SWS_EM_02255}
    /// @uptrace{RS_EM_00101}
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    virtual StdReturnType terminateForced(const AppInstId app_id, const bool isReporting) = 0;

    /// @brief Spawn a process
    /// @param[in]   app_id        Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    virtual StdReturnType spawn(const AppInstId app_id, const bool isReporting) = 0;

    /// @brief Terminate a process
    /// @param[in]   app_id        Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    virtual StdReturnType terminate(const AppInstId app_id, const bool isReporting) = 0;

}; /* class IExecutor */
} /* namespace apl */
} /* namespace exm */

#endif
