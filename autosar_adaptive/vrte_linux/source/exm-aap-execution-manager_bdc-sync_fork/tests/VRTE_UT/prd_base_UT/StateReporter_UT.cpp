//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      StateReporter_UT.cpp
 *  \brief     State Reporter Tests
 *  \copyright Robert Bosch GmbH  2019
 *  \author    Christopher Serr
 */

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "ara/exec/execution_client.h"

#include "function_replacement/Thread.hpp"
#include "function_replacement/Fcntl.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/CondVar.hpp"
#include "function_replacement/Mutex.hpp"

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"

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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of StateReporter_UT.
///
///      **Test Design**
///
///          Google test with mocked interfaces for StateReporter_UT.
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
                static_cast<StdReturnType (fds::FileDescriptorServer::*)(utils::Pipe&)>(
                    &fds::FileDescriptorServer::GetNewPipe)));

        EXPECT_CALL(
            iFileDescriptor, GetNewPipe(::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Invoke(
                &server,
                static_cast<StdReturnType (fds::FileDescriptorServer::*)(
                    utils::Pipe&, AppInstId, fds::IFileDescriptor::PipeInheritance, const char*)>(
                    &fds::FileDescriptorServer::GetNewPipe)));
    }

    void Start() { EXPECT_OK(stateReporter.Start(&iProcess)); }

    void CancelAndJoin()
    {
        ASSERT_OK(stateReporter.Cancel());
        EXPECT_OK(stateReporter.Join());
    }

    void NewPipe()
    {
        int fds[2];
        ASSERT_EQ(pipe(fds), 0);
        thePipe.read_fd = fds[0];
        thePipe.write_fd = fds[1];

        EXPECT_CALL(
            iFileDescriptor, GetNewPipe(::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .Times(2)
            .WillRepeatedly(::testing::DoAll(
                ::testing::SetArgReferee<0>(thePipe), ::testing::Return(StdReturnType::OK)));
    }

    void ClosePipe()
    {
        EXPECT_EQ(close(thePipe.read_fd), 0);
        EXPECT_EQ(close(thePipe.write_fd), 0);
    }

    /*! \brief REP Interface Mock */
    Mock_IProcess iProcess;
    Mock_ICriticalError criticalError;
    fds::FileDescriptorServer server;
    Mock_IFileDescriptor iFileDescriptor;

    /*! \brief Component Under Test */
    prd::StateReporter stateReporter{ criticalError, iFileDescriptor };

    utils::Pipe thePipe;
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
/// **Test case: Fail Start when poll interruption pipe creation fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenPollInterruptionPipeCreationFails)
{
    EXPECT_CALL(iFileDescriptor, GetNewPipe(::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_ERR(stateReporter.Start(&iProcess));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when poll interruption pipe blocking state cant be queried.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenPollInterruptionPipeBlockingStateCantBeQueried)
{
    // There are 2 sets and 2 gets before that in the initial pipe creation.
    FailFcntlIn(4 + 1);
    EXPECT_ERR(stateReporter.Start(&iProcess));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when poll interruption pipe cant be set to non blocking.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailStartWhenPollInterruptionPipeCantBeSetToNonBlocking)
{
    // There are 2 sets and 2 gets before that in the initial pipe creation.
    FailFcntlIn(4 + 2);
    EXPECT_ERR(stateReporter.Start(&iProcess));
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
TEST_F(StateReporter_UT, FailJoinWhenUnstarted) { EXPECT_ERR(stateReporter.Join()); }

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
TEST_F(StateReporter_UT, FailCancelWhenUnstarted) { EXPECT_ERR(stateReporter.Cancel()); }

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel thread when poll fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, CancelThreadWhenPollFails)
{
    Start();
    EXPECT_CALL(criticalError, report(::testing::_)).Times(1);
    FailPollIn(1, -1);
    // Waiting till the thread cancels itself.
    sleep(1);
    // We still need to cancel the other thread.
    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel thread when HandleInterruptionPipe fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, CancelThreadWhenHandleInterruptionPipeFails)
{
    Start();
    EXPECT_CALL(criticalError, report(::testing::_)).Times(1);

    // HandleInterruptionPipe tries to communicate back to the calling thread
    // via an expectation, so we make that fail.
    FailCondBroadcastIn(1);
    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    // Waiting till the thread cancels itself.
    sleep(1);
    // We still need to cancel the other thread.
    CancelAndJoin();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel thread when reading from reporting pipes fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, CancelThreadWhenReadingFromReportingPipesFails)
{
    Start();
    EXPECT_CALL(criticalError, report(::testing::_)).Times(1);

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    FailReadIn(1, -1, 0);
    // Notify the poll that there is data to read.
    ASSERT_EQ(write(thePipe.write_fd, "Hello", sizeof("Hello")), sizeof("Hello"));

    // Waiting till the thread cancels itself.
    sleep(1);
    // We still need to cancel the other thread.
    CancelAndJoin();

    ClosePipe();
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
/// **Test case: Fail ReportStateChangesIfPossible when reading from reporting pipes fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailReportStateChangesIfPossibleWhenReadingFromReportingPipesFails)
{
    Start();

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    FailReadIn(1, -1, 0);
    EXPECT_ERR(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    ClosePipe();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed ReportStateChangesIfPossible when reading from reporting pipes causes EAGAIN or EWOULDBLOCK.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedReportStateChangesIfPossibleWhenReadingFromReportingPipesCausesEAGAINOrEWOULDBLOCK)
{
    Start();

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    FailReadIn(1, -1, EAGAIN);
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));
    FailReadIn(1, -1, EWOULDBLOCK);
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    ClosePipe();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed ReportStateChangesIfPossible for unregistered apps.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, SucceedReportStateChangesIfPossibleForUnregisteredApps)
{
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));
}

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

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    char writeBuf = static_cast<char>(ara::exec::ExecutionState::kRunning);
    ASSERT_EQ(write(thePipe.write_fd, &writeBuf, 1), 1);
    // Make the CondVar in the RingBuffer fail.
    FailCondSignalIn(1);
    EXPECT_ERR(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    ClosePipe();
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed ReportStateChanges when sending normal state changes.**
///
/// @endverbatim
/// @}
#if(EXM_AR_VERSION_R1911)
TEST_F(StateReporter_UT, SucceedReportStateChangesWhenSendingNormalStateChanges)
{
    Start();

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();

    char writeBuf[2] = {
        static_cast<char>(ara::exec::ExecutionState::kRunning),
        static_cast<char>(ara::exec::ExecutionState::kTerminating),
    };
    ASSERT_EQ(write(thePipe.write_fd, &writeBuf, sizeof(writeBuf)), sizeof(writeBuf));
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    ClosePipe();
}
#endif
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

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    CancelAndJoin();
    char writeBuf[1] = {
        'Z' // Some random character that is not a valid ExecutionState.
    };
    ASSERT_EQ(write(thePipe.write_fd, &writeBuf, sizeof(writeBuf)), sizeof(writeBuf));
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    // Wait a bit to see if something breaks.
    sleep(1);

    ClosePipe();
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
    int fds[2];
    ASSERT_EQ(pipe(fds), 0);
    int read_fd = fds[0];
    int write_fd = fds[1];

    EXPECT_OK(stateReporter.ReportClientFeedback(write_fd, StdReturnType::OK));

    close(read_fd);
    close(write_fd);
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
    EXPECT_ERR(stateReporter.ReportClientFeedback(-1, StdReturnType::OK));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeed ReportStateChanges when sending more state changes than expected.**
///
/// @endverbatim
/// @}
#if(EXM_AR_VERSION_R1911)
TEST_F(StateReporter_UT, SucceedReportStateChangesWhenSendingMoreStateChangesThanExpected)
{
    Start();

    NewPipe();

    EXPECT_OK(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));

    char writeBuf[3] = {
        static_cast<char>(ara::exec::ExecutionState::kRunning),
        static_cast<char>(ara::exec::ExecutionState::kTerminating),
        static_cast<char>(ara::exec::ExecutionState::kRunning),
    };
    ASSERT_EQ(write(thePipe.write_fd, &writeBuf, sizeof(writeBuf)), sizeof(writeBuf));
    EXPECT_OK(stateReporter.ReportStateChangesIfPossible(AppInstId::FIRST_VALID_ID));

    // Wait a bit to see if something breaks.
    sleep(1);
    CancelAndJoin();

    ClosePipe();
}
#endif

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleInterruptionPipe when poll for interruption pipe fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleInterruptionPipeWhenPollForInterruptionPipeFails)
{
    // Go through start, cancel and join to properly initialize the interruption
    // pipe.
    Start();
    CancelAndJoin();

    stateReporter.pollfdArray[stateReporter.INTERRUPTION_FD_IDX].revents = POLLERR;
    EXPECT_ERR(stateReporter.HandleInterruptionPipe());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleInterruptionPipe when read fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleInterruptionPipeWhenReadFails)
{
    // Go through start, cancel and join to properly initialize the interruption
    // pipe.
    Start();
    CancelAndJoin();

    stateReporter.pollfdArray[stateReporter.INTERRUPTION_FD_IDX].revents = POLLIN;
    FailReadIn(1, -1, 0);
    EXPECT_ERR(stateReporter.HandleInterruptionPipe());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleInterruptionPipe when read fails with EAGAIN or EWOULDBLOCK**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleInterruptionPipeWhenReadFailsWithEAGAINOrEWOULDBLOCK)
{
    // Go through start, cancel and join to properly initialize the interruption
    // pipe.
    Start();
    CancelAndJoin();

    stateReporter.pollfdArray[stateReporter.INTERRUPTION_FD_IDX].revents = POLLIN;
    FailReadIn(1, -1, EAGAIN);
    EXPECT_ERR(stateReporter.HandleInterruptionPipe());

    stateReporter.pollfdArray[stateReporter.INTERRUPTION_FD_IDX].revents = POLLIN;
    FailReadIn(1, -1, EWOULDBLOCK);
    EXPECT_ERR(stateReporter.HandleInterruptionPipe());
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail HandleInterruptionPipe when reading too little.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailHandleInterruptionPipeWhenReadingTooLittle)
{
    // Go through start, cancel and join to properly initialize the interruption
    // pipe.
    Start();
    CancelAndJoin();

    stateReporter.pollfdArray[stateReporter.INTERRUPTION_FD_IDX].revents = POLLIN;
    FailReadIn(1, 0, 0);
    EXPECT_ERR(stateReporter.HandleInterruptionPipe());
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
    stateReporter.nOfProcesses = prd::MAX_PROCESSES;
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
/// **Test case: Fail PrepareProcess when writing to interruption pipe fails.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailPrepareProcessWhenWritingToInterruptionPipeFails)
{
    // Make sure everything is initialized.
    Start();
    CancelAndJoin();

    // We stop the threads but still pretend that they are started such that we
    // can deterministically make the writing fail.
    stateReporter.isStarted = true;
    FailWriteIn(1, -1);

    EXPECT_ERR(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail DirectReportState when locking fails (first overload).**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailDirectReportStateWhenLockingFails1)
{
    FailLockingIn(1);
    EXPECT_ERR(stateReporter.DirectReportState(
        AppInstId::FIRST_VALID_ID, prd::StateNotification::Type::RUNNING));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail DirectReportState when locking fails (second overload).**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailDirectReportStateWhenLockingFails2)
{
    siginfo_t someSigInfo;
    memset(&someSigInfo, 0, sizeof(siginfo_t));

    FailLockingIn(1);
    EXPECT_ERR(stateReporter.DirectReportState(
        AppInstId::FIRST_VALID_ID,
        prd::StateNotification::Type::TERMINATED,
        apl::IProcess::AppTermState::TERM_SUCCESS,
        someSigInfo));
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
    stateReporter.nOfProcesses = prd::MAX_PROCESSES;
    EXPECT_ERR(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
}

/// @page StateReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail InsertProcess when failing to set non blocking for process file descriptor**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, FailInsertProcessWhenFailingToSetNonBlockingForProcessFileDescriptor)
{
    // There is a set and get before that in the initial pipe creation.
    FailFcntlIn(2 + 1);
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
/// **Test case: Return InvalidProcessIndex on GetProcessIndex when app doesn't exist.**
///
/// @endverbatim
/// @}
TEST_F(StateReporter_UT, ReturnInvalidProcessIndexOnGetProcessIndexWhenAppDoesntExist)
{
    EXPECT_OK(stateReporter.InsertProcess(AppInstId::FIRST_VALID_ID));
    EXPECT_EQ(
        stateReporter.GetProcessIndex(app_inst_id::FromId(200)),
        prd::MAX_PROCESSES);
}
}
}
