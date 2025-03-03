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

/// @file      IExecutor.hpp
/// @brief     Interface Definition: IExecutor
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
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
    virtual ~IExecutor() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IExecutor() = default;
    IExecutor(const IExecutor&) = delete;
    IExecutor(IExecutor&&) = delete;
    IExecutor& operator=(const IExecutor&) = delete;
    IExecutor& operator=(IExecutor&&) = delete;

    /// @brief Kill a process
    /// @param[in]   appId         Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @traceid{SWS_EM_02255}
    /// @uptrace{RS_EM_00101}
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    virtual StdReturnType terminateForced(const AppInstId appId, const bool isReporting) = 0;

    /// @brief Spawn a process
    /// @param[in]   app_id        Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    virtual StdReturnType spawn(const AppInstId app_id, const bool isReporting) = 0;

    /// @brief Terminate a process
    /// @param[in]   appId         Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    virtual StdReturnType terminate(const AppInstId appId, const bool isReporting) = 0;

}; /* class IExecutor */
} /* namespace apl */
} /* namespace exm */

#endif
