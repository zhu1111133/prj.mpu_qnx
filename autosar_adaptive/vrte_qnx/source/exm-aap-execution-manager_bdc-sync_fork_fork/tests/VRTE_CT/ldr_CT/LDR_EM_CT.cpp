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
/// @file      LDR_EM_CT.cpp
/// @brief     Component test for the ILoaderControl.hpp and InstanceIf.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Mock_ITimeoutServer.hpp"
#include "Mock_ITimeout.hpp"
#include "Mock_ExmFlatCfg.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock

#include "ara/core/initialization.h"
#ifdef __UCM_TRIGGER__
#include "em/UcmTriggerReceiver.hpp"
#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#endif
#include "utils/StdReturnType.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "ldr/Loader.hpp"

#define private public
#define protected public
#include "em/ExecutionManagerFull.hpp"
#undef private
#undef protected
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Expectation;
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

class LDR_EM_CT : public ::testing::Test
{
public:
    LDR_EM_CT()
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

    ~LDR_EM_CT()
    {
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

TEST_F(LDR_EM_CT, get_em_sched_getISecurityPolicy)
{
    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // So the timeout is set to 1 via ExecutionManagerFull::ParseArguments
    exm::Integer _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-t";
    char arg2[] = "1";
    char* _argv[] = {arg0, arg1, arg2};
    ASSERT_EQ(executionManagerFull->ParseArguments(_argc, _argv), StdReturnType::OK);

    // ExecutionManagerBase::start
    EXPECT_CALL(mockTimeoutServer, Start(_, _)).WillOnce(Return(StdReturnType::OK));

    // ExecutionManagerBase::cancel
    EXPECT_CALL(mockTimeoutServer, cancel()).WillOnce(Return(StdReturnType::OK));

    // ExecutionManagerBase::join
    EXPECT_CALL(mockTimeoutServer, Join()).WillOnce(Return(StdReturnType::OK));

    // ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices ->
    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(&mockTimeout), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).WillOnce(Return(StdReturnType::OK));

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

    // exm::ldr::getLoaderControl() implementation is found in the linked shared lib EXM::DUMMY_CONFIG
    ASSERT_EQ(executionManagerFull->start(exm::ldr::getLoaderControl()), StdReturnType::OK);
    ASSERT_NO_THROW(executionManagerFull->cancel());
    ASSERT_NO_THROW(executionManagerFull->join());
}

TEST_F(LDR_EM_CT, InstanceIf_RemoveFromFunctionGroupState)
{
    // Create the ILoaderRegistrar reference object
    exm::ldr::ILoaderRegistrar& reg = executionManagerFull->mfeObject;

    // Register a dummy app instance
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    ASSERT_EQ(instance->init("'dummyAppInst'", "/dummy/path"), 0);

    // Initialize MachineFG and create the FuncGroup (MachineFG) and FuncGroupStates
    // (2 states: Startup (so that test sequence finishes successfully) and ToBeRemoved)
    ASSERT_EQ(executionManagerFull->mfeObject.InitMachineFG(), StdReturnType::OK);
    FuncGroupId funcGroupId = executionManagerFull->mfeObject.FuncGroup_GetOrCreate("/MachineFG");
    ASSERT_NE(funcGroupId, FuncGroupId::INVALID);
    FuncGroupStateId startupStateId = executionManagerFull->mfeObject.FuncGroupState_GetOrCreate("/Startup", funcGroupId);
    ASSERT_NE(startupStateId, FuncGroupStateId::INVALID);
    FuncGroupStateId toBeRemovedStateId = executionManagerFull->mfeObject.FuncGroupState_GetOrCreate("/ToBeRemoved", funcGroupId);
    ASSERT_NE(toBeRemovedStateId, FuncGroupStateId::INVALID);

    // Add the instance to the FuncGroupState ToBeRemoved
    ASSERT_EQ(instance->AddToFunctionGroupState(funcGroupId, toBeRemovedStateId), 0);

    // Install previously created dummy app instance
    ASSERT_EQ(executionManagerFull->mfeObject.install_instance(*static_cast<exm::ldr::Instance*>(instance)), StdReturnType::OK);

    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // So the timeout is set to 1 via ExecutionManagerFull::ParseArguments

    // ! Reset optind variable so that getopt in ParseArguments is reinitialized (otherwise current parsing fails)
#ifdef __linux__
    optind = 0;
#endif // __linux__
#ifdef __QNX__
    optind = 1;
#endif // __QNX__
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
    // 8 valid autosarArPath() calls to reach ConfigLoader::RemoveSurplusStates
    Expectation validArPathCalls =
            EXPECT_CALL(*EXMFlatBuffer::s_mockModeDeclaration_p, autosarArPath()).Times(8).WillRepeatedly(Return(&arPath));

    // ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::UnlinkApplicationsFromState
    // 1 call of autosarArPath() returns nullptr to reach ManifestFrontEnd::UnlinkApplicationsFromState
    EXPECT_CALL(*EXMFlatBuffer::s_mockModeDeclaration_p, autosarArPath()).After(validArPathCalls).WillOnce(Return(nullptr));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessShortNamesMock(_)).WillOnce(Return(StdReturnType::OK));

    // StartEMUserMode will trigger all the methods to be tested
    ASSERT_EQ(executionManagerFull->StartEMUserMode(), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->CancelEMUserMode(), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->JoinEMUserMode(), StdReturnType::OK);
}

TEST_F(LDR_EM_CT, InstanceIf_isInstalled_get_dependency_cnt_get_dependency)
{
    // Create the ILoaderRegistrar reference object
    exm::ldr::ILoaderRegistrar& reg = executionManagerFull->mfeObject;

    // Register a dummy app instance
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    ASSERT_EQ(instance->init("'dummyAppInst'", "/dummy/path"), 0);

    // Register another dummy app instance as a dependency to the previous one
    exm::ldr::InstanceIf* dependency = reg.getNewInstance("'dummyDependency'", "/dummy/path");
    ASSERT_EQ(dependency->init("'dummyDependency'", "/dummy/path"), 0);

    // Add the dependency between the previously-created instances
    ASSERT_EQ(instance->add_dependency(dependency, exm::ldr::Dependency::Type::RUNNING), 0);

    // Install both previously created dummy app instances
    ASSERT_EQ(executionManagerFull->mfeObject.install_instance(*static_cast<exm::ldr::Instance*>(instance)), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->mfeObject.install_instance(*static_cast<exm::ldr::Instance*>(dependency)), StdReturnType::OK);

    // Initialize MachineFG and create the FuncGroup (MachineFG) and FuncGroupState
    ASSERT_EQ(executionManagerFull->mfeObject.InitMachineFG(), StdReturnType::OK);
    FuncGroupId funcGroupId = executionManagerFull->mfeObject.FuncGroup_GetOrCreate("/MachineFG");
    ASSERT_NE(funcGroupId, FuncGroupId::INVALID);
    FuncGroupStateId startupStateId = executionManagerFull->mfeObject.FuncGroupState_GetOrCreate("/Startup", funcGroupId);
    ASSERT_NE(startupStateId, FuncGroupStateId::INVALID);

    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // So the timeout is set to 1 via ExecutionManagerFull::ParseArguments

    // ! Reset optind variable so that getopt in ParseArguments is reinitialized (otherwise current parsing fails)
#ifdef __linux__
    optind = 0;
#endif // __linux__
#ifdef __QNX__
    optind = 1;
#endif // __QNX__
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

    // Create a ShortNames vector with the names of the previously installed instances
    // The vector will be used to SetArgReferee on the argument of the getProcessShortNames call
    cfgldr::IConfigLoaderDriver::ShortName nameInst;
    nameInst.TryAppendStr("'dummyAppInst'");
    cfgldr::IConfigLoaderDriver::ShortName nameDep;
    nameDep.TryAppendStr("'dummyDependency'");
    cfgldr::IConfigLoaderDriver::ShortNames namesVector;
    namesVector.try_push_back(nameInst);
    namesVector.try_push_back(nameDep);

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessShortNamesMock(_))
            .WillOnce(DoAll(SetArgReferee<0>(namesVector), Return(StdReturnType::OK)));

    // Create Process pointer pointing to an EXMFlatBuffer::Process (which is a mocked type)
    // This is required so that the Process pointer can be returned by getProcessNodeMock EXPECT_CALL below
    EXMFlatBuffer::Process process;
    EXMFlatBuffer::Process* processPtr{&process};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> (1) and (2)
    // (1) -> FlatCfgUtils::getProcessConfig
    // (2) -> FlatCfgUtils::getStartupConfigShortnamesOfProcess
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessNodeMock(_)).WillRepeatedly(Return(processPtr));

    // Create a MockProcess object so that the static pointer s_mockProcess_p can point to it
    // s_mockProcess_p is used to redirect any real method calls related to the
    // Process created above to MOCK_METHODs
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;

    // Create ProcessSgid pointer pointing to an EXMFlatBuffer::ProcessSgid (which is a mocked type)
    // This is required so that the ProcessSgid pointer can be pushed back into a FlatBufferVector later
    EXMFlatBuffer::ProcessSgid processSgid;
    EXMFlatBuffer::ProcessSgid* processSgidPtr{&processSgid};

    // Create a MockProcessSgid object so that the static pointer s_mockProcessSgid_p can point to it
    // s_mockProcessSgid_p is used to redirect any real method calls related to the
    // ProcessSgid created above to MOCK_METHODs
    EXMFlatBuffer::MockProcessSgid mockProcessSgid;
    EXMFlatBuffer::s_mockProcessSgid_p = &mockProcessSgid;

    // Create a pointer to an EXMFlatBuffer::FlatBufferVector
    // of EXMFlatBuffer::ProcessSgid* with one element (all are mocked types);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> processSgidVect;
    processSgidVect.push_back(processSgidPtr);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*>* processSgidVectPtr{&processSgidVect};

    // Create various string variables which will be returned by the mocks below
    // (types are ara::core::String since the respective MOCK_METHODs
    // all return pointers to ara::core::String types)
    ara::core::String vrtePath{"/dummy/path"};
    ara::core::String exeName{"dummyExeName"};
    ara::core::String exeVersion{"1.0"};
    ara::core::String coreMask{"1"};
    ara::core::String fcAffiliation{"1"};
    ara::core::String securityDetails{"details"};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigExecInfo
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_path()).WillRepeatedly(Return(&vrtePath));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, executable_name()).WillRepeatedly(Return(&exeName));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, executable_version()).WillRepeatedly(Return(&exeVersion));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_coremask()).WillRepeatedly(Return(&coreMask));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigExecClientInfo
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, executable_reportingBehavior())
            .WillRepeatedly(Return(EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, functionClusterAffiliation()).WillRepeatedly(Return(&fcAffiliation));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigSecurity
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_isSetUid()).WillRepeatedly(Return(false));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_isSetGid()).WillRepeatedly(Return(false));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_uid()).WillRepeatedly(Return(1));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_gid()).WillRepeatedly(Return(1));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_securityPolicyDetails()).WillRepeatedly(Return(&securityDetails));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigSecurity -> FlatCfgUtils::getProcessConfigSecurityGroups
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_sgids()).WillRepeatedly(Return(processSgidVectPtr));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcessSgid_p, vrte_sgid()).WillRepeatedly(Return(1));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getStartupConfigShortnamesOfProcess
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, startupConfig()).WillRepeatedly(Return(nullptr));

    // StartEMUserMode will trigger all the methods to be tested
    ASSERT_EQ(executionManagerFull->StartEMUserMode(), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->CancelEMUserMode(), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->JoinEMUserMode(), StdReturnType::OK);
}

TEST_F(LDR_EM_CT, InstanceIf_init_GetResourceGroupId_IsAssignedMoreThanOneFg)
{
    // Initialize MachineFG and create the FuncGroup (MachineFG) and FuncGroupState
    ASSERT_EQ(executionManagerFull->mfeObject.InitMachineFG(), StdReturnType::OK);
    FuncGroupId funcGroupId = executionManagerFull->mfeObject.FuncGroup_GetOrCreate("/MachineFG");
    ASSERT_NE(funcGroupId, FuncGroupId::INVALID);
    FuncGroupStateId startupStateId = executionManagerFull->mfeObject.FuncGroupState_GetOrCreate("/Startup", funcGroupId);
    ASSERT_NE(startupStateId, FuncGroupStateId::INVALID);

    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // So the timeout is set to 1 via ExecutionManagerFull::ParseArguments

    // ! Reset optind variable so that getopt in ParseArguments is reinitialized (otherwise current parsing fails)
#ifdef __linux__
    optind = 0;
#endif // __linux__
#ifdef __QNX__
    optind = 1;
#endif // __QNX__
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

    // Create a ShortNames vector with the name of the instance to be configured during startup
    // The vector will be used to SetArgReferee on the argument of the getProcessShortNames call
    cfgldr::IConfigLoaderDriver::ShortName nameInst;
    nameInst.TryAppendStr("'dummyAppInst'");
    cfgldr::IConfigLoaderDriver::ShortNames namesVector;
    namesVector.try_push_back(nameInst);

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessShortNamesMock(_))
            .WillOnce(DoAll(SetArgReferee<0>(namesVector), Return(StdReturnType::OK)));

    // Create Process pointer pointing to an EXMFlatBuffer::Process (which is a mocked type)
    // This is required so that the Process pointer can be returned by getProcessNodeMock EXPECT_CALL below
    EXMFlatBuffer::Process process;
    EXMFlatBuffer::Process* processPtr{&process};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> (1) and (2)
    // (1) -> FlatCfgUtils::getProcessConfig
    // (2) -> FlatCfgUtils::getStartupConfigShortnamesOfProcess
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessNodeMock(_)).WillRepeatedly(Return(processPtr));

    // Create a MockProcess object so that the static pointer s_mockProcess_p can point to it
    // s_mockProcess_p is used to redirect any real method calls related to the
    // Process created above to MOCK_METHODs
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;

    // Create ProcessSgid pointer pointing to an EXMFlatBuffer::ProcessSgid (which is a mocked type)
    // This is required so that the ProcessSgid pointer can be pushed back into a FlatBufferVector below
    EXMFlatBuffer::ProcessSgid processSgid;
    EXMFlatBuffer::ProcessSgid* processSgidPtr{&processSgid};

    // Create a MockProcessSgid object so that the static pointer s_mockProcessSgid_p can point to it
    // s_mockProcessSgid_p is used to redirect any real method calls related to the
    // ProcessSgid created above to MOCK_METHODs
    EXMFlatBuffer::MockProcessSgid mockProcessSgid;
    EXMFlatBuffer::s_mockProcessSgid_p = &mockProcessSgid;

    // Create a pointer to an EXMFlatBuffer::FlatBufferVector
    // of EXMFlatBuffer::ProcessSgid* with one element (all are mocked types);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> processSgidVect;
    processSgidVect.push_back(processSgidPtr);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*>* processSgidVectPtr{&processSgidVect};

    // Create various string variables which will be returned by the mocks below
    // (types are ara::core::String since the respective MOCK_METHODs
    // all return pointers to ara::core::String types)
    ara::core::String vrtePath{"/dummy/path"};
    ara::core::String exeName{"dummyExeName"};
    ara::core::String exeVersion{"1.0"};
    ara::core::String coreMask{"1"};
    ara::core::String fcAffiliation{"1"};
    ara::core::String securityDetails{"details"};
    ara::core::String shortName{"dummy"};

    // Create ProcessStartupConfig pointer pointing to an EXMFlatBuffer::ProcessStartupConfig (which is a mocked type)
    // This is required so that the ProcessStartupConfig pointer can be pushed back into a FlatBufferVector below
    EXMFlatBuffer::ProcessStartupConfig processStartupCfg;
    EXMFlatBuffer::ProcessStartupConfig* processStartupCfgPtr{&processStartupCfg};

    // Create a pointer to an EXMFlatBuffer::FlatBufferVector
    // of EXMFlatBuffer::ProcessStartupConfig* with one element (all are mocked types);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> processStartupCfgVect;
    processStartupCfgVect.push_back(processStartupCfgPtr);
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>* processStartupCfgVectPtr{&processStartupCfgVect};

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigExecInfo
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_path()).WillRepeatedly(Return(&vrtePath));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, executable_name()).WillRepeatedly(Return(&exeName));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, executable_version()).WillRepeatedly(Return(&exeVersion));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_coremask()).WillRepeatedly(Return(&coreMask));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigExecClientInfo
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, executable_reportingBehavior())
            .WillRepeatedly(Return(EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, functionClusterAffiliation()).WillRepeatedly(Return(&fcAffiliation));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigSecurity
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_isSetUid()).WillRepeatedly(Return(false));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_isSetGid()).WillRepeatedly(Return(false));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_uid()).WillRepeatedly(Return(1));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_gid()).WillRepeatedly(Return(1));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_securityPolicyDetails()).WillRepeatedly(Return(&securityDetails));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getProcessConfig ->
    // FlatCfgUtils::getProcessConfigSecurity -> FlatCfgUtils::getProcessConfigSecurityGroups
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, vrte_sgids()).WillRepeatedly(Return(processSgidVectPtr));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcessSgid_p, vrte_sgid()).WillRepeatedly(Return(1));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getStartupConfigShortnamesOfProcess
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, startupConfig()).WillRepeatedly(Return(processStartupCfgVectPtr));

    // Create a MockProcessStartupConfig object so that the static pointer s_mockProcessStartupConfig_p can point to it
    // s_mockProcessStartupConfig_p is used to redirect any real method calls related to the
    // ProcessStartupConfig created above to MOCK_METHODs
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::ConfigureProcessStartup -> FlatCfgUtils::getStartupConfigModeDependencies ->
    // FlatCfgUtils::getStartupConfigNodeFromStrings -> FlatCfgUtils::getStartupConfigNodeFromShortnames
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcessStartupConfig_p, shortName()).WillRepeatedly(Return(&shortName));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::CreateProcess -> FlatCfgUtils::getStartupConfigTerminationBehavior
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcessStartupConfig_p, terminationBehavior())
            .WillRepeatedly(Return(EXMFlatBuffer::TerminationBehaviorEnum::ProcessIsSelfTerminating));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::ConfigureProcessStartup -> FlatCfgUtils::getStartupConfigModeDependencies
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcessStartupConfig_p, functionGroupStateDependency()).WillRepeatedly(Return(nullptr));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::ConfigureProcessStartup -> FlatCfgUtils::getNumberOfRestartAttempts
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, numberOfRestartAttempts()).WillRepeatedly(Return(0));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->
    // ConfigLoader::ConfigureProcessStartup -> ConfigLoader::ConfigureProcessStartup ->
    // ConfigLoader::ConfigureProcessDependencies -> FlatCfgUtils::getStartupConfigExecutionDependencies
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcessStartupConfig_p, executionDependency()).WillRepeatedly(Return(nullptr));

    // StartEMUserMode will trigger all the methods to be tested
    ASSERT_EQ(executionManagerFull->StartEMUserMode(), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->CancelEMUserMode(), StdReturnType::OK);
    ASSERT_EQ(executionManagerFull->JoinEMUserMode(), StdReturnType::OK);
}

TEST_F(LDR_EM_CT, InstanceIf_setRoleAsEarlyProcess_setRoleAsECUCFG_SetResourceGroup)
{
    // Create the ILoaderRegistrar reference object
    exm::ldr::ILoaderRegistrar& reg = executionManagerFull->mfeObject;

    // Register a dummy app instance
    exm::ldr::InstanceIf* instanceIfEarlyProcess = reg.getNewInstance("'dummyAppInstEarlyProcess'", "/dummy/path");
    ASSERT_EQ(instanceIfEarlyProcess->init("'dummyAppInstEarlyProcess'", "/dummy/path"), 0);
    exm::ldr::Instance* instanceEarlyProcess = static_cast<exm::ldr::Instance*>(instanceIfEarlyProcess);

    // Minimal test for InstanceIf::setRoleAsEarlyProcess method
    ASSERT_NO_THROW(instanceEarlyProcess->setRoleAsEarlyProcess());
    ASSERT_EQ(instanceEarlyProcess->approle, exm::utils::AppRole::EarlyProcess);

    // Register another dummy app instance
    exm::ldr::InstanceIf* instanceIfEcuCfg = reg.getNewInstance("'dummyAppInstEcuCfg'", "/dummy/path");
    ASSERT_EQ(instanceIfEcuCfg->init("'dummyAppInstEcuCfg'", "/dummy/path"), 0);
    exm::ldr::Instance* instanceEcuCfg = static_cast<exm::ldr::Instance*>(instanceIfEcuCfg);

    // Minimal test for InstanceIf::setRoleAsECUCFG method
    ASSERT_NO_THROW(instanceEcuCfg->setRoleAsECUCFG());
    ASSERT_EQ(instanceEcuCfg->approle, exm::utils::AppRole::EcuCfg);

    // Minimal test for InstanceIf::SetResourceGroup method
    ASSERT_NO_THROW(instanceEcuCfg->SetResourceGroup(static_cast<exm::ResourceGroupId>(42)));
    ASSERT_EQ(instanceEcuCfg->GetResourceGroupId(), static_cast<exm::ResourceGroupId>(42));
}

} // namespace testing
} // namespace exm