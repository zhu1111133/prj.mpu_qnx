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
/// @file      Mock_IConfigGetter.hpp
/// @brief     Mock for the Interface: REP <-> Any other component
/// @author    baetz
//====================================================================================

#ifndef MOCK_ICONFIGGETTER_HPP
#define MOCK_ICONFIGGETTER_HPP

#include "mfe/IConfigGetter.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_IConfigGetter : public exm::IConfigGetter
{
public:
    MOCK_METHOD3(
            GetAppDependencies,
            StdReturnType(
                    const cfgldr::IConfigLoaderDriver::ShortName& process_name,
                    cfgldr::DependenciesWithShortName& dependencies,
                    const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));

    MOCK_METHOD3(
            GetAppResolvers,
            StdReturnType(
                    const cfgldr::IConfigLoaderDriver::ShortName& process_name,
                    cfgldr::ResolversWithShortName& resolvers,
                    const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));

    MOCK_METHOD3(
            GetAppInfo,
            StdReturnType(
                    const cfgldr::IConfigLoaderDriver::ShortName& process_name,
                    utils::ApplicationInfo& appInfo,
                    const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState));

    MOCK_METHOD4(
            GetStaticAttr,
            StdReturnType(
                    const cfgldr::IConfigLoaderDriver::ShortName& process_name,
                    utils::ProcessStaticAttributes& attributes,
                    const cfgldr::IConfigLoaderDriver::ShortName& startupConfigState,
                    prd::ListEnvVariablesAndArguments& listEnvAndArg));
};

} // namespace testing
} // namespace exm

#endif
