//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IChannel.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/Mock_ITimeout.hpp"

#include "function_replacement/Mutex.hpp"
#include "function_replacement/Time.hpp"

#define private public
#include "fgclt/FuncGroupJob.hpp"
#undef private

namespace exm
{
namespace testing
{


/// @brief Fixture for unit testing of the FuncGroupJob_UT class.

/// @page FuncGroupJob_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupJob_UT
///      :id: TS_UT_FuncGroupJob
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Scope**
///
///           This unit test case is to verify the process jobs involved in the function group.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupJob_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupJob_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FuncGroupJob_UT
class FuncGroupJob_UT : public ::testing::Test
{
    public:

    virtual void SetUp() override
    {
        timeoutServer.DelegateToFake();
    }

    virtual void TearDown() override
    {

    }

    FuncGroupJob funcGroupJob;  // Unit under test
    Mock_ITimeoutServer timeoutServer;
    Mock_IStateClientNotificator notif;
    Mock_IChannel channel;
    Mock_ITimeout timeout;
};

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: TimeoutNotification with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationMutexFails)
{
    FailLockingIn(1);
    funcGroupJob.TimeoutNotification(nullptr);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InitJob with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InitJobMutexFails)
{
    FailLockingIn(1);
    ASSERT_ERR(funcGroupJob.InitJob(timeoutServer,channel));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InitJob with invalid state**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InitJobInvalidState)
{
    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    ASSERT_ERR(funcGroupJob.InitJob(timeoutServer,channel));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareSetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareSetStateMutexFails)
{
    FailLockingIn(1);
    ASSERT_ERR(funcGroupJob.PrepareSetState(0U,notif,1U));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareGetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetStateMutexFails)
{
    FailLockingIn(1);
    ASSERT_ERR(funcGroupJob.PrepareGetState(0U, notif, const_cast<char*>(""), 0U, true));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareGetState with failing get time**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetStateJobStateFails)
{
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR;
    ASSERT_ERR(funcGroupJob.PrepareGetState(0U, notif, const_cast<char*>(""), 0U, true));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareSetState with idle state fail**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareSetState_Idle)
{
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR;
    ASSERT_ERR(funcGroupJob.PrepareSetState(0U, notif, 1U));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareGetState with failing get time**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetStateGetTimeFails)
{
    FailGetTimeIn(1);
    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    ASSERT_ERR(funcGroupJob.PrepareGetState(0U, notif, const_cast<char*>(""), 0U, true));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: Cancel with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CancelMutexFails)
{
    FailLockingIn(1);
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE;
    funcGroupJob.Cancel();
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_STATE);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: CheckFinishGetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishGetStateMutexFails)
{
    FailLockingIn(1);
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_ERR(funcGroupJob.CheckFinishGetState(0U,result,"",""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: CheckFinishSetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishSetStateMutexFails)
{
    FailLockingIn(1);
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_ERR(funcGroupJob.CheckFinishSetState(0U,result,"",""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InsideCheckFinishGetState which fails getting time during get state message retry**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetStateGetTimeFails)
{
    FailGetTimeIn(1);
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    funcGroupJob.transactionId = 0U;
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;
    funcGroupJob.ipcTimeout = &timeout;
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.getStateResponseMaxSize = 100;
    FuncGroupJob::StackDataGetStateFinished stateFinished;
    EXPECT_CALL(timeout, Cancel());
    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U,result,"","",stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishGetState invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetState_Invalid)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    ASSERT_ERR(funcGroupJob.InsideCheckFinishGetState(0, result,"","", stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishSetState invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishSetState_Invalid)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FuncGroupJob::StackDataSetStateFinished stateFinished;
    FuncGroupJob::StackDataSetStatePartFinished stackObjSetStatePart;

    ASSERT_ERR(funcGroupJob.InsideCheckFinishSetState(0, result,"","", stateFinished, stackObjSetStatePart));

    funcGroupJob.transactionId = 5;
    ASSERT_ERR(funcGroupJob.InsideCheckFinishSetState(0, result,"","", stateFinished, stackObjSetStatePart));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CheckFinishSetState invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishGetExecutionError_Invalid)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;

    // The API implementation is flawed because if you call (the public method) CheckFinishGetExecutionError
    // before calling various other methods first (which you need to do), it used to have a segmentation violation.
    // Arguably, as a user of the class, you should have read the documentation, but equally, it should
    // not be possible to crash the process by not understanding how to use the class.
    // A redesign of the class is beyond to the scope of the current task, so the class implementation itself
    // has been changed slightly so it no longer crashes. However the flow of the class usage should be
    // investigated.

    ASSERT_EQ(::exm::StdReturnType::GENERAL_ERROR, funcGroupJob.CheckFinishGetExecutionError(255, result,"",""));
    ASSERT_EQ(::exm::StdReturnType::INVALID_STATE, funcGroupJob.CheckFinishGetExecutionError(0, result,"",""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishSetState valid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetExecutionError_Valid)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FuncGroupJob::StackDataGetExecutionErrorFinished stackObjGetExecutionError;
    constexpr char* testString = const_cast<char*>("abcde");
    constexpr uint32_t testStringLength = strlen(testString);
    char testBuffer[testStringLength] = "";

    EXPECT_CALL(timeoutServer, GetNew(::testing::_));

    ASSERT_OK(funcGroupJob.InitJob(timeoutServer,channel));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
    ASSERT_EQ(::exm::StdReturnType::INVALID_STATE, funcGroupJob.InsideCheckFinishGetExecutionError(0, result,"","", stackObjGetExecutionError));

    uint32_t responseSize = 0;
    ASSERT_OK(funcGroupJob.PrepareGetExecutionError(0, notif, const_cast<char*>(""), responseSize));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR);

    ASSERT_OK(funcGroupJob.InsideCheckFinishGetExecutionError(0, result, const_cast<char*>(""), const_cast<char*>(""), stackObjGetExecutionError));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
    ASSERT_EQ(stackObjGetExecutionError.result_, result);
    ASSERT_EQ(strlen(stackObjGetExecutionError.getExecutionErrorResponseBuffer_), responseSize);
    ASSERT_EQ(stackObjGetExecutionError.getExecutionErrorResponseMaxSize_, responseSize);

    // Manually force the jobState back to IDLE and start again
    responseSize = strlen(testString);
    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    ASSERT_OK(funcGroupJob.PrepareGetExecutionError(0, notif,testBuffer, responseSize));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR);

    ASSERT_OK(funcGroupJob.InsideCheckFinishGetExecutionError(0, result, const_cast<char*>(""),testString, stackObjGetExecutionError));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
    ASSERT_EQ(stackObjGetExecutionError.result_, result);
    // The string is truncated to fit the trailing null
    ASSERT_EQ(strlen(stackObjGetExecutionError.getExecutionErrorResponseBuffer_), responseSize-1);
    ASSERT_EQ(stackObjGetExecutionError.getExecutionErrorResponseMaxSize_, responseSize-1);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: PrepareGetExecutionError invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetExecutionError_Invalid)
{
    ASSERT_ERR(funcGroupJob.PrepareGetExecutionError(0, notif, const_cast<char*>(""), 0));
}

} // testing
} // exm
