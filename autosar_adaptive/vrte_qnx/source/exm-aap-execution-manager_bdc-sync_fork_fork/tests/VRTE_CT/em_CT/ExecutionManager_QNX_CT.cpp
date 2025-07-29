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
/// @file      ExecutionManager_QNX_CT.cpp
/// @brief     Component test for the ExecutionManagerBase.hpp header (QNX)
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "Mock_ExmFlatCfg.hpp"
#include "Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "Mock_ILogStaticDataAccessor.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IAppInstPropertiesAccessor.hpp"
#include "TestLogger.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "utils/Expectations.hpp"      // this is a mock
#include "em/StartupStateStarter.hpp"  // this is a mock

#define CONFIG_TYPE_FLATBUFFER 1 // prevents a warning during compilation

#define main main_ct // so that main can be directly called within the test
#include "main/src/main.cpp"
#undef main

using ::testing::_;
using ::testing::A;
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

namespace em
{
std::unique_ptr<StartupStateStarter> g_mockStartupStateStarter;
} // namespace em

namespace utils
{
std::unique_ptr<Expectations> g_mockExpectations;
} // namespace utils

namespace testing
{

class ExecutionManager_QNX_CT : public ::testing::Test
{
public:
    ExecutionManager_QNX_CT()
    {
        // Expectations mock pointer for redirecting real method calls to mocks
        exm::utils::g_mockExpectations = std::make_unique<exm::utils::Expectations>();

        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();

        // StartupStateStarter mock pointer for redirecting real method calls to mocks
        exm::em::g_mockStartupStateStarter = std::make_unique<exm::em::StartupStateStarter>(expectationsVar, mockError, mockAccessor);
    }

    ~ExecutionManager_QNX_CT()
    {
        exm::em::g_mockStartupStateStarter = nullptr;
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
        exm::utils::g_mockExpectations = nullptr;
    }

    void SetUp() override {}

    void TearDown() override {}

    // needed for constructing the StartupStateStarter unique_ptr instance
    utils::Expectations expectationsVar;
    Mock_ICriticalError mockError;
    Mock_IAppInstPropertiesAccessor mockAccessor;

    // helper variables for test execution
    static struct timespec timeoutValue;
    static pthread_t mainThread;
    static pthread_t killMainThread;
    static pthread_condattr_t attr;
    static std::uint8_t timeoutInSeconds;
    static pthread_cond_t testConditionVar;
    static pthread_mutex_t testMutex;
    static bool mainThreadCanBeKilled;
    static bool mainExitedSuccessfully;
    static bool testThreadTimeoutOrFailure;

    // needed for setting LogLevel to CT_DEBUG after main method is called, so that CT logs within real code to be listed in the report
    static TestLogger logger;
    static exm::testing::Mock_IFuncGroupUniqueIdTranslator mockFuncGroupUniqueIdTranslator;
    static exm::testing::Mock_ILogStaticDataAccessor mockLogStaticDataAccessor;
};

// Initializations for static variables from test fixture class
struct timespec ExecutionManager_QNX_CT::timeoutValue;
pthread_t ExecutionManager_QNX_CT::mainThread;
pthread_t ExecutionManager_QNX_CT::killMainThread;
pthread_condattr_t ExecutionManager_QNX_CT::attr;
std::uint8_t ExecutionManager_QNX_CT::timeoutInSeconds = 2;
pthread_cond_t ExecutionManager_QNX_CT::testConditionVar = PTHREAD_COND_INITIALIZER;
pthread_mutex_t ExecutionManager_QNX_CT::testMutex = PTHREAD_MUTEX_INITIALIZER;
bool ExecutionManager_QNX_CT::mainThreadCanBeKilled = false;
bool ExecutionManager_QNX_CT::mainExitedSuccessfully = false;
bool ExecutionManager_QNX_CT::testThreadTimeoutOrFailure = false;
TestLogger ExecutionManager_QNX_CT::logger;
exm::testing::Mock_IFuncGroupUniqueIdTranslator ExecutionManager_QNX_CT::mockFuncGroupUniqueIdTranslator;
exm::testing::Mock_ILogStaticDataAccessor ExecutionManager_QNX_CT::mockLogStaticDataAccessor;

extern "C"
{
    void* runMain(void* arg)
    {
        (void)arg; // avoid unused argument warning

        // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
        // These arguments are passed directly to main and are relevant for ExecutionManagerBase::ParseArguments
        exm::Integer _argc = 3;
        char arg0[] = "dummy";
        char arg1[] = "-t";
        char arg2[] = "1";
        char* _argv[] = {arg0, arg1, arg2};

        // ExecutionManagerFull::StartEMUserMode -> Loader::Configure -> ConfigLoader::Configure ->
        // FlatCfgUtils::isOperational -> FlatCfgUtils::assertion
        // Also called before any operation involving FlatBufferParser (therefore WillRepeatedly Return OK)
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock())
                .WillRepeatedly(InvokeWithoutArgs(
                        [&]()
                        {
                            exm::log::ILog::SetLogger(
                                    ExecutionManager_QNX_CT::logger,
                                    ExecutionManager_QNX_CT::mockLogStaticDataAccessor,
                                    ExecutionManager_QNX_CT::mockFuncGroupUniqueIdTranslator);
                            exm::log::ILog::SetLogLevel(exm::Severity::CT_DEBUG);
                            return StdReturnType::OK;
                        }));

        // ExecutionManagerFull::StartEMUserMode -> Loader Ctor -> ConfigLoader Ctor -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillRepeatedly(Return(StdReturnType::OK));
        // ExecutionManagerFull::StartEMUserMode -> Loader Ctor -> ConfigLoader Ctor -> FlatCfgUtils::LoadConfiguration ->
        // FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillRepeatedly(Return(nullptr));

        // TimeoutServer::routine -> TimeoutServer::WaitAndEval
        EXPECT_CALL(*exm::utils::g_mockExpectations, StartWaitingMock(A<const exm::utils::Time&>(), _))
                .WillRepeatedly(Return(StdReturnType::OK));

        // TimeoutServer::routine -> TimeoutServer::WaitAndEval
        // and
        // ExecutionManagerBase::start -> ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices
        EXPECT_CALL(*exm::utils::g_mockExpectations, IncrementExpectationsByMock(_)).WillRepeatedly(Return(StdReturnType::OK));

        // ExecutionManagerBase::start -> ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices
        EXPECT_CALL(*exm::utils::g_mockExpectations, StartWaitingMock(A<uint32_t>(), _)).WillRepeatedly(Return(StdReturnType::OK));

        // TimeoutServer::cancel -> TimeoutServer::InterruptServer
        EXPECT_CALL(*exm::utils::g_mockExpectations, SignalOneCallMock()).WillRepeatedly(Return(StdReturnType::OK));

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

        // ExecutionManagerFull::StartEMUserMode -> Loader::Configure ->
        // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getProcessShortNamesMock(_)).WillOnce(Return(StdReturnType::OK));

        // ExecutionManagerFull::StartEMUserMode ->
        // ExecutionManagerFull::StartServices -> StartupStateStarter::StartTransition
        EXPECT_CALL(ExecutionManager_QNX_CT::mockFuncGroupUniqueIdTranslator, GetFuncGroupState(_, _, _))
                .WillRepeatedly(Return(StdReturnType::OK));

        // ExecutionManagerBase::start -> ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices
        EXPECT_CALL(*exm::em::g_mockStartupStateStarter, StartTransitionMock(_, _, _, _)).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::em::g_mockStartupStateStarter, SetMachineFGStartupResultMock(_))
                .WillOnce(
                        DoAll(InvokeWithoutArgs(
                                      [&]() -> void
                                      {
                                          pthread_mutex_lock(&ExecutionManager_QNX_CT::testMutex);
                                          // set the boolean variable and signal the other thread to wake up
                                          ExecutionManager_QNX_CT::mainThreadCanBeKilled = true;
                                          pthread_cond_signal(&ExecutionManager_QNX_CT::testConditionVar);
                                          pthread_mutex_unlock(&ExecutionManager_QNX_CT::testMutex);
                                      }),
                              Return(StdReturnType::OK)));

        // Call main (possible through the #define directive above)
        if (main_ct(_argc, _argv) == EXIT_SUCCESS)
        {
            ExecutionManager_QNX_CT::mainExitedSuccessfully = true;
        }
        return (0);
    }
}

extern "C"
{
    void* killMain(void* arg)
    {
        (void)arg; // avoid unused argument warning

        // Set up the condition variable attributes to use CLOCK_MONOTONIC
        pthread_condattr_init(&ExecutionManager_QNX_CT::attr);
        pthread_condattr_setclock(&ExecutionManager_QNX_CT::attr, CLOCK_MONOTONIC);
        pthread_cond_init(&ExecutionManager_QNX_CT::testConditionVar, &ExecutionManager_QNX_CT::attr);

        pthread_mutex_lock(&ExecutionManager_QNX_CT::testMutex);

        // Wait for 2 seconds *from now* when pthread_cond_timedwait is called
        clock_gettime(CLOCK_MONOTONIC, &ExecutionManager_QNX_CT::timeoutValue);
        ExecutionManager_QNX_CT::timeoutValue.tv_sec += ExecutionManager_QNX_CT::timeoutInSeconds;

        // wait for the boolean variable to be set by the SetMachineFGStartupResultMock EXPECT_CALL above
        while (!ExecutionManager_QNX_CT::mainThreadCanBeKilled)
        {
            int retVal = pthread_cond_timedwait(
                    &ExecutionManager_QNX_CT::testConditionVar,
                    &ExecutionManager_QNX_CT::testMutex,
                    &ExecutionManager_QNX_CT::timeoutValue);
            if (retVal == ETIMEDOUT || retVal != 0) // timeout or any NOK value will fail the test
            {
                ExecutionManager_QNX_CT::testThreadTimeoutOrFailure = true;
            }
        }
        pthread_mutex_unlock(&ExecutionManager_QNX_CT::testMutex);

        // At this point, the threads started by ExecutionManagerBase::start should be running
        // (waiting for signals/messages within their respective routines)
        // and ExecutionManagerBase::start should have finished by now;
        // Since no signals/messages (mocked or real) will be sent from this test,
        // the threads will wait forever, therefore attempt to kill main here (by interrupting
        // ExecutionManagerBase::routine with a SIGTERM)
        // so that the test can continue; this also then allows testing ExecutionManagerBase::cancel
        // and ExecutionManagerBase::join
        pthread_kill(ExecutionManager_QNX_CT::mainThread, SIGTERM);
        return (0);
    }
}

TEST_F(ExecutionManager_QNX_CT, EM_Start)
{
    // create test threads
    if (pthread_create(&ExecutionManager_QNX_CT::mainThread, nullptr, &runMain, nullptr) != 0)
    {
        EXPECT_TRUE(false) << "Could not create thread to run main function";
    }
    if (pthread_create(&ExecutionManager_QNX_CT::killMainThread, nullptr, &killMain, nullptr) != 0)
    {
        EXPECT_TRUE(false) << "Could not create thread to kill main function";
    }

    // synchronize test threads
    if (pthread_join(ExecutionManager_QNX_CT::mainThread, nullptr) != 0)
    {
        EXPECT_TRUE(false) << "Could not join thread to run main function";
    }
    if (pthread_join(ExecutionManager_QNX_CT::killMainThread, nullptr) != 0)
    {
        EXPECT_TRUE(false) << "Could not join thread to kill main function";
    }

    ASSERT_FALSE(ExecutionManager_QNX_CT::testThreadTimeoutOrFailure) << "Test thread timed out OR pthread_cond_timedwait failed";
    ASSERT_TRUE(ExecutionManager_QNX_CT::mainExitedSuccessfully) << "main function returned with value != EXIT_SUCCESS";
}

} // namespace testing
} // namespace exm
