//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      APW_StartAndCancel_UT.cpp
 *  \brief     APW Test Cases
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "TestMacros.hpp"
#include "gtest/gtest.h"

#include "apw/ApplicationWorker.hpp"        // component under test
#include "apw/ApplicationWorkerRequest.hpp" // component under test

#include "function_replacement/Mutex.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/Thread.hpp"

// mocks
#include "mocks/Mock_IAppInstanceLauncher.hpp"
#include "mocks/Mock_IAppInstanceWorkerNotificator.hpp"
#include "mocks/Mock_ICriticalError.hpp"

#include <pthread.h>

namespace exm
{
namespace testing
{

/// @class    APW_StartAndCancel_UT
/// @brief Fixture for Application Worker testing
///
/// @page APW_StartAndCancel_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APW_StartAndCancel_UT
///      :id: TS_UT_APW_StartAndCancel
///      :status: accepted
///      :tests: SC_EXM_APW
///
///      **Test Scope**
///
///           This unit test case is to verify process request.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APW_StartAndCancel_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: APW_StartAndCancel_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class APW_StartAndCancel_UT : public ::testing::Test
{
public:
    /*! \brief APW Test Constructor
     *
     */
    APW_StartAndCancel_UT()
        : criticalError(), apl(), appworker(apl, criticalError) {}

    /*! \brief APW Set State Test Destructor
     *
     */
    virtual ~APW_StartAndCancel_UT()
    {
        // intentionally left blank
    }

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
     */
    virtual void TearDown() {}

    /*! \brief Setup REP mock to expect no critical error reporting
     *
     *  \return void
     */
    void ExpectNoCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_)).Times(0);
    }

    /*! \brief Setup REP mock to expect a single general error to be reported.
     *
     *  \return void
     */
    void ExpectGeneralErrorToBeReported()
    {
        EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
            .Times(1);
    }

    /*! \brief Setup Notificator mock to expect no application start/stop notification
     *
     *  \return void
     */
    void ExpectNoWorkerNotification()
    {
        EXPECT_CALL(appInsWorkerNotif1, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);
        EXPECT_CALL(appInsWorkerNotif2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup Notificator mock to expect no application start/stop notification
     *
     *  \return void
     */
    void ExpectNoCallToApl()
    {
        EXPECT_CALL(apl, StartAppInst(::testing::_, ::testing::_)).Times(0);
        EXPECT_CALL(apl, StopAppInst(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&apl);
        ::testing::Mock::VerifyAndClearExpectations(&criticalError);
        ::testing::Mock::VerifyAndClearExpectations(&appInsWorkerNotif1);
        ::testing::Mock::VerifyAndClearExpectations(&appInsWorkerNotif2);
    }

    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceWorkerNotificator appInsWorkerNotif1;
    Mock_IAppInstanceWorkerNotificator appInsWorkerNotif2;

    /*! \brief Application Launcher Mock */
    Mock_IAppInstanceLauncher apl;

    /*! \brief Component Under Test */
    apw::ApplicationWorker appworker;

private:
};

const exm::AppInstId AppIdA = static_cast<exm::AppInstId>(50);

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing. It is expected no error are thrown.**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, DoNothing)
{
    // do nothing
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report notification coming from apl before start**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, ReportBeforeStart)
{
    StdReturnType rv = StdReturnType::OK;

    apw::ApplicationWorkerRequest request;
    rv = request.AppInstStatusChanged(AppIdA, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start Stop Before Start**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, StartStopBeforeStart)
{
    StdReturnType rv = StdReturnType::OK;

    ExpectNoCallToApl();
    ExpectNoCriticalErrorReporting();
    ExpectNoWorkerNotification();

    rv = appworker.StartAppInst(AppIdA, &appInsWorkerNotif1);
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);

    rv = appworker.StopAppInst(AppIdA, &appInsWorkerNotif1);
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Join without start**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, JoinWithoutStart)
{
    StdReturnType rv = StdReturnType::OK;
    rv = appworker.Join();
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel without start**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, CancelWithoutStart)
{
    StdReturnType rv = StdReturnType::OK;
    rv = appworker.Cancel();
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start, Cancel and Join. Good case**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, StartCancelJoin)
{
    StdReturnType rv = StdReturnType::OK;
    utils::Pipe local_pipe;
    int fd[2];

    for (int i = 0; i < 2;
         i++) // repeat the test twice to make sure it is possible to re-start the object
    {
        int ret = pipe(fd);
        ASSERT_EQ(ret, 0);

        local_pipe.read_fd = fd[0];
        local_pipe.write_fd = fd[1];

        rv = appworker.Start(local_pipe);
        ASSERT_EQ(rv, StdReturnType::OK);

        // It should not be possible to start the APW twice
        rv = appworker.Start(local_pipe);
        ASSERT_EQ(rv, StdReturnType::INVALID_STATE);

        rv = appworker.Cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = appworker.Join();
        ASSERT_EQ(rv, StdReturnType::OK);

        // It should not be possible to join the APW twice
        rv = appworker.Join();
        ASSERT_EQ(rv, StdReturnType::INVALID_STATE);

        close(fd[0]);
        close(fd[1]);
    }
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start with invalid parameter**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, StartInvalidParam)
{
    StdReturnType rv = StdReturnType::OK;
    utils::Pipe local_pipe;
    int fd[2];

    int ret = pipe(fd);
    ASSERT_EQ(ret, 0);

    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = -1;
    rv = appworker.Start(local_pipe);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);

    local_pipe.read_fd = -1;
    local_pipe.write_fd = fd[1];
    rv = appworker.Start(local_pipe);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);

    local_pipe.read_fd = -1;
    local_pipe.write_fd = -1;
    rv = appworker.Start(local_pipe);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);

    rv = appworker.Cancel();
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);

    rv = appworker.Join();
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);

    close(fd[0]);
    close(fd[1]);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when using broken pipe**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, FailStartWhenUsingBrokenPipe)
{
    utils::Pipe local_pipe;
    int fd[2];

    ASSERT_EQ(pipe(fd), 0);
    ASSERT_EQ(close(fd[0]), 0);
    ASSERT_EQ(close(fd[1]), 0);

    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = fd[1];
    EXPECT_ERR(appworker.Start(local_pipe));
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Start when worker thread creation fails**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, FailStartWhenWorkerThreadCreationFails)
{
    utils::Pipe local_pipe;
    int fd[2];

    ASSERT_EQ(pipe(fd), 0);
    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = fd[1];

    FailThreadCreateIn(1);

    EXPECT_ERR(appworker.Start(local_pipe));

    EXPECT_EQ(close(fd[0]), 0);
    EXPECT_EQ(close(fd[1]), 0);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Join when worker thread joining fails**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, FailJoinWhenWorkerThreadJoiningFails)
{
    utils::Pipe local_pipe;
    int fd[2];

    ASSERT_EQ(pipe(fd), 0);
    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = fd[1];

    ASSERT_OK(appworker.Start(local_pipe));

    ASSERT_OK(appworker.Cancel());

    FailThreadJoinIn(1);

    EXPECT_ERR(appworker.Join());

    EXPECT_OK(appworker.Join());

    EXPECT_EQ(close(fd[0]), 0);
    EXPECT_EQ(close(fd[1]), 0);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel worker thread when reading fails**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, CancelWorkerThreadWhenReadingFails)
{
    ExpectGeneralErrorToBeReported();

    utils::Pipe local_pipe;
    int fd[2];

    ASSERT_EQ(pipe(fd), 0);
    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = fd[1];

    ASSERT_OK(appworker.Start(local_pipe));

    char data[1] = { 2 };
    FailReadIn(1, -1, EBADFD);
    ASSERT_EQ(write(local_pipe.write_fd, data, 1), 1);

    EXPECT_OK(appworker.Join());

    EXPECT_EQ(close(fd[0]), 0);
    EXPECT_EQ(close(fd[1]), 0);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel worker thread when reading too little**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, CancelWorkerThreadWhenReadingTooLittle)
{
    ExpectGeneralErrorToBeReported();

    utils::Pipe local_pipe;
    int fd[2];

    ASSERT_EQ(pipe(fd), 0);
    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = fd[1];

    ASSERT_OK(appworker.Start(local_pipe));

    char data[1] = { 2 };

    FailReadIn(1, 1);
    ASSERT_EQ(write(local_pipe.write_fd, data, 1), 1);

    EXPECT_OK(appworker.Join());

    EXPECT_EQ(close(fd[0]), 0);
    EXPECT_EQ(close(fd[1]), 0);
}

/// @page APW_StartAndCancel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel worker thread when reading message with nullptr**
///
/// @endverbatim
/// @}
TEST_F(APW_StartAndCancel_UT, CancelWorkerThreadWhenReadingMessageWithNullptr)
{
    ExpectGeneralErrorToBeReported();

    utils::Pipe local_pipe;
    int fd[2];

    ASSERT_EQ(pipe(fd), 0);
    local_pipe.read_fd = fd[0];
    local_pipe.write_fd = fd[1];

    ASSERT_OK(appworker.Start(local_pipe));

    apw::ApplicationWorkerMessage message;
    message.appInstId = AppInstId::FIRST_VALID_ID;
    message.appInstStatus = AppInstStatus::RUNNING;
    message.workerRequest = nullptr;

    ASSERT_EQ(
        write(local_pipe.write_fd, static_cast<void*>(&message), sizeof(message)), sizeof(message));

    EXPECT_OK(appworker.Join());

    EXPECT_EQ(close(fd[0]), 0);
    EXPECT_EQ(close(fd[1]), 0);
}
}
}
