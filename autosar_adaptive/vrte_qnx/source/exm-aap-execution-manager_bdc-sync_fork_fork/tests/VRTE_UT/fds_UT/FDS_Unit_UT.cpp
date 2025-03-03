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
/// @file      FDS_Unit_UT.cpp
/// @brief     Unit tests for the FileDescriptorSever class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

// Hack to ensure calls to private methods are possible
#define private public

#include "fds/FileDescriptorServer.hpp" // component under test
#include "fds/FileDescriptorServerConfig.hpp"

#include "mocks/Mock_AppContainerElement.hpp"
#include "mocks/Mock_IMutex.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "gmock/gmock.h"

#include "function_replacement/Fcntl.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Pipe.hpp"

#include <pthread.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

namespace exm
{
namespace testing
{

/// @page FDS_Unit_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FDS_Unit_UT
///      :id: TS_UT_FDS_Unit
///      :status: accepted
///      :tests: SC_EXM_FDS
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
///         This unit test case is to verify the process pipe
///
///      **Test Design**
///
///         Google test with mocked interfaces for FDS_Unit_UT class.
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
///      .. doxygenpage:: FDS_Unit_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FDS_Unit_UT
/// @brief Test fixture for FDS unit testing
class FDS_Unit_UT : public ::testing::Test
{
public:
    /// @brief FDS Test Constructor
    FDS_Unit_UT() : fds() {}

    /// @brief FDS Set State Test Destructor
    ///
    ///
    virtual ~FDS_Unit_UT()
    {
        // intentionally left blank
    }

    /// @brief Setup REP mock to expect no critical error reporting
    ///
    /// \return void
    ///
    void ExpectNoCriticalErrorReporting() {}

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations() {}

    int isEnvVarInEnvp(const char** envp, const char* name, int fd)
    {
        int ret = 0;

        while (*envp != nullptr)
        {
            char read_name[500] = {0};
            int read_fd = -1;
            int n = sscanf(*envp, "%[^=]=%d", read_name, &read_fd);

            if ((n == 2) && (strcmp(name, read_name) == 0) && (read_fd == fd))
            {
                ret++;
            }

            envp++;
        }

        return ret;
    }

    int EnvpSize(const char** envp)
    {
        int ret = 0;

        while (*envp != nullptr)
        {
            ret++;
            envp++;
        }

        return ret;
    }

    void CheckIfPipeIsWorking(utils::Pipe pipe)
    {
        const char tx_char = 'x';
        char rx_char = 0;

        ssize_t ret_tx = write(pipe.write_fd, &tx_char, sizeof(tx_char));
        ASSERT_EQ(ret_tx, static_cast<ssize_t>(sizeof(tx_char)));

        ssize_t ret_rx = read(pipe.read_fd, &rx_char, sizeof(rx_char));
        ASSERT_EQ(ret_rx, static_cast<ssize_t>(sizeof(rx_char)));
        ASSERT_EQ(tx_char, rx_char);
    }

    void GetSomeNewPipeFromFds(utils::Pipe& pipe, fds::IFileDescriptor::PipeInheritance whichEnd)
    {
        StdReturnType ret = StdReturnType::OK;
        char valid_env_var_name[] = "MY_ENV_VAR_NAME";
        pipe.read_fd = -1;
        pipe.write_fd = -1;

        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, whichEnd, valid_env_var_name);

        ASSERT_EQ(ret, StdReturnType::OK);
        ASSERT_NE(pipe.read_fd, -1);
        ASSERT_NE(pipe.write_fd, -1);
    }

    // Component under test
    fds::FileDescriptorServer fds;
};

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call private method GetNewPublicPipe with invalid arguments.**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, InvalidAppIdToGetNewPublicPipe)
{
    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;
    FailPipeIn(1);
    ASSERT_EQ(
            fds.GetNewPublicPipe(pipe, AppInstId::INVALID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::FATAL_ERROR);

    ExpectNoCriticalErrorReporting();

    // Invalid appid directly in to fds.GetNewPublicPipe().
    // The line is unreachable, because it is checked before the call to
    // GetNewPublicPipe.
    {
        ret = fds.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.GetNewPublicPipe(pipe, AppInstId::INVALID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);
        ASSERT_EQ(ret, StdReturnType::FATAL_ERROR);

        ret = fds.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call private method GetNewPublicPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPublicPipe)
{
    utils::Pipe pipe;
    FileDesc inherited_fd = 0;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    Mock_IProcessFd mock;
    ON_CALL(mock, SetCloseOnExec(inherited_fd)).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
    ASSERT_EQ(
            fds.GetNewPublicPipe(pipe, AppInstId::INVALID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Provoke some internal errors of ProcessFdInfo.**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, ProcessFdInfo_Internal_Errors)
{
    // Add one element to the FDS
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    pipe.read_fd = -1;
    pipe.write_fd = -1;

    ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);

    ASSERT_EQ(ret, StdReturnType::OK);
    ASSERT_NE(pipe.read_fd, -1);
    ASSERT_NE(pipe.write_fd, -1);

    AppInstId appId = AppInstId::FIRST_VALID_ID;
    fds::ProcessFdInfo* procFdInfo = nullptr;
    char long_env_var_name[fds::ENV_VAR_MAX_SIZE + 1] = {0};
    for (uint8_t i = 0; i < fds::ENV_VAR_MAX_SIZE; i++)
        long_env_var_name[i] = 'e';

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = fds.processContainer.Get(appId, &procFdInfo);
    ASSERT_EQ(ret, StdReturnType::OK);
    ASSERT_NE(procFdInfo, nullptr);

    // Try to add too long env var.
    ret = procFdInfo->addEnvVar(pipe.write_fd, long_env_var_name);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    EXPECT_EQ(procFdInfo->set_number_of_env_var(fds::MAX_ENV_VAR + 10), StdReturnType::OK);

    EXPECT_EQ(procFdInfo->addEnvVar(pipe.write_fd, long_env_var_name), StdReturnType::INSUFFICIENT_RESOURCES);

    EXPECT_EQ(procFdInfo->set_number_of_env_var(10), StdReturnType::OK);
    EXPECT_EQ(procFdInfo->FillEnvp(nullptr, 5), StdReturnType::INSUFFICIENT_RESOURCES);

    fds::CloseFileAction close_file_action;
    procFdInfo->GetFileAction(close_file_action);

    FileDesc fd_to_close = 0;
    EXPECT_EQ(procFdInfo->add_close_action(fd_to_close), StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ProcessFdInfo FillEnvp Valid Case.**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, ProcessFdInfo_FillEnvpValidCase)
{
    fds::ProcessFdInfo fdInfo;
    const char* fdList[3];
    ASSERT_EQ(StdReturnType::OK, fdInfo.FillEnvp(fdList, fds::MAX_ENV_VAR));
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ProcessFdInfo addEnvVar lock failed**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, ProcessFdInfo_addEnvVarLockFail)
{
    fds::ProcessFdInfo* procFdInfo = nullptr;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    pipe.read_fd = -1;
    pipe.write_fd = -1;

    ASSERT_EQ(
            fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::OK);
    ASSERT_NE(pipe.read_fd, -1);
    ASSERT_NE(pipe.write_fd, -1);

    ASSERT_EQ(fds.processContainer.Get(AppInstId::FIRST_VALID_ID, &procFdInfo), StdReturnType::OK);
    ASSERT_NE(procFdInfo, nullptr);

    FailLockingIn(1);
    ASSERT_EQ(procFdInfo->addEnvVar(pipe.write_fd, valid_env_var_name), StdReturnType::GENERAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetNewPipe with single param which works.**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_SingleParamValid)
{
    utils::Pipe pipe;

    // get a new pipe
    pipe.read_fd = -1;
    pipe.write_fd = -1;

    ASSERT_EQ(StdReturnType::OK, fds.GetNewPipe(pipe));
    // Ensure the file descriptors have been changed
    ASSERT_NE(pipe.read_fd, -1);
    ASSERT_NE(pipe.write_fd, -1);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetNewPipe with single param - fail to lock.**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_SingleParamFailLock)
{
    utils::Pipe pipe;

    FailLockingIn(1);
    ASSERT_EQ(StdReturnType::FATAL_ERROR, fds.GetNewPipe(pipe));
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetNewPipe with single param - fail to unlock.**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_SingleParamFailUnlock)
{
    utils::Pipe pipe;

    FailUnlockingIn(1);
    ASSERT_EQ(StdReturnType::FATAL_ERROR, fds.GetNewPipe(pipe));
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetNewPipe invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_InvalidArg)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    EXPECT_EQ(
            fds.GetNewPipe(pipe, AppInstId::INVALID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::INVALID_ARGUMENTS);
    EXPECT_EQ(
            fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, nullptr),
            StdReturnType::INVALID_ARGUMENTS);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetNewPipe Locking Error**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_LockingError)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;
    FailLockingIn(1);
    EXPECT_EQ(
            fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetNewPipe Unlocking Error**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_UnlockingError)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;
    FailUnlockingIn(1);
    EXPECT_EQ(
            fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessFd**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFd)
{
    const AppInstId appId = AppInstId::FIRST_VALID_ID;
    const char* envVarList[1] = {"test"};
    const uint32_t envVarListMax = 1;
    fds::CloseFileAction close_file_action;
    ASSERT_EQ(fds.LockServer(), StdReturnType::OK);
    EXPECT_EQ(fds.GetProcessFd(appId, envVarList, envVarListMax, close_file_action), StdReturnType::OK);
    EXPECT_EQ(fds.GetProcessFd(AppInstId::INVALID, envVarList, envVarListMax, close_file_action), StdReturnType::INVALID_ARGUMENTS);
    EXPECT_EQ(fds.GetProcessFd(appId, envVarList, 0, close_file_action), StdReturnType::FATAL_ERROR);
    FailTryLockIn(1);
    EXPECT_EQ(fds.GetProcessFd(appId, envVarList, envVarListMax, close_file_action), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessFd locking error, user shall call LockServer first**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFd_LockingWithoutCallingTheServer)
{
    utils::Mutex fd_guard;
    fds::CloseFileAction close_fa;
    const char* envp[20];
    Mock_IMutex mock;
    ON_CALL(mock, TryLock()).WillByDefault(::testing::Return(StdReturnType::OK));
    EXPECT_EQ(fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, 0, close_fa), StdReturnType::INVALID_STATE);

    FailUnlockingIn(1);
    EXPECT_EQ(fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, 0, close_fa), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to verify isStringValid function**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, CheckIsStringValid)
{
    ASSERT_EQ(fds.isStringValid(nullptr, 0), false);
    ASSERT_EQ(fds.isStringValid("", 0), false);
    ASSERT_EQ(fds.isStringValid("StringLengthLimitCheck", 5), false);
    ASSERT_EQ(fds.isStringValid("TestString", 20), true);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for RegisterFdToBeClosed invalid appindex**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, RegisterFdToBeClosed_InvalidAppIndex)
{
    AppInstId appIndex;
    FileDesc inherited_fd = 0;
    appIndex = AppInstId::INVALID;

    ASSERT_EQ(fds.RegisterFdToBeClosed(appIndex, inherited_fd), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for RegisterFdToBeClosed valid appindex**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, RegisterFdToBeClosed_ValidAppIndex)
{
    AppInstId appIndex = AppInstId::INVALID;
    FileDesc inherited_fd = 0;
    Mock_AppContainerElement mock;
    ON_CALL(mock, isMatching(appIndex)).WillByDefault(::testing::Return(true));
    appIndex = AppInstId::FIRST_VALID_ID;
    ASSERT_EQ(fds.RegisterFdToBeClosed(appIndex, inherited_fd), StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNewPublicPipe pipe() failed
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPublicPipe_pipefailed)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;
    FailPipeIn(1);

    ASSERT_EQ(
            fds.GetNewPublicPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name),
            StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test SetCloseOnExec valid case**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, SetCloseOnExecSuccess)
{
    FileDesc pipefd[2];
    EXPECT_EQ(pipe(pipefd), 0);

    FileDesc other_fd = pipefd[0];
    FileDesc inherited_fd = pipefd[1];
    (void)inherited_fd;

    EXPECT_EQ(fds.SetCloseOnExec(other_fd), StdReturnType::OK);

    FailFcntlIn(2);
    EXPECT_EQ(fds.SetCloseOnExec(other_fd), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test SetCloseOnExec invalid case**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, SetCloseOnExecFailed)
{
    FileDesc other_fd = 0x12345678; // Some random, non-zero value

    EXPECT_EQ(fds.SetCloseOnExec(other_fd), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetNewPrivatePipe valid case**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipeValid)
{
    utils::Pipe pipe;

    EXPECT_EQ(fds.GetNewPrivatePipe(pipe), StdReturnType::OK);
    FailPipeIn(1);
    EXPECT_EQ(fds.GetNewPrivatePipe(pipe), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test LockServer invalid case**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, LockServer_invalidCase)
{
    FailLockingIn(1);
    EXPECT_EQ(fds.LockServer(), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test ReleaseServer invalid case**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, ReleaseServer_invalidCase)
{
    FailUnlockingIn(1);
    EXPECT_EQ(fds.ReleaseServer(), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetServerGuard Returns Guard
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetServerGuard_ReturnsGuard)
{
    // Call the getServerGuard() method and verify the return value
    utils::IMutex& guard = fds.getServerGuard();
    ASSERT_EQ(&guard, &(fds.guard));
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing, no error expected**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, DoNothing)
{
    // do nothing, apart from calling the constructor/destructor
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Try to get a new pipe with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFdInvalidParam)
{
    constexpr uint32_t ENV_MAX = 10;
    StdReturnType ret = StdReturnType::OK;
    const char* envp[ENV_MAX];
    fds::CloseFileAction cfa;

    ExpectNoCriticalErrorReporting();

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    // invalid appid
    ret = fds.GetProcessFd(AppInstId::INVALID, envp, ENV_MAX, cfa);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid fdlist
    ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, nullptr, ENV_MAX, cfa);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, 0, cfa);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Try to get a new pipe with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetFdInvalidParam)
{
    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    char toolong_env_var_name[] = "012345678901234567890123456789_";
    char empty_env_var_name[] = "";

    ExpectNoCriticalErrorReporting();

    // check that the size of the buffer is still correct
    uint32_t toolong_env_var_name_size = strlen(toolong_env_var_name);
    ASSERT_EQ(toolong_env_var_name_size, fds::ENV_VAR_NAME_MAX_SIZE + 1);

    // invalid app id
    ret = fds.GetNewPipe(pipe, AppInstId::INVALID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid env var name
    ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, nullptr);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid env var name
    ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, empty_env_var_name);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid env var name
    ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, toolong_env_var_name);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Try to get a new pipe, read inheritance**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipeReadInherit)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;

        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_EQ(ret, StdReturnType::OK);
        ASSERT_NE(pipe.read_fd, -1);
        ASSERT_NE(pipe.write_fd, -1);
    }

    // check if the pipe is working
    {
        const char tx_char = 'x';
        char rx_char = 0;

        ssize_t ret_tx = write(pipe.write_fd, &tx_char, sizeof(tx_char));
        ASSERT_EQ(ret_tx, static_cast<ssize_t>(sizeof(tx_char)));

        ssize_t ret_rx = read(pipe.read_fd, &rx_char, sizeof(rx_char));
        ASSERT_EQ(ret_rx, static_cast<ssize_t>(sizeof(rx_char)));
        ASSERT_EQ(tx_char, rx_char);
    }

    // now get the info fd info by process
    {
        constexpr uint32_t ENV_MAX = 10;
        const char* envp[ENV_MAX] = {nullptr};
        fds::CloseFileAction cfa;

        ret = fds.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.read_fd);
        ASSERT_EQ(n, 1);

        n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.write_fd);
        ASSERT_EQ(n, 0);

        int size = EnvpSize(envp);
        ASSERT_EQ(size, 1);

        ASSERT_EQ(cfa.n_of_fds, 0U);
    }

    // now get the info fd info by process for another app
    {
        constexpr uint32_t ENV_MAX = 10;
        const char* envp[ENV_MAX] = {nullptr};
        fds::CloseFileAction cfa;
        AppInstId AnyApp = static_cast<AppInstId>(50);

        ret = fds.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.GetProcessFd(AnyApp, envp, ENV_MAX, cfa);
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.read_fd);
        ASSERT_EQ(n, 0);

        int size = EnvpSize(envp);
        ASSERT_EQ(size, 0);

        ASSERT_EQ(cfa.n_of_fds, 1U);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Try to get a new pipe, write inheritance**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipeWriteInherit)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;

        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);

        ASSERT_EQ(ret, StdReturnType::OK);
        ASSERT_NE(pipe.read_fd, -1);
        ASSERT_NE(pipe.write_fd, -1);
    }

    // check if the pipe is working
    {
        const char tx_char = 'x';
        char rx_char = 0;

        ssize_t ret_tx = write(pipe.write_fd, &tx_char, sizeof(tx_char));
        ASSERT_EQ(ret_tx, static_cast<ssize_t>(sizeof(tx_char)));

        ssize_t ret_rx = read(pipe.read_fd, &rx_char, sizeof(rx_char));
        ASSERT_EQ(ret_rx, static_cast<ssize_t>(sizeof(rx_char)));
        ASSERT_EQ(tx_char, rx_char);
    }

    // now get the info fd info by process
    {
        constexpr uint32_t ENV_MAX = 10;
        const char* envp[ENV_MAX] = {nullptr};
        fds::CloseFileAction cfa;

        ret = fds.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        // check that the write end is in the envp
        int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.write_fd);
        ASSERT_EQ(n, 1);

        // check that the read end is *NOT* in the envp
        n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.read_fd);
        ASSERT_EQ(n, 0);

        int size = EnvpSize(envp);
        ASSERT_EQ(size, 1);

        ASSERT_EQ(cfa.n_of_fds, 0U);
    }

    // now get the info fd info by process for another app
    {
        constexpr uint32_t ENV_MAX = 10;
        const char* envp[ENV_MAX] = {nullptr};
        fds::CloseFileAction cfa;
        AppInstId AnyApp = static_cast<AppInstId>(50);

        ret = fds.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.GetProcessFd(AnyApp, envp, ENV_MAX, cfa);
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.write_fd);
        ASSERT_EQ(n, 0);

        int size = EnvpSize(envp);
        ASSERT_EQ(size, 0);

        ASSERT_EQ(cfa.n_of_fds, 1U);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Generate as many file descriptor as possible, check boundaries**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipeBoundaryPerApp)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[100] = {0};
    utils::Pipe pipe;

    for (uint32_t i = 0u; i < fds::MAX_ENV_VAR; i++)
    {
        sprintf(valid_env_var_name, "MY_ENV_VAR_NAME_%d", i);

        // get a new pipe
        {
            pipe.read_fd = -1;
            pipe.write_fd = -1;

            ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);

            ASSERT_EQ(ret, StdReturnType::OK);
            ASSERT_NE(pipe.read_fd, -1);
            ASSERT_NE(pipe.write_fd, -1);
        }

        // check if the pipe is working
        {
            const char tx_char = 'x';
            char rx_char = 0;

            ssize_t ret_tx = write(pipe.write_fd, &tx_char, sizeof(tx_char));
            ASSERT_EQ(ret_tx, static_cast<ssize_t>(sizeof(tx_char)));

            ssize_t ret_rx = read(pipe.read_fd, &rx_char, sizeof(rx_char));
            ASSERT_EQ(ret_rx, static_cast<ssize_t>(sizeof(rx_char)));
            ASSERT_EQ(tx_char, rx_char);
        }

        // now get the info fd info by process
        {
            constexpr uint32_t ENV_MAX = 10;
            const char* envp[ENV_MAX] = {nullptr};
            fds::CloseFileAction cfa;

            ret = fds.LockServer();
            ASSERT_EQ(ret, StdReturnType::OK);

            ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
            ASSERT_EQ(ret, StdReturnType::OK);

            ret = fds.ReleaseServer();
            ASSERT_EQ(ret, StdReturnType::OK);

            int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.write_fd);
            ASSERT_EQ(n, 1);

            int size = EnvpSize(envp);
            ASSERT_EQ(size, static_cast<int>(i + 1));

            ASSERT_EQ(cfa.n_of_fds, 0U);
        }

        // now get the info fd info by process for another app
        {
            constexpr uint32_t ENV_MAX = 10;
            const char* envp[ENV_MAX] = {nullptr};
            fds::CloseFileAction cfa;
            AppInstId AnyApp = static_cast<AppInstId>(50);

            ret = fds.LockServer();
            ASSERT_EQ(ret, StdReturnType::OK);

            ret = fds.GetProcessFd(AnyApp, envp, ENV_MAX, cfa);
            ASSERT_EQ(ret, StdReturnType::OK);

            ret = fds.ReleaseServer();
            ASSERT_EQ(ret, StdReturnType::OK);

            int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.write_fd);
            ASSERT_EQ(n, 0);

            ASSERT_EQ(cfa.n_of_fds, (i + 1));
        }

        // now get the info fd info by process for another app that was still not allocated
        {
            constexpr uint32_t ENV_MAX = 10;
            const char* envp[ENV_MAX] = {nullptr};
            fds::CloseFileAction cfa;
            AppInstId AnyApp = static_cast<AppInstId>(100 + i);

            ret = fds.LockServer();
            ASSERT_EQ(ret, StdReturnType::OK);

            ret = fds.GetProcessFd(AnyApp, envp, ENV_MAX, cfa);
            ASSERT_EQ(ret, StdReturnType::OK);

            ret = fds.ReleaseServer();
            ASSERT_EQ(ret, StdReturnType::OK);

            int n = isEnvVarInEnvp(envp, valid_env_var_name, pipe.write_fd);
            ASSERT_EQ(n, 0);

            ASSERT_EQ(cfa.n_of_fds, (i + 1));
        }
    }

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;

        ret = fds.GetNewPipe(
                pipe,
                AppInstId::FIRST_VALID_ID,
                fds::IFileDescriptor::PipeInheritance::WRITE_END,
                valid_env_var_name); // max number of env_var already reached

        ASSERT_NE(ret, StdReturnType::OK);
    }

    // try to get a new pipe with too long env_var_name
    {
        char long_env_var_name[fds::ENV_VAR_MAX_SIZE + 1] = {0};
        for (uint32_t i = 0; i < fds::ENV_VAR_MAX_SIZE; i++)
        {
            long_env_var_name[i] = 'e';
        }
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        AppInstId someApp = static_cast<AppInstId>(200);

        ret = fds.GetNewPipe(pipe, someApp, fds::IFileDescriptor::PipeInheritance::WRITE_END, long_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
    }

    // now try to get the info with not sufficient buffer for the env_vars
    {
        constexpr uint32_t ENV_MAX = 10;
        const char* envp[ENV_MAX] = {nullptr};
        fds::CloseFileAction cfa;

        ret = fds.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, fds::MAX_ENV_VAR - 1, cfa);
        ASSERT_NE(ret, StdReturnType::OK);

        ret = fds.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fill all elements of the fds.processContainer and check reaction for the next appid after MAX_ELEMENTS**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, FullContainer)
{
    utils::Pipe pipe;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    AppInstId appId;
    uint32_t appIndex = 0;
    StdReturnType ret = StdReturnType::GENERAL_ERROR;
    // fill completely the rest of the processContainer
    for (; appIndex < fds::MAX_PROCESSES; appIndex++)
    {
        appId = static_cast<AppInstId>(static_cast<int32_t>(AppInstId::FIRST_VALID_ID) + appIndex);
        ret = fds.GetNewPipe(pipe, appId, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);
        ASSERT_EQ(ret, StdReturnType::OK);
    }
    // the processContainer is full now, try to add a next element
    appId = static_cast<AppInstId>(static_cast<int32_t>(AppInstId::FIRST_VALID_ID) + appIndex);
    ret = fds.GetNewPipe(pipe, appId, fds::IFileDescriptor::PipeInheritance::WRITE_END,
                         valid_env_var_name); // procFdInfo -> nullptr
    ASSERT_NE(ret, StdReturnType::OK);        // no place anymore in the processContainer

    // now try to get the info for the not existed appId
    constexpr uint32_t ENV_MAX = 5;
    const char* envp[ENV_MAX];
    fds::CloseFileAction cfa;
    // not existed appid (the processContainer is full already)
    appId = static_cast<AppInstId>(static_cast<int32_t>(AppInstId::FIRST_VALID_ID) + fds::MAX_PROCESSES);

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = fds.GetProcessFd(appId, envp, ENV_MAX, cfa);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

#if 0
// This test requires the executable ./Child_UT to be compiled and stored locally.
// This test was introduced in April 2022, but it appears the mechanism for building
// this executable was never ported over (from where the test came from) so this test
// has laid unused and unmaintained since git records of this directory.
// To bring this test back in, it would appear to be necessary to find a mechanism
// of building the chile process, but this was beyond the scope of the current work item.

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Create a private pipe, good case**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, PrivatePipeGoodCase)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new private pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;

        ret = fds.GetNewPipe(pipe);

        ASSERT_EQ(ret, StdReturnType::OK);
        ASSERT_NE(pipe.read_fd, -1);
        ASSERT_NE(pipe.write_fd, -1);
    }

    // check if the pipe is working
    {
        const char tx_char = 'x';
        char rx_char = 0;

        ssize_t ret_tx = write(pipe.write_fd, &tx_char, sizeof(tx_char));
        ASSERT_EQ(ret_tx, static_cast<ssize_t>(sizeof(tx_char)));

        ssize_t ret_rx = read(pipe.read_fd, &rx_char, sizeof(rx_char));
        ASSERT_EQ(ret_rx, static_cast<ssize_t>(sizeof(rx_char)));
        ASSERT_EQ(tx_char, rx_char);
    }

    {
        pid_t pid;
        char buffer1[50];
        char buffer2[50];

        sprintf(buffer1, "%d", pipe.read_fd);
        sprintf(buffer2, "%d", pipe.write_fd);
        char *argv[] =
        { "./Child_UT", buffer1, buffer2, nullptr };

        int r = posix_spawn(&pid, "./Child_UT", nullptr, nullptr, argv,
                environ);
        ASSERT_EQ(r, 0);

        int status = -1;
        r = waitpid(pid, &status, 0);
        ASSERT_NE(r, -1);
        ASSERT_EQ(status, 0);
    }

    // check if the pipe is still working
    {
        const char tx_char = 'x';
        char rx_char = 0;

        ssize_t ret_tx = write(pipe.write_fd, &tx_char, sizeof(tx_char));
        ASSERT_EQ(ret_tx, static_cast<ssize_t>(sizeof(tx_char)));

        ssize_t ret_rx = read(pipe.read_fd, &rx_char, sizeof(rx_char));
        ASSERT_EQ(ret_rx, static_cast<ssize_t>(sizeof(rx_char)));
        ASSERT_EQ(tx_char, rx_char);
    }
}
#endif

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Try to handle more file descriptors than MAX_CLOSE_ACTION_PER_PROCESS**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, CloseActionLimit)
{
    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    ExpectNoCriticalErrorReporting();

    // fill all elements of the fds.processContainer with one opened FD and check a reaction by opening further FDs till
    // MAX_CLOSE_ACTION_PER_PROCESS
    AppInstId appId;
    uint32_t appIndex = 0;

    // fill completely the processContainer
    for (; appIndex < fds::MAX_PROCESSES; appIndex++)
    {
        appId = static_cast<AppInstId>(static_cast<int32_t>(AppInstId::FIRST_VALID_ID) + appIndex);
        ret = fds.GetNewPipe(pipe, appId, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);
        ASSERT_EQ(ret, StdReturnType::OK);
    }
    // now each element of the processContainer shall have fds::MAX_PROCESSES-1 file descriptors marked to be closed
    // open further FDs to reach fds::MAX_CLOSE_ACTION_PER_PROCESS FDs to be closed
    for (appIndex = 0; appIndex < fds::MAX_CLOSE_ACTION_PER_PROCESS - fds::MAX_PROCESSES + 1; appIndex++)
    {
        appId = static_cast<AppInstId>(static_cast<int32_t>(AppInstId::FIRST_VALID_ID) + appIndex);
        ret = fds.GetNewPipe(pipe, appId, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);
        ASSERT_EQ(ret, StdReturnType::OK);
    }
    // the fds_to_close[MAX_CLOSE_ACTION_PER_PROCESS] is full now in each element of the processContainer, try to open a next FD
    appId = static_cast<AppInstId>(static_cast<int32_t>(AppInstId::FIRST_VALID_ID) + appIndex);
    ret = fds.GetNewPipe(pipe, appId, fds::IFileDescriptor::PipeInheritance::WRITE_END, valid_env_var_name);
    // no place anymore in the fds_to_close[MAX_CLOSE_ACTION_PER_PROCESS]
    ASSERT_EQ(ret, StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pipe call fails during call to GetNewPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_PipeFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailPipeIn(1);
        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: First fcntl call fails during call to GetNewPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_FirstFcntlFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailFcntlIn(1);
        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Second fcntl call fails during call to GetNewPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_SecondFcntlFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailFcntlIn(2);
        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mutex lock fails during call to GetNewPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_MutexLockFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailLockingIn(1);
        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mutex lock fails within AppContainer during call to GetNewPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_SecondMutexLockFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailLockingIn(2);
        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mutex unlock fails during call to GetNewPipe**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPipe_MutexUnlockFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        // Within FDS call, processContainer.GetOrCreate is called, which uses a mutex as well. Thus, we need to fail on the second unlock
        // call.
        FailUnlockingIn(3);
        ret = fds.GetNewPipe(pipe, AppInstId::FIRST_VALID_ID, fds::IFileDescriptor::PipeInheritance::READ_END, valid_env_var_name);

        ASSERT_NE(ret, StdReturnType::OK);
        // Pipes are already assigned.
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Pipe call fails during call to GetNewPipe(pipe)**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipe_PipeFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailPipeIn(1);
        ret = fds.GetNewPipe(pipe);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: First fcntl call fails during call to GetNewPipe(pipe)**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipe_FirstFcntlFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailFcntlIn(1);
        ret = fds.GetNewPipe(pipe);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Second fcntl call fails during call to GetNewPipe(pipe)**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipe_SecondFcntlFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailFcntlIn(2);
        ret = fds.GetNewPipe(pipe);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Third fcntl call fails during call to GetNewPipe(pipe)**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipe_ThirdFcntlFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailFcntlIn(3);
        ret = fds.GetNewPipe(pipe);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mutex lock call fails during call to GetNewPipe(pipe)**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipe_MutexLockFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailLockingIn(1);
        ret = fds.GetNewPipe(pipe);

        ASSERT_NE(ret, StdReturnType::OK);
        ASSERT_EQ(pipe.read_fd, -1);
        ASSERT_EQ(pipe.write_fd, -1);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Mutex unlock call fails during call to GetNewPipe(pipe)**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetNewPrivatePipe_MutexUnlockFail)
{
    ExpectNoCriticalErrorReporting();

    StdReturnType ret = StdReturnType::OK;
    utils::Pipe pipe;

    // get a new pipe
    {
        pipe.read_fd = -1;
        pipe.write_fd = -1;
        FailUnlockingIn(1);
        ret = fds.GetNewPipe(pipe);

        ASSERT_NE(ret, StdReturnType::OK);
    }
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Lock server fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, LockServer_mutexLockFail)
{
    FailLockingIn(1);
    StdReturnType ret = fds.LockServer();
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Lock server succeeds, but release fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, ReleaseServer_mutexUnlockFail)
{
    FailUnlockingIn(1);
    StdReturnType ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = fds.ReleaseServer();
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get a new pipe, but GetProcessFd fails due to mutex issue**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFd_MutexLockFail)
{
    ExpectNoCriticalErrorReporting();

    utils::Pipe pipe;
    GetSomeNewPipeFromFds(pipe, fds::IFileDescriptor::PipeInheritance::READ_END);

    CheckIfPipeIsWorking(pipe);

    // now get the info fd info by process
    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};
    fds::CloseFileAction cfa;
    cfa.n_of_fds = 0;
    cfa.fds = nullptr;
    StdReturnType ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    FailLockingIn(1);
    ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    ASSERT_EQ(cfa.n_of_fds, 0U);
    ASSERT_EQ(cfa.fds, nullptr);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get a new pipe, but GetProcessFd fails due to mutex trylock issue**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFd_MutexTryLockFail)
{
    ExpectNoCriticalErrorReporting();

    utils::Pipe pipe;
    GetSomeNewPipeFromFds(pipe, fds::IFileDescriptor::PipeInheritance::READ_END);

    CheckIfPipeIsWorking(pipe);

    // now get the info fd info by process
    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};
    fds::CloseFileAction cfa;
    cfa.n_of_fds = 0;
    cfa.fds = nullptr;

    FailTryLockIn(1);
    StdReturnType ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
    ASSERT_NE(ret, StdReturnType::OK);

    ASSERT_EQ(cfa.n_of_fds, 0U);
    ASSERT_EQ(cfa.fds, nullptr);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get a new pipe, but GetProcessFd fails due to mutex unlock issue**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFd_MutexUnlockFail)
{
    ExpectNoCriticalErrorReporting();

    utils::Pipe pipe;
    GetSomeNewPipeFromFds(pipe, fds::IFileDescriptor::PipeInheritance::READ_END);

    CheckIfPipeIsWorking(pipe);

    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};
    fds::CloseFileAction cfa;
    cfa.n_of_fds = 0;
    cfa.fds = nullptr;

    FailUnlockingIn(1);
    StdReturnType ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
    ASSERT_NE(ret, StdReturnType::OK);

    ASSERT_EQ(cfa.n_of_fds, 0U);
    ASSERT_EQ(cfa.fds, nullptr);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get a new pipe, but call GetProcessFd without locking the server.**
/// This resolves the old PJIF-15252 story.
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessFd_WithoutLockServer)
{
    ExpectNoCriticalErrorReporting();

    utils::Pipe pipe;

    GetSomeNewPipeFromFds(pipe, fds::IFileDescriptor::PipeInheritance::READ_END);

    // check if the pipe is working
    CheckIfPipeIsWorking(pipe);

    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};
    fds::CloseFileAction cfa;
    cfa.n_of_fds = 0;
    cfa.fds = nullptr;

    StdReturnType ret = fds.GetProcessFd(AppInstId::FIRST_VALID_ID, envp, ENV_MAX, cfa);
    ASSERT_NE(ret, StdReturnType::OK);

    ASSERT_EQ(cfa.n_of_fds, 0U);
    ASSERT_EQ(cfa.fds, nullptr);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test SetProcessEnv invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, SetProcessEnvInvalidParam)
{
    StdReturnType ret = StdReturnType::OK;
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    char toolong_env_var_name[] = "012345678901234567890123456789_";
    char empty_env_var_name[] = "";

    ExpectNoCriticalErrorReporting();

    // check that the size of the buffer is still correct
    uint32_t toolong_env_var_name_size = strlen(toolong_env_var_name);
    ASSERT_EQ(toolong_env_var_name_size, fds::ENV_VAR_NAME_MAX_SIZE + 1);

    // invalid app id
    ret = fds.SetProcessEnv(AppInstId::INVALID, valid_env_var_name);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid env var name
    ret = fds.SetProcessEnv(AppInstId::FIRST_VALID_ID, empty_env_var_name);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid env var name
    ret = fds.SetProcessEnv(AppInstId::FIRST_VALID_ID, toolong_env_var_name);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test SetProcessEnv success**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, SetProcessEnvValid)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";

    EXPECT_EQ(fds.SetProcessEnv(AppInstId::FIRST_VALID_ID, valid_env_var_name), StdReturnType::OK);
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetOrCreate When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, FailsGetOrCreateWhenUnlockingFails)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    FailUnlockingIn(1);
    EXPECT_ERR(fds.SetProcessEnv(AppInstId::FIRST_VALID_ID, valid_env_var_name));
}

/// @page AppContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetOrCreate When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, FailsGetOrCreateWhenExceedMax)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";
    fds.processContainer.next_free_instance = 200;
    EXPECT_EQ(fds.SetProcessEnv(AppInstId::FIRST_VALID_ID, valid_env_var_name), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail SetProcessEnv when when the maximum number of env var is exceeded**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, FailSetProcessEnvNoOfEnvVarExceeded)
{
    char valid_env_var_name[] = "MY_ENV_VAR_NAME";

    for (int i = 0; i < static_cast<int>(fds::MAX_ENV_VAR); i++)
    {
        EXPECT_EQ(fds.SetProcessEnv(AppInstId::FIRST_VALID_ID, valid_env_var_name), StdReturnType::OK);
    }

    EXPECT_ERR(fds.SetProcessEnv(static_cast<AppInstId>(0), valid_env_var_name));
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv TryLock fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnv_MutexTryLockFails)
{
    // now get the info fd info by process
    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};

    FailTryLockIn(1);
    ASSERT_NE(fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, ENV_MAX), StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv Unlock fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnv_MutexUnlockFails)
{
    // now get the info fd info by process
    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};

    FailUnlockingIn(1);
    ASSERT_EQ(fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, ENV_MAX), StdReturnType::FATAL_ERROR);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv locking without calling the server**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnv_LockingWithoutCallingTheServer)
{
    // now get the info fd info by process
    constexpr uint32_t ENV_MAX = 10;
    const char* envp[ENV_MAX] = {nullptr};
    Mock_IMutex mock;
    ON_CALL(mock, TryLock()).WillByDefault(::testing::Return(StdReturnType::OK));
    ASSERT_EQ(fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, ENV_MAX), StdReturnType::INVALID_STATE);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnvInvalidParam)
{
    constexpr uint32_t ENV_MAX = 10;
    StdReturnType ret = StdReturnType::OK;
    const char* envp[ENV_MAX];

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    // invalid appid
    ret = fds.GetProcessEnv(AppInstId::INVALID, envp, ENV_MAX);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    // invalid envp
    ret = fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, nullptr, ENV_MAX);
    ASSERT_EQ(ret, StdReturnType::INVALID_ARGUMENTS);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv get or create process fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnvGetOrCreateProcessFail)
{
    constexpr uint32_t ENV_MAX = 10;
    StdReturnType ret = StdReturnType::OK;
    const char* envp[ENV_MAX];

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    FailLockingIn(1);

    ret = fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, ENV_MAX);
    ASSERT_EQ(ret, StdReturnType::FATAL_ERROR);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv process file descriptor is null**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnvProcessFileDescriptorIsNull)
{
    constexpr uint32_t ENV_MAX = 10;
    StdReturnType ret = StdReturnType::OK;
    const char* envp[ENV_MAX];

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    fds.processContainer.next_free_instance = 200;

    ret = fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, ENV_MAX);
    ASSERT_EQ(ret, StdReturnType::FATAL_ERROR);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv fill environment value fails**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnvFillEnvpFail)
{
    constexpr uint32_t ENV_MAX = 10;
    StdReturnType ret = StdReturnType::OK;
    const char* envp[ENV_MAX];

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, 0);
    ASSERT_EQ(ret, StdReturnType::FATAL_ERROR);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

/// @page FDS_Unit_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GetProcessEnv Success**
///
/// @endverbatim
/// @}
TEST_F(FDS_Unit_UT, GetProcessEnvSuccess)
{
    constexpr uint32_t ENV_MAX = 10;
    StdReturnType ret = StdReturnType::OK;
    const char* envp[ENV_MAX];

    ret = fds.LockServer();
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = fds.GetProcessEnv(AppInstId::FIRST_VALID_ID, envp, ENV_MAX);
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = fds.ReleaseServer();
    ASSERT_EQ(ret, StdReturnType::OK);
}

} // namespace testing
} // namespace exm
