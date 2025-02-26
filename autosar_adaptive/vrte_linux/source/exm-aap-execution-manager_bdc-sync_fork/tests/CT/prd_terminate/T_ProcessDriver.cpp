//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        T_ProcessDriver.cpp
//!  \brief       test for ProcessDriver class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author
//!  \version
//!  \remarks     to be changed by user: no<BR>
//!               platform dependent:    no
//!    <B>Description</B>
//!    -

#include <unistd.h>
#include <signal.h>
#include <string.h>
 
#include <sys/types.h>
#include <sys/wait.h>

#include "prd/ProcessDriver.hpp"
#include "testapp.hpp"
#include "helper/Helper_ProcessDriver.hpp"
#include "gtest/gtest.h"

#include "mocks/Mock_IExecInfo.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"

namespace exm {
namespace testing {

class TC_start : public ::testing::Test
{
protected:
    Mock_ICriticalError icriterror;
    Mock_IExecInfo iexecinfo;
    Mock_IProcess iprocess;
    Mock_IProcessFd iprocfd;
    ::testing::NiceMock<Mock_IFileDescriptor> fdGetter;
    Mock_IExecInstanceStaticDataAccessor istat;
    Mock_IResourceGroupStaticDataAccessor iresGrpstat;
    // component under test
    prd::ProcessDriver prd;

public:
    TC_start() : prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat) {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        int status;
        
        // flush all processes started by other tests
        while ( waitpid(-1, &status, 0) != -1 )
        {
            // do nothing
        }
        
        ON_CALL(fdGetter, GetNewPipe(::testing::_))
                 .WillByDefault(::testing::Invoke(this, &TC_start::GetNewPipe));
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        prd.join();
    }

    StdReturnType GetNewPipe(utils::Pipe& pipe_)
    {
        int pipefd[2];

        if(pipe(pipefd) != 0)
        {
            return StdReturnType::FATAL_ERROR;
        }

        const int read_end = pipefd[0];
        const int write_end = pipefd[1];

        pipe_.read_fd = read_end;
        pipe_.write_fd = write_end;

        return StdReturnType::OK;
    }
};


TEST_F(TC_start, startBadCase)
{
    StdReturnType ret;

    /* test with invalid parameter */
    ret = prd.start(nullptr, nullptr);
    ASSERT_EQ( ret, StdReturnType::INVALID_ARGUMENTS);

    /* join() before thread creation - negative case */
    ret = prd.join();
    ASSERT_EQ( ret,  StdReturnType::GENERAL_ERROR);

    /* cancel() before thread creation - negative case */
    ret = prd.cancel();
    ASSERT_EQ( ret, StdReturnType::FATAL_ERROR);
}

TEST_F(TC_start, startGoodCase)
{
    StdReturnType ret;

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    /* test with valid parameter */
    ret = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  ret );

    /* test for cancel tracking - positive case */
    ret = prd.cancel();
    ASSERT_EQ( StdReturnType::OK,  ret);

    /* join() after thread creation - positive case. */
    ret = prd.join();
    ASSERT_EQ( StdReturnType::OK, ret );

    /* join() after thread exited - negative case. */
    ret = prd.join();
    ASSERT_EQ( StdReturnType::GENERAL_ERROR,  ret);
}

class TC_threadTrackTermination : public ::testing::Test
{
protected:
    static constexpr uint8_t SLEEP_MS = 200;
    static constexpr AppInstId APPID_SUCCESS = static_cast<AppInstId>(100);
    static constexpr AppInstId APPID_FAILURE = static_cast<AppInstId>(101);
    static constexpr AppInstId APPID_DELAYED = static_cast<AppInstId>(102);

    Mock_ICriticalError icriterror;
    Mock_IExecInfo iexecinfo;
    Mock_IProcess iprocess;
    Mock_IProcessFd iprocfd;
    ::testing::NiceMock<Mock_IFileDescriptor> fdGetter;
    Mock_IExecInstanceStaticDataAccessor istat;
    Mock_IResourceGroupStaticDataAccessor iresGrpstat;
    prd::ProcessDriver* p;  // used by helper
    pid_t childpid;        // used by helper

public:
    void Helper_terminatedSuccess(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        (void)(appid);
        (void)(status);

        ASSERT_EQ( SIGCHLD, errorinfo->si_signo );
        ASSERT_EQ( CLD_EXITED, errorinfo->si_code );
        ASSERT_EQ( childpid, errorinfo->si_pid );
        ASSERT_EQ( EXIT_SUCCESS, errorinfo->si_status );

        ASSERT_EQ( p->cancel(), StdReturnType::OK );
    }
    void Helper_terminatedFailure(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        (void)(appid);
        (void)(status);

        ASSERT_EQ( SIGCHLD, errorinfo->si_signo );
        ASSERT_EQ( CLD_EXITED, errorinfo->si_code );
        ASSERT_EQ( childpid, errorinfo->si_pid );
        ASSERT_EQ( EXIT_FAILURE, errorinfo->si_status );

        ASSERT_EQ( p->cancel(), StdReturnType::OK );
    }
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        int status;
        
        // flush all processes started by other tests
        while ( waitpid(-1, &status, 0) != -1 )
        {
            // do nothing
        }
        
        ON_CALL(fdGetter, GetNewPipe(::testing::_))
                 .WillByDefault(::testing::Invoke(this, &TC_threadTrackTermination::GetNewPipe));
    }

    StdReturnType GetNewPipe(utils::Pipe& pipe_)
    {
        int pipefd[2];

        if(pipe(pipefd) != 0)
        {
            return StdReturnType::FATAL_ERROR;
        }

        const int read_end = pipefd[0];
        const int write_end = pipefd[1];

        pipe_.read_fd = read_end;
        pipe_.write_fd = write_end;

        return StdReturnType::OK;
    }
};

TEST_F( TC_threadTrackTermination, noinit )
{
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::GENERAL_ERROR) ).Times(1);

    prd::ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat);
    utils::Thread th;

    ASSERT_EQ( StdReturnType::OK, th.create(prd, "some thread") );
    ASSERT_EQ( StdReturnType::OK, th.join() );
}

TEST_F( TC_threadTrackTermination, nochild )
{
    prd::ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat);

    EXPECT_CALL( icriterror, report(::testing::_)      ).Times(0);
    EXPECT_CALL( iexecinfo,  getAppId(::testing::_)    ).Times(0);
    EXPECT_CALL( iprocess,   running(::testing::_)     ).Times(0);
    EXPECT_CALL( iprocess,   terminating(::testing::_) ).Times(0);
    EXPECT_CALL( iprocess,   terminated(::testing::_, ::testing::_, ::testing::_) ).Times(0);
    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    usleep(SLEEP_MS * 1000);
    ASSERT_EQ( StdReturnType::OK, prd.cancel() );
    ASSERT_EQ( StdReturnType::OK, prd.join() );
}

TEST_F( TC_threadTrackTermination, exitSuccess )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    AppInstId appid = APPID_SUCCESS;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination::Helper_terminatedSuccess)
        ));
    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_exitSuccess();
        break;

    default:
        childpid = fret;
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

TEST_F( TC_threadTrackTermination, exitFailure )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    AppInstId appid = APPID_FAILURE;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination::Helper_terminatedFailure)
        ));
    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_exitFailure();
        break;

    default:
        childpid = fret;
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

TEST_F( TC_threadTrackTermination, delayedStart )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    AppInstId appid = APPID_DELAYED;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination::Helper_terminatedSuccess)
        ));
    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    usleep(SLEEP_MS * 1000);

    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_delayedStart();
        break;

    default:
        childpid = fret;
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

TEST_F( TC_threadTrackTermination, invalidAppid )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::GENERAL_ERROR) ).Times(1);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(AppInstId::INVALID));
    EXPECT_CALL( iprocess, terminated(::testing::_, ::testing::_, ::testing::_) ).Times(0);
    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    pid_t fret = fork();
    switch( fret )
    {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_invalidAppid();
        break;

    default:
        childpid = fret;
        usleep(SLEEP_MS * 1000);
        ASSERT_EQ( StdReturnType::OK, prd.cancel() );
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

}
} /* all namespaces */
