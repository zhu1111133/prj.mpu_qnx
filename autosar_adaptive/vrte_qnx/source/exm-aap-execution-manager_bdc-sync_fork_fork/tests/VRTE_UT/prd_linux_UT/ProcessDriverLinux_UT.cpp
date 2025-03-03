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
/// @file      ProcessDriverLinux_UT.cpp
/// @brief     Unit tests for the StateReporter class
/// @author    Streanga Sarmis-Stefan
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

#include "TestMacros.hpp"

#include "TestLogger.hpp"
#include "TestMacros.hpp"
#include "ara/core/string.h"
#include "UnrecoverableStateAccessor.hpp"

#define protected public
#define private public

#include "prd/ProcessDriver.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace prd
{
class ProcessDriverLinux_Test : public ProcessDriver
{
public:
    ProcessDriverLinux_Test(
            rep::ICriticalError& rep,
            fds::IProcessFd& procFd,
            fds::IFileDescriptor& fdGetter,
            IExecInstanceStaticDataAccessor& stat,
            IResourceGroupStaticDataAccessor& resGrpstat)
            : ProcessDriver::ProcessDriver(rep, procFd, fdGetter, stat, resGrpstat)
    {
        // left empty
    }
};
} // namespace prd

namespace testing
{

/// @brief   Fixture for Process Driver Linux unit test

/// @page ProcessDriverLinux_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessDriverLinux_UT
///      :id: TS_UT_ProcessDriverLinux
///      :status: accepted
///      :tests: SC_EXM_PRD_LINUX
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This unit test case is to verify the functionalities of ProcessDriverLinux_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ProcessDriverLinux_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | app_id              | Valid        | [INT16_MIN <= 0 <= INT16_MAX]       | | INT16_MIN: `Spawn_BoundaryMIN`_                               |
///         |                     |              |                                     | | 0: `SpawnPrepareProcessSuccess`_                              |
///         |                     |              |                                     | | INT16_MAX: `Spawn_BoundaryMAX`_                               |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDriverLinux_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDriverLinux_UT
class ProcessDriverLinux_UT : public ::testing::Test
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
        unrecoverableStateHolder.create(0240U); // init shared memory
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
    prd::ProcessDriverLinux_Test prd_linux{m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for destructor coverage**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, CallD0Destructor)
{
    prd::ProcessDriver* prd = new prd::ProcessDriver{m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
    delete prd;
    prd = nullptr;
    delete prd;
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check spawn for invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, InvalidAppInstIdSpawnFail)
{
    // invalid AppInstId
    StdReturnType result;
    result = prd_linux.spawn(AppInstId::INVALID, true);
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, result);
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check spawn for failing get_parameters()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, GetParameterSpawnFail)
{
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_linux.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check spawn for failing get_parameters()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, SetSpawnAttributesSpawnFail)
{
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_linux.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check spawn for failing process preparation**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, SpawnPrepareProcessFail)
{
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/proc/boot/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/proc/boot/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_linux.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result); // Fails because process was not started

    usleep(200000);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check spawn when successful process preparation**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, SpawnPrepareProcessSuccess)
{
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/bin/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                attributes.execInstAttrinfo.set_credentials(1,1);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn(static_cast<AppInstId>(0), true);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for spawn with MAX value**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, Spawn_BoundaryMAX)
{
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/bin/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                attributes.execInstAttrinfo.set_credentials(1,1);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn(static_cast<AppInstId>(INT16_MAX), true);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for spawn with MIN value**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, Spawn_BoundaryMIN)
{
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/bin/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                attributes.execInstAttrinfo.set_credentials(1,1);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn(static_cast<AppInstId>(INT16_MIN), true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check spawn when invalide uid and gid**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, SpawnFaildWithInvalidUidGid)
{
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/bin/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<const char**>(argv_test);
                attributes.execEnvVars = const_cast<const char**>(env_test);
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn(static_cast<AppInstId>(0), true);
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, result);

    usleep(200000);

    prd_linux.cancel();
    prd_linux.join();
}
/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check if process is spawned with the correct core affinity**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, DISABLED_SpawnProcessCorrectCore)
{
    const char* argv_test[] = {"/bin/cat"};
    const char* env_test[] = {NULL};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("cat");
                attributes.execPath.TrySetNonEmptyStr("/bin/cat");
                attributes.argvCount = 1;
                attributes.envCount = 0;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                attributes.execInstAttrinfo.set_credentials(1,1);
                attributes.execInstAttrinfo.set_cpumask(1);
                return StdReturnType::OK;
            }));
    EXPECT_CALL(m_procFd, GetProcessEnv(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([](AppInstId, const char** envVarList, uint32_t) {
                envVarList[0] = nullptr;

                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    EXPECT_CALL(m_proc, GetApplicationState(::testing::_))
            .WillRepeatedly(::testing::Return(2U));

    result = prd_linux.spawn(static_cast<AppInstId>(0), false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    pid_t childPid;
    prd_linux.iexecinfo->getPid(static_cast<AppInstId>(0), childPid);
    ASSERT_NE(childPid, 0);

    cpu_set_t cpuMask;
    CPU_ZERO(&cpuMask);

//IProcess is not actually running a thread because it uses a mock
#if 1
    ASSERT_EQ(0, sched_getaffinity(childPid, sizeof(cpu_set_t), &cpuMask));

    int numberOfOnlineCores = sysconf(_SC_NPROCESSORS_ONLN);

    for (int i = 0; i < numberOfOnlineCores; ++i)
    { // make sure only OUR core is listed
        if (i == 0)
        {
            ASSERT_NE(CPU_ISSET(i, &cpuMask), 0);
        }
        else
        {
            bool isset = CPU_ISSET(i, &cpuMask);
            ASSERT_EQ(isset, 0);
        }
    }
#endif
    usleep(200000);

    result = prd_linux.terminateForced(static_cast<AppInstId>(0), false);
    ASSERT_EQ(result, StdReturnType::OK);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check if process is spawned with the correct core affinity**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, DISABLED_SpawnProcessCorrectCores)
{
    const char* argv_test[] = {"/bin/cat"};
    const char* env_test[] = {NULL};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([&](AppInstId, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg) {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("cat");
                attributes.execPath.TrySetNonEmptyStr("/bin/cat");
                attributes.argvCount = 1;
                attributes.envCount = 0;
                attributes.execArgv = argv_test;
                attributes.execEnvVars = env_test;
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                attributes.execInstAttrinfo.set_credentials(1,1);
                uint32_t coreMask = 0;

                coreMask |= 1 << 0; // core 0
                coreMask |= 1 << 2; // core 2
                coreMask |= 1 << 5; // core 5

                attributes.execInstAttrinfo.set_cpumask(coreMask);
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, GetProcessEnv(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke([](AppInstId, const char** envVarList, uint32_t) {
                envVarList[0] = nullptr;

                return StdReturnType::OK;
            }));
    StdReturnType result;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    EXPECT_CALL(m_proc, GetApplicationState(::testing::_))
            .WillRepeatedly(::testing::Return(2U));

    result = prd_linux.spawn(static_cast<AppInstId>(0), false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    pid_t childPid;
    prd_linux.iexecinfo->getPid(static_cast<AppInstId>(0), childPid);
    ASSERT_NE(childPid, 0);

    cpu_set_t cpuMask;
    CPU_ZERO(&cpuMask);

//IProcess is not actually running a thread because it uses a mock
#if 1
    ASSERT_EQ(0, sched_getaffinity(childPid, sizeof(cpu_set_t), &cpuMask));
    int numberOfOnlineCores = sysconf(_SC_NPROCESSORS_ONLN);

    for (int i = 0; i < numberOfOnlineCores; ++i)
    { // make sure only OUR cores are listed
        if (i == 0 || i == 2 || i == 5)
        {
            ASSERT_NE(CPU_ISSET(i, &cpuMask), 0);
        }
        else
        {
            bool isset = CPU_ISSET(i, &cpuMask);

            ASSERT_EQ(isset, 0);
        }
    }
#endif

    usleep(200000);

    result = prd_linux.terminateForced(static_cast<AppInstId>(0), false);
    ASSERT_EQ(result, StdReturnType::OK);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for Terminate**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, Terminate)
{
    StdReturnType result;
    result = prd_linux.terminate(AppInstId::INVALID, true);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    result = prd_linux.terminateForced(AppInstId::INVALID, true);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ProcessDriverLinux_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for configureLimits**
///
/// ========= ============================================================================================ ==============================
/// Test Step Description                                                                                  Expected Result
/// ========= ============================================================================================ ==============================
///     1     test configureLimitsPass Stack                                                                    StdReturnType::OK
///     2     test configureLimitsPass Heap                                                                     StdReturnType::OK
///     3     test configureLimitsPass Address space                                                            StdReturnType::OK
///     4     test configureLimitsPass CPU                                                                      StdReturnType::OK
/// ========= ============================================================================================ ==============================
/// @endverbatim
/// @}
TEST_F(ProcessDriverLinux_UT, configureLimitsPass)
{
    utils::ProcessStaticAttributes attributes;
    const utils::ProcessLimit plimit(utils::ProcessLimit::LimitType::STACK, 1);
    attributes.execInstAttrinfo.SetProcessLimit(plimit);
    StdReturnType result;
    result = prd_linux.configureLimits(attributes.execInstAttrinfo.GetProcessLimits());
    ASSERT_EQ(result, StdReturnType::OK);

    const utils::ProcessLimit hlimit(utils::ProcessLimit::LimitType::HEAP, 1);
    attributes.execInstAttrinfo.SetProcessLimit(hlimit);
    result = prd_linux.configureLimits(attributes.execInstAttrinfo.GetProcessLimits());
    ASSERT_EQ(result, StdReturnType::OK);

    const utils::ProcessLimit mlimit(utils::ProcessLimit::LimitType::ADDRESSSPACE, 1);
    attributes.execInstAttrinfo.SetProcessLimit(mlimit);
    result = prd_linux.configureLimits(attributes.execInstAttrinfo.GetProcessLimits());
    ASSERT_EQ(result, StdReturnType::OK);

    const utils::ProcessLimit climit(utils::ProcessLimit::LimitType::CPU, 1);
    attributes.execInstAttrinfo.SetProcessLimit(climit);
    result = prd_linux.configureLimits(attributes.execInstAttrinfo.GetProcessLimits());
    ASSERT_EQ(result, StdReturnType::OK);
}

} // namespace testing
} // namespace exm
