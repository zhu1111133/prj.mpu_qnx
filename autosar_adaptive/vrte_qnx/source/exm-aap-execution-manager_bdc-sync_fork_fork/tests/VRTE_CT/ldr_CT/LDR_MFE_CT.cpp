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
/// @file      LDR_MFE_CT.cpp
/// @brief     Component test for the IAppInstanceFuncGroupRegistration.hpp,
///            LoaderDependency.hpp, EnvVars.hpp, and StateMachine.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mocks/Mock_ExmFlatCfg.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "utils/StdReturnType.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/Mutex.hpp"
#include "Mock_IConfigLoaderDriver.hpp"

#include "mfe/FuncGroupData.hpp"

#define private public
#define protected public
#include "ldr/Instance.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#undef private
#undef protected

// clang-format on

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

namespace exm
{

namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter{nullptr};
std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;
} // namespace cfgldr

namespace testing
{
class LDR_MFE_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        // Create func group for add/remove application to state
        funcGroupId = fgData.FuncGroup_GetOrCreate("FuncGroup");
        ASSERT_EQ(FuncGroupId::FIRST_VALID_ID, funcGroupId);
        // Create func group state for add/remove application to state
        funcGroupStateId = fgData.FuncGroupState_GetOrCreate("State", funcGroupId);
        ASSERT_EQ(FuncGroupStateId::FIRST_VALID_ID, funcGroupStateId);
        // Set up instance for valid Register/Unregister/AllClearregisterFgStates call
        instance.AddToFunctionGroupState(funcGroupId, funcGroupStateId);
        instance.set_dbid(1);
    }

    void TearDown() override {}

    mfe::FuncGroupData fgData; ///< Component under test.
    ldr::Instance instance;    //!< Component calls component under test
    mfe::Database database;    //!< Component containing component under test
    FuncGroupId funcGroupId;
    FuncGroupStateId funcGroupStateId;
};

TEST_F(LDR_MFE_CT, AddApplicationToStateFail)
{
    instance.set_dbid(-1);
    EXPECT_EQ(-1, instance.RegisterFgStates(&fgData));
}

TEST_F(LDR_MFE_CT, AddApplicationToStateSuccess)
{
    EXPECT_EQ(0, instance.RegisterFgStates(&fgData));
}

TEST_F(LDR_MFE_CT, RemoveApplicationFromStateFail)
{
    EXPECT_EQ(-1, instance.UnregisterFgStates(&fgData));
}

TEST_F(LDR_MFE_CT, RemoveApplicationFromStateSuccess)
{
    EXPECT_EQ(0, instance.RegisterFgStates(&fgData));
    EXPECT_EQ(0, instance.UnregisterFgStates(&fgData));
}

TEST_F(LDR_MFE_CT, AllRemoveApplicationFromStateFail)
{
    EXPECT_EQ(-1, instance.AllClearregisterFgStates(fgData));
}

TEST_F(LDR_MFE_CT, AllRemoveApplicationFromStateSuccess)
{
    EXPECT_EQ(0, instance.RegisterFgStates(&fgData));
    EXPECT_EQ(0, instance.AllClearregisterFgStates(fgData));
}

TEST_F(LDR_MFE_CT, LoaderDependency_init)
{
    // Register an app instance
    ldr::Instance instance;
    instance.set_dbid(ldr::INVALID_ID + 10);
    EXPECT_EQ(instance.get_dbid(), 9);

    // Register another app instance, which will be dependency of the previous instance
    ldr::Instance dependency;
    dependency.set_dbid(ldr::INVALID_ID + 20);
    EXPECT_EQ(dependency.get_dbid(), 19);

    // Add dependency to instance
    // Instance::add_dependency -> Dependency::init
    EXPECT_EQ(0, instance.add_dependency(&dependency, ldr::Dependency::Type::RUNNING));

    // Check the dependency was initialized
    EXPECT_TRUE(instance.does_dependency_exist(&dependency));
}

TEST_F(LDR_MFE_CT, LoaderDependency_get_id_get_type)
{
    // mock used to create g_mockConfigGetter
    Mock_IConfigLoaderDriver mockConfigLoaderDriver;

    // FlatBufferParser mock pointer for redirecting real method calls to mocks
    cfgldr::g_mockFlatBufferParser = std::make_unique<cfgldr::FlatBufferParser>();
    exm::cfgldr::g_mockConfigGetter = std::make_unique<exm::cfgldr::ConfigGetter>(mockConfigLoaderDriver);

    // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in real code
    // (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace,
    // include guard, etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks
    // using the g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
    EXPECT_CALL(*cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

    // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
    EXPECT_CALL(*cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(*cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));
    utils::Mutex lock;
    std::unique_ptr<mfe::ManifestFrontEnd> mfe = std::make_unique<mfe::ManifestFrontEnd>(lock);

    // Register a dummy app instance
    exm::ldr::InstanceIf* instance = mfe->getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");

    // Register another dummy app instance as a dependency to the previous one
    exm::ldr::InstanceIf* dependency = mfe->getNewInstance("'dummyDependency'", "/dummy/path");
    dependency->init("'dummyDependency'", "/dummy/path");

    // Add the dependency between the previously-created instances
    instance->add_dependency(dependency, exm::ldr::Dependency::Type::RUNNING);

    DependenciesWithAppId dependencies;
    // dependency returned by GetAppDependenciesMock
    cfgldr::DependenciesWithShortName appDependencies;
    cfgldr::IConfigLoaderDriver::ShortName name;
    name.TryAppendStr("'dummyDependency'");
    utils::Dependency<cfgldr::IConfigLoaderDriver::ShortName> appDependency(name, utils::DependencyType::RUNNING);
    appDependencies.try_push_back(appDependency);

    // ManifestFrontEnd::GetAppDependencies -> ConfigGetter::GetAppDependencies
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetAppDependenciesMock(_, _, _))
            .WillOnce(DoAll(SetArgReferee<1>(appDependencies), Return(StdReturnType::OK)));

    // ManifestFrontEnd::GetAppDependencies -> Dependency::get_id
    // ManifestFrontEnd::GetAppDependencies -> Dependency::get_type
    EXPECT_EQ(mfe->GetAppDependencies(AppInstId::FIRST_VALID_ID, dependencies), StdReturnType::OK);

    // Verify the id and dependency type set in the ManifestFrontEnd::GetAppDependencies
    EXPECT_EQ(dependencies.data()->app, static_cast<AppInstId>(1));
    EXPECT_EQ(dependencies.data()->type, utils::DependencyType::RUNNING);

    // clean-up
    cfgldr::g_mockFlatBufferParser = nullptr;
    exm::cfgldr::g_mockConfigGetter = nullptr;
}

TEST_F(LDR_MFE_CT, GetState_ErrorNoState)
{
    ldr::id_t instance_id = 0;
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, database.instance_init(instance_id, &fgData));
}

TEST_F(LDR_MFE_CT, GetState_SuccessStateInstalling)
{
    ldr::id_t instance_id = database.instance_alloc();
    ASSERT_EQ(StdReturnType::OK, database.instance_init(instance_id, &fgData));
}

TEST_F(LDR_MFE_CT, SetState)
{
    ldr::id_t instance_id = database.instance_alloc();
    ASSERT_EQ(StdReturnType::OK, database.instance_init(instance_id, &fgData));
    ASSERT_EQ(StdReturnType::OK, database.instance_remove(instance_id, &fgData));
}

TEST_F(LDR_MFE_CT, SetErrorState)
{
    ldr::StateMachine objUnderTest;
    ldr::ErrorCodeInstance code_expected = ldr::ErrorCodeInstance::ERROR_APP_NOT_AVAILABLE;

    ASSERT_EQ(objUnderTest.set_error_state(code_expected), 0);
    ASSERT_EQ(objUnderTest.get_error_code(), code_expected);
}

TEST_F(LDR_MFE_CT, GetErrorState)
{
    ldr::StateMachine objUnderTest;

    ldr::ErrorCodeInstance code_expected = ldr::ErrorCodeInstance::ERROR_NONE;
    ASSERT_EQ(objUnderTest.get_error_code(), code_expected);
}

} // namespace testing
} // namespace exm