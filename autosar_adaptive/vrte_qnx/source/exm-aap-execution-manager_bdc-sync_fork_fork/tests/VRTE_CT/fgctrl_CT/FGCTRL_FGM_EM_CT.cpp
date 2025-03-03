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
/// @file      FGCTRL_FGM_EM_CT.cpp
/// @brief     Component test for the FuncGroupController.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denisa Tichindelean
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Mock_ITimeoutServer.hpp"
#include "Mock_ITimeout.hpp"
#include "Mock_ExmFlatCfg.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock

#define private public
#define protected public
#include "ara/core/initialization.h"
#ifdef __UCM_TRIGGER__
#include "em/UcmTriggerReceiver.hpp"
#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#include "utils/StdReturnType.hpp"
#endif
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"

#include "em/ExecutionManagerFull.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace exm
{

namespace cfgldr
{
std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;
} // namespace cfgldr

namespace testing
{

class FGCTRL_FGM_EM_CT : public ::testing::Test
{
public:
    FGCTRL_FGM_EM_CT()
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();

        // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in real code
        // (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace,
        // include guard, etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks
        // using the g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

        // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

        executionManagerFull = std::make_unique<exm::em::ExecutionManagerFull>(mockTimeoutServer);
    }

    ~FGCTRL_FGM_EM_CT()
    {
        executionManagerFull = nullptr;
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
    }

    void SetUp() override {}

    void TearDown() override {}

    static void SetUpTestSuite()
    {
        const std::size_t kMemoryPoolCapacity{static_cast<std::size_t>(10U * 1024U * 1024U)}; // 10 mb size
        exm::utils::DaemonMemoryPool::get().initialize(kMemoryPoolCapacity);
        auto rt = ara::core::Initialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        }
    }

    static void TearDownTestSuite()
    {
        exm::utils::DaemonMemoryPool::get().deinitialize();
        auto rt = ara::core::Deinitialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        }
    }

    // mocks
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_ITimeout mockTimeout;

    // real component
    std::unique_ptr<exm::em::ExecutionManagerFull> executionManagerFull;
};

TEST_F(FGCTRL_FGM_EM_CT, FuncGroupController_Interface_Methods)
{
    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // So the timeout is set to 1 via ExecutionManagerFull::ParseArguments
    exm::Integer _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-t";
    char arg2[] = "1";
    char* _argv[] = {arg0, arg1, arg2};
    ASSERT_EQ(executionManagerFull->ParseArguments(_argc, _argv), StdReturnType::OK);

    // ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices ->
    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(&mockTimeout), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).WillOnce(Return(StdReturnType::OK));

    // MachineFG data are set, because they are required from
    // ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices ->
    // StartupStateStarter::StartTransition
    ASSERT_EQ(executionManagerFull->mfeObject.fgData.InitMachineFGData(), StdReturnType::OK);
    FuncGroupId fgId = executionManagerFull->mfeObject.fgData.FuncGroup_GetOrCreate("/MachineFG");
    ASSERT_NE(fgId, FuncGroupId::INVALID);
    FuncGroupStateId fgsId = executionManagerFull->mfeObject.fgData.FuncGroupState_GetOrCreate("/Startup", fgId);
    ASSERT_NE(fgsId, FuncGroupStateId::INVALID);

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure -> ConfigLoader::Configure ->
    // FlatCfgUtils::isOperational -> FlatCfgUtils::assertion
    // Also called before any operation involving FlatBufferParser (therefore WillRepeatedly Return OK)
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillRepeatedly(Return(StdReturnType::OK));

    // ExecutionManagerFull::StartEMUserMode -> Loader Ctor -> ConfigLoader Ctor -> FlatCfgUtils::LoadConfiguration
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

    // ExecutionManagerFull::StartEMUserMode -> Loader Ctor -> ConfigLoader Ctor -> FlatCfgUtils::LoadConfiguration ->
    // FlatCfgUtils::getGlobalEnvVars
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

    // Create MachineFG AutosarArPath and append it to a vector of AutosarArPath
    // which will be set below by the getModeGroupARPathsMock EXPECT_CALL of the mocked FlatBufferParser;
    // This is required by ExecutionManagerFull::StartEMUserMode ->
    // ExecutionManagerFull::StartServices -> StartupStateStarter::StartTransition
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath machineFg;
    machineFg.TrySetNonEmptyStr("/MachineFG");
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    arPathFGs.try_push_back(machineFg);

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure -> ConfigLoader::Configure ->
    // ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getModeGroupARPathsMock(_))
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // Create ModeGroup pointer pointing to an EXMFlatBuffer::ModeGroup (which is a mocked type)
    // This is required so that the ModeGroup pointer can be returned by getModeGroupNodeMock EXPECT_CALL below
    EXMFlatBuffer::ModeGroup modeGroup;
    EXMFlatBuffer::ModeGroup* modeGroupPtr{&modeGroup};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure -> ConfigLoader::Configure ->
    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // FlatCfgUtils::getModeDeclarationsOfModeGroup
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getModeGroupNodeMock(_)).WillRepeatedly(Return(modeGroupPtr));

    // Create a MockModeGroup object so that the static pointer s_mockModeGroup_p can point to it
    // s_mockModeGroup_p is used to redirect any real method calls related to the
    // ModeGroup created above to MOCK_METHODs
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;

    // The following sequence of statements creates a pointer to an EXMFlatBuffer::FlatBufferVector
    // of EXMFlatBuffer::ModeDeclaration* with only one element (all are mocked types);
    // This is required by ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups ->
    // ConfigLoader::ConfigureFuncGroup -> FlatCfgUtils::getModeDeclarationsOfModeGroup;
    // The pointer needs to be valid so that certain nullptr checks succeed, and the vector
    // being pointed to needs to have at least one element so the ArPath of the ModeDeclaration element can be set;
    // The ArPath which is set will be required later by ExecutionManagerFull::StartEMUserMode ->
    // ExecutionManagerFull::StartServices -> StartupStateStarter::StartTransition
    EXMFlatBuffer::ModeDeclaration modeDeclaration;
    EXMFlatBuffer::ModeDeclaration* modeDeclarationPtr{&modeDeclaration};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> modeDeclarationVector;
    modeDeclarationVector.push_back(modeDeclarationPtr);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*>* modeDeclarationVectorPtr{&modeDeclarationVector};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups ->
    // ConfigLoader::ConfigureFuncGroup -> FlatCfgUtils::getModeDeclarationsOfModeGroup
    // (this is called multiple times within FlatCfgUtils::getModeDeclarationsOfModeGroup -> WillRepeatedly)
    EXPECT_CALL(*EXMFlatBuffer::s_mockModeGroup_p, modeDeclaration()).WillRepeatedly(Return(modeDeclarationVectorPtr));

    // Create a MockModeDeclaration object so that the static pointer s_mockModeDeclaration_p can point to it
    // s_mockModeDeclaration_p is used to redirect any real method calls related to the
    // ModeDeclaration element created above to MOCK_METHODs
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;

    // Create the ArPath mentioned previously (type is ara::core::String since
    // the MOCK_METHOD autosarArPath() returns a pointer to an ara::core::String)
    ara::core::String arPath{"/Startup"};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups ->
    // ConfigLoader::ConfigureFuncGroup -> FlatCfgUtils::getModeDeclarationsOfModeGroup
    // (this is called multiple times within FlatCfgUtils::getModeDeclarationsOfModeGroup -> WillRepeatedly)
    EXPECT_CALL(*EXMFlatBuffer::s_mockModeDeclaration_p, autosarArPath()).WillRepeatedly(Return(&arPath));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessShortNamesMock(_)).WillOnce(Return(StdReturnType::OK));

    // ________________________method to be tested________________________
    // ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices
    // -> ExecutionManagerFull::StartFgctrl -> FuncGroupController::StartWaitingForRequests
    ASSERT_EQ(executionManagerFull->StartEMUserMode(), StdReturnType::OK);

    // ________________________method to be tested________________________
    // ExecutionManagerFull::CancelEMUserMode -> FuncGroupController::Cancel
    ASSERT_EQ(executionManagerFull->CancelEMUserMode(), StdReturnType::OK);

    // ________________________method to be tested________________________
    // ExecutionManagerFull::JoinEMUserMode -> FuncGroupController::Join
    ASSERT_EQ(executionManagerFull->JoinEMUserMode(), StdReturnType::OK);
}

} // namespace testing
} // namespace exm