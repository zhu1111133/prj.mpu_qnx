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
/// @brief     Mock of ConfigGetter for PRD_MFE_CT.cpp
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip

#ifndef CONFIGGETTER_HPP_INCLUDED
#define CONFIGGETTER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "mfe/IConfigGetter.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "utils/Dependency.hpp"

namespace exm
{
namespace cfgldr
{

class ConfigGetter;
extern std::unique_ptr<exm::cfgldr::ConfigGetter> g_mockConfigGetter;

/// @brief Mock of ConfigGetter for PRD_MFE_CT.cpp
class ConfigGetter : public IConfigGetter
{
public:
    ConfigGetter(cfgldr::IConfigLoaderDriver& cfgDrv) : IConfigGetter(), m_cfgDriver(cfgDrv) {}
    ConfigGetter() = delete;

    MOCK_METHOD(
            StdReturnType,
            GetAppDependenciesMock,
            (const IConfigLoaderDriver::ShortName&, cfgldr::DependenciesWithShortName&, const IConfigLoaderDriver::ShortName&),
            ());
    MOCK_METHOD(
            StdReturnType,
            GetAppResolversMock,
            (const cfgldr::IConfigLoaderDriver::ShortName&,
             cfgldr::ResolversWithShortName&,
             const cfgldr::IConfigLoaderDriver::AutosarArPath&,
             const cfgldr::IConfigLoaderDriver::AutosarArPath&),
            ());
    MOCK_METHOD(
            StdReturnType,
            GetAppInfoMock,
            (const cfgldr::IConfigLoaderDriver::ShortName&, utils::ApplicationInfo&, const IConfigLoaderDriver::ShortName&),
            ());
    MOCK_METHOD(
            StdReturnType,
            GetStaticAttrMock,
            (const cfgldr::IConfigLoaderDriver::ShortName&, utils::ProcessStaticAttributes&, const IConfigLoaderDriver::ShortName&, prd::ListEnvVariablesAndArguments& listEnvAndArg),
            ());
    MOCK_METHOD(StdReturnType, GetEmProcessConfigMock, (cfgldr::EmProcessConfig&), ());

    StdReturnType GetAppDependencies(
            const IConfigLoaderDriver::ShortName& process_name,
            cfgldr::DependenciesWithShortName& dependencies,
            const IConfigLoaderDriver::ShortName& startupConfigName) override
    {
        return g_mockConfigGetter->GetAppDependenciesMock(process_name, dependencies, startupConfigName);
    }

    StdReturnType GetAppResolvers(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            cfgldr::ResolversWithShortName& resolvers,
            const cfgldr::IConfigLoaderDriver::AutosarArPath& fggroup,
            const cfgldr::IConfigLoaderDriver::AutosarArPath& fgstate) override
    {
        return g_mockConfigGetter->GetAppResolversMock(process_name, resolvers, fggroup, fgstate);
    }

    StdReturnType GetAppInfo(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            utils::ApplicationInfo& appInfo,
            const IConfigLoaderDriver::ShortName& startupConfigName) override
    {
        return g_mockConfigGetter->GetAppInfoMock(process_name, appInfo, startupConfigName);
    }

    StdReturnType GetStaticAttr(
            const cfgldr::IConfigLoaderDriver::ShortName& process_name,
            utils::ProcessStaticAttributes& attributes,
            const IConfigLoaderDriver::ShortName& startupConfigName,
            prd::ListEnvVariablesAndArguments& listEnvAndArg) override
    {
        return g_mockConfigGetter->GetStaticAttrMock(process_name, attributes, startupConfigName, listEnvAndArg);
    }

    StdReturnType GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig) override
    {
        return g_mockConfigGetter->GetEmProcessConfigMock(emProcessConfig);
    }

    cfgldr::IConfigLoaderDriver& m_cfgDriver;
};
} // namespace cfgldr
} // namespace exm
#endif
