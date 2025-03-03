//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      T_PRD_StateReporter_FDS.cpp
 *  \brief     APL Test Cases
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#include "gtest/gtest.h"
#include "ExpectationsWrapper.hpp"

#include "fds/FileDescriptorServer.hpp" // component under test
#include "fds/FileDescriptorServerConfig.hpp" // component under test
#include "ara/exec/execution_client.h"

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"

#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#include "prd_base/StateReporter.hpp"        // component under test



namespace exm
{
namespace testing
{

/// @brief  Fixture for PRD component testing
class T_PRD_StateReporter_FDS: public ::testing::Test
{
public:
    /*! \brief APL Test Constructor
     *
     */
    T_PRD_StateReporter_FDS():
            criticalError(),
            iprocess(),
            fdServer(),
            stateReporter(criticalError, fdServer)
    {
    }

    /*! \brief APL Set State Test Destructor
     *
     */
    virtual ~T_PRD_StateReporter_FDS()
    {
        // intentionally left blank
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        StdReturnType ret;

        ret = stateReporter.Start(&iprocess);
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        StdReturnType ret;

        ret = stateReporter.Cancel();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = stateReporter.Join();
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    /*! \brief Setup REP mock to expect no critical error reporting
     *
     *  \return void
     */
    void ExpectNoCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_))
            .Times(0);
    }

    void ExpectNoReporting()
    {
        EXPECT_CALL(iprocess, running(::testing::_))
            .Times(0);
        EXPECT_CALL(iprocess, terminating(::testing::_))
            .Times(0);
        EXPECT_CALL(iprocess, terminated(::testing::_, ::testing::_, ::testing::_))
            .Times(0);
    }

    void ExpectReportRunning(AppInstId appId)
    {
        EXPECT_CALL(iprocess, running(::testing::Eq(appId)))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    void ExpectReportTerminating(AppInstId appId)
    {
        EXPECT_CALL(iprocess, terminating(::testing::Eq(appId)))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    void GetFdFromFds(AppInstId appId, int& write_fd)
    {


        StdReturnType ret;
        char read_name[100];
        char* fdlist[512];
        fds::CloseFileAction fa;
        ret = fdServer.LockServer();
        ASSERT_EQ(ret, StdReturnType::OK);
        ret = fdServer.GetProcessFd(appId, fdlist, 512, fa);
        ASSERT_EQ(ret, StdReturnType::OK);
        ret = fdServer.ReleaseServer();
        ASSERT_EQ(ret, StdReturnType::OK);
        int n = sscanf(fdlist[0], "%[^=]=%d", read_name, &write_fd);
        ASSERT_EQ(n, 2);
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&criticalError);
        ::testing::Mock::VerifyAndClearExpectations(&iprocess);
    }


    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;

    /*! \brief APL Interface Mock */
    Mock_IProcess iprocess;

    /*! \brief Component Under Test */
    fds::FileDescriptorServer fdServer;
    prd::StateReporter stateReporter;

    const AppInstId AppId50 = static_cast<AppInstId>(50);
    const AppInstId AppId51 = static_cast<AppInstId>(51);

    ExpectationsWrapper expectationWaiter;

    void msleep(uint32_t ms)
    {
        usleep(1000*ms);
    }

    void sendReport(const int fd, const ara::exec::ExecutionState state)
    {
        const char c = static_cast<char>(state);
        ssize_t count = write(fd, &c, sizeof(c));
        ASSERT_EQ(count, static_cast<ssize_t>(sizeof(c)));
    }


private:

};


/*! \test DoNothing */
TEST_F(T_PRD_StateReporter_FDS, DoNothing)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();

    // Do nothing, only constructor/destructor will be called.
    msleep(2*prd::POLL_TIMEOUT);
}

/*! \test Prepare 1 new file descriptor and send data on it */
TEST_F(T_PRD_StateReporter_FDS, PrepareProcess)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();
    ExpectReportRunning(AppId50);

    StdReturnType ret;

    for( uint32_t i=0; i<(prd::MAX_PROCESSES+10); i++)
    {
        ret = stateReporter.PrepareProcess(AppId50);
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    int write_fd = -1;
    GetFdFromFds(AppId50, write_fd);
    sendReport(write_fd, ara::exec::ExecutionState::kRunning);
    #if (EXM_AR_VERSION_R1911)
    sendReport(write_fd, ara::exec::ExecutionState::kTerminating);
    #endif
    expectationWaiter.StartWaiting(60000);
}

/*! \test Prepare multiple new file descriptor and send data on it */
TEST_F(T_PRD_StateReporter_FDS, PrepareMultipleProcesses)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();
    ExpectReportRunning(AppId50);

    StdReturnType ret;

    ret = stateReporter.PrepareProcess(AppId50);
    ASSERT_EQ(ret, StdReturnType::OK);

    ret = stateReporter.PrepareProcess(AppId51);
    ASSERT_EQ(ret, StdReturnType::OK);

    int write_fd_50 = -1;
    int write_fd_51 = -1;
    GetFdFromFds(AppId50, write_fd_50);
    GetFdFromFds(AppId51, write_fd_51);
    sendReport(write_fd_50, ara::exec::ExecutionState::kRunning);
    #if (EXM_AR_VERSION_R1911)
    sendReport(write_fd_51, ara::exec::ExecutionState::kTerminating);
    #endif
    expectationWaiter.StartWaiting(60000);
}

/*! \test Prepare a new file descriptor and send wrong data on it */
TEST_F(T_PRD_StateReporter_FDS, PrepareProcessWrongData)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();
    //ExpectReportUnexpected(AppId50); todo: PJIF-15228

    StdReturnType ret;

    ret = stateReporter.PrepareProcess(AppId50);
    ASSERT_EQ(ret, StdReturnType::OK);

    int write_fd_50 = -1;
    GetFdFromFds(AppId50, write_fd_50);
    sendReport(write_fd_50, static_cast<ara::exec::ExecutionState>(-1));

    //expectationWaiter.StartWaiting(); todo: PJIF-15228
    msleep(2*prd::POLL_TIMEOUT); // todo: remove when PJIF-15228 is completed
}

/*! \test Prepare a new file descriptor and send too much data on it */
TEST_F(T_PRD_StateReporter_FDS, PrepareProcessTooMuchData)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();
    //ExpectReportUnexpected(AppId50); todo: PJIF-15228

    StdReturnType ret;

    ret = stateReporter.PrepareProcess(AppId50);
    ASSERT_EQ(ret, StdReturnType::OK);

    int write_fd_50 = -1;
    GetFdFromFds(AppId50, write_fd_50);

    char buffer[3];
    for(uint32_t i=0; i<sizeof(buffer); i++)
    {
        buffer[i] = static_cast<char>(ara::exec::ExecutionState::kRunning);
    }
    
    ssize_t count = write(write_fd_50, buffer, sizeof(buffer));
    ASSERT_EQ(count, static_cast<ssize_t>(sizeof(buffer)));

    //expectationWaiter.StartWaiting(); todo: PJIF-15228
    msleep(2*prd::POLL_TIMEOUT); // todo: remove when PJIF-15228 is completed
}

/*! \test Prepare a new file descriptor and send a large amount of data on it */
TEST_F(T_PRD_StateReporter_FDS, PrepareProcessLargeData)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();
    //ExpectReportUnexpected(AppId50); todo: PJIF-15228

    StdReturnType ret;

    ret = stateReporter.PrepareProcess(AppId50);
    ASSERT_EQ(ret, StdReturnType::OK);

    int write_fd_50 = -1;
    GetFdFromFds(AppId50, write_fd_50);

    char buffer[2*PIPE_BUF];
    for(uint32_t i=0; i<sizeof(buffer); i++)
    {
        buffer[i] = static_cast<char>(ara::exec::ExecutionState::kRunning);
    }
    
    ssize_t count = write(write_fd_50, buffer, sizeof(buffer));
    ASSERT_EQ(count, static_cast<ssize_t>(sizeof(buffer)));

    //expectationWaiter.StartWaiting(); todo: PJIF-15228
    msleep(2*prd::POLL_TIMEOUT); // todo: remove when PJIF-15228 is completed
}

}
}
