//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ConfigGetter.hpp
/// @brief     Definition of ConfigGetter
/// @copyright Robert Bosch GmbH  2018
/// @author    Avnish Kasbi

#ifndef CONFIGGETTER_HPP_INCLUDED
#define CONFIGGETTER_HPP_INCLUDED

#include "mfe/IConfigGetter.hpp"
#include "utils/EnVariables.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "utils/Dependency.hpp"
#include "utils/ExecInstanceAttr.hpp"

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
    StdReturnType GetAppDependencies(const IConfigLoaderDriver::ShortName& process_name, cfgldr::DependenciesWithShortName& dependencies, const IConfigLoaderDriver::ShortName& startupConfigName) override;

    ///  Get the Application Resolvers
    ///
    /// @param[in]    process_name            Process name
    /// @param[in]    fggroup                 Function group
    /// @param[in]    fgstate                 Function group state
    /// @param[out]   resolvers Reference to the Dependency vector
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppResolvers(const cfgldr::IConfigLoaderDriver::ShortName& process_name, cfgldr::ResolversWithShortName& resolvers, const cfgldr::IConfigLoaderDriver::ShortName& fggroup, const cfgldr::IConfigLoaderDriver::ShortName& fgstate) override;

    ///  Get the Application Info
    ///
    /// @param[in]    process_name            Process name
    /// @param[in]    startupConfigName       Startup configuration used
    /// @param[out]   appInfo                 Reference to an Application Information object
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetAppInfo(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ApplicationInfo& appInfo, const IConfigLoaderDriver::ShortName& startupConfigName) override;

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
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetStaticAttr(const cfgldr::IConfigLoaderDriver::ShortName& process_name, utils::ProcessStaticAttributes& attributes, const IConfigLoaderDriver::ShortName& startupConfigName) override;

    private:
    cfgldr::IConfigLoaderDriver& m_cfgDriver;
};
}
}
#endif
