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
/// @file      IConfigGetter.hpp
/// @brief     Declaration/Definition of IConfigGetter
/// @author    Arnaud Riess
//====================================================================================
#ifndef ICONFIGGETTER_HPP_
#define ICONFIGGETTER_HPP_

#include "utils/StdReturnType.hpp"
#include "utils/Dependency.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/ProcessStaticAttributes.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"

#include "prd_base/ArgumentsAndEnvVarsList.hpp"

namespace exm
{

/// @brief    Get configuration from ecucfg
class IConfigGetter
{
public:
    virtual ~IConfigGetter() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IConfigGetter() = default;
    IConfigGetter(const IConfigGetter&) = delete;
    IConfigGetter(IConfigGetter&&) = delete;
    IConfigGetter& operator=(const IConfigGetter&) = delete;
    IConfigGetter& operator=(IConfigGetter&&) = delete;

    /// Get the Application Dependencies
    ///
    /// @param[in]    process_name            Process name
    /// @param[out]   dependencies Reference to Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppDependencies(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            cfgldr::DependenciesWithShortName& dependencies,
            const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName) = 0;

    ///  Get the Application Resolvers
    ///
    /// @param[in]    process_name            Process name
    /// @param[out]   resolvers Reference to the Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppResolvers(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            cfgldr::ResolversWithShortName& resolvers,
            const cfgldr::IConfigLoaderDriver::AutosarArPath& fggroup,
            const cfgldr::IConfigLoaderDriver::AutosarArPath& fgstate) = 0;

    ///  Get the Application Info
    ///
    /// @param[in]    process_name            Process name
    /// @param[out]   appInfo                 Reference to an Application Information object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetAppInfo(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            utils::ApplicationInfo& appInfo,
            const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName) = 0;

    /// @brief Get the Application instance attribute
    /// @param[in]    process_name            Process name
    /// @param[out]   attributes              Process attribute info
    /// @param[in]    startupConfigName       Startup configuration used
    /// @param[out]   envVars                 Environment variables for startup settings
    /// @param[out]   options                 Launch configuration options
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetStaticAttr(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            utils::ProcessStaticAttributes& attributes,
            const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName,
            prd::ListEnvVariablesAndArguments& listEnvAndArg) = 0;

    /// @brief Get the Execution Management Daemon Configuration from the model
    /// @param[out]   emProcessConfig         reference to the Execution Management Daemon Configuration
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  NOT_APPLICABLE  Configuration not found
    virtual StdReturnType GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig) = 0;
};

} // namespace exm

#endif
