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

/// @file      Mock_ConfigGetter.cpp
/// @brief     Definition of ConfigGetter Mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation023
/// @author    Shota Inoue

#include "cfgldr/ConfigGetter.hpp"
#include <iostream>

int g_mockConfigGetterRetPattern = 0;
// g_mockConfigGetterRetPattern changes ConfigGetter behavior.
// 0 : default. It is designed to work normally.
// 1 : ConfigGetter::GetAppDependencies returns dummy dependencies.
// 2 : ConfigGetter::GetAppResolvers returns dummy resolvers.

namespace exm
{
namespace cfgldr
{

ConfigGetter::ConfigGetter(cfgldr::IConfigLoaderDriver& cfgDrv) : IConfigGetter(), m_cfgDriver(cfgDrv) {}

ConfigGetter::~ConfigGetter() {}

StdReturnType ConfigGetter::GetAppDependencies(
        const IConfigLoaderDriver::ShortName& process_name,
        cfgldr::DependenciesWithShortName& dependencies,
        const IConfigLoaderDriver::ShortName& startupConfigName)
{
    // Consume unused parameters
    static_cast<void>(process_name);
    static_cast<void>(startupConfigName);

    IConfigLoaderDriver::ShortName pName;
    exm::utils::Dependency<IConfigLoaderDriver::ShortName> deps_internal(pName, utils::DependencyType::RUNNING);

    switch (g_mockConfigGetterRetPattern)
    {
        // push process_A dependencies(default).
        case 0:
        default:
            (void)deps_internal.app.TrySetStr("process_A");
            (void)dependencies.try_push_back(deps_internal);
            break;

        // push process_dmy dependencies.
        case 1:
            (void)deps_internal.app.TrySetStr("process_dmy");
            (void)dependencies.try_push_back(deps_internal);
            break;
    }
    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetAppResolvers(
        const cfgldr::IConfigLoaderDriver::ShortName& process_name,
        cfgldr::ResolversWithShortName& resolvers,
        const cfgldr::IConfigLoaderDriver::AutosarArPath& fggroup,
        const cfgldr::IConfigLoaderDriver::AutosarArPath& fgstate)
{
    // Consume unused parameters
    static_cast<void>(process_name);
    static_cast<void>(fggroup);
    static_cast<void>(fgstate);

    IConfigLoaderDriver::ShortName pName;
    exm::utils::Dependency<IConfigLoaderDriver::ShortName> deps_internal(pName, utils::DependencyType::RUNNING);

    switch (g_mockConfigGetterRetPattern)
    {
        // push process_A resolvers(default).
        case 0:
        default:
            (void)deps_internal.app.TrySetStr("process_A");
            (void)resolvers.try_push_back(deps_internal);
            break;

        // push process_dmy resolvers.
        case 2:
            (void)deps_internal.app.TrySetStr("process_dmy");
            (void)resolvers.try_push_back(deps_internal);
            break;
    }
    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetAppInfo(
        const cfgldr::IConfigLoaderDriver::ShortName& process_name,
        utils::ApplicationInfo& appInfo,
        const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName)
{
    // Consume unused parameters
    static_cast<void>(process_name);
    static_cast<void>(appInfo);
    static_cast<void>(startupConfigName);

    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetStaticAttr(
        const cfgldr::IConfigLoaderDriver::ShortName& process_name,
        utils::ProcessStaticAttributes& attributes,
        const cfgldr::IConfigLoaderDriver::ShortName& startupConfigName,
        prd::ListEnvVariablesAndArguments& listEnvAndArg)
{
    // Consume unused parameters
    static_cast<void>(process_name);
    static_cast<void>(attributes);
    static_cast<void>(startupConfigName);
    static_cast<void>(listEnvAndArg);

    return StdReturnType::OK;
}

StdReturnType ConfigGetter::GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig)
{
    // Consume unused parameters
    static_cast<void>(emProcessConfig);

    return StdReturnType::OK;
}

} // namespace cfgldr
} // namespace exm
