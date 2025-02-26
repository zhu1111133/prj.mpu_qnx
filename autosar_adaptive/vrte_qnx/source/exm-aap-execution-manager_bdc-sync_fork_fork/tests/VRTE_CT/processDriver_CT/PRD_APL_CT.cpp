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
/// @file      PRD_APL_CT.cpp
/// @brief     Component test for the IExecutor.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

#include "Mock_ExmFlatCfg.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "Mock_IFileDescriptor.hpp"
#include "Mock_IProcess.hpp"
#include "Mock_ITimeout.hpp"
#include "Mock_IAppInstPropertiesAccessor.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IApplicationError.hpp"
#include "Mock_ITimeoutServer.hpp"
#include "Mock_IProcessFd.hpp"
#include "Mock_IExecInstanceStaticDataAccessor.hpp"
#include "Mock_ManifestFrontEnd.hpp"
#include "Mock_ISecurityPolicy.hpp"
#include "Mock_IAppInstanceLauncherNotificator.hpp"

#ifdef __QNX__
#include "MockPosix.hpp"
#include <secpol/secpol.h>
#endif

#include "apl/ApplicationLauncher.hpp"
#include "prd/ProcessDriver.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "SesReporter.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetErrnoAndReturn;
using ::testing::InvokeWithoutArgs;

#ifdef __QNX__
namespace mockposix
{
std::unique_ptr<MockPosix> g_mockPosix;
} // namespace mockposix
#endif
namespace exm
{

namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter{nullptr};
std::unique_ptr<exm::cfgldr::FlatBufferParser> g_mockFlatBufferParser{nullptr};
} // namespace cfgldr

namespace testing
{

class PRD_APL_CT : public ::testing::Test
{
public:
    PRD_APL_CT() : timeout(&mockTimeout) {}

    void SetUp() override
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();

        // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in real code
        // (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace,
        // include guard, etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks
        // using the g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).Times(1).WillOnce(Return(StdReturnType::OK));

        // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).Times(1).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).Times(1);

#ifdef __QNX__
        // use mock pointer only for QNX in order to redirect real posix calls to mocks
        mockposix::g_mockPosix = std::make_unique<mockposix::MockPosix>();
#endif
        // mock pointer for MFE
        mock_manifestFrontEnd = std::make_unique<Mock_ManifestFrontEnd>();

        // real PRD unique_ptr instance
        processDriver = std::make_unique<exm::prd::ProcessDriver>(
                mockCriticalError, mockIProcessFd, mockIFileDescriptor, mockIExecInstanceStaticDataAccessor, *mock_manifestFrontEnd);

        // real APL unique_ptr instance
        appLauncher = std::make_unique<exm::apl::ApplicationLauncher>(
                mockPropertiesAccessor, *processDriver, mockCriticalError, mockAppError, mockTimeoutServer, sesrepObject);

        int ret = pipe(fd);
        ASSERT_EQ(ret, 0);
        local_pipe.read_fd = fd[0];
        local_pipe.write_fd = fd[1];
        fgIds.Push_back(fgId);
        testThreadCanBeUnblocked = false;

#ifdef __QNX__
        // from ProcessDriverBase::routine
        EXPECT_CALL(*mockposix::g_mockPosix, waitidMock(_, _, _, _)).WillRepeatedly(SetErrnoAndReturn(ECHILD, -1));
#endif
        // create and start PRD thread
        ASSERT_EQ(StdReturnType::OK, processDriver->start(&mockProcess, &mockSecurityPolicy));
    }

    void TearDown() override
    {
        // terminate PRD thread
        ASSERT_EQ(StdReturnType::OK, processDriver->cancel());
        ASSERT_EQ(StdReturnType::OK, processDriver->join());

        fgIds.clear();
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
    }

    /*! \brief  Sets up the stuff shared by all tests in this test case.
    *
    * Google Test will call Foo::SetUpTestCase() before running the first
    * test in test case Foo.  Hence a sub-class can define its own
    * SetUpTestCase() method to shadow the one defined in the super class
    */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
    *
    * Google Test will call Foo::TearDownTestCase() after running the last
    * test in test case Foo.  Hence a sub-class can define its own
    * TearDownTestCase() method to shadow the one defined in the super class
    */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }

    Mock_IAppInstPropertiesAccessor mockPropertiesAccessor;
    Mock_ICriticalError mockCriticalError;
    Mock_IApplicationError mockAppError;
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_ITimeout mockTimeout;
    Mock_IFileDescriptor mockIFileDescriptor;
    Mock_IProcessFd mockIProcessFd;
    Mock_IExecInstanceStaticDataAccessor mockIExecInstanceStaticDataAccessor;
    Mock_ISecurityPolicy mockSecurityPolicy;
    Mock_IProcess mockProcess;
    Mock_IAppInstanceLauncherNotificator notificator;
    std::unique_ptr<Mock_ManifestFrontEnd> mock_manifestFrontEnd;

    const AppInstId appInstId = static_cast<AppInstId>(42);
    utils::Pipe local_pipe{};
    int fd[2];
    uint32_t val{0U};

    exm::FuncGroupIds fgIds{};
    exm::FuncGroupId fgId = static_cast<exm::FuncGroupId>(43);

    utils::ITimeout* timeout = &mockTimeout;
    std::unique_ptr<exm::prd::ProcessDriver> processDriver;
    std::unique_ptr<exm::apl::ApplicationLauncher> appLauncher;
    ses::SesReporter sesrepObject;

    bool testThreadCanBeUnblocked{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
};

TEST_F(PRD_APL_CT, spawn_terminate_terminateForced)
{
    // For blocking the thread
    std::unique_lock<std::mutex> testLock(testMutex);

    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};
    exm::apl::ApplicationInstance appInstance;

    // ----------------- related to StartAppInst for testing spawn -----------------
    // from ProcessDriverBase::fill_spawn_param which is called from ProcessDriverBase::get_parameters <- ProcessDriver::spawn
    EXPECT_CALL(mockIExecInstanceStaticDataAccessor, GetProcessStaticAttributes(_, _, _))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                (void)listEnvAndArg;
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = appInstId;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                attributes.execInstAttrinfo.set_qnx_secpol_type("SecPolA_t");
                return StdReturnType::OK;
            }));

    // from inside initiateStartInternal method
    EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).WillOnce(Return(false));

    // StartAppInst related to APL contains an ApplicationInstance which would call Initialize method from Timeout
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(timeout), Return(StdReturnType::OK)));

    // from accessAppConfig method called via initiateStartInternal method
    EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppDependencies(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppResolvers(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // from ApplicationInstance::setStateInitializingIfPossible
    EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _)).Times(2).WillRepeatedly(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _)).Times(2).WillRepeatedly(Return(StdReturnType::OK));

    // from StateReporter::InsertProcess
    EXPECT_CALL(mockIFileDescriptor, SetProcessEnv(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

#ifdef __QNX__
    // from ProcessDriver::spawn -> ProcessDriver::set_spawn_attributes -> ProcessDriver::set_spawn_attributes_security
    utils::Mutex fd_guard;
    EXPECT_CALL(mockIProcessFd, getServerGuard()).Times(1).WillOnce(ReturnRef(fd_guard));
    EXPECT_CALL(mockSecurityPolicy, getQNXSecpol(_, _, _)).WillOnce(::testing::Return(StdReturnType::OK));
#endif

    // from ProcessDriver::spawn
    EXPECT_CALL(mockIProcessFd, LockServer()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mockIProcessFd, ReleaseServer()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(mockIProcessFd, GetProcessEnv(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

#ifdef __QNX__
    // from ProcessDriver::spawn -> ProcessDriver::set_spawn_attributes -> ProcessDriver::set_spawn_attributes_security
    EXPECT_CALL(*mockposix::g_mockPosix, posixSpawnMock(_, _, _, _, _, _)).WillOnce(Return(0));
    // from ProcessDriver::HandleFileAndSpawn -> ProcessDriver::PostSpawnConfigAndContinue -> ProcessDriverBase::sendSignal
    EXPECT_CALL(*mockposix::g_mockPosix, killMock(0, 25)).Times(1);
#endif

    // from ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart -> initiateStartOperation ->
    // initiateStartInternal -> initializeIfPossibleInternal -> Operation::StartTimeout -> Timeout::Start_StartingTimeout
    EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // from ApplicationInstance::initiateStartOperation
    EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));

    // call ApplicationLauncher::StartAppInst
    ASSERT_EQ(StdReturnType::OK, appLauncher->StartAppInst(appInstId, &notificator));
    appInstance.setAppId(appInstId);

    // call running
    EXPECT_CALL(notificator, AppInstStatusChanged(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    appLauncher->running(appInstId);

    // ----------------- related to StopAppInst for testing terminate -----------------
    // ApplicationInstance::initiateStop -> ApplicationInstance::initiateStopInternal -> ApplicationInstance::terminateIfPossible ->
    // Operation::StartTimeout -> Timeout::Start_StoppingTimeout -> Timeout::Start
    EXPECT_CALL(mockTimeout, Start(_, _, _))
            .Times(1)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }), Return(StdReturnType::OK)));

#ifdef __QNX__
    // ApplicationInstance::terminateIfPossible -> ProcessDriver::terminate -> ProcessDriverBase::sendSignal
    EXPECT_CALL(*mockposix::g_mockPosix, killMock(0, 15)).Times(1);
#endif
    // call ApplicationLauncher::StopAppInst
    ASSERT_EQ(StdReturnType::OK, appLauncher->StopAppInst(appInstId, &notificator));

    // ----------------- related to TimeoutNotification for testing terminateForced -----------------
#ifdef __QNX__
    // from ProcessDriver::HandleFileAndSpawn -> ProcessDriver::PostSpawnConfigAndContinue -> ProcessDriverBase::sendSignal
    EXPECT_CALL(*mockposix::g_mockPosix, killMock(0, 9)).Times(1);
#endif

    // Let previous actions be fulfilled
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }

    // the report comes from ApplicationInstance:TimeoutNotification when the operation == IOperation::Type::STOPPING
    EXPECT_CALL(mockAppError, report(_, _, _)).Times(1);
    // Call ApplicationLauncher::TimeoutNotification for testing terminateForced
    appLauncher->TimeoutNotification(static_cast<void*>(&appInstance));
}

} // namespace testing
} // namespace exm