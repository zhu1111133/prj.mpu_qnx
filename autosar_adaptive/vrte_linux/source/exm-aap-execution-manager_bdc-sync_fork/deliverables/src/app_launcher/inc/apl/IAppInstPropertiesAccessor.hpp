//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IAppInstPropertiesAccessor.hpp
/// @brief     Interface Definition: APL <-> MFE IAppInstPropertiesAccessor
/// @copyright Robert Bosch GmbH  2018
/// @author

#ifndef APL_IAPPINSTPROPERTIESACCESSOR_HPP_INCLUDED
#define APL_IAPPINSTPROPERTIESACCESSOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/Dependency.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"

namespace exm
{
namespace apl
{
/// @brief Abstract class which defines the Interface between the APL and the MFE
class IAppInstPropertiesAccessor
{
public:

    /// Virtual Destructor
    virtual ~IAppInstPropertiesAccessor() {}; // Not covered: Deleting destructors of pure virtual
                                              // base classes can not be called.

    // rule of five
    IAppInstPropertiesAccessor() = default;
    IAppInstPropertiesAccessor(const IAppInstPropertiesAccessor&) = delete;
    IAppInstPropertiesAccessor(IAppInstPropertiesAccessor&&) = delete;
    IAppInstPropertiesAccessor& operator=(const IAppInstPropertiesAccessor&) = delete;
    IAppInstPropertiesAccessor& operator=(IAppInstPropertiesAccessor&&) = delete;

    /// Get the Application Dependencies
    ///
    /// @param[in]    appId Application Instance Id for which we request the dependencies
    /// @param[out]   dependencies Reference to Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppDependencies(const AppInstId appId, DependenciesWithAppId& dependencies) = 0;

    ///  Get the Application Resolvers
    ///
    /// @param[in]    appId Application Instance Id for which we request the resolvers
    /// @param[out]   resolvers Reference to the Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppResolvers(const AppInstId appId, ResolversWithAppId& resolvers) = 0;

    ///  Get the Application Info
    ///
    /// @param[in]    appId                   Application Instance Id
    /// @param[out]   appInfo                 Reference to an Application Information object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppInfo(const AppInstId appId, utils::ApplicationInfo& appInfo) = 0;

    /// @brief checks whether   dependent Application Instance is  configured for this state or not
    /// @param[in] funGroupID  Function Group ID
    /// @param[in] state       Function Group State ID
    /// @param[in] application The dependent application to check whether it is there or not  in this FG State
    /// @return OK on success, if dependent application is available in this state
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
    virtual StdReturnType CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application) =0;
    
    /// @brief Get the instance/process function group state id 
    /// @param[in]    appId                     Application Instance Id
    /// @param[out]   funcGroupStateId          Application instance/process function group state id
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetProcessState(AppInstId appId, FuncGroupStateId& funcGroupStateId) = 0;

    /// @brief Get the instance/process function group id 
    /// @param[in]    appId                Application Instance Id
    /// @param[out]   funcGroupId          Application instance/process function group id
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetProcessRegisteredFuncGroup(AppInstId appId, FuncGroupId& funcGroupId) = 0;

    /// @brief Retrieve the number of restart attempts an instance has
    /// @param[in]    appId                     ID of the application
    /// @param[out]   numberOfRestartAttempts   The number of restart attempts
    /// @return StdReturnType
    /// @retval  OK                 OK
    /// @retval  INVALID_ARGUMENTS  Invalid app id
    virtual StdReturnType GetNumberOfRestartAttempts(const AppInstId appId, uint32_t& numberOfRestartAttempts) = 0;

}; /* class IAppInstPropertiesAccessor */

} /* namespace apl*/
} /* namespace exm */

#endif
