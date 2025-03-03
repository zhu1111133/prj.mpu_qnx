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
/// @file      PRD_MFE_CT.cpp
/// @brief     Component test for the IExecInstanceStaticDataAccessor.hpp
///            and IResourceGroupStaticDataAccessor.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <thread>
#include <mutex>
#include <condition_variable>

// > includes for mocks
#include "cfgldr/ConfigGetter.hpp" // this is a mock
#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "Mock_ExmFlatCfg.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IProcessFd.hpp"
#include "Mock_IFileDescriptor.hpp"
#include "Mock_IMutex.hpp"
#include "Mock_ISecurityPolicy.hpp"
#include "Mock_IProcess.hpp"
#include "Mock_IConfigLoaderDriver.hpp"
#include "MockPosix.hpp"

// > includes for real classes/objects
#include "utils/DaemonMemoryPool.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "prd/ProcessDriver.hpp"
#include "prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "prd_base/IResourceGroupStaticDataAccessor.hpp"
#include "UnrecoverableStateAccessor.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;
#ifdef __QNX__
using ::testing::SetErrnoAndReturn;
#endif
using ::testing::InvokeWithoutArgs;

namespace mockposix
{
std::unique_ptr<MockPosix> g_mockPosix;
} // namespace mockposix

namespace exm
{

namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter;
std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;
} // namespace cfgldr

namespace testing
{

class PRD_MFE_CT : public ::testing::Test
{
public:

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

    PRD_MFE_CT()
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

        // real MFE unique_ptr instance (created as unique_ptr to be able to EXPECT_CALL before its creation)
        manifestFrontEnd = std::make_unique<exm::mfe::ManifestFrontEnd>(mockMutex);

        // real interfaces
        exm::prd::IExecInstanceStaticDataAccessor& execInstanceStaticDataAccessor(*manifestFrontEnd);
        exm::prd::IResourceGroupStaticDataAccessor& resourceGroupStaticDataAccessor(*manifestFrontEnd);

        // real PRD unique_ptr instance (created as unique_ptr due to creation order of the real MFE and interfaces)
        processDriver = std::make_unique<exm::prd::ProcessDriver>(
                mockCriticalError, mockIProcessFd, mockIFileDescriptor, execInstanceStaticDataAccessor, resourceGroupStaticDataAccessor);

        unrecoverableStateHolder.create(0240U);
    }

    ~PRD_MFE_CT()
    {
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
        manifestFrontEnd = nullptr;
        processDriver = nullptr;
    }

    void SetUp() override
    {
        // ConfigGetter mock pointer for redirecting real method calls to mocks (same approach as FlatBufferParser)
        exm::cfgldr::g_mockConfigGetter = std::make_unique<exm::cfgldr::ConfigGetter>(mockConfigLoaderDriver);
        // mock pointer for redirecting real posix calls to mocks
        mockposix::g_mockPosix = std::make_unique<mockposix::MockPosix>();

        testThreadCanBeUnblocked = false;
    }

    void TearDown() override
    {
        exm::cfgldr::g_mockConfigGetter = nullptr;
        mockposix::g_mockPosix = nullptr;
    }

    Mock_ICriticalError mockCriticalError;
    Mock_IFileDescriptor mockIFileDescriptor;
    Mock_IMutex mockMutex;
    Mock_IProcessFd mockIProcessFd;
    Mock_IProcess mockProcess;
    Mock_ISecurityPolicy mockSecurityPolicy;
    Mock_IConfigLoaderDriver mockConfigLoaderDriver;

    const AppInstId appInstId = static_cast<AppInstId>(0);
    std::unique_ptr<exm::mfe::ManifestFrontEnd> manifestFrontEnd;
    std::unique_ptr<exm::prd::ProcessDriver> processDriver;

    bool testThreadCanBeUnblocked{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

TEST_F(PRD_MFE_CT, GetProcessStaticAttributes_GetAppInfo)
{
    // For blocking the thread until ProcessDriverBase::routine can fulfill its actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // Register a dummy app instance
    exm::ldr::ILoaderRegistrar& reg(*manifestFrontEnd);
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");
    reg.registerInstance(instance);

    // process static attribute to be got
    const char* path = "/proc/boot/ls";
    const char* exename = "ls";
    const char* appcwd = "/proc/boot/";
    const char* envstr = "env=abc";
    utils::ProcessStaticAttributes attr;
    attr.execPath.TrySetNonEmptyStr(path);
    attr.execName.TrySetNonEmptyStr(exename);
    attr.execCwd.TrySetNonEmptyStr(appcwd);
    attr.argvCount = 1;
    attr.envCount = 1;
    attr.appId = appInstId;
    attr.execInstAttrinfo.set_credentials(123u, 456u);
    utils::vector<const char*, 24U> argvec;
    argvec.try_push_back(path);
    attr.execArgv = argvec.data();
    utils::vector<const char*, 6U> env;
    env.try_push_back(envstr);
    attr.execEnvVars = env.data();

    // appInfo
    utils::ApplicationInfo appInfo;

#ifdef __QNX__
    pid_t dummyPid = static_cast<pid_t>(0);
#elif __linux__
    pid_t dummyPid = static_cast<pid_t>(1);
#endif

    // Set up struct containing signal information
    siginfo_t info;
    info.si_signo = SIGCHLD; // child process
    info.si_code = CLD_EXITED;
    info.si_status = EXIT_SUCCESS; // mock successful termination
    info.si_pid = dummyPid;

    // waitid is continuously called inside ProcessDriverBase::routine to monitor/handle process termination
    // Here, we set the mock expectation so that routine immediately goes to handle process termination (waitid returns 0)
    // However, since the process is only spawned after the spawn() call further below, the routine
    // will report error for a while since the appId can't be found (check happens in ProcessDriverBase::handleTermination)
    // Once spawn() executes and the appId is set, ProcessDriverBase::handleTermination will proceed as usual
    EXPECT_CALL(mockCriticalError, report(_)).WillRepeatedly(Return());
    EXPECT_CALL(*mockposix::g_mockPosix, waitidMock(_, _, _, _)).WillRepeatedly(DoAll(SetArgPointee<2>(info), Return(0)));

    // ProcessDriver::spawn -> ProcessDriverBase::get_parameters -> ProcessDriverBase::fill_spawn_param
    // -> IExecInstanceStaticDataAccessor::GetProcessStaticAttributes (ManifestFrontEnd::GetProcessStaticAttributes)
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetStaticAttrMock(_, _, _, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<1>(attr), Return(StdReturnType::OK)));

    // ProcessDriver::spawn -> StateReporter::PrepareProcess -> StateReporter::InsertProcess
    EXPECT_CALL(mockIFileDescriptor, SetProcessEnv(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

#ifdef __QNX__
    // ProcessDriver::spawn -> ProcessDriver::HandleFileAndSpawn -> ProcessDriver::AtomicallySpawnProcess
    EXPECT_CALL(*mockposix::g_mockPosix, chdirMock(_)).WillRepeatedly(Return(0));
    EXPECT_CALL(*mockposix::g_mockPosix, posixSpawnMock(_, _, _, _, _, _)).WillOnce(Return(0));
#elif __linux__
    // ProcessDriver::spawn
    EXPECT_CALL(*mockposix::g_mockPosix, accessMock(_, _)).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*mockposix::g_mockPosix, forkMock()).Times(1).WillOnce(Return(dummyPid));
#endif

    // ProcessDriver::spawn
    EXPECT_CALL(mockIProcessFd, GetProcessEnv(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockIProcessFd, LockServer()).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockIProcessFd, ReleaseServer()).Times(1).WillOnce(Return(StdReturnType::OK));

    // ProcessDriverBase::routine -> ProcessDriverBase::handleTermination
    // -> IExecInstanceStaticDataAccessor::GetAppInfo (ManifestFrontEnd::GetAppInfo)
    EXPECT_CALL(*exm::cfgldr::g_mockConfigGetter, GetAppInfoMock(_, _, _))
            .Times(1)
            .WillOnce(
                    DoAll(SetArgReferee<1>(appInfo),
                          InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }),
                          Return(StdReturnType::OK)));

    // Start PRD thread
    ASSERT_EQ(StdReturnType::OK, processDriver->start(&mockProcess, &mockSecurityPolicy));

    // Spawn the dummy app instance (after this call, ProcessDriverBase::handleTermination inside routine can proceed as usual)
    // ProcessDriver::spawn -> ProcessDriverBase::get_parameters -> ProcessDriverBase::fill_spawn_param
    // -> IExecInstanceStaticDataAccessor::GetProcessStaticAttributes (ManifestFrontEnd::GetProcessStaticAttributes)
    ASSERT_EQ(StdReturnType::OK, processDriver->spawn(appInstId, true));

    // Let ProcessDriverBase::routine fulfill its actions
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        // expect (not assert) so that the thread can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }

    // Stop PRD thread
    ASSERT_EQ(StdReturnType::OK, processDriver->cancel());
    ASSERT_EQ(StdReturnType::OK, processDriver->join());
}

#ifdef __QNX__
TEST_F(PRD_MFE_CT, GetWindowSize_GetNumberOfResourceGroups_GetResourceGroup)
{
    // ProcessDriverBase::routine
    EXPECT_CALL(*mockposix::g_mockPosix, waitidMock(_, _, _, _)).WillRepeatedly(SetErrnoAndReturn(ECHILD, -1));

    // ProcessDriverBase::start -> ProcessDriverBase::initResourceGroups
    // -> ProcessDriver::initResourceGroupOsService -> ManifestFrontEnd::GetWindowSize -> ResourceGroupData::GetWindowSize

    // ProcessDriverBase::start -> ProcessDriverBase::initResourceGroups
    // -> ProcessDriver::initAllResourceGroups -> ManifestFrontEnd::GetNumberOfResourceGroups
    // -> ResourceGroupData::GetNumberOfResourceGroups

    // ProcessDriverBase::start -> ProcessDriverBase::initResourceGroups
    // -> ProcessDriver::initAllResourceGroups -> ManifestFrontEnd::GetResourceGroup
    // -> ResourceGroupData::GetResourceGroup

    // Start PRD thread
    ASSERT_EQ(StdReturnType::OK, processDriver->start(&mockProcess, &mockSecurityPolicy));

    // Let ProcessDriverBase::routine fulfill its actions
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Stop PRD thread
    ASSERT_EQ(StdReturnType::OK, processDriver->cancel());
    ASSERT_EQ(StdReturnType::OK, processDriver->join());
}
#endif

} // namespace testing
} // namespace exm