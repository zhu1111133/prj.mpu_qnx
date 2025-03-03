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
/// @file      LDR_APL_CT.cpp
/// @brief     Component test for the InstanceIf.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denisa Tichindelean
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "Mock_ExmFlatCfg.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "cfgldr/ConfigGetter.hpp" // this is a mock
#include "Mock_ITimeout.hpp"
#include "Mock_IExecutor.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IApplicationError.hpp"
#include "Mock_ITimeoutServer.hpp"
#include "Mock_IMutex.hpp"
#include "Mock_IAppInstanceLauncherNotificator.hpp"
#include "Mock_IConfigLoaderDriver.hpp"

#include "SesReporter.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "ldr/Loader.hpp"
#include "apl/ApplicationLauncher.hpp"
#include "mfe/ManifestFrontEnd.hpp"
// clang-format on

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

namespace exm
{
namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter{nullptr};
std::unique_ptr<exm::cfgldr::FlatBufferParser> g_mockFlatBufferParser{nullptr};
} // namespace cfgldr

namespace testing
{

class LDR_APL_CT : public ::testing::Test
{
public:
    LDR_APL_CT() {}

    void SetUp() override
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();
        // ConfigGetter mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockConfigGetter = std::make_unique<exm::cfgldr::ConfigGetter>(mockConfigLoaderDriver);

        // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in real code
        // (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace,
        // include guard, etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks
        // using the g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

        // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

        // real MFE unique_ptr instance
        manifestFrontEnd = std::make_unique<exm::mfe::ManifestFrontEnd>(mockMutex);

        // real APL unique_ptr instance
        appLauncher = std::make_unique<exm::apl::ApplicationLauncher>(
                *manifestFrontEnd, mockExecutor, mockCriticalError, mockAppError, mockTimeoutServer, sesrepObject);
    }

    void TearDown() override
    {
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
        exm::cfgldr::g_mockConfigGetter = nullptr;
        manifestFrontEnd = nullptr;
        appLauncher = nullptr;
    }

    Mock_IApplicationError mockAppError;
    Mock_IAppInstanceLauncherNotificator notificator;
    Mock_IConfigLoaderDriver mockConfigLoaderDriver;
    Mock_ICriticalError mockCriticalError;
    Mock_IExecutor mockExecutor;
    Mock_IMutex mockMutex;
    Mock_ITimeout mockTimeout;
    Mock_ITimeoutServer mockTimeoutServer;
    ses::SesReporter sesrepObject;

    exm::AppInstId appInstId{static_cast<exm::AppInstId>(0)};
    utils::ITimeout* timeout = &mockTimeout;

    std::unique_ptr<exm::apl::ApplicationLauncher> appLauncher;
    std::unique_ptr<exm::mfe::ManifestFrontEnd> manifestFrontEnd;
};

TEST_F(LDR_APL_CT, InstanceIf_Interface_Methods)
{
    // helpful variables
    cfgldr::DependenciesWithShortName dependencies;
    cfgldr::IConfigLoaderDriver::ShortName name;
    FuncGroupId funcGroupId;
    FuncGroupStateId funcGroupStateId;
    exm::ldr::InstanceIf* instance;

    // Register a dummy app instance
    exm::ldr::ILoaderRegistrar& reg = *manifestFrontEnd;
    instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    ASSERT_EQ(instance->init("'dummyAppInst'", "/dummy/path"), 0);
    ASSERT_EQ(reg.registerInstance(instance), 0);

    // Register another dummy app instance as a dependency to the previous one
    exm::ldr::InstanceIf* dependInstance = reg.getNewInstance("'dummyDependency'", "/dummy/path");
    ASSERT_EQ(dependInstance->init("'dummyDependency'", "/dummy/path"), 0);

    // Add the dependency between the previously-created instances
    ASSERT_EQ(instance->add_dependency(dependInstance, exm::ldr::Dependency::Type::RUNNING), 0);

    // needed for reaching ManifestFrontEnd::CheckDependencyError
    name.TryAppendStr("'dummyDependency'");
    utils::Dependency<cfgldr::IConfigLoaderDriver::ShortName> dependency(name, utils::DependencyType::RUNNING);
    dependencies.try_push_back(dependency);

    // needed in FuncGroupDefinition::CheckDependencyError
    ASSERT_EQ(manifestFrontEnd->SetAppCurrentState(appInstId, FuncGroupStateId::FIRST_VALID_ID), StdReturnType::OK);

    // needed in FuncGroupData::CheckDependencyError
    funcGroupId = manifestFrontEnd->FuncGroup_GetOrCreate("MachineFG");
    ASSERT_NE(funcGroupId, FuncGroupId::INVALID);
    funcGroupStateId = manifestFrontEnd->FuncGroupState_GetOrCreate("Startup", funcGroupId);
    ASSERT_NE(funcGroupStateId, FuncGroupStateId::INVALID);
    ASSERT_EQ(manifestFrontEnd->AddFuncGroupState(instance, funcGroupId, funcGroupStateId), 0);
    ASSERT_EQ(manifestFrontEnd->AddFuncGroupState(dependInstance, funcGroupId, funcGroupStateId), 0);

    // needed in FuncGroupStateDefinition::CheckDependencyError
    ASSERT_EQ(instance->AddToFunctionGroupState(funcGroupId, funcGroupStateId), 0);
    ASSERT_EQ(dependInstance->AddToFunctionGroupState(funcGroupId, funcGroupStateId), 0);

    // from ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> ApplicationInstance::initiateStartOperation ->
    // ApplicationInstance::initiateStartInternal -> ApplicationInstance::accessAppConfig -> (1)/(2)/(3)
    // (1)  ManifestFrontEnd::GetAppInfo
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetAppInfoMock(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // (2) ManifestFrontEnd::GetAppDependencies
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetAppDependenciesMock(_, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(dependencies), Return(StdReturnType::OK)));

    // (3) ManifestFrontEnd::GetAppResolvers
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetAppResolversMock(_, _, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // StartAppInst related to APL contains an ApplicationInstance which would call Initialize method from Timeout
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(timeout), Return(StdReturnType::OK)));

    // ApplicationLauncher::StartAppInst will trigger all the methods to be tested
    // (init, IsAssignedMoreThanOneFg, get_dependency_cnt, get_dependency)
    ASSERT_EQ(StdReturnType::OK, appLauncher->StartAppInst(appInstId, &notificator));
}

} // namespace testing
} // namespace exm