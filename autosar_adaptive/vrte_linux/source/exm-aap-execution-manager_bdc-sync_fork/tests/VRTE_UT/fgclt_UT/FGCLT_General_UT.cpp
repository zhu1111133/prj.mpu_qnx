//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      T_FGCLT_General_UT.cpp
///  @brief
///  @copyright Robert Bosch GmbH  2018
///  @author    Jyothi Kuntgowda

#include "gtest/gtest.h"
#include "FGCLT_Base_UT.hpp"
#include "utils/EnVariables.hpp"

namespace exm
{
namespace testing
{

/// @class    FGCLT_General_UT
/// @brief Fixture for unit testing of the FuncGroupClient_UT class.
///
/// @page FGCLT_General_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGCLT_General_UT
///      :id: TS_UT_FGCLT_General
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Scope**
///
///           This unit test case is to verify the function group client initialization.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupClient_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGCLT_General_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGCLT_General_UT: public FGCLT_Base_UT
{
public:
    void SetUp()
    {
        //fd variables are global variables, reinitializing for every test
        fds_1[0] = {-1}; fds_1[1] = {-1};
        fds_2[0] = {-1}; fds_2[1] = {-1};
        FGCLT_Base_UT::SetUp();
        ASSERT_GT(fds_1[0], -1);
        ASSERT_GT(fds_2[1], -1);
    }

    void TearDown()
    {
        FGCLT_Base_UT::TearDown();
    }

    void SetUpEnv()
    {
        //Set env vars to read from StateClient
        //Reserve buffer for int string, unint64 is about 10^18, so 20 chars should be sufficient with margin.
        char buffer[20];
        int rv = sprintf(buffer, "%d", fds_1[0]);
        ASSERT_GT(rv, 0);
        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, buffer, 0);
        ASSERT_EQ(rv, 0);

        rv = sprintf(buffer, "%d", fds_2[1]);
        ASSERT_GT(rv, 0);
        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, buffer, 0);
        ASSERT_EQ(rv, 0);
    }

    void UnSetUpEnv()
    {
        int result = unsetenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR);
        EXPECT_EQ(result, 0);
        result = unsetenv(utils::CLIENT_SEND_PIPE_ENV_VAR);
        EXPECT_EQ(result, 0);
    }
};

/// @page FGCLT_General_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality with valid fds passed in constructors**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_General_UT, SetStateBasic_FdFromConstructor)
{
    //Passing valid file descriptors to FG client.
    FuncGroupClient localClient(FGCLT_Base_UT::fds_1[0],FGCLT_Base_UT::fds_2[1] );

    ::bosch::vrte::exm::StateClientResult result = localClient.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
    WaitForResponses();
}

/// @page FGCLT_General_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState functionality with default constructor,FDs will be read from CLIENT_SEND_PIPE_ENV_VAR and CLIENT_RECEIVE_PIPE_ENV_VAR**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_General_UT, SetStateBasic_FdsFromEnV)
{
    FuncGroupClient localClient;
    SetUpEnv();

    ::bosch::vrte::exm::StateClientResult result = localClient.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectSetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);
    ReplyNextSetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, 0);
    WaitForResponses();

    UnSetUpEnv();
}

/// @page FGCLT_General_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality with valid fds passed in constructors**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_General_UT, GetStateBasic_FdFromConstructor)
{
    //Passing valid file descriptors to FG client.
    FuncGroupClient localClient(FGCLT_Base_UT::fds_1[0],FGCLT_Base_UT::fds_2[1] );

    const char* fgState = "TestState_1";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    ::bosch::vrte::exm::StateClientResult result = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);
    ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgState);
    WaitForResponses();

    int strTest = strcmp(fgStateBuffer, fgState);
    ASSERT_EQ(strTest, 0);
}

/// @page FGCLT_General_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality with with default constructor,FDs will be read from CLIENT_SEND_PIPE_ENV_VAR and CLIENT_RECEIVE_PIPE_ENV_VAR**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_General_UT, GetStateBasic_FdsFromEnV)
{
    FuncGroupClient localClient;

    const char* fgState = "TestState_1";
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] =
    { 0 };

    SetUpEnv();

    ::bosch::vrte::exm::StateClientResult result = localClient.GetState("FG1", fgStateBuffer,
            sizeof(fgStateBuffer), notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);

    ExpectGetStateCalls(::bosch::vrte::exm::StateClientResult::OK, 1);
    ReplyNextGetStateMessageWith(::bosch::vrte::exm::StateClientResult::OK, fgState);
    WaitForResponses();

    int strTest = strcmp(fgStateBuffer, fgState);
    ASSERT_EQ(strTest, 0);

    UnSetUpEnv();
}

/// @page FGCLT_General_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Passing invalid file descriptors to FG Client constructor.**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_General_UT, InvalidfdToConstructors)
{
    //In FGCLT_General_UT test base setup function valid fds will be assigned.
    //assigning -1 to validate negative case
    fds_1[0] = {-1}; fds_1[1] = {-1};
    fds_2[0] = {-1}; fds_2[1] = {-1};

    FuncGroupClient localClient(FGCLT_Base_UT::fds_1[0], FGCLT_Base_UT::fds_2[1]);

    ::bosch::vrte::exm::StateClientResult result = localClient.SetState("FG1", "State1", notifier);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::FAILED);
}

}
}


