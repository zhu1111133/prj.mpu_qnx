//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IExecInstanceStaticDataAccessor.hpp
/// @brief     Interface Definition: EXE <-> MFE IExecInstanceStaticDataAccessor
/// @copyright Robert Bosch GmbH  2018
/// @author    

#ifndef _IEXECINSTANCESTATICDATAACCESSOR_HPP_INCLUDED
#define _IEXECINSTANCESTATICDATAACCESSOR_HPP_INCLUDED

#include <stdint.h>

#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/ProcessStaticAttributes.hpp"

namespace exm
{
namespace prd
{

/// @class    IExecInstanceStaticDataAccessor
/// @brief    Abstract class which defines the Interface between the EXE and the MFE
class IExecInstanceStaticDataAccessor
{
public :
    /// @brief Destructor
    virtual ~IExecInstanceStaticDataAccessor()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IExecInstanceStaticDataAccessor() = default;
    IExecInstanceStaticDataAccessor(const IExecInstanceStaticDataAccessor&) = delete;
    IExecInstanceStaticDataAccessor(IExecInstanceStaticDataAccessor&&) = delete;
    IExecInstanceStaticDataAccessor& operator=(const IExecInstanceStaticDataAccessor&) = delete;
    IExecInstanceStaticDataAccessor& operator=(IExecInstanceStaticDataAccessor&&) = delete;

    /// @brief Get the ApplicationInfo object
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   appinfo                 reference to ApplicationInfo object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppInfo(AppInstId appId, utils::ApplicationInfo& appinfo) = 0;

    /// @brief Get the executable name for application instance
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   executableName          Name of the App Instance
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetExecutableName(AppInstId appId, utils::exeString& executableName) = 0;

    /// @brief Get the Application instance attribute
    /// @param[in]    appId                   Application Instance Id
    /// @param[in]    appCwdSize              Application current working directory length
    /// @param[in]    max_arguments           Application max number of arguments
    /// @param[in]    max_envvars             Application max number of environment variables
    /// @param[out]   attributes              Application instance attribute info
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetProcessStaticAttributes(AppInstId appId, size_t appCwdsize, uint8_t max_arguments, uint8_t max_envvars, utils::ProcessStaticAttributes& attributes) = 0;

};/* class IExecInstanceStaticDataAccessor */
}/* namespace prd */
}/* namespace exm */

#endif
