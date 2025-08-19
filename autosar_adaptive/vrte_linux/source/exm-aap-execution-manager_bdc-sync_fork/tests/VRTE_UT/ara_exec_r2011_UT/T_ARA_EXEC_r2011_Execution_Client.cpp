//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     ReportExecutionState from ara_exec
 *  \copyright Robert Bosch GmbH  2021
 *  \author    uku2kor
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
// #include "ValidateVersionInfo.hpp"

#include "ara/core/error_code.h"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "exclt/ExecutionClientImpl.hpp"
#include "ara_exec/VersionInfo_LibrbAraExec.h"
#include "function_replacement/Stdio.hpp"

#define CWRAPPER_SUCCESS 0
#define CWRAPPER_GENERALERROR -1

namespace exm
{
namespace exclt
{
extern ExecutionClientImpl gclient;
}
}

namespace exm
{
namespace testing
{

// Test commented test to exclude rapidjson files from coverage

// TEST(T_ARA_EXEC_VersionInfo, AraExecVersionInfo)
// {
//     printf("ara::exec Versioning Info: %s\n", VersionInfo_LibrbAraExec());
//     ValidateVersionInfo(VersionInfo_LibrbAraExec());
// }

/// @brief Ara Execution Client Unit Test
/// 
/// @page AraExecutionClient2011_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ARA_EXEC_r2011_ExecutionClient_UT
///      :id: TS_CLASS_ARA_EXECUTION_CLIENT_2011
///      :status: accepted
///      :tests: 
///         DD_REPORT_EXECUTION_STATE
/// 
///      **Test Scope**
/// 
///          This Unit test is focusing on AraExecutionClient.
/// 
///      **Test Design**
/// 
///          Google test with mocked interfaces for ARA_EXEC_r2011_ExecutionClient_UT class.
/// 
///      **Test cases**
/// 
///      .. doxygenpage:: AraExecutionClientUnitTestCases2011
///         :project: exm_aap_execution_manager
/// 
/// @endverbatim
/// @}


/*! \class    ARA_EXEC_ExecutionClient
 *  \brief    Fixture for Unit testing of the ARA_EXEC_ExecutionClient
 */

class ARA_EXEC_r2011_ExecutionClient_UT : public ::testing::Test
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

/// @page AraExecutionClientUnitTestCases2011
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

/// \test Reporting State of Application to Execution Manager with negative file descriptor.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_Negativefd)
{
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kCommunicationError));

}

/// @page AraExecutionClientUnitTestCases2011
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
///     5     Reporting Running State            
///     6     Reading back state info
///     7     validating the state info                                              success                                         
///     8     Reporting Running State
///     9     Reading state info 
///     10    validating the state info                                              success
///     11    Closing write end of pipe 
///     12    Closing read end of pipe                                        
/// ========= ===================================================================== ============================
///                                                                                                          
/// @endverbatim
/// @}

/// \test Basic Reporting State of Application to Execution Manager.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_validFd)
{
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
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_TRUE(rv.HasValue());

    //Reading back state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kRunning);

    //Reporting Running State
    auto rv2 = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_TRUE(rv2.HasValue());

    //Reading state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kRunning);

    //Closing write end of pipe
    ret = close(fd[1]);
    ASSERT_EQ(ret, 0);

    //Closing read end of pipe
    ret = close(fd[0]);
    ASSERT_EQ(ret, 0);
}

/// @page AraExecutionClientUnitTestCases2011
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
/// \test Testing of method Name() in the exec_error_domain header
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ExecErrDomain_Name)
{
    //check the interface method Name()
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Name(), "Exec");
}

/// @page AraExecutionClientUnitTestCases2011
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

/// \test Testing of method Message() in the exec_error_domain header
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ExecErrDomain_Message)
{
    //check the interface method Message() -> error codes for the different execerrc error types
    ara::core::ErrorDomain::CodeType errCode[] = { 1, 2, 3, 4, 5, 6 };
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[0]), "Some unspecified error occurred");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[1]), "Invalid argument was passed");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[2]), "Communication error occurred");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[3]), "Wrong meta model identifier passed to a function");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[4]), "Transition to the requested Function Group state was cancelled by a newer request");
    ASSERT_STREQ(ara::exec::GetExecErrorDomain().Message(errCode[5]), "Transition to the requested Function Group state failed");
}

/// @page AraExecutionClientUnitTestCases2011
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
/// \test Testing of method ThrowAsException() in the exec_error_domain header
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ExecErrDomain_Throw)
{
    //check the interface method ThrowAsException()
    ara::core::ErrorDomain::SupportDataType data = 1;
    ara::exec::ExecErrc eCode = ara::exec::ExecErrc::kGeneralError;
    ara::core::ErrorCode araCoreErrCode = ara::exec::MakeErrorCode(eCode, data);
    ASSERT_NO_FATAL_FAILURE(ara::exec::ExecException exmException(araCoreErrCode));
    ASSERT_NO_FATAL_FAILURE(ara::exec::GetExecErrorDomain().ThrowAsException(araCoreErrCode));
}

/// @page AraExecutionClientUnitTestCases2011
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing of copy construtor**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result     
/// ========= ===================================================================== ============================
///     1     check the copy constructor                                            Success
/// ========= ===================================================================== ============================
///                                                                                                          
/// @endverbatim
/// @}
/// \test Testing of method ThrowAsException() in the exec_error_domain header
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ExecutionClient_CopyCtrAndAssign)
{
    //check the copy constructor
    ara::exec::ExecutionClient exclient1, exclient2;

    ASSERT_NO_FATAL_FAILURE(exclient2 = exclient1);
    ASSERT_NO_FATAL_FAILURE(exclient2 = exclient2);
    ASSERT_NO_FATAL_FAILURE(ara::exec::ExecutionClient exclient3 = exclient1);
}

/// @page AraExecutionClientUnitTestCases2011
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic Reporting State of Application to Execution Manager C wrapper**
///
/// ========= ===================================================================== ============================
/// Test Step Description                                                           Expected Result     
/// ========= ===================================================================== ============================
///     1     Create a pipe
///     2     Store pipe fd write end to buffer                                          
///     3     Set EXE_CLIENT_ENV_VAR variable
///     4     Re-initialize gimpl to  re invoke ExeClientImpl constructor 
///     5     Reporting Running State            
///     6     Reading back state info
///     7     validating the state info                                              success                                         
///     8     Reporting Running State
///     9     Reading state info 
///     10    validating the state info                                              success
///     11    Closing write end of pipe 
///     12    Closing read end of pipe                                        
/// ========= ===================================================================== ============================
///                                                                                                          
/// @endverbatim
/// @}

/// \test Basic Reporting State of Application to Execution Manager C wrapper.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_CWrapper_validFd)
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
    int8_t executionclient_runningInstance = 0x7F;

    //Creating Pipe
    ret = pipe(fd);
    ASSERT_EQ(ret, 0);

    //Storing pipe fd write end to buffer
    sprintf(stringFd, "%d", fd[1]);

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, stringFd, 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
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

    //Reporting Running State
    executionclient_runningInstance = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_runningInstance, CWRAPPER_SUCCESS);

    //Reading state info
    bytesRead = read(fd[0], &c, size);
    ASSERT_EQ(bytesRead, size);

    //validating the state info
    state = (ara::exec::ExecutionState(c));
    ASSERT_EQ(state, ara::exec::ExecutionState::kRunning);

    //Closing write end of pipe
    ret = close(fd[1]);
    ASSERT_EQ(ret, 0);

    //Closing read end of pipe
    ret = close(fd[0]);
    ASSERT_EQ(ret, 0);
}

/// @page AraExecutionClientUnitTestCases2011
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
/// \test Reporting State of Application to Execution Manager with negative file descriptor using C wrapper.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_CWrapper_Negativefd)
{
    //Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;

    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);
}

/// @page AraExecutionClientUnitTestCases2011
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
/// \test Reporting State of Application to Execution Manager with empty EnvVar using C wrapper.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_CWrapper_EmptyEnv)
{
    //Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;

    setenv(utils::EXE_CLIENT_ENV_VAR, "", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

}

/// @page AraExecutionClientUnitTestCases2011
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
/// \test Reporting State of Application to Execution Manager without EnvVar using C wrapper.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_CWrapper_NoEnv)
{
    //Execution Client Object
    ara::exec::ExecutionClient client;
    int8_t executionclient_running = 0x7F;

    //Clearing env variable
    unsetenv(utils::EXE_CLIENT_ENV_VAR);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    executionclient_running = ara_exec_ReportExecutionStateRunning();
    ASSERT_EQ(executionclient_running, CWRAPPER_GENERALERROR);

}

/// @page AraExecutionClientUnitTestCases2011
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reporting State of Application to Execution Manager wit no integer for env**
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
/// \test Reporting State of Application to Execution Manager wit no integer for env.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_EnvNoInt)
{
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable to string
    setenv(utils::EXE_CLIENT_ENV_VAR, "abc", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kCommunicationError));

}

/// @page AraExecutionClientUnitTestCases2011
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
/// \test Reporting State of Application to Execution Manager with failure while writing the state to pipe.
TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_WriteReturnsError)
{
    ara::exec::ExecutionClient client;

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, "4", 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    /*write system call returns -1*/
    FailWriteIn(1,-1);
    
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kGeneralError));

}

/// @page AraExecutionClientUnitTestCases2011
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

TEST_F(ARA_EXEC_r2011_ExecutionClient_UT, ReportExecutionState_WriteFailureWithPipe)
{
    ara::exec::ExecutionState state;
    //Execution Client Object
    ara::exec::ExecutionClient client;
    ssize_t size = sizeof(state);
    ssize_t bytesRead;
    int32_t fd[1], ret;
    char stringFd[10];
    char c;

    //Creating Pipe
    ret = pipe(fd);
    ASSERT_EQ(ret, 0);

    //Storing pipe fd write end to buffer
    sprintf(stringFd, "%d", fd[0]);

    //Setting EXE_CLIENT_ENV_VAR variable
    setenv(utils::EXE_CLIENT_ENV_VAR, stringFd, 1);

    // Re-initialize gimpl to  re invoke ExeClientImpl constructor
    exm::exclt::ExecutionClientImpl* TEST_gimpl = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
    (void)TEST_gimpl; //WA for Warning

    //Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    ASSERT_FALSE(rv.HasValue());
    ASSERT_TRUE(rv.CheckError(ara::exec::ExecErrc::kGeneralError));

    ret = close(fd[0]);
    ASSERT_EQ(ret, 0);
}

} //namespace testing
} //namespace exm
