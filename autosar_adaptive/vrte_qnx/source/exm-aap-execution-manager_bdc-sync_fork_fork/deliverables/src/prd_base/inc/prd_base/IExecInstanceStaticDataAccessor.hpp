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

/// @file      IExecInstanceStaticDataAccessor.hpp
/// @brief     Interface Definition: EXE <-> MFE IExecInstanceStaticDataAccessor
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef _IEXECINSTANCESTATICDATAACCESSOR_HPP_INCLUDED
#define _IEXECINSTANCESTATICDATAACCESSOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/ProcessStaticAttributes.hpp"

#include "prd_base/ArgumentsAndEnvVarsList.hpp"

namespace exm
{
namespace prd
{

/// @class    IExecInstanceStaticDataAccessor
/// @brief    Abstract class which defines the Interface between the EXE and the MFE
class IExecInstanceStaticDataAccessor
{
public:
    /// @brief Destructor
    virtual ~IExecInstanceStaticDataAccessor() =
            default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IExecInstanceStaticDataAccessor() = default;
    IExecInstanceStaticDataAccessor(const IExecInstanceStaticDataAccessor&) = delete;
    IExecInstanceStaticDataAccessor(IExecInstanceStaticDataAccessor&&) = delete;
    IExecInstanceStaticDataAccessor& operator=(const IExecInstanceStaticDataAccessor&) = delete;
    IExecInstanceStaticDataAccessor& operator=(IExecInstanceStaticDataAccessor&&) = delete;

    /// @brief Get the ApplicationInfo object
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   appInfo                 reference to ApplicationInfo object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppInfo(AppInstId appId, utils::ApplicationInfo& appInfo) = 0;

    /// @brief Get the executable name for application instance
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   executableName          Name of the App Instance
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetExecutableName(AppInstId appId, utils::exeString& executableName) = 0;

    /// @brief Get the Application instance attribute
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   attr                    Application instance attribute info
    /// @param[out]   listEnvAndArg           Defining the envVars/options structure
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetProcessStaticAttributes(
            AppInstId appId, utils::ProcessStaticAttributes& attr, prd::ListEnvVariablesAndArguments& listEnvAndArg) = 0;

}; /* class IExecInstanceStaticDataAccessor */
} /* namespace prd */
} /* namespace exm */

#endif
