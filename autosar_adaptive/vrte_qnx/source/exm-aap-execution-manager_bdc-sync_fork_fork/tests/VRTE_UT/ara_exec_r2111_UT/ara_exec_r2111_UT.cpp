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
/// @file      ara_exec_r2111_UT.cpp
/// @brief     Unit tests for the ARA_EXEC_R2111 class
/// @author    uku2kor
//====================================================================================

#include "gtest/gtest.h"

#include "ara/core/error_code.h"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "exclt/ExecutionClientImpl.hpp"
#include "ara_exec/VersionInfo_LibrbAraExec.h"
#include "function_replacement/Stdio.hpp"
#include "pipc_sa/pimp/Socket.hpp"

#define CWRAPPER_SUCCESS      0
#define CWRAPPER_GENERALERROR -1

namespace exm
{
namespace exclt
{
extern ExecutionClientImpl gclient;
}
} // namespace exm

namespace exm
{
namespace testing
{

/// @brief Fixture for Unit testing of the ARA_EXEC_ExecutionClient
///
/// @page ara_exec_r2111_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ara_exec_r2111_UT
///      :id: TS_UT_ara_exec_r2111
///      :status: accepted
///      :tests:
///         DD_REPORT_EXECUTION_STATE, SC_EXM_EXCLT, SC_ARA_EXEC_EXECUTION_CLIENT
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
///         This Unit test is focusing on AraExecutionClient component.
///
///      **Test Design**
///
///         The following software components are used without modifications:
///
///          - AraExecutionClient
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
///      .. doxygenpage:: ara_exec_r2111_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class ara_exec_r2111_UT
class ara_exec_r2111_UT : public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}
    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        // Clearing env variable
        unsetenv(utils::EXE_CLIENT_ENV_VAR);
    }
};

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager with negative file descriptor**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Set EXE_CLIENT_ENV_VAR variable
///     2     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     3     Invoke ReportExecutionState                                           ReportExecutionState returns
///                                                                                 kCommunicationError
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_NegativeFd)
{
    ara::exec::ExecutionClient client;

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kCommunicationError));
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of method Name() in the exec_error_domain header**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     check the interface method Name()                                     Method name match success.
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ExecErrDomain_Name)
{
    // check the interface method Name()
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Name(), "Exec");
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of ID set for ExecErrorDomain class in the exec_error_domain header**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     check the ID used for the ExecErrorDomain class                       ID matches expected value.
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ExecErrId)
{
    // check the ID used for the ExecErrorDomain class
    ara::core::ErrorDomain::IdType id = ara::exec::GetExecErrorDomain().Id();
    ASSERT_EQ(id, 0x8000000000000202ULL);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of method Message() in the exec_error_domain header**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     check the interface method Message()                                   ErrorCodes are same as
///                                                                                  input strings.
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ExecErrDomain_Message)
{
    // check the interface method Message() -> error codes for the different execerrc error types
    ara::core::ErrorDomain::CodeType errCode[] = {1, 2, 3, 4, 5, 6};
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[0]), "Some unspecified error occurred");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[1]), "Invalid argument was passed");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[2]), "Communication error occurred");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[3]), "Wrong meta model identifier passed to a function");
    ASSERT_STREQ(
            ara::exec::GetExecErrorDomain().Message(errCode[4]),
            "Transition to the requested Function Group state was cancelled by a newer request");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[5]), "Transition to the requested Function Group state failed");
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of method ThrowAsException() in the exec_error_domain header**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     heck the interface method ThrowAsException()                          Success
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ExecErrDomain_Throw)
{
    // check the interface method ThrowAsException()
    ara::core::ErrorDomain::SupportDataType data = 1;
    ara::exec::ExecErrc eCode = ara::exec::ExecErrc::kGeneralError;
    ara::core::ErrorCode araCoreErrCode = ara::exec::MakeErrorCode(eCode, data);
    auto& execErrorDomain = ara::exec::GetExecErrorDomain();
    ASSERT_THROW(execErrorDomain.ThrowAsException(araCoreErrCode), ara::exec::ExecException);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of copy constructor**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     check the copy constructor                                            Success
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ExecutionClient_CopyCtr)
{
    // check the copy constructor
    ara::exec::ExecutionClient exclient1;

    ASSERT_NO_FATAL_FAILURE(ara::exec::ExecutionClient exclient2 = exclient1);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager with negative file descriptor using C wrapper**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Set EXE_CLIENT_ENV_VAR variable to -1
///     2     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     3     Invoke ReportExecutionState                                           ReportExecutionState returns
///                                                                                 -1.
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_CWrapper_NegativeFd)
{
    // Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;

    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager with empty EnvVar using C wrapper**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Set EXE_CLIENT_ENV_VAR variable to empty
///     2     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     3     Invoke ReportExecutionState                                           ReportExecutionState returns
///                                                                                 -1
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_CWrapper_EmptyEnv)
{
    // Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;

    setenv(utils::EXE_CLIENT_ENV_VAR, "", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager without EnvVar using C wrapper**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Unset EXE_CLIENT_ENV_VAR variable
///     2     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     3     Invoke ReportExecutionState                                           ReportExecutionState returns
///                                                                                 -1.
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_CWrapper_NoEnv)
{
    // Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;

    // Clearing env variable
    unsetenv(utils::EXE_CLIENT_ENV_VAR);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager with no integer for env**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Set EXE_CLIENT_ENV_VAR variable to string
///     2     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     3     Invoke ReportExecutionState                                           ReportExecutionState returns
///                                                                                 kCommunicationError
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_EnvNoInt)
{
    ara::exec::ExecutionClient client;

    // Setting EXE_CLIENT_ENV_VAR variable to string
    setenv(utils::EXE_CLIENT_ENV_VAR, "abc", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kCommunicationError));
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager with failure while writing the state to pipe**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Set EXE_CLIENT_ENV_VAR variable
///     2     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     3     write call failure
///     4     Invoke ReportExecutionState                                           ReportExecutionState returns
///                                                                                 kGeneralError
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_WriteReturnsError)
{
    ara::exec::ExecutionClient client;

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "4", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    /*write system call returns -1*/
    FailWriteIn(1, -1);

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kGeneralError));
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic Reporting State of Application to Execution Manager**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result
/// ========= ===================================================================== ============================
///     1     Create a pipe
///     2     Store pipe fd write end to buffer
///     3     Set EXE_CLIENT_ENV_VAR variable
///     4     Re-initialize gimpl to  re invoke ExeClientImpl constructor
///     5     Reporting Running State                                                ReportExecutionState
///                                                                                  returns KGeneralError
///     6     Closing write end of pipe
/// ========= ===================================================================== ============================
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionState_WriteFailureWithPipe)
{
    // Execution Client Object
    ara::exec::ExecutionClient client;
    int32_t fd[1], ret;
    char stringFd[10];

    // Creating Pipe
    ret = pipe(fd);
    ASSERT_EQ(ret, 0);

    // Storing pipe fd write end to buffer
    sprintf(stringFd, "%d", fd[0]);

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, stringFd, 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    // Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kGeneralError));

    ret = close(fd[0]);
    ASSERT_EQ(ret, 0);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failing WaitNewData() inside the ExecutionClientImpl**
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionStateWaitForNewDataFail)
{

    pipc_sa::pimp::Socket<exm::utils::PIPC_MAXPAYLOAD, exm::utils::PIPC_QUEUE_SIZE> socket{};

    socket.create("EXM_ExecClient999");

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "999", 1);

    ara::exec::ExecutionClient client;
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kInvalidTransition));
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for valid report inside the ExecutionClientImpl**
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionStateValidReport)
{

    pipc_sa::pimp::Socket<exm::utils::PIPC_MAXPAYLOAD, exm::utils::PIPC_QUEUE_SIZE> socket{};

    socket.create("EXM_ExecClient999");

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "999", 1);

    ara::exec::ExecutionClient client;
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    PipcMessage message;
    socket.tryReceive(message);
    message.transactionId = static_cast<int8_t>(StdReturnType::OK);
    socket.trySend(message);

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    ASSERT_TRUE(rv.HasValue());
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for invalid report inside the ExecutionClientImpl**
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionStateInvalidReport)
{

    pipc_sa::pimp::Socket<exm::utils::PIPC_MAXPAYLOAD, exm::utils::PIPC_QUEUE_SIZE> socket{};

    socket.create("EXM_ExecClient999");

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "999", 1);

    ara::exec::ExecutionClient client;
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    PipcMessage message;
    socket.tryReceive(message);
    message.transactionId = static_cast<int8_t>(StdReturnType::INVALID_STATE);
    socket.trySend(message);

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kInvalidTransition));
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for invalid argument given to the ReportExecutionState()**
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionStateInvalidArgument)
{

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "999", 1);

    ara::exec::ExecutionClient client;
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    auto rv = client.ReportExecutionState(static_cast<ara::exec::ExecutionState>(-1));
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kGeneralError));
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ara_exec_ReportExecutionStateRunning() success reporting**
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, araexecReportExecutionStateRunningSuccess)
{

    pipc_sa::pimp::Socket<exm::utils::PIPC_MAXPAYLOAD, exm::utils::PIPC_QUEUE_SIZE> socket{};

    socket.create("EXM_ExecClient999");

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "999", 1);

    ara::exec::ExecutionClient client;
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    PipcMessage message;
    socket.tryReceive(message);
    message.transactionId = static_cast<int8_t>(StdReturnType::OK);
    socket.trySend(message);

    auto rv = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(rv, 0);
}

/// @page ara_exec_r2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failing SendMessage() inside ExecutionClientImpl**
///
/// @endverbatim
/// @}
TEST_F(ara_exec_r2111_UT, ReportExecutionStateFailToReport)
{

    pipc_sa::pimp::Socket<exm::utils::PIPC_MAXPAYLOAD, exm::utils::PIPC_QUEUE_SIZE> socket{};
    pipc_sa::pimp::Socket<exm::utils::PIPC_MAXPAYLOAD, exm::utils::PIPC_QUEUE_SIZE> socket_client{};

    socket.create("EXM_ExecClient999");
    socket_client.connect("EXM_ExecClient999");
    PipcMessage message;
    message.transactionId = static_cast<int8_t>(StdReturnType::INVALID_STATE);
    for (int i = 0; i < static_cast<int>(exm::utils::PIPC_QUEUE_SIZE); i++)
    {
        socket_client.trySend(message);
    }
    socket_client.close();

    // Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "999", 1);

    ara::exec::ExecutionClient client;
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; // WA for Warning

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kGeneralError));
}

} // namespace testing
} // namespace exm
