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
//
/// @file      ConfigGetter.hpp
/// @brief     Definition of ConfigGetter
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish Kasbi

#ifndef CONFIGGETTER_HPP_INCLUDED
#define CONFIGGETTER_HPP_INCLUDED

#include "mfe/IConfigGetter.hpp"
#include "utils/EnVariables.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "utils/Dependency.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "utils/Mutex.hpp"

#include "prd_base/ArgumentsAndEnvVarsList.hpp"

namespace exm
{
namespace cfgldr
{
/// @brief Class to get configuration from ecucfg.
class ConfigGetter : public IConfigGetter
{
public:
    /// @brief Constructor
    /// @param cfgDrv ConfigLoaderDriver.
    ConfigGetter(cfgldr::IConfigLoaderDriver& cfgDrv);

    // Delete default constructor
    ConfigGetter() = delete;

    /// @brief Destructor
    ~ConfigGetter() override;

    /// @brief No copy constructor needed.
    ConfigGetter(const ConfigGetter&) = delete;

    /// @brief No copy assignment operator needed.
    ConfigGetter& operator=(const ConfigGetter&) = delete;

    // rule of five
    ConfigGetter(ConfigGetter&&) = delete;
    ConfigGetter& operator=(ConfigGetter&&) = delete;

    /// Get the Application Dependencies
    ///
    /// @param[in]    process_name            Process name
    /// @param[in]    startupConfigName       Startup configuration used
    /// @param[out]   dependencies Reference to Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppDependencies(
            const IConfigLoaderDriver::ShortName& process_name,
            cfgldr::DependenciesWithShortName& dependencies,
            const IConfigLoaderDriver::ShortName& startupConfigName) override;

    ///  Get the Application Resolvers
    ///
    /// @param[in]    process_name            Process name
    /// @param[in]    fggroup                 Function group
    /// @param[in]    fgstate                 Function group state
    /// @param[out]   resolvers Reference to the Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppResolvers(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            cfgldr::ResolversWithShortName& resolvers,
            const cfgldr::IConfigLoaderDriver::AutosarArPath& fggroup,
            const cfgldr::IConfigLoaderDriver::AutosarArPath& fgstate) override;

    ///  Get the Application Info
    ///
    /// @param[in]    process_name            Process name
    /// @param[in]    startupConfigName       Startup configuration used
    /// @param[out]   appInfo                 Reference to an Application Information object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppInfo(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            utils::ApplicationInfo& appInfo,
            const IConfigLoaderDriver::ShortName& startupConfigName) override;

    /// @brief Get the Application instance attribute
    ///
    /// @traceid{SWS_EM_02246}@tracestatus{implemented}
    /// @uptrace{RS_EM_00010}
    /// @uptrace{RS_AP_00130}
    /// @traceid{SWS_EM_02248}@tracestatus{implemented}
    /// @uptrace{RS_EM_00010}
    /// @uptrace{RS_AP_00130}
    /// @traceid{SWS_EM_02102}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02106}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02107}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02108}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02103}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @param[in]    process_name            Process name
    /// @param[in]    startupConfigName       Startup configuration used
    /// @param[out]   attributes              Process attribute info
    /// @param[out]   envVars                 Environment variables for startup settings
    /// @param[out]   options                 Launch configuration options
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetStaticAttr(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            utils::ProcessStaticAttributes& attributes,
            const IConfigLoaderDriver::ShortName& startupConfigName,
            prd::ListEnvVariablesAndArguments& listEnvAndArg) override;

    /// @brief Get the Execution Management Daemon Configuration from the model
    ///
    /// @param[out]   emProcessConfig         reference to the Execution Management Daemon Configuration
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  NOT_APPLICABLE  Configuration not found
    StdReturnType GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig) override;

private:
    cfgldr::IConfigLoaderDriver& m_cfgDriver;
    utils::Mutex m_configMutex; /// Ensure only one thread is accessing the config at a time
};
} // namespace cfgldr
} // namespace exm
#endif
