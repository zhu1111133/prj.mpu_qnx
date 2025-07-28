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
/// @file      FuncGroupJob_UT.cpp
/// @brief     Unit tests for the FuncGroupJob class
/// @author    Denis Gurita
//====================================================================================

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
///         This unit test case is to verify the process jobs involved in the function group.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupJob_UT class.
///
///         The following parameters have been boundary-tested:
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter              | Type         | Value                               | TestCase                                                        |
///         +========================+==============+=====================================+=================================================================+
///         | transactionId_         | Valid        | [-1 <= 0 <= UINT8_MAX]              | | -1: `PrepareSetState_BoundaryMIN`_                            |
///         |                        |              |                                     | | 0: `PrepareSetState_Idle`_                                    |
///         |                        |              |                                     | | UINT8_MAX: `PrepareSetState_BoundaryMAX`_                     |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | nrOfTransitionRequests | Valid        | [-1 <= 1 <= UINT32_MAX]             | | -1: `PrepareSetState_BoundaryMIN`_                            |
///         |                        |              |                                     | | 1: `PrepareSetState_Idle`_                                    |
///         |                        |              |                                     | | UINT32_MAX: `PrepareSetState_BoundaryMAX`_                    |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | transactionId_         | Valid        | [-1 <= 0 <= UINT8_MAX]              | | -1: `PrepareGetState_BoundaryMIN`_                            |
///         |                        |              |                                     | | 0: `PrepareGetStateMutexFails`_                               |
///         |                        |              |                                     | | UINT8_MAX: `PrepareGetState_BoundaryMAX`_                     |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | responseBufferSize     | Valid        | [-1 <= 0 <= UINT32_MAX]             | | -1: `PrepareGetState_BoundaryMIN`_                            |
///         |                        |              |                                     | | 0: `PrepareGetStateMutexFails`_                               |
///         |                        |              |                                     | | UINT32_MAX: `PrepareGetState_BoundaryMAX`_                    |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | timeoutMs              | Valid        | [-1 <= 0 <= UINT32_MAX]             | | -1: `PrepareGetState_BoundaryMIN`_                            |
///         |                        |              |                                     | | 0: `PrepareGetStateMutexFails`_                               |
///         |                        |              |                                     | | UINT32_MAX: `PrepareGetState_BoundaryMAX`_                    |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | transactionId_         | Valid        | [-1 <= 0 <= UINT8_MAX]              | | -1: `PrepareGetExecutionError_BoundaryMIN`_                   |
///         |                        |              |                                     | | 0: `PrepareGetExecutionErrorMutexFails`_                      |
///         |                        |              |                                     | | UINT8_MAX: `PrepareGetExecutionError_BoundaryMAX`_            |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | responseBufferSize     | Valid        | [-1 <= 0 <= UINT32_MAX]             | | -1: `PrepareGetExecutionError_BoundaryMIN`_                   |
///         |                        |              |                                     | | 0: `PrepareGetExecutionErrorMutexFails`_                      |
///         |                        |              |                                     | | UINT32_MAX: `PrepareGetExecutionError_BoundaryMAX`_           |
///         +------------------------+--------------+-------------------------------------+-----------------------------------------------------------------+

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

    virtual void TearDown() override {}

    FuncGroupJob funcGroupJob; // Unit under test
    Mock_ITimeoutServer timeoutServer;
    Mock_IStateClientNotificator notif;
    utils::PipcChannelSTM channel;
    Mock_ITimeout timeout;
};

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: TimeoutNotification with state wait for resend get state(Timer start success)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationResendGetStateTimerStartSuccess)
{
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.caller = &notif;
    funcGroupJob.channel = &channel;
    funcGroupJob.channel->Init("EXM_STM");
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_RESEND;

    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    funcGroupJob.TimeoutNotification(nullptr);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: TimeoutNotification with state wait for resend get state(Timer start failed)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationResendGetStateTimerStartFailed)
{
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.caller = &notif;
    funcGroupJob.channel = &channel;
    funcGroupJob.channel->Init("EXM_STM");
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_RESEND;

    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));
    funcGroupJob.TimeoutNotification(nullptr);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: TimeoutNotification with jobState wait for get state blocking**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationGetStateBlocking)
{
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.caller = &notif;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;

    EXPECT_CALL(notif, GetStateFinished(::testing::_, ::testing::_, ::testing::_));
    funcGroupJob.TimeoutNotification(nullptr);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: TimeoutNotification with jobState wait for set state**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationSetState)
{
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.caller = &notif;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_SET_STATE;

    EXPECT_CALL(notif, SetStateFinished(::testing::_, ::testing::_));
    funcGroupJob.TimeoutNotification(nullptr);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: TimeoutNotification with jobState wait for get execution error**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationGetExecutionError)
{
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.caller = &notif;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR;

    EXPECT_CALL(notif, GetExecutionErrorFinished(::testing::_, ::testing::_, ::testing::_));
    funcGroupJob.TimeoutNotification(nullptr);
}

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
/// **Test case: T_FuncGroupJob: TimeoutNotification with invalid job state**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, TimeoutNotificationInvalidState)
{
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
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
    ASSERT_ERR(funcGroupJob.InitJob(timeoutServer, channel));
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
    ASSERT_ERR(funcGroupJob.InitJob(timeoutServer, channel));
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
    ASSERT_ERR(funcGroupJob.PrepareSetState(0U, notif, 1U));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareSetState with failing timeout**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareSetStateTimeoutFails)
{
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroupJob.PrepareSetState(0U, notif, 1U));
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
/// **Test case: Boundary test for PrepareSetState with MAX value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareSetState_BoundaryMAX)
{
    uint8_t transactionId = UINT8_MAX;
    uint32_t nrOfTransitionRequests = UINT32_MAX;

    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ASSERT_OK(funcGroupJob.PrepareSetState(transactionId, notif, nrOfTransitionRequests));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for PrepareSetState with MIN value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareSetState_BoundaryMIN)
{
    uint8_t transactionId = -1;
    uint32_t nrOfTransitionRequests = -1;

    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::OK));
    
    ASSERT_OK(funcGroupJob.PrepareSetState(transactionId, notif, nrOfTransitionRequests));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for PrepareGetState with MAX value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetState_BoundaryMAX)
{
    uint8_t transactionId = UINT8_MAX;
    uint32_t responseBufferSize = UINT32_MAX;
    uint32_t timeoutMs = UINT32_MAX;

    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(funcGroupJob.PrepareGetState(transactionId, notif, const_cast<char*>(""), responseBufferSize, false, timeoutMs));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for PrepareGetState with MIN value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetState_BoundaryMIN)
{
    uint8_t transactionId = -1;
    uint32_t responseBufferSize = -1;
    uint32_t timeoutMs = -1;

    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(funcGroupJob.PrepareGetState(transactionId, notif, const_cast<char*>(""), responseBufferSize, false, timeoutMs));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for PrepareGetExecutionError with MAX value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetExecutionError_BoundaryMAX)
{
    uint8_t transactionId = UINT8_MAX;
    uint32_t responseBufferSize = UINT32_MAX;
    
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    
    ASSERT_ERR(funcGroupJob.PrepareGetExecutionError(transactionId, notif, const_cast<char*>(""), responseBufferSize));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for PrepareGetExecutionError with MIN value**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetExecutionError_BoundaryMIN)
{
    uint8_t transactionId = -1;
    uint32_t responseBufferSize = -1;
    
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    
    ASSERT_ERR(funcGroupJob.PrepareGetExecutionError(transactionId, notif, const_cast<char*>(""), responseBufferSize));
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
/// **Test case: T_FuncGroupJob: PrepareGetState with failing timeout**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetStateTimeoutFails)
{
    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    funcGroupJob.ipcTimeout = &timeout;

    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroupJob.PrepareGetState(0U, notif, const_cast<char*>(""), 0U, false));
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
/// **Test case: T_FuncGroupJob: Cancel with passing mutex**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, Cancel)
{
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_));
    EXPECT_CALL(timeout, Cancel());
    funcGroupJob.ipcTimeout->Start(500U, funcGroupJob, funcGroupJob.ipcTimeout);
    funcGroupJob.Cancel();
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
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
    ASSERT_ERR(funcGroupJob.CheckFinishGetState(0U, result, "", ""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: CheckFinishGetState with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishGetState)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_ERR(funcGroupJob.CheckFinishGetState(0U, result, "", ""));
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
    ASSERT_ERR(funcGroupJob.CheckFinishSetState(0U, result, "", ""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: CheckFinishSetState with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishSetState)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    ASSERT_ERR(funcGroupJob.CheckFinishSetState(0U, result, "", ""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareGetExecutionError with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetExecutionErrorMutexFails)
{
    FailLockingIn(1);
    ASSERT_ERR(funcGroupJob.PrepareGetExecutionError(0, notif, const_cast<char*>(""), 0));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: PrepareGetExecutionError with failing ipc timeout start**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, PrepareGetExecutionErrorStartFails)
{
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::IDLE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    ASSERT_ERR(funcGroupJob.PrepareGetExecutionError(0, notif, const_cast<char*>(""), 0));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishGetState calling FinishGetState**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetState_FinishGetState)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;
    funcGroupJob.transactionId = 0U;
    funcGroupJob.ipcTimeout = &timeout;
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.getStateResponseMaxSize = 1;
    FuncGroupJob::StackDataGetStateFinished stateFinished;
    char state[3];
    for (auto i = 0U; i < static_cast<uint32_t>(sizeof(state)); i++)
    {
        state[i] = ' ';
    }
    EXPECT_CALL(timeout, Cancel());

    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U, result, "", state, stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InsideCheckFinishGetState with time expiring**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetStateTimeIsUp)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    funcGroupJob.transactionId = 0U;
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.getStateTimeoutTime.m_microSec = 0;
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.getStateResponseMaxSize = 100;
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    EXPECT_CALL(timeout, Cancel());
    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U, result, "", "", stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InsideCheckFinishGetState with Repeating Get State request**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetStateRepeating)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    funcGroupJob.transactionId = 0U;
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;
    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.getStateTimeoutTime.m_microSec = 999999999999;
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.getStateResponseMaxSize = 100;
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    EXPECT_CALL(timeout, Cancel()).Times(1);
    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_));
    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U, result, "", "", stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InsideCheckFinishGetState with Repeating Get State and ipcTimeout->Cancel fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetStateRepeatingCancelFails)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    funcGroupJob.transactionId = 0U;
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;

    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.getStateTimeoutTime.m_microSec = 999999999999;
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.getStateResponseMaxSize = 100;
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    EXPECT_CALL(timeout, Cancel()).Times(2).WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));
    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U, result, "", "", stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupJob: InsideCheckFinishGetState with Repeating Get State and ipcTimeout->Start fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetStateRepeatingStartFails)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    funcGroupJob.transactionId = 0U;
    funcGroupJob.jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING;

    funcGroupJob.ipcTimeout = &timeout;
    funcGroupJob.getStateTimeoutTime.m_microSec = 999999999999;
    char respBuffer[100];
    funcGroupJob.getStateResponseBuffer = respBuffer;
    funcGroupJob.getStateResponseMaxSize = 100;
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));
    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U, result, "", "", stateFinished));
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
    ASSERT_OK(funcGroupJob.InsideCheckFinishGetState(0U, result, "", "", stateFinished));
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
    ASSERT_NE(funcGroupJob.jobState, exm::FuncGroupJob::JobState::WAIT_FOR_GET_STATE_BLOCKING);
    ASSERT_NE(funcGroupJob.jobState, exm::FuncGroupJob::JobState::WAIT_FOR_GET_STATE);
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    ASSERT_ERR(funcGroupJob.InsideCheckFinishGetState(0, result, "", "", stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishGetState invalid transaction Id**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishGetState_TransactionId)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    FuncGroupJob::StackDataGetStateFinished stateFinished;

    ASSERT_ERR(funcGroupJob.InsideCheckFinishGetState(2U, result, "", "", stateFinished));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishSetState result is OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishSetState_resultIsOk)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::OK;
    FuncGroupJob::StackDataSetStateFinished stateFinished;
    FuncGroupJob::StackDataSetStatePartFinished stackObjSetStatePart;

    funcGroupJob.failedTransitions = 0;
    funcGroupJob.pendingResponses = 1U;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_SET_STATE;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Cancel());
    ASSERT_OK(funcGroupJob.InsideCheckFinishSetState(0, result, "", "", stateFinished, stackObjSetStatePart));
    ASSERT_EQ(funcGroupJob.failedTransitions, 0);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishSetState pending response exist after set success**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, InsideCheckFinishSetState_PendingResponseExistAfterSet)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FuncGroupJob::StackDataSetStateFinished stateFinished;
    FuncGroupJob::StackDataSetStatePartFinished stackObjSetStatePart;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_SET_STATE;
    funcGroupJob.pendingResponses = 2U;
    funcGroupJob.ipcTimeout = &timeout;
    ASSERT_EQ(
            funcGroupJob.InsideCheckFinishSetState(0, result, "", "", stateFinished, stackObjSetStatePart),
            StdReturnType::OK); // full execution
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

    ASSERT_ERR(funcGroupJob.InsideCheckFinishSetState(0, result, "", "", stateFinished, stackObjSetStatePart)); // invalid jobState

    funcGroupJob.jobState = exm::FuncGroupJob::JobState::WAIT_FOR_SET_STATE;
    funcGroupJob.pendingResponses = 0U;
    ASSERT_OK(funcGroupJob.InsideCheckFinishSetState(0, result, "", "", stateFinished, stackObjSetStatePart)); // 0 pending responses

    funcGroupJob.pendingResponses = 1U;
    funcGroupJob.ipcTimeout = &timeout;
    EXPECT_CALL(timeout, Cancel());
    ASSERT_OK(funcGroupJob.InsideCheckFinishSetState(0, result, "", "", stateFinished, stackObjSetStatePart)); // full execution

    funcGroupJob.transactionId = 5;
    ASSERT_ERR(funcGroupJob.InsideCheckFinishSetState(0, result, "", "", stateFinished, stackObjSetStatePart)); // invalid trans id
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CheckCallSetStatePartFinished invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckCallSetStatePartFinished)
{
    FuncGroupJob::StackDataSetStatePartFinished stackObjSetStatePart;

    stackObjSetStatePart.doCall = true;
    stackObjSetStatePart.caller_ = &notif;
    stackObjSetStatePart.result_ = ::bosch::vrte::exm::StateClientResult::FAILED;
    stackObjSetStatePart.funcGroup_ = "";
    stackObjSetStatePart.funcGroupState_ = "";

    EXPECT_CALL(notif, SetStatePartFinished(::testing::_, ::testing::_, ::testing::_));
    stackObjSetStatePart.CheckCallSetStatePartFinished();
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

    ASSERT_EQ(::exm::StdReturnType::GENERAL_ERROR, funcGroupJob.CheckFinishGetExecutionError(255, result, "", ""));
    ASSERT_EQ(::exm::StdReturnType::INVALID_STATE, funcGroupJob.CheckFinishGetExecutionError(0, result, "", ""));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CheckFinishSetState invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishGetExecutionError_MutexLockFailed)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FailLockingIn(1);
    ASSERT_EQ(
            ::exm::StdReturnType::FATAL_ERROR,
            funcGroupJob.CheckFinishGetExecutionError(0, result, const_cast<char*>(""), const_cast<char*>("")));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CheckFinishGetExecutionError valid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishGetExecutionError_Valid)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FuncGroupJob::StackDataGetExecutionErrorFinished stackObjGetExecutionError;
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::NOT_INITIALIZED;

    EXPECT_CALL(timeoutServer, GetNew(::testing::_));

    ASSERT_OK(funcGroupJob.InitJob(timeoutServer, channel));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);

    uint32_t responseSize = 0;
    ASSERT_OK(funcGroupJob.PrepareGetExecutionError(0, notif, const_cast<char*>(""), responseSize));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR);

    EXPECT_CALL(notif, GetExecutionErrorFinished(::testing::_, ::testing::_, ::testing::_));
    ASSERT_OK(funcGroupJob.CheckFinishGetExecutionError(0, result, const_cast<char*>(""), const_cast<char*>("")));
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: InsideCheckFinishGetExecutionError valid arguments**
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

    ASSERT_OK(funcGroupJob.InitJob(timeoutServer, channel));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
    ASSERT_EQ(
            ::exm::StdReturnType::INVALID_STATE,
            funcGroupJob.InsideCheckFinishGetExecutionError(0, result, "", "", stackObjGetExecutionError));

    uint32_t responseSize = 0;
    ASSERT_OK(funcGroupJob.PrepareGetExecutionError(0, notif, const_cast<char*>(""), responseSize));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR);

    ASSERT_OK(funcGroupJob.InsideCheckFinishGetExecutionError(
            0, result, const_cast<char*>(""), const_cast<char*>(""), stackObjGetExecutionError));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
    ASSERT_EQ(stackObjGetExecutionError.result_, result);
    ASSERT_EQ(strlen(stackObjGetExecutionError.getExecutionErrorResponseBuffer_), responseSize);
    ASSERT_EQ(stackObjGetExecutionError.getExecutionErrorResponseMaxSize_, responseSize);

    // Manually force the jobState back to IDLE and start again
    responseSize = strlen(testString);
    funcGroupJob.jobState = FuncGroupJob::JobState::IDLE;
    ASSERT_OK(funcGroupJob.PrepareGetExecutionError(0, notif, testBuffer, responseSize));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR);

    ASSERT_OK(funcGroupJob.InsideCheckFinishGetExecutionError(0, result, const_cast<char*>(""), testString, stackObjGetExecutionError));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);
    ASSERT_EQ(stackObjGetExecutionError.result_, result);
    // The string is truncated to fit the trailing null
    ASSERT_EQ(strlen(stackObjGetExecutionError.getExecutionErrorResponseBuffer_), responseSize - 1);
    ASSERT_EQ(stackObjGetExecutionError.getExecutionErrorResponseMaxSize_, responseSize - 1);
}

/// @page FuncGroupJob_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FinishGetExecutionError func process name length is invalid**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupJob_UT, CheckFinishGetExecutionError_InvalidNameLength)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    FuncGroupJob::StackDataGetExecutionErrorFinished stackObjGetExecutionError;
    constexpr char* testString = const_cast<char*>("ab");
    constexpr uint32_t testStringLength = strlen(testString);
    char testBuffer[testStringLength] = "";
    funcGroupJob.jobState = exm::FuncGroupJob::JobState::NOT_INITIALIZED;
    funcGroupJob.getExecutionErrorResponseMaxSize = 0;
    EXPECT_CALL(timeoutServer, GetNew(::testing::_));

    ASSERT_OK(funcGroupJob.InitJob(timeoutServer, channel));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::IDLE);

    uint32_t responseSize = strlen(testString);
    ASSERT_OK(funcGroupJob.PrepareGetExecutionError(0, notif, testBuffer, responseSize));
    ASSERT_EQ(funcGroupJob.jobState, FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR);

    funcGroupJob.FinishGetExecutionError(result, const_cast<char*>(""), stackObjGetExecutionError);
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

} // namespace testing
} // namespace exm
