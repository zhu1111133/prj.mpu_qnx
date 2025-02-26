//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ConfigGetter_UT.cpp
/// @brief     Declaration/Definition of ConfigGetter_UT
/// @author    Avnish Kasbi
//=============================================================================

#include <limits>
#define private public
#include "utils/ExecInstanceAttr.hpp"
#include "utils/ProcessLimits.hpp"
#undef private

#include "cfgldr/ConfigGetter.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "mocks/Mock_IConfigLoaderDriver.hpp"
#include "mocks/Mock_IConfigGetter.hpp"
#include "TestMacros.hpp"

namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Fixture for ConfigGetter testing
/// @page ConfigGetter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigGetter_UT
///      :id: TS_UT_ConfigGetter
///      :status: accepted
///      :tests: SC_EXM_CFGLDR
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of cfgldr::ConfigGetter class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for cfgldr::ConfigGetter class.
///
///      **Test cases**
///
///      .. doxygenpage:: ConfigGetter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ConfigGetter_UT
class ConfigGetter_UT :public ::testing::Test
{
public:
    ConfigGetter_UT(): cfggetter(ecucfg)
    {
    }

    Mock_IConfigLoaderDriver ecucfg;
    cfgldr::ConfigGetter cfggetter;
};

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to GetAppInfo with valid parameters**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppInfoCheckOk)
{
    cfgldr::Timeout timeouts;
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    cfgldr::ProcessConfig processConfig;
    utils::ApplicationInfo appInfo;

    startupConfig.TryAppendStr("Config_0");

    timeouts.enterTimeoutMs =10;
    timeouts.exitTimeoutMs =10;
    processConfig.isOneShot = true;
    processConfig.reportsProcessState = false;

    EXPECT_CALL(ecucfg, getStartupConfigTimeouts(::testing::_,::testing::_, ::testing::_))
                .WillOnce(DoAll(
                ::testing::SetArgReferee<2>(timeouts),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
                .WillOnce(DoAll(
                ::testing::SetArgReferee<1>(processConfig),
                ::testing::Return(StdReturnType::OK)));

    // Added for code coverage. Doesn't change behaviour of test, just executes a logger call
    EXPECT_CALL(ecucfg, getNumberOfRestartAttempts(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_OK(cfggetter.GetAppInfo(process_name, appInfo, startupConfig));
    ASSERT_EQ(appInfo.isOneShot, true);
    ASSERT_EQ(appInfo.isReporting, false);
    ASSERT_EQ(appInfo.start_timeout,10);
    ASSERT_EQ(appInfo.stop_timeout, 10);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppInfo returns error if getStartupConfigTimeouts fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppInfoCheckFailGetStartupConfigTimeouts)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    utils::ApplicationInfo appInfo;

    EXPECT_CALL(ecucfg, getStartupConfigTimeouts(::testing::_,::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
                .Times(0);

    ASSERT_EQ(cfggetter.GetAppInfo(process_name, appInfo, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppInfo returns error if getProcessConfig fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppInfoCheckFailGetProcessConfig)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    utils::ApplicationInfo appInfo;

    EXPECT_CALL(ecucfg, getStartupConfigTimeouts(::testing::_,::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(ecucfg, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
                .Times(0);

    ASSERT_EQ(cfggetter.GetAppInfo(process_name, appInfo, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppInfo returns error if getStartupConfigTerminationBehavior fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppInfoCheckFailGetStartupConfigTerminationBehavior)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    utils::ApplicationInfo appInfo;

    EXPECT_CALL(ecucfg, getStartupConfigTimeouts(::testing::_,::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(ecucfg, getNumberOfRestartAttempts(::testing::_, ::testing::_))
                .Times(0);

    ASSERT_EQ(cfggetter.GetAppInfo(process_name, appInfo, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppInfo returns error if getStartupConfigExecutionError fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppInfoCheckFailGetStartupConfigExecutionError)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    utils::ApplicationInfo appInfo;

    EXPECT_CALL(ecucfg, getStartupConfigTimeouts(::testing::_,::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_EQ(cfggetter.GetAppInfo(process_name, appInfo, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to GetAppDependencyCheckOk with valid parameters**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppDependencyCheckOk)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig, processA, processB;
    cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
    cfgldr::DependenciesWithShortName dependencies;
    cfgldr::IConfigLoaderDriver::Dependencies deps_internal;
    cfgldr::IConfigLoaderDriver::Dependency deps0, deps1;

    startupConfig.TryAppendStr("Config_0");

    process_name.TryAppendStr("dummyApp");
    processA.TryAppendStr("process_A");
    processB.TryAppendStr("process_B");
    deps0.Process = processA;
    deps0.type = ldr::Dependency::Type::RUNNING;

    deps1.Process = processB;
    deps1.type = ldr::Dependency::Type::TERMINATED;

    deps_internal.try_push_back(deps0);
    deps_internal.try_push_back(deps1);

    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(process_name.AsStr(),::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(deps_internal),
            ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(cfggetter.GetAppDependencies(process_name, dependencies, startupConfig));
    for(uint32_t i = 0U; i< dependencies.size(); i++)
    {
        ASSERT_TRUE(dependencies[i].app.Eq(deps_internal[i].Process));
        ASSERT_EQ(dependencies[i].type, static_cast<utils::DependencyType>(deps_internal[i].type));
    }
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppDependencies returns error if getStartupConfigShortnamesOfProcess fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppDependencyCheckFailedGetStartupConfigShortnamesOfProcess)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    cfgldr::DependenciesWithShortName dependencies;

    startupConfig.TryAppendStr("Config_0");

    process_name.TryAppendStr("dummyApp");

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_,::testing::_, ::testing::_)).
            Times(0);

    ASSERT_EQ(cfggetter.GetAppDependencies(process_name, dependencies, startupConfig), StdReturnType::GENERAL_ERROR);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppDependencies returns error if getStartupConfigExecutionDependencies fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppDependencyCheckFailedGetStartupConfigExecutionDependencies)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig;
    cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
    cfgldr::DependenciesWithShortName dependencies;

    startupConfig.TryAppendStr("Config_0");

    process_name.TryAppendStr("dummyApp");

    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_EQ(cfggetter.GetAppDependencies(process_name, dependencies, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppDependencies returns error if insufffient resources to add dependencies**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppDependencyCheckFailAddingDependencies)
{
    cfgldr::IConfigLoaderDriver::ShortName process_name, startupConfig, processA, processB;
    cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
    cfgldr::DependenciesWithShortName dependencies;
    cfgldr::IConfigLoaderDriver::Dependencies deps_internal;
    cfgldr::IConfigLoaderDriver::Dependency deps0, deps1;

    startupConfig.TryAppendStr("Config_0");

    process_name.TryAppendStr("dummyApp");
    processA.TryAppendStr("process_A");
    processB.TryAppendStr("process_B");
    deps0.Process = processA;
    deps0.type = ldr::Dependency::Type::RUNNING;

    deps1.Process = processB;
    deps1.type = ldr::Dependency::Type::TERMINATED;

    deps_internal.try_push_back(deps0);
    deps_internal.try_push_back(deps1);

    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(process_name.AsStr(),::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(deps_internal),
            ::testing::Return(StdReturnType::OK)));

    dependencies.usedElements = utils::MAX_PROCESS_DEPENDENCY;
    ASSERT_EQ(cfggetter.GetAppDependencies(process_name, dependencies, startupConfig), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to GetAppResolvers with valid parameters**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppResolversCheckOk)
{
    cfgldr::IConfigLoaderDriver::ShortName startupConfig, processA, processB, processC;
    cfgldr::IConfigLoaderDriver::Dependencies depsA,depsB;
    cfgldr::IConfigLoaderDriver::Dependency depsA0, depsA1, depsB0;
    cfgldr::IConfigLoaderDriver::FGDependencies FGDependencies, FGDependenciesEmpty;
    cfgldr::IConfigLoaderDriver::FGDependency FGDependency;
    cfgldr::IConfigLoaderDriver::ShortNames processShortnames, startupConfigShortnames;
    cfgldr::ResolversWithShortName resolvers;

    processA.TryAppendStr("process_A");
    processB.TryAppendStr("process_B");
    processC.TryAppendStr("process_C");
    processShortnames.try_push_back(processA);
    processShortnames.try_push_back(processB);

    depsA0.Process = processB;
    depsA0.type = ldr::Dependency::Type::RUNNING;

    depsA1.Process = processC;
    depsA1.type = ldr::Dependency::Type::TERMINATED;

    depsB0.Process = processC;
    depsB0.type = ldr::Dependency::Type::RUNNING;

    depsA.try_push_back(depsA0);
    depsA.try_push_back(depsA1);
    depsB.try_push_back(depsB0);

    ASSERT_OK(FGDependency.functionGroup.TrySetNonEmptyStr("DummyFg"));
    ASSERT_OK(FGDependency.functionGroupState.TrySetNonEmptyStr("DummyFgState"));
    FGDependencies.try_push_back(FGDependency);
    ASSERT_OK(startupConfig.TrySetNonEmptyStr("DummyConfig"));
    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_)).
                WillOnce(DoAll(
                    ::testing::SetArgReferee<0>(processShortnames),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillRepeatedly(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    // Return empty FGdependencies first time around to improve code coverage.  Means processA won't be a resolver for processC
    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(FGDependenciesEmpty),
            ::testing::Return(StdReturnType::OK))).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(FGDependencies),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(depsB),
            ::testing::Return(StdReturnType::OK)));

    cfgldr::IConfigLoaderDriver::ShortName fgname;
    cfgldr::IConfigLoaderDriver::ShortName fgstatename;
    ASSERT_OK(fgstatename.TrySetNonEmptyStr("DummyFgState"));
    ASSERT_OK(fgname.TrySetNonEmptyStr("DummyFg"));

    //get resolvers for process C
    ASSERT_OK(cfggetter.GetAppResolvers(processC, resolvers, fgname, fgstatename));

    ASSERT_TRUE(resolvers[0].app.Eq(processB));
    ASSERT_EQ(resolvers[0].type, utils::DependencyType::RUNNING);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getProcessShortnames fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppResolversCheckFailGetStartupConfigShortnames)
{
    cfgldr::IConfigLoaderDriver::ShortName process;
    cfgldr::ResolversWithShortName resolvers;

    process.TryAppendStr("process_A");

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_)).
                WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                Times(0);

    cfgldr::IConfigLoaderDriver::ShortName fgname;
    cfgldr::IConfigLoaderDriver::ShortName fgstatename;

    ASSERT_EQ(cfggetter.GetAppResolvers(process, resolvers, fgname, fgstatename), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getStartupConfigShortnamesOfProcess fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppResolversCheckFailGetStartupConfigShortnamesOfProcess)
{
    cfgldr::IConfigLoaderDriver::ShortName process;
    cfgldr::IConfigLoaderDriver::ShortNames processShortnames;
    cfgldr::ResolversWithShortName resolvers;

    process.TryAppendStr("process_A");

    processShortnames.try_push_back(process);

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_)).
                WillOnce(DoAll(
                    ::testing::SetArgReferee<0>(processShortnames),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_,::testing::_, ::testing::_)).
                Times(0);

    cfgldr::IConfigLoaderDriver::ShortName fgname;
    cfgldr::IConfigLoaderDriver::ShortName fgstatename;

    ASSERT_EQ(cfggetter.GetAppResolvers(process, resolvers, fgname, fgstatename), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getStartupConfigModeDependencies fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppResolversCheckFailGetStartupConfigModeDependencies)
{
    cfgldr::IConfigLoaderDriver::ShortName startupConfig, process;
    cfgldr::IConfigLoaderDriver::ShortNames processShortnames, startupConfigShortnames;;
    cfgldr::ResolversWithShortName resolvers;

    process.TryAppendStr("process_A");

    processShortnames.try_push_back(process);

    ASSERT_OK(startupConfig.TrySetNonEmptyStr("DummyConfig"));
    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_)).
                WillOnce(DoAll(
                    ::testing::SetArgReferee<0>(processShortnames),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_,::testing::_, ::testing::_)).
            Times(0);

    cfgldr::IConfigLoaderDriver::ShortName fgname;
    cfgldr::IConfigLoaderDriver::ShortName fgstatename;

    ASSERT_EQ(cfggetter.GetAppResolvers(process, resolvers, fgname, fgstatename), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getStartupConfigExecutionDependencies fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppResolversCheckFailGetStartupConfigExecutionDependencies)
{
    cfgldr::IConfigLoaderDriver::ShortName startupConfig, processA, processB, processC;
    cfgldr::IConfigLoaderDriver::FGDependencies FGDependencies, FGDependenciesEmpty;
    cfgldr::IConfigLoaderDriver::FGDependency FGDependency;
    cfgldr::IConfigLoaderDriver::ShortNames processShortnames, startupConfigShortnames;
    cfgldr::ResolversWithShortName resolvers;

    processA.TryAppendStr("process_A");
    processB.TryAppendStr("process_B");
    processC.TryAppendStr("process_C");
    processShortnames.try_push_back(processA);
    processShortnames.try_push_back(processB);

    ASSERT_OK(FGDependency.functionGroup.TrySetNonEmptyStr("DummyFg"));
    ASSERT_OK(FGDependency.functionGroupState.TrySetNonEmptyStr("DummyFgState"));
    FGDependencies.try_push_back(FGDependency);
    ASSERT_OK(startupConfig.TrySetNonEmptyStr("DummyConfig"));
    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_)).
                WillOnce(DoAll(
                    ::testing::SetArgReferee<0>(processShortnames),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillRepeatedly(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    // Return empty FGdependencies first time around to improve code coverage.  Means processA won't be a resolver for processC
    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(FGDependenciesEmpty),
            ::testing::Return(StdReturnType::OK))).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(FGDependencies),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    cfgldr::IConfigLoaderDriver::ShortName fgname;
    cfgldr::IConfigLoaderDriver::ShortName fgstatename;
    ASSERT_OK(fgstatename.TrySetNonEmptyStr("DummyFgState"));
    ASSERT_OK(fgname.TrySetNonEmptyStr("DummyFg"));

    ASSERT_EQ(cfggetter.GetAppResolvers(processC, resolvers, fgname, fgstatename), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error due to insufficent resources when adding dependency resolvers**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetAppResolversCheckFailAddingResolvers)
{
    cfgldr::IConfigLoaderDriver::ShortName startupConfig, processA, processB, processC;
    cfgldr::IConfigLoaderDriver::Dependencies depsA,depsB;
    cfgldr::IConfigLoaderDriver::Dependency depsA0, depsA1, depsB0;
    cfgldr::IConfigLoaderDriver::FGDependencies FGDependencies, FGDependenciesEmpty;
    cfgldr::IConfigLoaderDriver::FGDependency FGDependency;
    cfgldr::IConfigLoaderDriver::ShortNames processShortnames, startupConfigShortnames;
    cfgldr::ResolversWithShortName resolvers;

    processA.TryAppendStr("process_A");
    processB.TryAppendStr("process_B");
    processC.TryAppendStr("process_C");
    processShortnames.try_push_back(processA);
    processShortnames.try_push_back(processB);

    depsB0.Process = processC;
    depsB0.type = ldr::Dependency::Type::RUNNING;

    depsB.try_push_back(depsB0);

    ASSERT_OK(FGDependency.functionGroup.TrySetNonEmptyStr("DummyFg"));
    ASSERT_OK(FGDependency.functionGroupState.TrySetNonEmptyStr("DummyFgState"));
    FGDependencies.try_push_back(FGDependency);
    ASSERT_OK(startupConfig.TrySetNonEmptyStr("DummyConfig"));
    startupConfigShortnames.try_push_back(startupConfig);

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_)).
                WillOnce(DoAll(
                    ::testing::SetArgReferee<0>(processShortnames),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_,::testing::_)).
                WillRepeatedly(DoAll(
                ::testing::SetArgReferee<1>(startupConfigShortnames),
                ::testing::Return(StdReturnType::OK)));

    // Return empty FGdependencies first time around to improve code coverage.  Means processA won't be a resolver for processC
    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(FGDependenciesEmpty),
            ::testing::Return(StdReturnType::OK))).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(FGDependencies),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_,::testing::_, ::testing::_)).
            WillOnce(DoAll(
            ::testing::SetArgReferee<2>(depsB),
            ::testing::Return(StdReturnType::OK)));

    cfgldr::IConfigLoaderDriver::ShortName fgname;
    cfgldr::IConfigLoaderDriver::ShortName fgstatename;
    ASSERT_OK(fgstatename.TrySetNonEmptyStr("DummyFgState"));
    ASSERT_OK(fgname.TrySetNonEmptyStr("DummyFg"));

    //
    resolvers.usedElements = utils::MAX_PROCESS_RESOLVER;

    ASSERT_EQ(cfggetter.GetAppResolvers(processC, resolvers, fgname, fgstatename), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to GetStaticAttrCheckOk with valid parameters**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckOk)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::Limits limits;
    utils::ProcessLimit::LimitValue limitValue;
    cfgldr::ProcessConfig pConfig;
    cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1,envVar2;
    cfgldr::IConfigLoaderDriver::Options options;
    cfgldr::IConfigLoaderDriver::Option option1, option2;
    cfgldr::Scheduling scheduling;

    pname.TrySetNonEmptyStr("dummyApp");
    ASSERT_OK(startupConfigShortnames.try_push_back(startupConfig));
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeVersion.TrySetNonEmptyStr("2.1");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    scheduling.isSetPolicy = true;
    scheduling.policy = 1;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;
    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;
    // changed the names of the environment vars to force GetStaticAttr to add a process env var to the list internally (for code coverage)
    // Doesn't affect outcome of call
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVar2.TryAppendStr("PROCESSIDENTIFIERVar2"));
    ASSERT_OK(option1.TryAppendStr("DummyOption1"));
    ASSERT_OK(option2.TryAppendStr("DummyOption2"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    ASSERT_OK(envVars.try_push_back(envVar2));
    ASSERT_OK(options.try_push_back(option1));
    ASSERT_OK(options.try_push_back(option2));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(options),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(cfggetter.GetStaticAttr(pname, attributes,startupConfig));
    ASSERT_EQ(attributes.argvCount,options.size()+1 );
    ASSERT_EQ(attributes.envCount,envVars.size()+1);
    ASSERT_TRUE(pConfig.exeArPath.Eq(attributes.execArgv[0]));
    for(uint32_t opt=0; opt< options.size(); opt++)
    {
        ASSERT_TRUE(options[opt].Eq(attributes.execArgv[opt+1]));
    }

    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    ASSERT_TRUE(attributes.execName.Eq(pConfig.exeName));
    ASSERT_TRUE(attributes.execPath.Eq(pConfig.exeArPath));
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_EQ(attributes.execInstAttrinfo.get_uid(), pConfig.uid);
    ASSERT_EQ(attributes.execInstAttrinfo.get_gid(), pConfig.gid);

    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    for (uint16_t grp = 0; grp < pConfig.sgids.size(); grp++)
    {
        ASSERT_EQ(group[grp], pConfig.sgids[grp]);
    }

    ASSERT_EQ(attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPolicy(),
                            scheduling.policy);
    const sched_param* data = attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPriority();

    ASSERT_EQ(data->sched_priority, scheduling.prio);

    ASSERT_TRUE(attributes.execInstAttrinfo.get_qnx_secpol_type_name().Eq(pConfig.secPolTypeName));

    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue));
    ASSERT_EQ(limitValue, limits.memory);

    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue));
    ASSERT_EQ(limitValue, limits.heap);

    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue));
    ASSERT_EQ(limitValue, limits.stack);

    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue));
    ASSERT_EQ(limitValue, limits.cpu);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getProcessConfig fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailGetProcessConfig)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;

    pname.TrySetNonEmptyStr("dummyApp");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                Times(0);

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getStartupConfigEnvVars fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailGetStartupConfigEnvVar)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;

    pname.TrySetNonEmptyStr("dummyApp");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if getStartupConfigOptions fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailGetStartupConfigOptions)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;

    pname.TrySetNonEmptyStr("dummyApp");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if there is a failure in setting the environment variable string when checking for existence of PROCESS_IDENTIFIER_ENV_VAR**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetEnvVarString)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    // Force the TrySetNonEmptyStr call to fail by including a null terminator at start of string.
    // We need to set the length manually so it passes the length check in GetStaticAttr
    ASSERT_OK(envVar1.TryAppendStr("\0NULL_STRING"));
    envVar1.len = 50;
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if there is a failure in truncating the environment variable string when checking for existence of PROCESS_IDENTIFIER_ENV_VAR**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailTruncateEnvVarString)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    // Force the TryTruncate call to fail by including a null terminator to create a very short string.
    // We need to set the length manually so it passes the length check in GetStaticAttr
    ASSERT_OK(envVar1.TryAppendStr("N\0ULL_STRING"));
    envVar1.len = 50;
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
}

// Unable to force the following 4 tests to following the correct failure paths due to inability to force fails to TrySetStr or TryPrintInto to fail
// Left in in case anything changes in the future
/*
/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetStaticAttr returns error if there is a problem setting the attribute exec name**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetAttrExecName)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.exeName.buf) = nullptr;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetStaticAttr returns error if there is a problem setting the attribute exec path**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetAttrExecPath)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath = nullptr;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetStaticAttr returns error if there is a problem setting the process ID string**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetProcIdString)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("dummyPath");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_STATE);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetStaticAttr returns error if there is a problem setting the executable version string**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetProcExeVerString)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("dummyPath");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_STATE);
}*/

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if there is a failure due to an empty execPath in attributes**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailEmptyExecPath)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    // Change to a non-matching process env var string to increase code coverage
    ASSERT_OK(envVar1.TryAppendStr("NOTPROCESSID"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");

    // Return an uninitialised processConfig which results in setting an empty execPath later
    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.argvCount, 0U);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if there is an invalid core mask specifed**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetCoreMask)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    // Set to a number of cores unlikely to occur during testing
    pConfig.coreMask = std::numeric_limits<uint32_t>::max();
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_NE(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error if attempting to set an empty qnx_secpol_type_name**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetSecPolTypeName)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    // Force a failure by spoofing a valid length for an empty string
    pConfig.secPolTypeName.len = 1;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.IsEmpty());
}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error when no slashes are present in exeArPath**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailGetLastSlash)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    // Path with no slashes
    pConfig.exeArPath.TrySetNonEmptyStr("dummyPath");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.IsEmpty());

}

// Unable to make snprintf fail
/*
/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetStaticAttr returns error if there is a problem formatting the CWD string**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailFormatCwd)
{
    // non ascii char in CWD string
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt\u4CF3/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.IsEmpty());

}*/

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error when attempting to set empty CWD**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetCwd)
{
    // Empty cwd
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    // No folders before slash in path results in empty parsed CWD
    pConfig.exeArPath.TrySetNonEmptyStr("/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.IsEmpty());

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error on failure to add supplementary groups to attributes**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSuppGroup)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    // Spoof a full vector to cause try_push_back call to fail
    attributes.execInstAttrinfo.credentials.groups.usedElements = exm::utils::MAX_SUPPLEMENTARY_GROUPS;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                Times(0);


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_NE(group[0], pConfig.sgids[0]);


}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error when call to getStartupConfigScheduling fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailGetStartupConfigScheduling)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::ProcessConfig pConfig;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::INSUFFICIENT_RESOURCES));


    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error due to invalid scheduling policy**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetSched)
{
    // Fail line 276 due to invalid scheduling policy
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::IConfigLoaderDriver::Limits limits;
    cfgldr::ProcessConfig pConfig;
    cfgldr::Scheduling scheduling;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));

    // Different values between QNX and linux.  Set to value currentrly invalid for both (10 in this case, see system sched.h header for valid values)
    scheduling.isSetPolicy = true;
    scheduling.policy = 10;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;

    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::OK);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);
    ASSERT_TRUE(attributes.execInstAttrinfo.schedulingParam.sch_configured);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error when call to getStartupConfigLimits fails**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailGetStartupConfigLimits)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::IConfigLoaderDriver::Limits limits;
    utils::ProcessLimit::LimitValue limitValue;
    cfgldr::ProcessConfig pConfig;
    cfgldr::Scheduling scheduling;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    scheduling.isSetPolicy = true;
    scheduling.policy = 1;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;
    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::INVALID_STATE)));

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);
    ASSERT_TRUE(attributes.execInstAttrinfo.schedulingParam.sch_configured);
    ASSERT_EQ(attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPolicy(),
                            scheduling.policy);
    const sched_param* data = attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPriority();

    ASSERT_EQ(data->sched_priority, scheduling.prio);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue), StdReturnType::INVALID_STATE);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error on failure to set heap limit**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetHeapLimit)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::IConfigLoaderDriver::Limits limits;
    utils::ProcessLimit::LimitValue limitValue;
    cfgldr::ProcessConfig pConfig;
    cfgldr::Scheduling scheduling;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    scheduling.isSetPolicy = true;
    scheduling.policy = 1;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;
    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;
    exm::Longint dummyLimit = 5;

    // pre-set a heap limit to force fail
    utils::ProcessLimit plimit_dummy(utils::ProcessLimit::LimitType::HEAP, dummyLimit);
    attributes.execInstAttrinfo.SetProcessLimit(plimit_dummy);

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);
    ASSERT_TRUE(attributes.execInstAttrinfo.schedulingParam.sch_configured);
    ASSERT_EQ(attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPolicy(),
                            scheduling.policy);
    const sched_param* data = attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPriority();

    ASSERT_EQ(data->sched_priority, scheduling.prio);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue));
    ASSERT_EQ(limitValue, dummyLimit);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue), StdReturnType::INVALID_STATE);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error on failure to set memory limit**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetMemoryLimit)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::IConfigLoaderDriver::Limits limits;
    utils::ProcessLimit::LimitValue limitValue;
    cfgldr::ProcessConfig pConfig;
    cfgldr::Scheduling scheduling;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    scheduling.isSetPolicy = true;
    scheduling.policy = 1;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;
    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;
    exm::Longint dummyLimit = 5;

    // pre-set a memory limit to force fail
    utils::ProcessLimit plimit_dummy(utils::ProcessLimit::LimitType::ADDRESSSPACE, dummyLimit);
    attributes.execInstAttrinfo.SetProcessLimit(plimit_dummy);

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);
    ASSERT_TRUE(attributes.execInstAttrinfo.schedulingParam.sch_configured);
    ASSERT_EQ(attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPolicy(),
                            scheduling.policy);
    const sched_param* data = attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPriority();

    ASSERT_EQ(data->sched_priority, scheduling.prio);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue));
    ASSERT_EQ(limitValue, limits.heap);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue));
    ASSERT_EQ(limitValue, dummyLimit);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue), StdReturnType::INVALID_STATE);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue), StdReturnType::INVALID_STATE);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error on failure to set stack limit**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetStackLimit)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::IConfigLoaderDriver::Limits limits;
    utils::ProcessLimit::LimitValue limitValue;
    cfgldr::ProcessConfig pConfig;
    cfgldr::Scheduling scheduling;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    scheduling.isSetPolicy = true;
    scheduling.policy = 1;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;
    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;
    exm::Longint dummyLimit = 5;

    // pre-set a stack limit to force fail
    utils::ProcessLimit plimit_dummy(utils::ProcessLimit::LimitType::STACK, dummyLimit);
    attributes.execInstAttrinfo.SetProcessLimit(plimit_dummy);

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);
    ASSERT_TRUE(attributes.execInstAttrinfo.schedulingParam.sch_configured);
    ASSERT_EQ(attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPolicy(),
                            scheduling.policy);
    const sched_param* data = attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPriority();

    ASSERT_EQ(data->sched_priority, scheduling.prio);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue));
    ASSERT_EQ(limitValue, limits.heap);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue));
    ASSERT_EQ(limitValue, limits.memory);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue));
    ASSERT_EQ(limitValue, dummyLimit);
    ASSERT_EQ(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue), StdReturnType::INVALID_STATE);

}

/// @page ConfigGetter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetAppResolvers returns error on failure to set CPU limit**
///
/// @endverbatim
/// @}
TEST_F(ConfigGetter_UT, GetStaticAttrCheckFailSetCPULimit)
{
    cfgldr::IConfigLoaderDriver::ShortName pname, startupConfig;
    utils::ProcessStaticAttributes attributes;
    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar1;
    cfgldr::IConfigLoaderDriver::Limits limits;
    utils::ProcessLimit::LimitValue limitValue;
    cfgldr::ProcessConfig pConfig;
    cfgldr::Scheduling scheduling;
    ASSERT_OK(envVar1.TryAppendStr("PROCESSIDENTIFIERVar1"));
    ASSERT_OK(envVars.try_push_back(envVar1));
    pname.TrySetNonEmptyStr("dummyApp");
    pConfig.coreMask = 1U;
    pConfig.exeName.TrySetNonEmptyStr("dummyApp");
    pConfig.exeArPath.TrySetNonEmptyStr("opt/subfolder/dummyApp");
    pConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    pConfig.uid = 1;
    pConfig.gid = 1;
    ASSERT_OK(pConfig.sgids.try_push_back(pConfig.gid));
    scheduling.isSetPolicy = true;
    scheduling.policy = 1;
    scheduling.isSetPrio = true;
    scheduling.prio = 1;
    limits.heap = 0;
    limits.memory = 0;
    limits.stack = 0;
    limits.cpu = 0;
    exm::Longint dummyLimit = 5;

    // pre-set a stack limit to force fail
    utils::ProcessLimit plimit_dummy(utils::ProcessLimit::LimitType::CPU, dummyLimit);
    attributes.execInstAttrinfo.SetProcessLimit(plimit_dummy);

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_,::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<1>(pConfig),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(envVars),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_,::testing::_, ::testing::_)).
                WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(scheduling),
                ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_,::testing::_, ::testing::_)).
                WillOnce(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(cfggetter.GetStaticAttr(pname, attributes, startupConfig), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(attributes.execInstAttrinfo.get_cpumask(), pConfig.coreMask);
    ASSERT_TRUE(attributes.execInstAttrinfo.qnx_secpol_type_name.Eq(pConfig.secPolTypeName));
    ASSERT_TRUE(attributes.execCwd.Eq("opt/subfolder"));
    utils::Credentials::Groups& group = attributes.execInstAttrinfo.get_glist();
    ASSERT_EQ(group[0], pConfig.sgids[0]);
    ASSERT_TRUE(attributes.execInstAttrinfo.schedulingParam.sch_configured);
    ASSERT_EQ(attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPolicy(),
                            scheduling.policy);
    const sched_param* data = attributes.execInstAttrinfo.schedulingParam.Get_SchedulingPriority();

    ASSERT_EQ(data->sched_priority, scheduling.prio);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue));
    ASSERT_EQ(limitValue, limits.heap);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue));
    ASSERT_EQ(limitValue, limits.memory);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue));
    ASSERT_EQ(limitValue, limits.stack);
    ASSERT_OK(attributes.execInstAttrinfo.plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue));
    ASSERT_EQ(limitValue, dummyLimit);

}

}
}
