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
/// @file      MFE_FGA_CT.cpp
/// @brief     Component test for the IFuncGroupStaticDataAccessor.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>


#include "ldr/Instance.hpp"
#include "utils/FuncGroupId.hpp"

// real components interacting with IFuncGroupStaticDataAccessor
#include "fgm/AppInstanceController.hpp"
#define private public
#define protected public
#include "fgm/FuncGroup.hpp"
#undef protected
#undef private
#include "fgm/FuncGroupContainer.hpp"
#include "fgm/FuncGroupManager.hpp"
#include "mfe/FuncGroupData.hpp"
#include "fga/FuncGroupName.hpp"
#include "utils/AppInstStatus.hpp"
#include "utils/AppInstId.hpp"

// real implementation of IFuncGroupStaticDataAccessor
#include "mfe/ManifestFrontEnd.hpp"

// mocked objects
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "Mock_ICriticalError.hpp"
#include "Mock_IMutex.hpp"
#include "Mock_IAppInstanceWorker.hpp"
#include "Mock_IFuncGroupNotificator.hpp"
#include "Mock_InstanceIf.hpp"
#include "Mock_ExmFlatCfg.hpp"

// there's no mock of this
#include "fgm/FuncGroupSocket.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/PrimaryConfig.hpp"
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
std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;
} // namespace cfgldr

namespace testing
{

class MFE_FGA_CT : public ::testing::Test
{
public:
    MFE_FGA_CT()
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();

        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillRepeatedly(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, loadConfigurationMock(_)).WillRepeatedly(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillRepeatedly(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillRepeatedly(Return(nullptr));

        // real MFE unique_ptr instance (created as unique_ptr to be able to EXPECT_CALL before its creation)
        manifestFrontEnd = std::make_unique<exm::mfe::ManifestFrontEnd>(mockMutex);
        funcGroupContainer = std::make_unique<exm::fgm::FuncGroupContainer>(*appInstanceController, *manifestFrontEnd, mockCriticalError);
        appInstanceController = std::make_unique<exm::fgm::AppInstanceController>(mockAppInstanceWorker, *manifestFrontEnd, *funcGroupContainer, mockCriticalError);

        fgId = manifestFrontEnd->FuncGroup_GetOrCreate("MockFuncGroupName");
        fgsId = manifestFrontEnd->FuncGroupState_GetOrCreate("MockFuncGroupState", fgId);
        manifestFrontEnd->AddFuncGroupState(mockInstance, fgId, fgsId);
    }

    void SetUp() override {}

    void TearDown() override {}

    ~MFE_FGA_CT()
    {
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
        manifestFrontEnd = nullptr;
    }

    Mock_ICriticalError mockCriticalError;
    Mock_IMutex mockMutex;
    Mock_IAppInstanceWorker mockAppInstanceWorker;
    Mock_InstanceIf* mockInstance;

    std::unique_ptr<exm::mfe::ManifestFrontEnd> manifestFrontEnd;//implements fga::IFuncGroupStaticDataAccessor

    std::unique_ptr<exm::fgm::FuncGroupContainer> funcGroupContainer;
    std::unique_ptr<exm::fgm::AppInstanceController> appInstanceController;
    exm::fgm::FuncGroup funcGroup;
    exm::FuncGroupId fgId;
    FuncGroupStateId fgsId;
};

TEST_F(MFE_FGA_CT, GetListOfAppInstanceIDsSuccess)
{
    fgm::FuncGroupSocket funcGroupSocket;
    exm::FuncGroupId expectedFGId = static_cast<exm::FuncGroupId>(static_cast<int32_t>(FuncGroupId::FIRST_VALID_ID) + 1);

    // FuncGroup.Init -> ManifestFrontEndPlatform.GetListOfAppInstanceIDs
    // First FuncGroup created will have the first valid id
    EXPECT_EQ(funcGroup.Init(
            FuncGroupId::FIRST_VALID_ID,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );
    EXPECT_EQ(funcGroup.GetFuncGroupId(), FuncGroupId::FIRST_VALID_ID);

    // FuncGroups ids are created incrementally
    exm::FuncGroupId funcGroupTwo = manifestFrontEnd->FuncGroup_GetOrCreate("MockAnotherFuncGroupName");
    exm::fgm::FuncGroup funcGroup2;
    EXPECT_EQ(funcGroupTwo, expectedFGId);
    EXPECT_EQ(funcGroup2.Init(
            funcGroupTwo,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );
    manifestFrontEnd->FuncGroup_Remove("MockAnotherFuncGroupName");
    
    // FuncGroup.SetState -> FuncGroup.InitiateStateTransitionTo -> FuncGroup.BuildAppInstIdActions -> ManifestFrontEndPlatform.GetListOfAppInstanceIDs
    Mock_IFuncGroupNotificator funcGroupNotificator;
    EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(_, _));
    EXPECT_EQ(funcGroup.SetState(
            FuncGroupStateId::FIRST_VALID_ID,
            funcGroupNotificator
        ), StdReturnType::OK
    );
}

TEST_F(MFE_FGA_CT, GetListOfAppInstanceIDsFailure)
{
    fgm::FuncGroupSocket funcGroupSocket;
    exm::FuncGroupId fakeFGId = static_cast<exm::FuncGroupId>(13);
    // Func Group 13 hasn't been created
    EXPECT_EQ(funcGroup.Init(
            fakeFGId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::INVALID_ARGUMENTS
    );
}

TEST_F(MFE_FGA_CT, GetListOfFuncGroupIdsByAppIdSuccess)
{
    apl::IProcess::AppTermState termState = apl::IProcess::AppTermState::TERM_FAILURE;
    fgm::FuncGroupSocket funcGroupSocket;

    EXPECT_EQ(funcGroup.Init(
            FuncGroupId::FIRST_VALID_ID,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );

    // AppInstanceController.AppStateChanges -> ManifestFrontEndPlatform.GetListOfFuncGroupIdsByAppId
    appInstanceController->AppInstStatusChanged(AppInstId::FIRST_VALID_ID, AppInstStatus::CANCELLED, termState);
    // test is checked by verifying log, this is the initialized func group that we expect to be found by GetListOfFuncGroupIdsByAppId:
    //[DEBUG] - FGM::AppInstanceController::AppInstStatusChanged() - Notifying 1 groups
}

TEST_F(MFE_FGA_CT, GetListOfFuncGroupIdsByAppIdFailure)
{
    apl::IProcess::AppTermState termState = apl::IProcess::AppTermState::TERM_FAILURE;
    fgm::FuncGroupSocket funcGroupSocket;
    manifestFrontEnd->FuncGroup_Remove("MockFuncGroupName");
    // AppInstanceController.AppStateChanges -> ManifestFrontEndPlatform.GetListOfFuncGroupIdsByAppId
    appInstanceController->AppInstStatusChanged(static_cast<AppInstId>(-13), AppInstStatus::ERROR, termState);
    // test is checked by verifying log, this is the initialized func group that we expect to be found by GetListOfFuncGroupIdsByAppId:
    // [WARN]  - FGM::AppInstanceController::AppInstStatusChanged - no related function group found
}

TEST_F(MFE_FGA_CT, GetFuncGroupStateFailure)
{
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );

    fga::FuncGroupStateArPath name;
    utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME> expectedStateName;
    expectedStateName.TrySetNonEmptyStr("MockFuncGroupState");

    // this func group data obj doesn't have the initialized mock func group state in it
    std::unique_ptr<mfe::FuncGroupData> funcGroupData = std::make_unique<mfe::FuncGroupData>();
    EXPECT_EQ(funcGroupData->GetFuncGroupState(
            fgId,
            fgsId,
            name
        ), StdReturnType::INVALID_ARGUMENTS
    );
    EXPECT_FALSE(name.Eq(expectedStateName));
}

TEST_F(MFE_FGA_CT, GetFuncGroupStateSuccess)
{
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );

    fga::FuncGroupStateArPath name;
    utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME> expectedStateName;
    expectedStateName.TrySetNonEmptyStr("MockFuncGroupState");

    EXPECT_EQ(manifestFrontEnd->GetFuncGroupState(
            fgId,
            fgsId,
            name
        ), StdReturnType::OK
    );
    EXPECT_TRUE(name.Eq(expectedStateName));
}

TEST_F(MFE_FGA_CT, SetAppCurrentStateSuccess)
{
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );

    EXPECT_EQ(manifestFrontEnd->SetAppCurrentState(
            exm::AppInstId::FIRST_VALID_ID,
            fgsId
        ), StdReturnType::OK
    );
}

TEST_F(MFE_FGA_CT, SetAppCurrentStateFailure)
{
    fgm::FuncGroupSocket funcGroupSocket;

    EXPECT_EQ(manifestFrontEnd->SetAppCurrentState(
            exm::AppInstId::INVALID,
            fgsId
        ), StdReturnType::GENERAL_ERROR
    );
}

TEST_F(MFE_FGA_CT, GetAppCurrentStartupConfigurationNameSuccess)
{
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );
    cfgldr::IConfigLoaderDriver::ShortName currentStartupConfigName;

    EXPECT_EQ(manifestFrontEnd->GetAppCurrentStartupConfigurationName(
            exm::AppInstId::FIRST_VALID_ID,
            currentStartupConfigName
        ), StdReturnType::OK
    );
}

TEST_F(MFE_FGA_CT, GetAppCurrentStartupConfigurationNameFailure)
{
    fgm::FuncGroupSocket funcGroupSocket;
    cfgldr::IConfigLoaderDriver::ShortName currentStartupConfigName;

    EXPECT_EQ(manifestFrontEnd->GetAppCurrentStartupConfigurationName(
            exm::AppInstId::INVALID,
            currentStartupConfigName
        ), StdReturnType::INVALID_ARGUMENTS
    );
}

TEST_F(MFE_FGA_CT, GetStartupConfigurationNameFromStateSuccess)
{
    // setup
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );
    FuncGroupStateId stateId;
    stateId = static_cast<exm::FuncGroupStateId>(0);
    bool found = false;
    FuncGroupStateId actual_fgsId;
    cfgldr::IConfigLoaderDriver::ShortName configName;
    configName.TrySetNonEmptyStr("cfgName");

    ldr::InstanceIf* instance = manifestFrontEnd->getNewInstance("MockInstanceName", "MockInstancePath");
    ldr::Instance* instanceWritable = static_cast<ldr::Instance*>(instance);
    
    cfgldr::IConfigLoaderDriver::PStartupConfiguration configuration;
    configuration.configurationName.TrySetNonEmptyStr("cfgName");
    configuration.statesId.try_push_back(stateId);
    instanceWritable->AddStartupConfiguration(configuration);
    instanceWritable->SetCurrentStartupConfiguration(configName);
    manifestFrontEnd->AddFuncGroupState(instance, fgId, fgsId);

    // FuncGroup.IsStartupConfigSameForState -> ManifestFrontEnd.GetStartupConfigurationNameFromState
    // FuncGroup.IsStartupConfigSameForState -> ManifestFrontEnd.GetAppCurrentStartupConfigurationName
    EXPECT_EQ(funcGroup.IsStartupConfigSameForState(
            static_cast<exm::AppInstId>(instanceWritable->get_dbid()),
            actual_fgsId,
            found
        ), StdReturnType::OK
    );
    EXPECT_FALSE(found);
    EXPECT_EQ(actual_fgsId, FuncGroupStateId::OFF);
}

TEST_F(MFE_FGA_CT, GetStartupConfigurationNameFromStateFailure)
{
    FuncGroupStateId stateId;
    cfgldr::IConfigLoaderDriver::ShortName configurationName;

    EXPECT_EQ(manifestFrontEnd->GetStartupConfigurationNameFromState(
            exm::AppInstId::INVALID,
            stateId,
            configurationName
        ), StdReturnType::INVALID_ARGUMENTS
    );
}

TEST_F(MFE_FGA_CT, SetAppCurrentStartupConfigurationNameFromStateIdSuccess)
{
    // setup
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );
    FuncGroupStateId stateId;
    stateId = static_cast<exm::FuncGroupStateId>(1);

    ldr::InstanceIf* instance = manifestFrontEnd->getNewInstance("MockInstanceName", "MockInstancePath");
    ldr::Instance* instanceWritable = static_cast<ldr::Instance*>(instance);
    
    cfgldr::IConfigLoaderDriver::PStartupConfiguration configuration;
    configuration.configurationName.TrySetNonEmptyStr("cfgName");
    configuration.statesId.try_push_back(stateId);
    instanceWritable->AddStartupConfiguration(configuration);
    
    cfgldr::IConfigLoaderDriver::ShortName actualConfigurationName;
    EXPECT_EQ(manifestFrontEnd->SetAppCurrentStartupConfigurationNameFromStateId(
            static_cast<exm::AppInstId>(instanceWritable->get_dbid()),
            stateId
        ), StdReturnType::OK
    );
}

TEST_F(MFE_FGA_CT, SetAppCurrentStartupConfigurationNameFromStateIdFailure)
{
    FuncGroupStateId stateId = static_cast<exm::FuncGroupStateId>(1);
    EXPECT_EQ(manifestFrontEnd->SetAppCurrentStartupConfigurationNameFromStateId(
            exm::AppInstId::INVALID,
            stateId
        ), StdReturnType::INVALID_ARGUMENTS
    );
}

TEST_F(MFE_FGA_CT, GetNumberOfRestartAttemptsSuccess)
{
    uint32_t actualNumberOfRestartAttempts = 3; //this is what the func state has
    uint32_t expectedNumberOfRestartAttempts = 4; //this is what we expect
    // setup
    fgm::FuncGroupSocket funcGroupSocket;
    EXPECT_EQ(funcGroup.Init(
            fgId,
            &(*appInstanceController),
            &(*manifestFrontEnd),
            &mockCriticalError,
            funcGroupSocket
        ), StdReturnType::OK
    );

    FuncGroupStateId stateId;
    stateId = static_cast<exm::FuncGroupStateId>(1);

    ldr::InstanceIf* instance = manifestFrontEnd->getNewInstance("MockInstanceName", "MockInstancePath");
    ldr::Instance* instanceWritable = static_cast<ldr::Instance*>(instance);

    cfgldr::IConfigLoaderDriver::PStartupConfiguration configuration;
    configuration.configurationName.TrySetNonEmptyStr("cfgName");
    configuration.statesId.try_push_back(stateId);
    instanceWritable->SetNumberOfRestartAttempts(actualNumberOfRestartAttempts);
    manifestFrontEnd->AddFuncGroupState(instance, fgId, fgsId);

    // FuncGroup.FillRestartDetailsForApps -> ManifestFrontEnd.GetNumberOfRestartAttempts
    EXPECT_EQ(funcGroup.FillRestartDetailsForApps(fgsId), StdReturnType::OK);
    EXPECT_EQ(funcGroup.appInstRestartDetails[static_cast<uint32_t>(0)].restartsLeft, expectedNumberOfRestartAttempts);
}

TEST_F(MFE_FGA_CT, GetNumberOfRestartAttemptsFailure)
{
    uint32_t actualNumberOfRestartAttempts = 5; //this is going to be overwritten
    uint32_t expectedNumberOfRestartAttempts = 3; //this is not what's retrieved

    cfgldr::IConfigLoaderDriver::ShortName fgStateName;
    fgStateName.TrySetNonEmptyStr("MockFuncGroupState2");

    ldr::InstanceIf* instance = manifestFrontEnd->getNewInstance("MockInstanceName", "MockInstancePath");
    ldr::Instance* instanceWritable = static_cast<ldr::Instance*>(instance);
    instanceWritable->SetNumberOfRestartAttempts(expectedNumberOfRestartAttempts);

    EXPECT_EQ(manifestFrontEnd->GetNumberOfRestartAttempts(
            exm::AppInstId::INVALID,
            actualNumberOfRestartAttempts
        ), StdReturnType::INVALID_ARGUMENTS
    );
    EXPECT_NE(actualNumberOfRestartAttempts, expectedNumberOfRestartAttempts);
}

} // namespace testing
} // namespace exm
