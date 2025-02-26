//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        T_ProcessDriver_AppCrash.cpp
//!  \brief       test for catching application crashes
//!  \copyright   Robert Bosch GmbH 2018
//!  \author
//!  \version
//!  \remarks     to be changed by user: no<BR>
//!               platform dependent:    no
//!    <B>Description</B>
//!    -

#include <signal.h>
#include <fstream>
#include <unistd.h>
#include <signal.h>
#include <string.h>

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

class TC_threadTrackTermination_AppCrash : public ::testing::Test
{
protected:
    /* some constants used by the test code */
    static constexpr uint32_t  POLL_DURATION_US = 1000;
    static constexpr AppInstId APPID_SIGKILL = static_cast<AppInstId>(100);
    static constexpr AppInstId APPID_SIGSEGV = static_cast<AppInstId>(101);
    static constexpr AppInstId APPID_SIGFPE = static_cast<AppInstId>(102);
    static constexpr AppInstId APPID_SIGILL = static_cast<AppInstId>(103);
    static constexpr AppInstId APPID_SIGTERM = static_cast<AppInstId>(104);

    /* Instantiating the mocks */
    Mock_ICriticalError icriterror;
    Mock_IExecInfo iexecinfo;
    Mock_IProcess iprocess;
    Mock_IProcessFd iprocfd;
    ::testing::NiceMock<Mock_IFileDescriptor> fdGetter;
    Mock_IExecInstanceStaticDataAccessor istat;
    Mock_IResourceGroupStaticDataAccessor resGrpstat;

    /* the following variables are set during the TEST and read by Helper */
    prd::ProcessDriver* p;
    pid_t childpid;

public:

    virtual void SetUp()
    {
        ON_CALL(fdGetter, GetNewPipe(::testing::_))
                 .WillByDefault(::testing::Invoke(this, &TC_threadTrackTermination_AppCrash::GetNewPipe));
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
    
    void Helper_terminated(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        (void) appid;
        (void) status;

        ASSERT_EQ( SIGCHLD, errorinfo->si_signo );
        ASSERT_EQ( childpid, errorinfo->si_pid );
        ASSERT_NE( EXIT_SUCCESS, errorinfo->si_status );

        ASSERT_EQ( p->cancel(), StdReturnType::OK );
    }

    void Helper_terminatedSIGKILL(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        Helper_terminated(appid, status, errorinfo);
        ASSERT_EQ( SIGKILL, errorinfo->si_status );
    }

    void Helper_terminatedSIGSEGV(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        Helper_terminated(appid, status, errorinfo);
        ASSERT_EQ( SIGSEGV, errorinfo->si_status );
    }

    void Helper_terminatedSIGFPE(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        Helper_terminated(appid, status, errorinfo);
        ASSERT_EQ( SIGFPE, errorinfo->si_status );
    }

    void Helper_terminatedSIGILL(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        Helper_terminated(appid, status, errorinfo);
        ASSERT_EQ( SIGILL, errorinfo->si_status );
    }

    void Helper_terminatedSIGTERM(AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        Helper_terminated(appid, status, errorinfo);
        ASSERT_EQ( SIGTERM, errorinfo->si_status );
    }
};

TEST_F( TC_threadTrackTermination_AppCrash, exitSIGKILL )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, resGrpstat,  &iexecinfo);

    AppInstId appid = APPID_SIGKILL;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination_AppCrash::Helper_terminatedSIGKILL)
        ));
    EXPECT_CALL(resGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(resGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    remove("testapp_exitSIGKILL.txt");
    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_exitAppCrash("testapp_exitSIGKILL");
        break;

    default:
        childpid = fret;

        std::ifstream file;
        uint16_t cnt=0;
        for(; cnt<1000; cnt++)
        {
            usleep(POLL_DURATION_US);
            file.open("testapp_exitSIGKILL.txt");
            if(file)
            {
                file.close();
                ASSERT_FALSE( kill(childpid, SIGKILL) );
                break;
            }
        }
        ASSERT_FALSE( (1000==cnt) && (!file) );
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}
// PWI for resolving the TC: https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/21518
// TEST_F( TC_threadTrackTermination_AppCrash, exitSIGSEGV )
// {
//     Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, resGrpstat, &iexecinfo);

//     AppInstId appid = APPID_SIGSEGV;
//     EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
//     EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
//     EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
//     EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_) )
//         .Times(1)
//         .WillOnce( ::testing::DoAll(
//                 ::testing::Assign(&p, &prd),
//                 ::testing::Invoke(this, &TC_threadTrackTermination_AppCrash::Helper_terminated)
//         ));
//     EXPECT_CALL(resGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
//     EXPECT_CALL(resGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

//     ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

//     pid_t fret = fork();
//     switch( fret ) {
//     case -1:
//         FAIL() << "fork() failed";
//         break;

//     case 0:
//         testapp_exitAppCrash("testapp_exitSIGSEGV");
//         break;

//     default:
//         childpid = fret;
//         ASSERT_EQ( StdReturnType::OK, prd.join() );
//     }
// }

TEST_F( TC_threadTrackTermination_AppCrash, exitSIGFPE )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, resGrpstat, &iexecinfo);

    AppInstId appid = APPID_SIGFPE;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination_AppCrash::Helper_terminated)
        ));
    EXPECT_CALL(resGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(resGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_exitAppCrash("testapp_exitSIGFPE");
        break;

    default:
        childpid = fret;
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

TEST_F( TC_threadTrackTermination_AppCrash, exitSIGILL )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, resGrpstat, &iexecinfo);

    AppInstId appid = APPID_SIGILL;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination_AppCrash::Helper_terminated)
        ));
    EXPECT_CALL(resGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(resGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_exitAppCrash("testapp_exitSIGILL");
        break;

    default:
        childpid = fret;
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

TEST_F( TC_threadTrackTermination_AppCrash, exitSIGTERM )
{
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, resGrpstat, &iexecinfo);

    AppInstId appid = APPID_SIGTERM;
    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
        .Times(1)
        .WillOnce( ::testing::DoAll(
                ::testing::Assign(&p, &prd),
                ::testing::Invoke(this, &TC_threadTrackTermination_AppCrash::Helper_terminatedSIGTERM)
        ));
    EXPECT_CALL(resGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(resGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    ASSERT_EQ( StdReturnType::OK, prd.start(&iprocess, nullptr) );

    remove("testapp_exitSIGTERM.txt");
    pid_t fret = fork();
    switch( fret ) {
    case -1:
        FAIL() << "fork() failed";
        break;

    case 0:
        testapp_exitAppCrash("testapp_exitSIGTERM");
        break;

    default:
        childpid = fret;

        std::ifstream file;
        uint16_t cnt=0;
        for(; cnt<1000; cnt++)
        {
            usleep(POLL_DURATION_US);
            file.open("testapp_exitSIGTERM.txt");
            if(file)
            {
                file.close();
                ASSERT_FALSE( kill(childpid, SIGTERM) );
                break;
            }
        }
        ASSERT_FALSE( (1000==cnt) && (!file) );
        ASSERT_EQ( StdReturnType::OK, prd.join() );
    }
}

}} /* all namespaces */
