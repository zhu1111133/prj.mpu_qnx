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
/// @file      ProcessDriverQNX_UT.cpp
/// @brief     Unit tests for the ProcessDriverQNX class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#include "fds/FileDescriptorServer.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInfo.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"

#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_ISecurityPolicy.hpp"

#include "function_replacement/Process.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Unistd.hpp"
#include "function_replacement/RLimit.hpp"
#include "function_replacement/SchedCtl.hpp"
#include "function_replacement/Signal.hpp"
#include "TestMacros.hpp"

#include "TestLogger.hpp"
#include "TestMacros.hpp"
#include "SecurityPolicy.cpp"
#include "ara/core/string.h"
#include "UnrecoverableStateAccessor.hpp"

#define protected public
#define private public

#include "prd/ProcessDriver.hpp"
#include "utils/DaemonMemoryPool.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace prd
{
class ProcessDriverQNX_Test : public ProcessDriver
{
public:
    ProcessDriverQNX_Test(
            rep::ICriticalError& rep,
            fds::IProcessFd& procFd,
            fds::IFileDescriptor& fdGetter,
            IExecInstanceStaticDataAccessor& stat,
            IResourceGroupStaticDataAccessor& resGrpstat)
            : ProcessDriver::ProcessDriver(rep, procFd, fdGetter, stat, resGrpstat)
    {
        unrecoverableStateHolder.create(0240U); // init shared memory
    }

    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};
} // namespace prd

namespace testing
{

/// @brief   Fixture for component testing of the ProcessDriverQNX

/// @page ProcessDriverQNX_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ProcessDriverQNX_UT
///      :id: TS_UT_ProcessDriverQNX
///      :status: accepted
///      :tests: SC_EXM_PRD_QNX
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of ProcessDriverQNX_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ProcessDriverQNX_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDriverQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDriverQNX_UT
class ProcessDriverQNX_UT : public ::testing::Test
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

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        logger.resetLock();

        ::testing::Mock::VerifyAndClearExpectations(&m_error);
        ::testing::Mock::VerifyAndClearExpectations(&m_procFd);
        ::testing::Mock::VerifyAndClearExpectations(&m_fileDsc);
        ::testing::Mock::VerifyAndClearExpectations(&m_stat);

        EXPECT_CALL(m_procFd, GetProcessEnv(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Invoke([](AppInstId, const char** envVarList, uint32_t) {
                    envVarList[0] = "envVar";
                    envVarList[1] = nullptr;

                    return StdReturnType::OK;
                }));

        EXPECT_CALL(m_procFd, LockServer()).WillRepeatedly(::testing::Return(StdReturnType::OK));
        EXPECT_CALL(m_procFd, ReleaseServer()).WillRepeatedly(::testing::Return(StdReturnType::OK));
        ON_CALL(m_procFd, getServerGuard()).WillByDefault(::testing::ReturnRef(fd_guard));

        // windows size default is 100 ms
        ON_CALL(m_resGrpstat, GetWindowSize()).WillByDefault(::testing::Return(100));

        // default is one resource group
        ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(::testing::Return(1));

        ON_CALL(m_resGrpstat, GetResourceGroup(::testing::_, ::testing::_))
                .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                    // default is min budget 100% and max utilization 100%
                    rgrp.SetResourceBudget(100, 100);

                    rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                    rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                    return StdReturnType::OK;
                }));

        EXPECT_CALL(m_fileDsc, GetNewPipe(::testing::_))
                .WillRepeatedly(::testing::Invoke(
                        &server,
                        static_cast<StdReturnType (fds::FileDescriptorServer::*)(utils::Pipe&)>(&fds::FileDescriptorServer::GetNewPipe)));

        EXPECT_CALL(m_fileDsc, GetNewPipe(::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Invoke(
                        &server,
                        static_cast<StdReturnType (fds::FileDescriptorServer::*)(
                                utils::Pipe&, AppInstId, fds::IFileDescriptor::PipeInheritance, const char*)>(
                                &fds::FileDescriptorServer::GetNewPipe)));

        EXPECT_CALL(m_error, report(::testing::_)).WillRepeatedly(::testing::Invoke([](const rep::ICriticalError::CriticalError errortype) {
            (void)errortype;
            const ara::core::String log_message = "Critical Error";
            DEBUG_ERROR_F(log_message.c_str());
        }));
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        logger.resetLock();
    }

    utils::Mutex fd_guard;

    Mock_ICriticalError m_error;
    Mock_IProcessFd m_procFd;
    Mock_IFileDescriptor m_fileDsc;
    Mock_IExecInstanceStaticDataAccessor m_stat;
    Mock_IResourceGroupStaticDataAccessor m_resGrpstat;

    Mock_IExecInfo m_iexecinfo;

    Mock_IProcess m_proc;
    Mock_ISecurityPolicy m_secpol;

    fds::FileDescriptorServer server;
    prd::ProcessDriverQNX_Test prd_qnx{m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
};

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for destructor coverage**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, CallD0Destructor)
{
    prd::ProcessDriver* prd = new prd::ProcessDriver{m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
    delete prd;
    prd = nullptr;
    delete prd;
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, InvalidAppInstIdSpawnFail)
{
    // invalid AppInstId
    StdReturnType result;
    result = prd_qnx.spawn(AppInstId::INVALID, true);
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing get_parameters()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, GetParameterSpawnFail)
{
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing get_parameters()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSpawnFail)
{
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing process preparation**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnPrepareProcessFail)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/proc/boot/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/proc/boot/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                attributes.execInstAttrinfo.set_credentials(0, 0);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result); // Fails because process was not started

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn Success for non reporting Process**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnSuccessForNonReportingProcess)
{

    // tests failing since location of ls is different in the qnx7.1 image
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    ON_CALL(m_proc, GetApplicationState(::testing::Eq(AppInstId::FIRST_VALID_ID))).WillByDefault(::testing::Return(2));

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn Success for non reporting Process**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnSuccessForNonReportingProcessWithOneSingleEBADF)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    FailPosixSpawnIn(1);
    errno = EBADF;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    ON_CALL(m_proc, GetApplicationState(::testing::Eq(AppInstId::FIRST_VALID_ID))).WillByDefault(::testing::Return(2));

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with failing chdir**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithWrongChdir)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "Not a path #+~|<^^^°!$%&/()=";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn Success for reporting Process**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnSuccessForReportingProcess)
{
    // test failing as location of ls is different in qnx 7.1 image
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

#if 0

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails due to PostSpawnConfigAndContinue**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnPostSpawnConfigAndContinueFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0,0);
                attributes.execInstAttrinfo.SetResourceGroup(static_cast<ResourceGroupId>(1));
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);

    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    // Process has not been started (SIGCONT) yet and is still in HALT mode.
    prd_qnx.PostSpawnConfigAndContinue(AppInstId::FIRST_VALID_ID,ResourceGroupId::MACHINE_RESOURCEGROUP_ID,false);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for SpawnLogLockFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnLogLockFails)
{
    EXPECT_CALL(m_error, report(::testing::_))
            .Times(1);
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0,0);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    logger.LockFails();

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

// Problem 469178: if something goes wrong AFTER a succesful posix_spawn(),
// then we may have zombie processes running around.
#if 0 // commenting it out for now as this test times out, will be checked as part of Problem WI
//https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/5144
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for SpawnLogUnLockFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnLogUnlockFails)
{

    EXPECT_CALL(m_error, report(::testing::_))
            .Times(1);
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    char* path = "/proc/boot/ls";
    char* exename = "ls";
    char* appcwd = "/proc/boot/";
    char* envstr = "env=abc";
    utils::ProcessStaticAttributes attr;
    attr.execPath.TrySetNonEmptyStr(path);
    attr.execName.TrySetNonEmptyStr(exename);
    attr.execCwd.TrySetNonEmptyStr(appcwd);
    attr.argvCount = 1;
    attr.envCount = 1;

    utils::vector<char*, 24U>argvec;

    argvec.try_push_back(path);

    utils::vector<char*, 6U> env;
    env.try_push_back(envstr);

    attr.execArgv = argvec.data();

    attr.execEnvVars = env.data();

    attr.appId = AppInstId::FIRST_VALID_ID;

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce
        (::testing::DoAll
        (::testing::SetArgReferee<4>(attr),
        (::testing::Return(StdReturnType::OK))));


    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    logger.UnlockFails();

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    /*
    pid_t pid = 0;
    ASSERT_EQ(prd_qnx.iexecinfo->getPid(AppInstId::FIRST_VALID_ID, pid), StdReturnType::OK);
    kill(pid, SIGKILL);
    */

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when nullptr is specified in argv**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnArgvIsNullptr)
{

    std::string exename = "ls";
    std::string path = "/bin/ls";
    std::string appcwd = "/bin/";
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = nullptr;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    // Fail LockServer because it shouldn't spawn
    EXPECT_CALL(m_procFd, LockServer()).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when argv[0] doesn't include slash**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnArgvNoSlash)
{

    std::string path = "ls"; // it doesn't include slash
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"ls"}; // it doesn't include slash
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    // Fail LockServer because it shouldn't spawn
    EXPECT_CALL(m_procFd, LockServer()).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when uid , gid  is not set **
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnFaildWithInvalidUidGid)
{

    // test failing as location of ls is different in qnx 7.1 image
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing LockServer**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnLockServerFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, LockServer()).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing ReleaseServer**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnReleaseServerFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string exename = "ls";
    std::string path = "/bin/ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, ReleaseServer()).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing GetProcessEnv**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnGetProcessEnvFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, GetProcessEnv(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with non-existing secpol**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolButNoTranslationInterfaceAvailable)
{

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("NonExistentSecPol");
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, nullptr);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with secpol where translation interface fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolButNoTranslationInterfaceFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("NonExistentSecPol");
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

#include <secpol/secpol.h>
#if 0 // tests failing due to missing secpol in qnx7.1 imagw
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case to check spawn with secpol successfully**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolSuccess)
{
    //
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([](utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
           {
               LOCK(guard, "error while locking", StdReturnType::FATAL_ERROR);

                //open the security policy file if available
                secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
                if( nullptr == secpolFileHandler )
                {
                    printf("failed to find secpol\n");
                    return StdReturnType::FATAL_ERROR;
                }

                type_id = secpol_get_type_id( secpolFileHandler, secpolname );
                if( SECPOL_INVALID_TYPE == type_id )
                {
                    printf("failed to find policy typename: '%s'\n", secpolname );
                    return StdReturnType::FATAL_ERROR;
                }

                if( nullptr != secpolFileHandler )

                {
                    secpol_close(secpolFileHandler);
                }

                printf("succeeded to find policy typename: '%s'\n", secpolname );

                return StdReturnType::OK;
            }));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test);
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0,0);
                attributes.execInstAttrinfo.set_qnx_secpol_type("SecPolA_t");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with secpol security attributes when setting type id fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolSetTypeIdFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([](utils::IMutex& guard, const char* secpolname, uint32_t& type_id) {
                LOCK(guard, "error while locking", StdReturnType::FATAL_ERROR);

                // open the security policy file if available
                secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
                if (nullptr == secpolFileHandler)
                {
                    printf("failed to find secpol\n");
                    return StdReturnType::FATAL_ERROR;
                }

                type_id = secpol_get_type_id(secpolFileHandler, secpolname);
                if (SECPOL_INVALID_TYPE == type_id)
                {
                    printf("failed to find policy typename: '%s'\n", secpolname);
                    return StdReturnType::FATAL_ERROR;
                }

                if (nullptr != secpolFileHandler)
                {
                    secpol_close(secpolFileHandler);
                }
                return StdReturnType::OK;
            }));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("SecPolA_t");
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    FailPosixSpawnattrSettypeidIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Getxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrGetxflagsFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Getxflags fails
    FailPosixSpawnattrGetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Setxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetxflagsFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Setxflags fails
    FailPosixSpawnattrSetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Setrunmask fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetrunmaskFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Setrunmask fails
    FailPosixSpawnattrSetrunmaskIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);
    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Setcred fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetcredFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // setcred fails
    FailPosixSpawnattrSetcredIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when init fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrInitFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));
    StdReturnType result;

    // init fails
    FailPosixSpawnattrInitIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setschedparam fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetschedparamFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // set scheduling parameters fails
    FailPosixSpawnattrSetschedparamIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setschedpolicy fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetschedpolicyFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // set sched policy fails
    FailPosixSpawnattrSetschedpolicyIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setpgroup fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetpgroupFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // set pgroug fails
    FailPosixSpawnattrSetpgroupIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Getflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrGetflagsFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // getflags fails
    FailPosixSpawnattrGetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetflagsFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Set flags fails
    FailPosixSpawnattrSetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn with invalid ExecInfo**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnFailsInvalidExecInfo)
{
    // fails because iexecinfo is nullptr
    prd::spawn_param params;
    posix_spawnattr_t attr;
    prd_qnx.iexecinfo = nullptr;
    StdReturnType result = prd_qnx.AtomicallySpawnProcess(params, attr);
    ASSERT_EQ(result, StdReturnType::FATAL_ERROR);
}

#if 0

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check atomic spawn fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0,0);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // posix_spawn() fails
    FailPosixSpawnIn(1);
    errno = EBADE; // we want to be sure, that this is not EBADF (Bad file descriptor)
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check atomic spawn fails when adding close file action.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnFailsWhenAddingCloseFileActions)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));
    EXPECT_CALL(m_procFd, GetProcessEnv(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([](AppInstId, const char** envVarList, uint32_t) {
                envVarList[0] = "envVar";
                envVarList[1] = nullptr;

                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    FailPosixSpawnFileActionsAddCloseIn(1);
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails when ExecInfo mutex locking fails.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnFailsWhenExecInfoMutexLockingFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string exename = "ls";
    std::string path = "/bin/ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    FailLockingIn(1);
    EXPECT_NE(StdReturnType::OK, prd_qnx.execinfo.getMutex().Lock());

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when posix_spawn_file_actions_destroy fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PosixSpawnFileActionsFail)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string exename = "ls";
    std::string path = "/bin/ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // posix_spawn_file_actions_destroy() fails
    FailPosixSpawnFileActionsDestroyIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when posix_spawn_file_actions_init fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PosixSpawnFileActionsInit)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));
    StdReturnType result;
    // posix_spawn_file_actions_init() fails
    FailPosixSpawnFileActionsInitIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when sendSignal(SIGCONT) fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PosixSpawnPostSpawnConfigAndContinueFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string exename = "ls";
    std::string path = "/bin/ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));
    StdReturnType result;
    // PostSpawnConfigAndContinue() -> sendSignal() fails
    FailKillIn(1);

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    ON_CALL(m_proc, GetApplicationState(::testing::Eq(AppInstId::FIRST_VALID_ID))).WillByDefault(::testing::Return(2));

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // process is spawned and held, so it shall be killed.
    result = prd_qnx.terminateForced(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when chdir_guard.Lock fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, xfail_PosixSpawnChdir_guard)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    std::string exename = "ls";
    std::string path = "/bin/ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));
    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    ON_CALL(m_proc, GetApplicationState(::testing::Eq(AppInstId::FIRST_VALID_ID))).WillByDefault(::testing::Return(2));

    // destroy chdir_guard
    prd_qnx.chdir_guard.~Mutex();

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check that PostSpawnConfigAndContinue returns FATAL_ERROR if resource group id does not exist**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PostSpawnConfigAndContinueGetResourceGroupDynIndex)
{

    StdReturnType result = prd_qnx.PostSpawnConfigAndContinue(AppInstId::FIRST_VALID_ID, static_cast<ResourceGroupId>(1), false);
    ASSERT_EQ(StdReturnType::FATAL_ERROR, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check that PostSpawnConfigAndContinue returns error if getPid call fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PostSpawnConfigAndContinueGetPid)
{

    ASSERT_OK(prd_qnx.initResourceGroupOsService());
    ASSERT_OK(prd_qnx.initAllResourceGroups());

    // Mock execinfo
    prd_qnx.iexecinfo = &m_iexecinfo;
    EXPECT_CALL(m_iexecinfo, getPid(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    StdReturnType result = prd_qnx.PostSpawnConfigAndContinue(AppInstId::FIRST_VALID_ID, ResourceGroupId::MACHINE_RESOURCEGROUP_ID, false);
    ASSERT_NE(StdReturnType::OK, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check that PostSpawnConfigAndContinue returns error if SchedCtl call fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PostSpawnConfigAndContinueSchedCtl)
{

    ASSERT_OK(prd_qnx.initResourceGroupOsService());
    ASSERT_OK(prd_qnx.initAllResourceGroups());

    // Mock execinfo
    prd_qnx.iexecinfo = &m_iexecinfo;
    EXPECT_CALL(m_iexecinfo, getPid(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    // SchedCtl fails
    FailSchedCtl(1);

    StdReturnType result = prd_qnx.PostSpawnConfigAndContinue(AppInstId::FIRST_VALID_ID, ResourceGroupId::MACHINE_RESOURCEGROUP_ID, false);
    ASSERT_NE(StdReturnType::OK, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check that PostSpawnConfigAndContinue returns error if kill call fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PostSpawnConfigAndContinueSendSignal)
{

    ASSERT_OK(prd_qnx.initResourceGroupOsService());
    ASSERT_OK(prd_qnx.initAllResourceGroups());

    // Mock execinfo
    prd_qnx.iexecinfo = &m_iexecinfo;
    EXPECT_CALL(m_iexecinfo, getPid(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    // sendSignal() fails
    FailKillIn(1);

    StdReturnType result = prd_qnx.PostSpawnConfigAndContinue(AppInstId::FIRST_VALID_ID, ResourceGroupId::MACHINE_RESOURCEGROUP_ID, false);
    ASSERT_NE(StdReturnType::OK, result);
}

#if 0 // test failing in qnx 7.1 image: to be looked into if it has a link to missing test data
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case to check successful spawn with failing lock**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SuccessWithLockFailBeforeHandleFileAndSpawn)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0,0);
                return StdReturnType::OK;
            }));

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    // This number may need to be changed if the source code has changed.
    // At this point of time, a total of 37 lock will be made thread local
    // before the interesting lock happens. Many of these locks happen in
    // gtest etc. so this number is also dependent on external libraries
    // The 38th lock is the lock before HandleFileAndSpawn()
    FailLockingInThreadLocal(39);
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when the state reporter fails. A state reporter fail is provoked in this test by an lock fail**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, StateReporterFails)
{
    // Story 448384: fix with a mutex mock
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail resetPid**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, FailResetPid)
{
    // Story 448384: fix
    // Story 448384: replace by a mock!!!
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Terminate**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, Terminate)
{
    StdReturnType result;
    result = prd_qnx.terminate(AppInstId::INVALID, true);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    result = prd_qnx.terminateForced(AppInstId::INVALID, true);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ScopedSetGroups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, TestScopedSetGroups)
{
    prd::spawn_param spawn_parameters;
    StdReturnType retVal = spawn_parameters.instattr.push_supplementary_group(0);
    ASSERT_EQ(StdReturnType::OK, retVal);

    retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&] { return StdReturnType::OK; });

    ASSERT_EQ(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ScopedSetGroups switch user groups for application failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, TestScopedSetGroupsSwitchUserGroupsForApplicationFailed)
{
    prd::spawn_param spawn_parameters;
    StdReturnType retVal = spawn_parameters.instattr.push_supplementary_group(0);
    ASSERT_EQ(StdReturnType::OK, retVal);

    FailSetGroupsIn(1);
    retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&] { return StdReturnType::OK; });

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ScopedSetGroups Switch user groups back for exm failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, TestScopedSetGroupsSwitchUserGroupsBackForExmFailed)
{
    prd::spawn_param spawn_parameters;
    StdReturnType retVal = spawn_parameters.instattr.push_supplementary_group(0);
    ASSERT_EQ(StdReturnType::OK, retVal);

    FailSetGroupsIn(2);
    retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&] { return StdReturnType::OK; });

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ScopedSetGroups remove user groups for application failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, TestScopedSetGroupsRemoveUserGroupsForApplicationFailed)
{
    prd::spawn_param spawn_parameters;
    auto no_of_groups = static_cast<Integer>(spawn_parameters.instattr.get_ngroups());
    ASSERT_EQ(no_of_groups, 0);

    FailSetGroupsIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&] { return StdReturnType::OK; });

    ASSERT_NE(StdReturnType::OK, retVal);
}

#if 0 // tests failing on qnx 7.1 with seg fault: because of users and group data currently not present in qnx image
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for successful call to ScopedSetGroups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetGroups_setgroupsPasses)
{
    prd::spawn_param spawn_parameters;
    constexpr uint32_t MAX_GRP = 1;
    gid_t glist[MAX_GRP] = {0};
    spawn_parameters.instattr.set_credentials(0,0,MAX_GRP,glist);
    const char* exename = "name";
    spawn_parameters.execArgv[0] = const_cast<char*>(exename);
    prd_qnx.exm_credentials.setCredentials(0,0,MAX_GRP,glist);

    EXPECT_CALL(m_error, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(0);

    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_EQ(StdReturnType::OK, retVal);
}
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for call to ScopedSetGroups correctly handling failure to set groups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetGroups_setgroupsFails)
{
    prd::spawn_param spawn_parameters;
    constexpr uint32_t MAX_GRP = 1;
    gid_t glist[MAX_GRP] = {0};
    spawn_parameters.instattr.set_credentials(0,0,MAX_GRP,glist);
    const char* exename = "name";
    spawn_parameters.execArgv[0] = const_cast<char*>(exename);
    prd_qnx.exm_credentials.setCredentials(0,0,MAX_GRP,glist);

    EXPECT_CALL(m_error, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(0);

    FailSetGroupsIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for call to ScopedSetGroups correctly handling failure to set groups on second set**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetGroups_secondSetgroupsFails)
{
    prd::spawn_param spawn_parameters;
    constexpr uint32_t MAX_GRP = 1;
    gid_t glist[MAX_GRP] = {0};
    FailSetGroupsIn(2);
    spawn_parameters.instattr.set_credentials(0,0,MAX_GRP,glist);
    const char* exename = "name";
    spawn_parameters.execArgv[0] = const_cast<char*>(exename);
    prd_qnx.exm_credentials.setCredentials(0,0,MAX_GRP,glist);

    EXPECT_CALL(m_error, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(1);

    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ScopedSetProcessLimits_GetExMProcessLimitsFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetProcessLimits_GetExMProcessLimitsFails)
{
    utils::ProcessLimits plimits;

    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE, 22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs), StdReturnType::OK);

    FailGetRlimitIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetProcessLimits(plimits, [&] { return StdReturnType::OK; });

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ScopedSetProcessLimits_SetProcessLimitsFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetProcessLimits_SetProcessLimitsFails)
{
    utils::ProcessLimits plimits;

    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE, 22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs), StdReturnType::OK);

    FailSetRlimitIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetProcessLimits(plimits, [&] { return StdReturnType::OK; });

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ScopedSetProcessLimits_SetExMProcessLimitsFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetProcessLimits_SetExMProcessLimitsFails)
{
    utils::ProcessLimits plimits;

    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE, 22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs), StdReturnType::OK);

    FailSetRlimitIn(2);
    StdReturnType retVal = prd_qnx.ScopedSetProcessLimits(plimits, [&] { return StdReturnType::OK; });

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initAllResourceGroups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroups)
{
    // default is one resource group
    ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(::testing::Return(3));

    ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 100% and max utilization 100%
                rgrp.SetResourceBudget(100, 100);

                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                rgrp.SetResourceGroupName("ResourceGroup00");
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                rgrp.SetResourceGroupName("ResourceGroup10");
                return StdReturnType::OK;
            }));

    ASSERT_OK(prd_qnx.initResourceGroupOsService());

    ASSERT_OK(prd_qnx.initAllResourceGroups());

    // Init in case group already exists
    ASSERT_OK(prd_qnx.initAllResourceGroups());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initAllResourceGroupsModifyResourceGroupFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroupsModifyResourceGroupFails)
{
    // default is one resource group
    ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(::testing::Return(3));

    ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 100% and max utilization 100%
                rgrp.SetResourceBudget(100, 100);

                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                rgrp.SetResourceGroupName("ResourceGroup01");
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                rgrp.SetResourceGroupName("ResourceGroup11");
                return StdReturnType::OK;
            }));

    ASSERT_OK(prd_qnx.initResourceGroupOsService());

    ASSERT_OK(prd_qnx.initAllResourceGroups());

    FailSchedCtl(1);

    // Init in case group already exists
    ASSERT_ERR(prd_qnx.initAllResourceGroups());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initAllResourceGroupsCreateResourceGroupFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroupsCreateResourceGroupFails)
{
    // default is one resource group
    ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(::testing::Return(3));

    ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 100% and max utilization 100%
                rgrp.SetResourceBudget(100, 100);

                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                rgrp.SetResourceGroupName("ResourceGroup02");
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                rgrp.SetResourceGroupName("ResourceGroup12");
                return StdReturnType::OK;
            }));

    ASSERT_OK(prd_qnx.initResourceGroupOsService());

    FailSchedCtl(1);

    ASSERT_ERR(prd_qnx.initAllResourceGroups());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initResourceGroupOsServiceFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initResourceGroupOsServiceFails)
{
    // default is one resource group
    ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(::testing::Return(3));

    ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 100% and max utilization 100%
                rgrp.SetResourceBudget(100, 100);

                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                rgrp.SetResourceGroupName("ResourceGroup03");
                return StdReturnType::OK;
            }));

    ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 1% and max utilization 1%
                rgrp.SetResourceBudget(1, 1);

                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                rgrp.SetResourceGroupName("ResourceGroup13");
                return StdReturnType::OK;
            }));

    FailSchedCtl(1);

    ASSERT_ERR(prd_qnx.initResourceGroupOsService());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check that initAllResourceGroups returns error if GetResourceGroup call fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroupsGetResourceGroupFails)
{
    // default is one resource group
    ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(::testing::Return(1));

    ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_))
            .WillByDefault(::testing::Invoke([](uint32_t index, utils::ResourceGroup& rgrp) {
                // default is min budget 100% and max utilization 100%
                rgrp.SetResourceBudget(100, 100);

                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                // return FATAL_ERROR
                return StdReturnType::FATAL_ERROR;
            }));

    ASSERT_ERR(prd_qnx.initAllResourceGroups());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check that set_spawn_attributes fails because isValidSchedulingParameters returns false**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, setSpawnAttributes_isValidSchedulingParameters)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;
    Integer const policy = SCHED_FIFO;
    Integer const priority = -1; // Priority Below Threshold
    inst_attributes.set_sched(policy, priority);

    FailPosixSpawnattrSetxflagsIn(1);
    ASSERT_EQ(prd_qnx.set_spawn_attributes(spawn_attributes, inst_attributes), StdReturnType::INVALID_ARGUMENTS);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check set_spawn_attributes_security fails while PosixSpawnattrSetxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSsecurity_posix_spawnattr_setxflags)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;

    int ret = posix_spawnattr_init(&spawn_attributes);
    ASSERT_EQ(ret, EOK);

    FailPosixSpawnattrSetxflagsIn(1);
    ASSERT_EQ(prd_qnx.set_spawn_attributes_security(spawn_attributes, inst_attributes), StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check set_spawn_attributes_security fails while PosixSpawnattrGetxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSsecurity_posix_spawnattr_getxflags)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;

    int ret = posix_spawnattr_init(&spawn_attributes);
    ASSERT_EQ(ret, EOK);

    FailPosixSpawnattrGetxflagsIn(1);
    ASSERT_EQ(prd_qnx.set_spawn_attributes_security(spawn_attributes, inst_attributes), StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check set_spawn_attributes_security fails while posix_spawnattr_settypeid fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSsecurity_posix_spawnattr_settypeid)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;
    inst_attributes.set_qnx_secpol_type("secpol");
    int ret = posix_spawnattr_init(&spawn_attributes);
    ASSERT_EQ(ret, EOK);
    // Mock secpol
    prd_qnx.secpol = &m_secpol;
    FailPosixSpawnattrSettypeidIn(1);
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    ASSERT_EQ(prd_qnx.set_spawn_attributes_security(spawn_attributes, inst_attributes), StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check set_spawn_attributes_security success**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSsecuritySuccess)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;
    inst_attributes.set_qnx_secpol_type("secpol");
    int ret = posix_spawnattr_init(&spawn_attributes);
    ASSERT_EQ(ret, EOK);
    // Mock secpol
    prd_qnx.secpol = &m_secpol;
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    ASSERT_EQ(prd_qnx.set_spawn_attributes_security(spawn_attributes, inst_attributes), StdReturnType::OK);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to cover failure of getcwd while creating object**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ProcessDriver_getcwd)
{
    Mock_ICriticalError m_error;
    Mock_IProcessFd m_procFd;
    Mock_IFileDescriptor m_fileDsc;
    Mock_IExecInstanceStaticDataAccessor m_stat;
    Mock_IResourceGroupStaticDataAccessor m_resGrpstat;

    FailGetcwdIn(1);
    prd::ProcessDriverQNX_Test::ProcessDriver test_obj{m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
    ASSERT_STREQ(test_obj.exm_dir, "");
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check AtomicallySpawnProcess fails while restoring exm current working directory**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnProcessChdirFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    // directSendSignal() fails
    FailKillIn(1);

    FailChdirIn(2);
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    // TODO: At the moment there is no way to kill the spawned process, because we do not know its pid. The QNX image does not provide the
    // necessary tools for getting it.
    // prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check AtomicallySpawnProcess fails while setting the pid**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnProcessSetPidUnsafeFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    // Mock execinfo
    utils::Mutex dummy;
    prd_qnx.iexecinfo = &m_iexecinfo;
    EXPECT_CALL(m_iexecinfo, getMutex()).WillRepeatedly(::testing::ReturnRef(dummy));
    EXPECT_CALL(m_iexecinfo, setPidUnsafe(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    // directSendSignal() fails
    FailKillIn(1);

    ASSERT_EQ(prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true), StdReturnType::FATAL_ERROR);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    // TODO: At the moment there is no way to kill the spawned process, because we do not know its pid. The QNX image does not provide the
    // necessary tools for getting it.
    // prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check AtomicallySpawnProcess fails while setting the SetLimits after posix_spawn()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnProcessspawnAfterSetLimitsFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes,
                prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_credentials(0, 0);
                listEnvAndArg.pEnvVars.try_push_back("/proc/boot/ls");
                listEnvAndArg.pOptions.try_push_back("env=abc");
                return StdReturnType::OK;
            }));

    // Mock execinfo
    utils::Mutex dummy;
    prd_qnx.iexecinfo = &m_iexecinfo;
    EXPECT_CALL(m_iexecinfo, getMutex()).WillRepeatedly(::testing::ReturnRef(dummy));

    utils::ProcessLimits plimits;
    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE, 22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs), StdReturnType::OK);
    FailSetRlimitIn(2);

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    // directSendSignal() fails
    FailKillIn(1);

    ASSERT_NE(prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true), StdReturnType::OK);

    // wait for spawned process
    usleep(200000);

    prd_qnx.cancel();
    // TODO: At the moment there is no way to kill the spawned process, because we do not know its pid. The QNX image does not provide the
    // necessary tools for getting it.
    // prd_qnx.join();
}

} // namespace testing
} // namespace exm
