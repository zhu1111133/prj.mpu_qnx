//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     ReportExecutionState from ara_exec
 *  \copyright Robert Bosch GmbH  201
 *  \author    Jyothi Kuntegowda
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
#include "ValidateVersionInfo.hpp"

#include "ara/exec/execution_client.h"
#include "exclt/ExecutionClientImpl.hpp"
#include "ara/exec/execution_client.h"
#include "ara_exec_r1810/VersionInfo_LibrbAraExec_R1810.h"

#define CWRAPPER_SUCCESS 0
#define CWRAPPER_GENERALERROR -1

namespace exm
{
namespace exclt
{
extern ExecutionClientImpl gimpl;
}
}

namespace exm
{
namespace testing
{

TEST(T_ARA_EXEC_VersionInfo, AraExecVersionInfo)
{
    printf("ara::exec Versioning Info: %s\n", VersionInfo_LibrbAraExec_R1810());
    ValidateVersionInfo(VersionInfo_LibrbAraExec_R1810());
}

/*! \class    ARA_EXEC_ExecutionClient
 *  \brief    Fixture for component testing of the ARA_EXEC_ExecutionClient
 */

class ARA_EXEC_ExecutionClient : public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
         *
         *  This is called for every test fixture (TEST_F) before the test body execution
         *
         *  \return void
         */
    virtual void SetUp()
    {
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
        //Clearing env variable
        unsetenv(utils::EXE_CLIENT_ENV_VAR);
    }
};

/// \test Basic Reporting State of Application to Execution Manager.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_validFd)
{
    ara::exec::ExecutionReturnType rv = ara::exec::ExecutionReturnType::kGeneralError;
    ara::exec::ExecutionState state;
    //Execution Client Object
    ara::exec::ExecutionClient client;
    ssize_t size = sizeof(state);
    ssize_t bytesRead;
    int32_t fd[2], ret;
    char stringFd[10];
    char c;

    //Creating Pipe
    ret = pipe(fd);
    ASSERT_EQ(ret, 0);

    //Storing pipe fd write end to buffer
    sprintf(stringFd, "%d", fd[1]);

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, stringFd, 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kSuccess);

    //Reading back state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kRunning);

    //Reporting Terminating State
    rv = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kSuccess);

    //Reading state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kTerminating);

    //Closing write end of pipe
    ret = close(fd[1]);
    ASSERT_EQ(ret, 0);

    //Closing read end of pipe
    ret = close(fd[0]);
    ASSERT_EQ(ret, 0);
}

/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_Negativefd)
{
    ara::exec::ExecutionReturnType rv = ara::exec::ExecutionReturnType::kGeneralError;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);
}

/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_NoEnv)
{
    ara::exec::ExecutionReturnType rv = ara::exec::ExecutionReturnType::kGeneralError;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Clearing env variable
    unsetenv(utils::EXE_CLIENT_ENV_VAR);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);
}

/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_EmptyEnv)
{
    ara::exec::ExecutionReturnType rv = ara::exec::ExecutionReturnType::kGeneralError;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to empty string
    setenv(utils::EXE_CLIENT_ENV_VAR, "", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);
}

/// \test Reporting State of Application to Execution Manager wit no integer for env.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_EnvNoInt)
{
    ara::exec::ExecutionReturnType rv = ara::exec::ExecutionReturnType::kGeneralError;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to string
    setenv(utils::EXE_CLIENT_ENV_VAR, "abc", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);
}

/// \test Reporting State of Application to Execution Manager wit no integer for env.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_EnvDoubleInt)
{
    ara::exec::ExecutionReturnType rv = ara::exec::ExecutionReturnType::kGeneralError;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to double integer
    setenv(utils::EXE_CLIENT_ENV_VAR, "123 456", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);

    rv = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    ASSERT_EQ(rv, ara::exec::ExecutionReturnType::kGeneralError);
}

/// \test Basic Reporting State of Application to Execution Manager.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_CWrapper_validFd)
{
    ara::exec::ExecutionState state;
    //Execution Client Object
    ara::exec::ExecutionClient client;
    ssize_t size = sizeof(state);
    ssize_t bytesRead;
    int32_t fd[2], ret;
    char stringFd[10];
    char c;
    int8_t executionclient_running = 0x7F;
    int8_t executionclient_terminating = 0x7F;

    //Creating Pipe
    ret = pipe(fd);
    ASSERT_EQ(ret, 0);

    //Storing pipe fd write end to buffer
    sprintf(stringFd, "%d", fd[1]);

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, stringFd, 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_SUCCESS);

    //Reading back state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kRunning);

    //Reporting Terminating State
    executionclient_terminating = ara_exec_ReportExecutionStateTerminating();
    ASSERT_EQ(executionclient_terminating, CWRAPPER_SUCCESS);

    //Reading state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kTerminating);

    //Closing write end of pipe
    ret = close(fd[1]);
    ASSERT_EQ(ret, 0);

    //Closing read end of pipe
    ret = close(fd[0]);
    ASSERT_EQ(ret, 0);
}

/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_CWrapper_Negativefd)
{
    //Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;
    int8_t executionclient_terminating = 0x7F;

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

    //Reporting Terminating State
    executionclient_terminating = ara_exec_ReportExecutionStateTerminating();
    ASSERT_EQ(executionclient_terminating, CWRAPPER_GENERALERROR);
}
/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_CWrapper_NoEnv)
{
    int8_t executionclient_running = 0x7F;
    int8_t executionclient_terminating = 0x7F;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Clearing env variable
    unsetenv(utils::EXE_CLIENT_ENV_VAR);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

    //Reporting Terminating State
    executionclient_terminating = ara_exec_ReportExecutionStateTerminating();
    ASSERT_EQ(executionclient_terminating, CWRAPPER_GENERALERROR);
}

/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_CWrapper_EmptyEnv)
{
    int8_t executionclient_running = 0x7F;
    int8_t executionclient_terminating = 0x7F;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to empty string
    setenv(utils::EXE_CLIENT_ENV_VAR, "", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

    //Reporting Terminating State
    executionclient_terminating = ara_exec_ReportExecutionStateTerminating();
    ASSERT_EQ(executionclient_terminating, CWRAPPER_GENERALERROR);
}

/// \test Reporting State of Application to Execution Manager wit no integer for env.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_CWrapper_EnvNoInt)
{
    int8_t executionclient_running = 0x7F;
    int8_t executionclient_terminating = 0x7F;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to string
    setenv(utils::EXE_CLIENT_ENV_VAR, "abc", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

    //Reporting Terminating State
    executionclient_terminating = ara_exec_ReportExecutionStateTerminating();
    ASSERT_EQ(executionclient_terminating, CWRAPPER_GENERALERROR);
}

/// \test Reporting State of Application to Execution Manager wit no integer for env.
TEST_F(ARA_EXEC_ExecutionClient, ReportExecutionState_CWrapper_EnvDoubleInt)
{
    int8_t executionclient_running = 0x7F;
    int8_t executionclient_terminating = 0x7F;
    //Execution Client Object
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to double integer
    setenv(utils::EXE_CLIENT_ENV_VAR, "123 456", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gimpl) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

    //Reporting Terminating State
    executionclient_terminating = ara_exec_ReportExecutionStateTerminating();
    ASSERT_EQ(executionclient_terminating, CWRAPPER_GENERALERROR);
}
TEST_F(ARA_EXEC_ExecutionClient, CheckCopyCtrAndCopyAssign)
{
    ara::exec::ExecutionClient eClient1, eClient2;

    ASSERT_NO_FATAL_FAILURE(eClient2 = eClient1);
    ASSERT_NO_FATAL_FAILURE(ara::exec::ExecutionClient eClient3 = eClient2);
    ASSERT_NO_FATAL_FAILURE(eClient2 = eClient2);
}
} //namespace testing
} //namespace exm
