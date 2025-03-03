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
/// @file      ExecutionManager_Linux_CT.cpp
/// @brief     Component test for the ExecutionManagerBase.hpp header (Linux)
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denisa Tichindelean
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

#include "Mock_ExmFlatCfg.hpp"
#include "Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "Mock_ILogStaticDataAccessor.hpp"
#include "TestLogger.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock

#define CONFIG_TYPE_FLATBUFFER 1 // prevents a warning during compilation

#define main main_ct // so that main can be directly called within the test
#include "main/src/main.cpp"
#undef main

using ::testing::_;
using ::testing::DoAll;
using ::testing::InvokeWithoutArgs;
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

class ExecutionManager_Linux_CT : public ::testing::Test
{
public:
    ExecutionManager_Linux_CT()
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();
    }

    ~ExecutionManager_Linux_CT()
    {
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
    }

    void SetUp() override {}

    void TearDown() override {}

    // helper variables for test execution
    static pid_t mainThreadId;
    static std::uint16_t timeoutInMilliseconds;
    static std::mutex testMutex;
    static std::condition_variable testConditionVar;
    static bool mainThreadCanBeKilled;

    // needed for setting LogLevel to CT_DEBUG after main method is called,
    // so that CT logs within the real code can be listed in the report
    static TestLogger logger;
    static exm::testing::Mock_IFuncGroupUniqueIdTranslator mockFuncGroupUniqueIdTranslator;
    static exm::testing::Mock_ILogStaticDataAccessor mockLogStaticDataAccessor;
};

// Initializations for static variables from test fixture class
pid_t ExecutionManager_Linux_CT::mainThreadId = 0;
std::uint16_t ExecutionManager_Linux_CT::timeoutInMilliseconds = 2000;
std::mutex ExecutionManager_Linux_CT::testMutex;
std::condition_variable ExecutionManager_Linux_CT::testConditionVar;
bool ExecutionManager_Linux_CT::mainThreadCanBeKilled = false;
TestLogger ExecutionManager_Linux_CT::logger;
exm::testing::Mock_IFuncGroupUniqueIdTranslator ExecutionManager_Linux_CT::mockFuncGroupUniqueIdTranslator;
exm::testing::Mock_ILogStaticDataAccessor ExecutionManager_Linux_CT::mockLogStaticDataAccessor;

void runMain()
{
    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // These arguments are passed directly to main and are relevant for ExecutionManagerBase::ParseArguments
    exm::Integer _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-t";
    char arg2[] = "1";
    char* _argv[] = {arg0, arg1, arg2};

    // Get the ID of the thread where main is running (used for killing it later)
    ExecutionManager_Linux_CT::mainThreadId = gettid();

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure -> ConfigLoader::Configure ->
    // FlatCfgUtils::isOperational -> FlatCfgUtils::assertion
    // Also called before any operation involving FlatBufferParser (therefore WillRepeatedly Return OK)
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock())
            .WillRepeatedly(InvokeWithoutArgs(
                    [&]()
                    {
                        exm::log::ILog::SetLogger(
                                ExecutionManager_Linux_CT::logger,
                                ExecutionManager_Linux_CT::mockLogStaticDataAccessor,
                                ExecutionManager_Linux_CT::mockFuncGroupUniqueIdTranslator);
                        exm::log::ILog::SetLogLevel(exm::Severity::CT_DEBUG);
                        return StdReturnType::OK;
                    }));

    // ExecutionManagerFull::StartEMUserMode -> Loader Ctor -> ConfigLoader Ctor -> FlatCfgUtils::LoadConfiguration
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillRepeatedly(Return(StdReturnType::OK));
    // ExecutionManagerFull::StartEMUserMode -> Loader Ctor -> ConfigLoader Ctor -> FlatCfgUtils::LoadConfiguration ->
    // FlatCfgUtils::getGlobalEnvVars
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillRepeatedly(Return(nullptr));

    // Create Process pointer pointing to an EXMFlatBuffer::Process (which is a mocked type)
    // This is required so that the Process pointer can be returned by getProcessNodeMock EXPECT_CALL below
    EXMFlatBuffer::Process process;
    EXMFlatBuffer::Process* processPtr{&process};

    // Create a MockProcess object so that the static pointer s_mockProcess_p can point to it
    // s_mockProcess_p is used to redirect any real method calls related to the
    // Process created above to MOCK_METHODs
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;

    // ExecutionManagerBase::start -> ManifestFrontEnd::GetEmProcessConfig ->
    // ConfigGetter::GetEmProcessConfig -> FlatCfgUtils::getEmProcessConfig
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getEmProcessNodeMock()).WillRepeatedly(Return(processPtr));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, gracefulTermination()).WillRepeatedly(Return(true));
    EXPECT_CALL(*EXMFlatBuffer::s_mockProcess_p, maxPollingTime()).WillRepeatedly(Return(1));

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

    // ExecutionManagerFull::StartEMUserMode ->
    // ExecutionManagerFull::StartServices -> StartupStateStarter::StartTransition
    EXPECT_CALL(ExecutionManager_Linux_CT::mockFuncGroupUniqueIdTranslator, GetFuncGroupState(_, _, _))
            .WillRepeatedly(Return(StdReturnType::OK));

    // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessShortNamesMock(_))
            .WillOnce(
                    DoAll(InvokeWithoutArgs([&]() -> void { ExecutionManager_Linux_CT::mainThreadCanBeKilled = true; }),
                          Return(StdReturnType::OK)));

    // Call main (possible through the #define directive above)
    // and assert that it exits successfully
    ASSERT_EQ(main_ct(_argc, _argv), EXIT_SUCCESS);
}

void killMain()
{
    std::unique_lock<std::mutex> testLock(ExecutionManager_Linux_CT::testMutex);

    // Wait until ExecutionManagerBase::start is almost over (so that other threads like APW, PRD, etc. can be started).
    // The test fails if mainThreadCanBeKilled is not set by the getProcessShortNamesMock EXPECT_CALL above before
    // timeout is reached
    if (!ExecutionManager_Linux_CT::testConditionVar.wait_for(
                testLock,
                std::chrono::milliseconds(ExecutionManager_Linux_CT::timeoutInMilliseconds),
                [&] { return ExecutionManager_Linux_CT::mainThreadCanBeKilled; }))
    {
        // expect (not assert) so that the test threads can still be joined later
        EXPECT_TRUE(false) << "Timeout occurred before the thread running the main function reached the point where main can be stopped.";
        // point where main can be stopped: getProcessShortNamesMock EXPECT_CALL from runMain() above
    }

    // At this point, the threads started by ExecutionManagerBase::start should be running
    // (waiting for signals/messages within their respective routines)
    // and ExecutionManagerBase::start should have finished by now;
    // Since no signals/messages (mocked or real) will be sent from this test,
    // the threads will wait forever, therefore attempt to kill main here (by interrupting
    // ExecutionManagerBase::routine with a SIGTERM)
    // so that the test can continue; this also then allows testing ExecutionManagerBase::cancel
    // and ExecutionManagerBase::join
    kill(ExecutionManager_Linux_CT::mainThreadId, SIGTERM);
}

TEST_F(ExecutionManager_Linux_CT, EM_Start)
{
    // create test threads
    std::thread threadToRunMain(runMain);
    std::thread threadToKillMain(killMain);

    // synchronize test threads
    threadToRunMain.join();  // pauses until threadToRunMain finishes
    threadToKillMain.join(); // pauses until threadToKillMain finishes
}

} // namespace testing
} // namespace exm
