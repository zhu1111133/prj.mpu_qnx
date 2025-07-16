//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   TC_term.cpp
/// @brief  Definition of class TC_term
//=============================================================================

#include <spawn.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>

#include "Config.hpp"
#include "T_term.hpp"

namespace exm {
namespace testing {

const bool isReporting = true;

/* calling terminate() and kill() with some invalid app id */
TEST_F(TC_term, appidInvalid) {
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getPid(APPID_UNKNOWN, ::testing::_) ).Times(0);

    EXPECT_EQ( StdReturnType::INVALID_ARGUMENTS, prd.terminate(AppInstId::INVALID,isReporting) );
}

/* calling terminate() and kill() with some non-existing app id */
TEST_F(TC_term, appidUnknown) {
    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getPid(APPID_UNKNOWN, ::testing::_) )
            .Times(1)
            .WillOnce( ::testing::Return(StdReturnType::INVALID_ARGUMENTS) );

    EXPECT_EQ( StdReturnType::GENERAL_ERROR, prd.terminate(APPID_UNKNOWN, isReporting) );
}

/* the following test will issue SIGTERM to an application which has already terminated normally by itself */
TEST_F(TC_term, termNormal) {

    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_NORMAL;
    strcpy(path, "./testapp_termNormal");
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(childpid),
                            ::testing::Return(StdReturnType::OK)
                             ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_Success),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

    waiter.StartWaiting(60000);

    retval = prd.terminate(appid,isReporting);
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );
}

/* the following test will issue SIGKILL to an application which has already terminated normally by itself */
TEST_F(TC_term, killNormal) {
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_killNORMAL;
    strcpy(path, "./testapp_killNormal");
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(childpid),
                            ::testing::Return(StdReturnType::OK)
                             ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_Success),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

    waiter.StartWaiting(60000);

    retval = prd.terminateForced(appid, isReporting);
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );

}

/* calling terminate() on a process which runs continuously */
TEST_F(TC_term, termSIGTERM) {
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_SIGTERM;
    strcpy(path, "./testapp_termSIGTERM");
    waitPrepare(path);
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(childpid),
                            ::testing::Return(StdReturnType::OK)
                             ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_TERM),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

    /* call terminate() for the spawned process */
    waitForChild(path);

    retval = prd.terminate(appid, isReporting);
    ASSERT_EQ( StdReturnType::OK, retval );

    waiter.StartWaiting(60000);

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );
}

/* calling terminateForced() on a process which runs continuously */
TEST_F(TC_term, killSIGTERM) {
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_killSIGTERM;
    strcpy(path, "./testapp_killSIGTERM");
    waitPrepare(path);
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(childpid),
                            ::testing::Return(StdReturnType::OK)
                            ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_KILL),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

    /* call terminate() for the spawned process */
    waitForChild(path);

    retval = prd.terminateForced(appid, isReporting);
    ASSERT_EQ( StdReturnType::OK, retval );

    waiter.StartWaiting(60000);

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );

}
/* calling terminate() on a process which ignores SIGTERM */
TEST_F(TC_term, termSIGKILL) {
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_SIGKILL;
    strcpy(path, "./testapp_termSIGKILL");
    waitPrepare(path);
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(childpid),
                            ::testing::Return(StdReturnType::OK)
                             ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_KILL),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);
    /* call terminate() for the spawned process */
    waitForChild(path);

    retval = prd.terminate(appid, isReporting);
    ASSERT_EQ( StdReturnType::OK, retval );

    usleep(20000);

    /* kill the test application after timeout */
    ret = kill(childpid, SIGKILL);
    ASSERT_EQ(0, ret);

    waiter.StartWaiting(60000);

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );

}

/* calling terminateForced() on a process which ignores SIGTERM */
TEST_F(TC_term, KILLSIGKILL){
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_killSIGKILL;
    strcpy(path, "./testapp_killSIGKILL");
    waitPrepare(path);
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                        ::testing::SetArgReferee<1>(childpid),
                        ::testing::Return(StdReturnType::OK)
                         ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_KILL),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

   /* call terminate() for the spawned process */
    waitForChild(path);

    retval = prd.terminateForced(appid, isReporting);
    ASSERT_EQ( StdReturnType::OK, retval );

    waiter.StartWaiting(60000);

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );

}

/* calling terminate() on a non reporting process which ignores SIGTERM */
TEST_F(TC_term, termSIGKILL_NonReporting)
{
    int status;
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    utils::ApplicationInfo appinfo;
    appinfo.isReporting = false;

    ON_CALL( istat, GetAppInfo(::testing::_, ::testing::_) )
            .WillByDefault( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(appinfo),
                            ::testing::Return(StdReturnType::OK)
                        ) );

    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_SIGKILL;
    strcpy(path, "./testapp_termSIGKILL");
    waitPrepare(path);
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                        ::testing::SetArgReferee<1>(childpid),
                        ::testing::Return(StdReturnType::OK)
                         ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_KILL),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

    EXPECT_CALL( iprocess, terminating(appid) )
    .Times(1)
    .WillOnce(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
                            waiter.IncrementExpectationsBy(1);

    /* call terminate() for the spawned process */
    waitForChild(path);

    retval = prd.terminate(appid, false);
    ASSERT_EQ( StdReturnType::OK, retval );

    usleep(20000);

    /* kill the test application after timeout */
    ret = kill(childpid, SIGKILL);
    ASSERT_EQ(0, ret);

    waiter.StartWaiting(60000);

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );
}


/* calling terminateForced() on a non reporting process which ignores SIGTERM */
TEST_F(TC_term, killSIGKILL_NonReporting) {
    int status;
    char path[STRSIZE];
    char* argv[] = { path, NULL };
    char* envp[] = { NULL };

    utils::ApplicationInfo appinfo;
    appinfo.isReporting = false;

    ON_CALL( istat, GetAppInfo(::testing::_, ::testing::_) )
            .WillByDefault( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(appinfo),
                            ::testing::Return(StdReturnType::OK)
                        ) );


    Helper_ProcessDriver prd(icriterror, iprocfd, fdGetter, istat, iresGrpstat, &iexecinfo);

    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).Times(1).WillOnce(::testing::Return(0));

    StdReturnType retval;
    retval = prd.start(&iprocess, nullptr);
    ASSERT_EQ( StdReturnType::OK,  retval);

    /* spawn an application */
    AppInstId appid = APPID_killSIGKILL;
    strcpy(path, "./testapp_killSIGKILL");
    waitPrepare(path);
    int ret = posix_spawn(&childpid, path, NULL, NULL, argv, envp);
    ASSERT_EQ(0, ret);

    /* setting expectations */
    EXPECT_CALL( icriterror, report(rep::ICriticalError::CriticalError::POSIX_ERROR) ).Times(0);
    EXPECT_CALL( iexecinfo, getAppId(::testing::_) ).Times(1).WillOnce(::testing::Return(appid));
    EXPECT_CALL( iexecinfo, resetPid(appid) ).Times(1).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL( iexecinfo, getPid(appid, ::testing::_) )
    .Times(1)
    .WillOnce( ::testing::DoAll(
                        ::testing::SetArgReferee<1>(childpid),
                        ::testing::Return(StdReturnType::OK)
                         ));
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_FAILURE, ::testing::_))
    .Times(1)
    .WillOnce( ::testing::DoAll(::testing::Invoke(this, &TC_term::Helper_terminated_KILL),
                                 ::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall)));
                                 waiter.IncrementExpectationsBy(1);

    EXPECT_CALL( iprocess, terminating(appid))
    .Times(1)
    .WillOnce(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
                            waiter.IncrementExpectationsBy(1);

    /* call terminate() for the spawned process */
    waitForChild(path);

    retval = prd.terminateForced(appid, false);
    ASSERT_EQ( StdReturnType::OK, retval );

    waiter.StartWaiting(60000);

    retval = prd.cancel();
    ASSERT_EQ( StdReturnType::OK, retval );

    retval = prd.join();
    ASSERT_EQ( StdReturnType::OK, retval );
}

}} /* namespaces */
