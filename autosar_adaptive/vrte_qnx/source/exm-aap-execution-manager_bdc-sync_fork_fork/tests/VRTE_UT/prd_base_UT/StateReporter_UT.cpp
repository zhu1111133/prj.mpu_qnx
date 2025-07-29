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
/// @file      StateReporter_UT.cpp
/// @brief     Unit tests for the StateReporter class
/// @author    Christopher Serr
//====================================================================================

#include "TestMacros.hpp"
#include "gtest/gtest.h"

#include "ara/exec/execution_client.h"
#include "exclt/ExecutionClientImpl.hpp"

#include "function_replacement/CondVar.hpp"
#include "function_replacement/Fcntl.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/Thread.hpp"

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "exm/psc/common.hpp"
#include <pthread.h>

#include "fds/FileDescriptorServer.hpp"
#define private public
#include "prd_base/StateReporter.hpp" // component under test
#undef private

namespace exm
{
namespace testing
{
/// @brief   Fixture for unit testing of StateReporter

/// @page StateReporter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  StateReporter_UT
///      :id: TS_UT_StateReporter
///      :status: accepted
///      :tests: SC_EXM_PRD_BASE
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
///         This unit test case is to verify the functionalities of StateReporter_UT.
///
///      **Test Design**
///
///         Google test with mocked interfaces for StateReporter_UT.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | appId               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]       | | INT16_MIN: `ReportClientFeedback_BoundaryMIN`_                |
///         |                     |              |                                     | | 0: `SucessReportClientFeedback`_                              |
///         |                     |              |                                     | | INT16_MAX: `ReportClientFeedback_BoundaryMAX`_                |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | response            | Valid        | [INT8_MIN <= 0 <= INT8_MAX]         | | INT8_MIN: `ReportClientFeedback_BoundaryMIN`_                 |
///         |                     |              |                                     | | 0: `SucessReportClientFeedback`_                              |
///         |                     |              |                                     | | INT8_MAX: `ReportClientFeedback_BoundaryMAX`_                 |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | appId               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]       | | INT16_MIN: `InsertProcess_BoundaryMIN`_                       |
///         |                     |              |                                     | | 0: `SucessReportClientFeedback`_                              |
///         |                     |              |                                     | | INT16_MAX: `InsertProcess_BoundaryMAX`_                       |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | appId               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]       | | INT16_MIN: `ReadNextMessage_BoundaryMIN`_                     |
///         |                     |              |                                     | | 0: `ReadNextMessageError`_                                    |
///         |                     |              |                                     | | INT16_MAX: `ReadNextMessage_BoundaryMAX`_                     |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: StateReporter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateReporter_UT
class StateReporter_UT : public ::testing::Test
{
public:
    StateReporter_UT()
    {
        EXPECT_CALL(iFileDescriptor, GetNewPipe(::testing::_))
                .WillRepeatedly(::testing::Invoke(
                        &server,
                        static_cast<StdReturnType (fds::FileDescriptorServer::*)(utils::Pipe&)>(&fds::FileDescriptorServer::GetNewPipe)));

        EXPECT_CALL(iFileDescriptor, SetProcessEnv(::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Invoke(&server, &fds::FileDescriptorServer::SetProcessEnv));

        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission
    }

    void Start()
    {
        EXPECT_OK(stateReporter.Start(&iProcess));
    }

    void CancelAndJoin()
    {
        ASSERT_OK(stateReporter.Cancel());
        EXPECT_OK(stateReporter.Join());
    }

    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }

    /*! \brief REP Interface Mock */
    testing::Mock_ICriticalError criticalError;
    Mock_IFileDescriptor iFileDescriptor;
    Mock_IProcess iProcess;
    fds::FileDescriptorServer server;
    AppInstId appidFirst = AppInstId::FIRST_VALID_ID;

    prd::StateReporter stateReporter{criticalError, iFileDescriptor};
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: DoNothing.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, DoNothing)
{
    // Do nothing, only constructor/destructor will be called.
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when passing nullptr process.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenPassingNullptrProcess)
{
    EXPECT_ERR(stateReporter.Start(nullptr));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when its already started.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenItsAlreadyStarted)
{
    Start();
    EXPECT_ERR(stateReporter.Start(&iProcess));
    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when starting state notification thread fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenStartingStateNotificationThreadFails)
{
    FailThreadCreateIn(1);
    EXPECT_ERR(stateReporter.Start(&iProcess));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when starting state reporter thread fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenStartingStateReporterThreadFails)
{
    FailThreadCreateIn(2);
    EXPECT_ERR(stateReporter.Start(&iProcess));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Join when unstarted.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailJoinWhenUnstarted)
{
    EXPECT_ERR(stateReporter.Join());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Join when joining fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailJoinWhenJoiningFails)
{
    Start();
    ASSERT_OK(stateReporter.Cancel());
    FailThreadJoinIn(1);
    EXPECT_ERR(stateReporter.Join());
    EXPECT_OK(stateReporter.Join());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Join when joining state notification thread fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailJoinWhenJoiningStateNotificationThreadFails)
{
    Start();
    ASSERT_OK(stateReporter.Cancel());
    FailThreadJoinIn(2);
    EXPECT_ERR(stateReporter.Join());
    EXPECT_OK(stateReporter.stateNotif.Join());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Cancel when unstarted.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailCancelWhenUnstarted)
{
    EXPECT_ERR(stateReporter.Cancel());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail ReportStateChangesIfPossible for invalid AppInstIds.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailReportStateChangesIfPossibleForInvalidAppInstIds)
{
    EXPECT_ERR(stateReporter.ReportStateChangesIfPossible(AppInstId::INVALID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Don't fail ReportStateChangesIfPossible when no new message is on the socket.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedsReportStateChangesIfPossibleWhenNoNewMessage)
{
    Start();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    EXPECT_EQ(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID), StdReturnType::NOT_APPLICABLE);
}

// locally passes, but on pipeline it core dumps
// to be analyzed in PWI 59691
/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed ReportStateChangesIfPossible for unregistered apps.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedReportStateChangesIfPossibleForUnregisteredApps)
{
    Start();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
    CancelAndJoin();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    ara::core::String name("EXM_ExecClient");
    name = name + ara::core::to_string(static_cast<int>(AppInstId::FIRST_VALID_ID));
    client.connect(name.c_str());
    PipcMessage message;
    message.transactionId2 = static_cast<int8_t>(exm::exclt::ExecutionState::kRunning);
    EXPECT_EQ(client.trySend(message), pipc_sa::ReturnCode::kOk);

    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(2));

    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));
    client.close();
}

// locally passes, but on pipeline it core dumps
// to be analyzed in PWI 59691
/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail ReportStateChanges if sending state notification fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailReportStateChangesIfSendingStateNotificationFails)
{
    Start();

    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(2));

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
    CancelAndJoin();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    ara::core::String name("EXM_ExecClient");
    name = name + ara::core::to_string(static_cast<int>(AppInstId::FIRST_VALID_ID));
    client.connect(name.c_str());
    PipcMessage message;
    message.transactionId2 = static_cast<int8_t>(exm::exclt::ExecutionState::kRunning);
    EXPECT_EQ(client.trySend(message), pipc_sa::ReturnCode::kOk);

    // Make the CondVar in the RingBuffer fail.
    FailCondSignalIn(1);
    EXPECT_ERR(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    client.close();
}

// locally passes, but on pipeline it core dumps
// to be analyzed in PWI 59691
/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed ReportStateChanges when sending invalid state changes.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedReportStateChangesWhenSendingInvalidStateChanges)
{
    Start();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    client.connect("EXM_ExecClient0", pipc_sa::pimp::ConnectionMode::kStraight); // "ExecClient_EXM" + FIRST_VALID_ID

    PipcMessage message;
    message.transactionId2 = 7; // Some random character that is not a valid ExecutionState.

    EXPECT_EQ(client.trySend(message), pipc_sa::ReturnCode::kOk);

    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(2));

    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    client.close();
    // Wait a bit to see if something breaks.
    sleep(1);
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to ReportClientFeedback.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucessReportClientFeedback)
{
    stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID);
    EXPECT_OK(stateReporter.ReportClientFeedback(AppInstId::FIRST_VALID_ID, StdReturnType::OK));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for ReportClientFeedback with MAX values**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReportClientFeedback_BoundaryMAX)
{
    EXPECT_OK(stateReporter.InsertProcess(static_cast<AppInstId>(INT16_MAX)));
    EXPECT_OK(stateReporter.ReportClientFeedback(static_cast<AppInstId>(INT16_MAX), static_cast<StdReturnType>(INT8_MAX)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for ReportClientFeedback with MIN values**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReportClientFeedback_BoundaryMIN)
{
    EXPECT_OK(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
    stateReporter.m_processes[static_cast<AppInstId>(INT16_MIN)] = stateReporter.m_processes[AppInstId::FIRST_VALID_ID];
    EXPECT_OK(stateReporter.ReportClientFeedback(static_cast<AppInstId>(INT16_MIN), static_cast<StdReturnType>(INT8_MIN)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for InsertProcess with MAX values**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, InsertProcess_BoundaryMAX)
{
    EXPECT_OK(stateReporter.InsertProcess(static_cast<AppInstId>(INT16_MAX)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for InsertProcess with MIN values**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, InsertProcess_BoundaryMIN)
{
    EXPECT_ERR(stateReporter.InsertProcess(static_cast<AppInstId>(INT16_MIN)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failed call to ReportClientFeedback.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ErrorReportClientFeedback)
{
    PipcMessage pipcMessage;
    stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID);

    for (size_t i = 1; i <= exm::utils::PIPC_QUEUE_SIZE; i++)
    {
        stateReporter.m_processes[AppInstId::FIRST_VALID_ID]->trySend(pipcMessage);
    }

    EXPECT_ERR(stateReporter.ReportClientFeedback(AppInstId::FIRST_VALID_ID, StdReturnType::OK));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail PrepareProcess when unstarted.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailPrepareProcessWhenUnstarted)
{
    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed PrepareProcess when preparing the same process multiple times.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedPrepareProcessWhenPreparingTheSameProcessMultipleTimes)
{
    Start();

    EXPECT_OK(stateReporter.PrepareProcess(app_inst_id::FromId(2)));
    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
    EXPECT_OK(stateReporter.PrepareProcess(app_inst_id::FromId(2)));
    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail PrepareProcess when passing invalid id.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailPrepareProcessWhenPassingInvalidID)
{
    Start();
    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::INVALID));
    EXPECT_ERR(stateReporter.PrepareProcess(app_inst_id::FromId(-10)));
    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail PrepareProcess when exhausting processes.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailPrepareProcessWhenExhaustingProcesses)
{

    Start();

    for (int i = 1; i <= prd::MAX_PROCESSES; i++)
    {
        stateReporter.PrepareProcess(static_cast<AppInstId>(i));
    }

    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail PrepareProcess when incrementing expectations fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailPrepareProcessWhenIncrementingExpectationsFails)
{
    // Make sure everything is initialized.
    Start();
    CancelAndJoin();

    // We stop the threads but still pretend that they are started such that we
    // can deterministically make the locking fail.
    stateReporter.isStarted = true;

    FailLockingIn(1);
    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Success DirectReportState when application state is not INITIALIZING.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailedDirectReportStateWhenAppStateIsNotInitializing)
{
    // Make sure everything is initialized.
    Start();
    CancelAndJoin();

    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(1));

    EXPECT_ERR(stateReporter.DirectReportState(AppInstId::FIRST_VALID_ID, prd::StateNotification::Type::RUNNING));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail DirectReportState when locking fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailDirectReportStateWhenLockingFails)
{
    siginfo_t someSigInfo;
    memset(&someSigInfo, 0, sizeof(siginfo_t));

    FailLockingIn(1);
    EXPECT_ERR(stateReporter.DirectReportState(
            AppInstId::FIRST_VALID_ID, prd::StateNotification::Type::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS, someSigInfo));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail InsertProcess when processes are exhausted.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailInsertProcessWhenProcessesAreExhausted)
{
    for (int i = 1; i <= prd::MAX_PROCESSES; i++)
    {
        stateReporter.InsertProcess(static_cast<AppInstId>(i));
    }
    EXPECT_ERR(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail InsertProcess when SetProcessEnv fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailInsertProcessWhenSetProcessEnvFails)
{
    EXPECT_CALL(iFileDescriptor, SetProcessEnv(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed InsertProcess when the process is already present.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedInsertProcessWhenTheProcessIsAlreadyPresent)
{
    EXPECT_OK(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
    EXPECT_OK(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReportStateChangesIfPossible with negative app id.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReportStateChangesIfPossibleWithNegativeId)
{
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(app_inst_id::FromId(-10)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error when reading the next message from a process.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReadNextMessageError)
{
    Start();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> server;

    stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID);
    PipcMessage message;
    EXPECT_ERR(stateReporter.ReadNextMessage(message, AppInstId::FIRST_VALID_ID));
    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for ReadNextMessage with MAX value**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReadNextMessage_BoundaryMAX)
{
    Start();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> server;
    PipcMessage message;

    stateReporter.InsertProcess(static_cast<AppInstId>(INT16_MAX));
    EXPECT_ERR(stateReporter.ReadNextMessage(message, static_cast<AppInstId>(INT16_MAX)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for ReadNextMessage with MIN value**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReadNextMessage_BoundaryMIN)
{
    Start();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> server;
    PipcMessage message;

    stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID);
    stateReporter.m_processes[static_cast<AppInstId>(INT16_MIN)] = stateReporter.m_processes[AppInstId::FIRST_VALID_ID];
    EXPECT_ERR(stateReporter.ReadNextMessage(message, static_cast<AppInstId>(INT16_MIN)));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report TERMINATING state to ReportStateChange.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SuccessReportStateChangesIfPossibleTerminating)
{
    Start();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    EXPECT_EQ(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    client.connect("EXM_ExecClient0"); // "ExecClient_EXM" + FIRST_VALID_ID

    PipcMessage message;
    message.transactionId2 = static_cast<int8_t>(exm::exclt::ExecutionState::kTerminating);

    EXPECT_EQ(client.trySend(message), pipc_sa::ReturnCode::kOk);

    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(2));

    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));
    client.close();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleRepPipes when GetApplicationState fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleRepPipesWhenGetApplicationStateFails)
{
    Start();
    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
    CancelAndJoin();

    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;

    EXPECT_EQ(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    client.connect("EXM_ExecClient0");
    PipcMessage message;
    message.transactionId2 = static_cast<int8_t>(exm::exclt::ExecutionState::kRunning);
    EXPECT_EQ(client.trySend(message), pipc_sa::ReturnCode::kOk);

    // Make the GetApplicationState fail.
    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(0));

    EXPECT_ERR(stateReporter.HandleReportingPipes());
    client.close();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failed ReportClientFeedback When Socket Queue Size Is Exceeded.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailedReportClientFeedbackWhenSocketQueueSizeIsExceeded)
{
    Start();
    CancelAndJoin();
    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    EXPECT_EQ(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    client.connect("EXM_ExecClient0");

    PipcMessage message1, message2;
    message1.transactionId2 = static_cast<int8_t>(exm::exclt::ExecutionState::kRunning);
    message2.transactionId = static_cast<int8_t>(StdReturnType::OK);
    for (size_t i = 0; i < exm::utils::PIPC_QUEUE_SIZE; i++)
    {
        EXPECT_EQ(stateReporter.m_processes[AppInstId::FIRST_VALID_ID]->trySend(message2), pipc_sa::ReturnCode::kOk);
    }
    client.trySend(message1);
    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(2));
    EXPECT_ERR(stateReporter.HandleReportingPipes());

    client.close();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleRepPipes when ReportStateChange And ReportClientFeedback Fail.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleRepPipesWhenReportStateChangeAndReportClientFeedbackFail)
{
    Start();
    CancelAndJoin();
    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    EXPECT_EQ(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    client.connect("EXM_ExecClient0");

    PipcMessage message1, message2;
    message1.transactionId2 = static_cast<int8_t>(exm::exclt::ExecutionState::kRunning);
    message2.transactionId = static_cast<int8_t>(StdReturnType::OK);
    for (size_t i = 0; i < exm::utils::PIPC_QUEUE_SIZE; i++)
    {
        EXPECT_EQ(stateReporter.m_processes[AppInstId::FIRST_VALID_ID]->trySend(message2), pipc_sa::ReturnCode::kOk);
    }
    client.trySend(message1);
    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(0));
    EXPECT_CALL(criticalError, report(::testing::_)).Times(1);
    stateReporter.HandleRepPipes();

    client.close();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleRepPipes when ReportStateChange And ReportClientFeedback Fail.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleRepPipesWhenReportStateChangeAndReportClientFeedbackSuccess)
{
    Start();
    CancelAndJoin();
    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    EXPECT_EQ(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    client.connect("EXM_ExecClient0");
    PipcMessage message;
    message.transactionId2 = 0x02;
    client.trySend(message);
    EXPECT_CALL(iProcess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(0));
    EXPECT_OK(stateReporter.HandleReportingPipes());

    client.close();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleReportingPipes when tryPeek Fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, HandleRepPipesWhentryPeekFails)
{
    Start();
    CancelAndJoin();
    pipc_sa::pimp::Socket<utils::PIPC_MAXPAYLOAD, utils::PIPC_QUEUE_SIZE> client;
    EXPECT_EQ(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);
    client.connect("EXM_ExecClient0");

    EXPECT_OK(stateReporter.HandleReportingPipes());

    client.close();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleReportingPipes when Lock fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleRepPipesWhenLockFails)
{
    FailLockingInThreadLocal(1);
    EXPECT_ERR(stateReporter.HandleReportingPipes());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleReportingPipes when Unlock fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleRepPipesWhenUnlockFails)
{
    FailUnlockingInThreadLocal(1);
    EXPECT_ERR(stateReporter.HandleReportingPipes());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail mutex lock when inserting a new process.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailMutexLockWhenInserting)
{
    Start();
    FailLockingInThreadLocal(1);
    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
}

} // namespace testing
} // namespace exm
