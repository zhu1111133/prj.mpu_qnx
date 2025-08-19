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

#define protected public
#define private public

#include "prd_base/ProcessDriverBase.hpp"

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_IExecInfo.hpp"

#include "function_replacement/Mutex.hpp"
#include "function_replacement/Signal.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/Time.hpp"
#include "function_replacement/Wait.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Sched.hpp"
#include "function_replacement/SysConf.hpp"
#include "function_replacement/Unistd.hpp"

namespace exm
{

namespace prd
{
    class ProcessDriverBase_Test : public ProcessDriverBase
    {
    public:
        ProcessDriverBase_Test(
                rep::ICriticalError& rep,
                fds::IProcessFd& procFd,
                fds::IFileDescriptor& fdGetter,
                IExecInstanceStaticDataAccessor& stat,
                IResourceGroupStaticDataAccessor& resGrpstat)
            : ProcessDriverBase::ProcessDriverBase(rep, procFd, fdGetter, stat, resGrpstat)
        {
            // left empty
        }
        virtual StdReturnType spawn(const AppInstId app_id, const bool isReporting) override
        {
            (void) app_id;
            (void) isReporting;
            return StdReturnType::OK;
        }
        virtual StdReturnType terminate(const AppInstId app_id, const bool isReporting) override
        {
            (void) app_id;
            (void) isReporting;
            return StdReturnType::OK;
        }
        virtual StdReturnType terminateForced(const AppInstId app_id, const bool isReporting) override
        {
            (void) app_id;
            (void) isReporting;
            return StdReturnType::OK;
        }
    };
}



namespace testing
{
using ::testing::DoAll;
/// @brief   Fixture for unit testing of the prd_base

/// @page ProcessDriverBase_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ProcessDriverBase_UT
///      :id: TS_UT_ProcessDriverBase
///      :status: accepted
///      :tests: SC_EXM_PRD_BASE
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessDriverBase_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ProcessDriverBase_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDriverBase_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDriverBase_UT
class ProcessDriverBase_UT: public ::testing::Test
{
public:

    ProcessDriverBase_UT():
         m_error(),
         m_procFd(),
         m_fileDsc(),
         m_stat(),
         m_iprocess()
    {
    }

    virtual ~ProcessDriverBase_UT()
    {
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        ::testing::Mock::VerifyAndClearExpectations(&m_error);
        ::testing::Mock::VerifyAndClearExpectations(&m_procFd);
        ::testing::Mock::VerifyAndClearExpectations(&m_fileDsc);
        ::testing::Mock::VerifyAndClearExpectations(&m_stat);
        ::testing::Mock::VerifyAndClearExpectations(&m_resGrpstat);
        ::testing::Mock::VerifyAndClearExpectations(&m_iprocess);
        ::testing::Mock::VerifyAndClearExpectations(&m_execInfo);
        prdbase = new prd::ProcessDriverBase_Test(m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        delete prdbase;
    }

    Mock_ICriticalError                     m_error;
    Mock_IProcessFd                         m_procFd;
    Mock_IFileDescriptor                    m_fileDsc;
    Mock_IExecInstanceStaticDataAccessor    m_stat;
    Mock_IResourceGroupStaticDataAccessor   m_resGrpstat;
    Mock_IExecInfo                          m_execInfo;
    Mock_IProcess m_iprocess;

    prd::ProcessDriverBase_Test*            prdbase;
};


/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure due to stateReporter already being started**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_stateReporterStartfails)
{
    prdbase->thterm.threadRunning = false;
    prdbase->stateReporter.isStarted = true;

    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    prdbase->stateReporter.isStarted = false;
    prdbase->cancel();
    prdbase->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure due to too many supplementary groups in start**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_TooManyGroups)
{
    FailSysConfIn(1, -1);
    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(StdReturnType::GENERAL_ERROR, rv);
    prdbase->cancel();
    prdbase->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure during call to getgroups in start**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_GetGroupsFails)
{
    FailGetGroupsIn(1);
    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(StdReturnType::GENERAL_ERROR, rv);
    prdbase->cancel();
    prdbase->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure during call to setCredentials in start**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_setCredentialsFails)
{
    prdbase->exm_credentials.groups.usedElements = exm::prd::EXM_MAX_SUPPLEMENTARY_GROUPS;
    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(StdReturnType::INSUFFICIENT_RESOURCES, rv);
    prdbase->cancel();
    prdbase->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure during call to sched_getscheduler in start**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_ExMgetSchedulerFails)
{
    FailGetSchedulerIn(1);
    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(StdReturnType::GENERAL_ERROR, rv);
    prdbase->cancel();
    prdbase->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure during call to sched_getparam in start**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_ExMgetParamFails)
{
    FailGetParamIn(1);
    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(StdReturnType::GENERAL_ERROR, rv);
    prdbase->cancel();
    prdbase->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure during call to SetSchedulingParameters in start**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_SetSchedulingParameters)
{
    SetInvalidScheduler();
    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, rv);
    prdbase->cancel();
    prdbase->join();
    ClearScheduler();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure in start due to nullptr on IProcess interface**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_nullptrIProcess)
{
    StdReturnType rv = prdbase->start(nullptr, nullptr);

    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure due to thterm thread already running**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_thtermcreatefails)
{
    prdbase->thterm.threadRunning = true;

    StdReturnType rv = prdbase->start(&m_iprocess, nullptr);

    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    prdbase->thterm.threadRunning = false;
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: join fails due to thterm.join() failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, join_thtermJoinfails)
{
    prdbase->thterm.threadRunning = false;

    StdReturnType rv = prdbase->join();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: join fails due to stateReporter.join() failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, join_stateReporterJoinfails)
{
    prdbase->thterm.threadRunning = true;
    prdbase->stateReporter.isStarted = false;

    FailThreadJoinIn(1);
    StdReturnType rv = prdbase->join();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    prdbase->thterm.threadRunning = false;
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: cancel fails due to iprocess being nullptr**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, cancel_iprocessNullptr)
{
    prdbase->cancelTerminationTracking = false;
    prdbase->iprocess = nullptr;

    StdReturnType rv = prdbase->cancel();
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
    ASSERT_EQ(prdbase->cancelTerminationTracking, false);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: cancel fails due to stateReporter.cancel() failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, cancel_stateReporterCancelFails)
{
    prdbase->cancelTerminationTracking = false;
    prdbase->iprocess = &m_iprocess;
    prdbase->stateReporter.isStarted = false;
    prdbase->stateReporter.cancelStateReporter = false;

    StdReturnType rv = prdbase->cancel();
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
    ASSERT_EQ(prdbase->cancelTerminationTracking, true);
    ASSERT_EQ(prdbase->stateReporter.cancelStateReporter, false);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to iprocess being nullptr**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_FailsiprocessNullptr)
{
    prdbase->iprocess = nullptr;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(1);

    prdbase->routine();
    ASSERT_EQ(prdbase->retThread, StdReturnType::GENERAL_ERROR);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to iprocess being nullptr**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_RelativeSleepFails)
{
    prdbase->iprocess = &m_iprocess;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(1);

    FailNanosleepIn(2);

    prdbase->routine();
    ASSERT_EQ(prdbase->retThread, StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal fails due to appId being invalid**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_failsAppIdInvalid)
{
    AppInstId appId = AppInstId::INVALID;
    Integer signo = 0;
    bool isReporting = false;

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to iexecinfo being a nullptr**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_iexecinfoNullptr)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;

    prdbase->iexecinfo = nullptr;

    prdbase->handleTermination(info, appid);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to GetAppInfo failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_GetAppInfoFails)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);

    EXPECT_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(1);

    prdbase->handleTermination(info, appid);
}
#if (EXM_AR_VERSION_R1911)
/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to ReportStateChangesIfPossible failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_ReportStateChangesIfPossible)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;
    prdbase->stateReporter.appIdArray[0] = appid;

    FailReadIn(1, -1);

    EXPECT_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(appInfo),::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(1);

    prdbase->handleTermination(info, appid);
}
#endif

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to resetpid failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_resetPidFails)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;

    prdbase->execinfo.appContainer.next_free_instance = 0;

    prdbase->iexecinfo->resetPid(appid);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
            .Times(1);

    prdbase->handleTermination(info, appid);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to DirectReportState failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_DirectReportState)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = false;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;
    prdbase->stateReporter.appIdArray[0] = appid;

    prdbase->stateReporter.stateNotif.ring.amountOfData = prd::NOTIFICATION_RING_DEPTH;

    EXPECT_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(appInfo),::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(1);

    prdbase->handleTermination(info, appid);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to DirectReportState failing when reporting termination**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_DirectReportStateTerminationFailed)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;
    prdbase->stateReporter.appIdArray[0] = appid;

    prdbase->stateReporter.stateNotif.ring.amountOfData = prd::NOTIFICATION_RING_DEPTH - 1;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(1);

    ASSERT_EQ(StdReturnType::OK, prdbase->iexecinfo->getPid(appid, info.si_pid));
    prdbase->handleTermination(info, appid);

    // Making double sure we've hit the call to iexecinfo->resetPid
    ASSERT_EQ(StdReturnType::INVALID_STATE, prdbase->iexecinfo->getPid(appid, info.si_pid));
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination exits successfully**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_Success1)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;
    prdbase->stateReporter.appIdArray[0] = appid;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(0);

    ASSERT_EQ(StdReturnType::OK, prdbase->iexecinfo->getPid(appid, info.si_pid));
    prdbase->handleTermination(info, appid);

    // Making double sure we've hit the call to iexecinfo->resetPid
    ASSERT_EQ(StdReturnType::INVALID_STATE, prdbase->iexecinfo->getPid(appid, info.si_pid));
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination exits successfully with alternate term_state EXIT_SUCCESS**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_Success2)
{
    // An alternative termination state for code coverage
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;
    prdbase->stateReporter.appIdArray[0] = appid;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(0);

    ASSERT_EQ(StdReturnType::OK, prdbase->iexecinfo->getPid(appid, info.si_pid));
    info.si_status = EXIT_SUCCESS;
    prdbase->handleTermination(info, appid);

    // Making double sure we've hit the call to iexecinfo->resetPid
    ASSERT_EQ(StdReturnType::INVALID_STATE, prdbase->iexecinfo->getPid(appid, info.si_pid));
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination exits successfully with alternate term_state SIGTERM**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_Success3)
{
    // ANOTHER alternative termination state for code coverage
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;
    prdbase->stateReporter.appIdArray[0] = appid;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(0);

    ASSERT_EQ(StdReturnType::OK, prdbase->iexecinfo->getPid(appid, info.si_pid));
    info.si_status = SIGTERM;
    prdbase->handleTermination(info, appid);

    // Making double sure we've hit the call to iexecinfo->resetPid
    ASSERT_EQ(StdReturnType::INVALID_STATE, prdbase->iexecinfo->getPid(appid, info.si_pid));
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to waitid failing**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_waitidFails)
{
    prdbase->iprocess = &m_iprocess;

    FailWaitIdIn(1);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(1);
    errno = 0;
    prdbase->routine();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to returned signal code being CLD_STOPPED**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_CLDSTOPPED)
{
    prdbase->iprocess = &m_iprocess;
    siginfo_t siginfo_ret;
    siginfo_ret.si_code = CLD_STOPPED;

    SetSigInfo(siginfo_ret);
    FailWaitIdIn(2);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(2);

    prdbase->routine();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to returned signal code being CLD_STOPPED**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_CLDCONTINUED)
{
    prdbase->iprocess = &m_iprocess;
    siginfo_t siginfo_ret;
    siginfo_ret.si_code = CLD_CONTINUED;

    SetSigInfo(siginfo_ret);
    FailWaitIdIn(2);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(2);

    prdbase->routine();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case:routine fails due to returned signal si_signo not being SIGCHLD**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_NoSIGCHLD)
{
    prdbase->iprocess = &m_iprocess;
    siginfo_t siginfo_ret;
    siginfo_ret.si_code = CLD_KILLED;

    SetSigInfo(siginfo_ret);
    FailWaitIdIn(2);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(2);

    prdbase->routine();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case:routine calls handletermination due to child process terminating**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_callhandleTermination)
{
    prdbase->iprocess = &m_iprocess;
    prdbase->iexecinfo = nullptr;
    siginfo_t siginfo_ret;
    siginfo_ret.si_code = CLD_EXITED;

    SetSigInfo(siginfo_ret);
    FailWaitIdIn(2);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(1);

    prdbase->routine();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal fails due to kill failing where errno != ESRCH**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_killFailsUnknownErrno)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    bool isReporting = false;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(1);

    FailKillIn(1);

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal fails due to kill failing where errno == ESRCH**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_killFailsUnknownProcess)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    bool isReporting = false;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(0);

    FailKillIn(1);
    errno = ESRCH;
    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::OK);
}

///#endif
/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal fails due to pid not being set**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_noPidSet)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    bool isReporting = false;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(0);

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

///#endif
/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal fails due to pid being invalidated**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_pidInvalidated)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    bool isReporting = false;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);
    prdbase->iexecinfo->resetPid(appId);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR))
        .Times(0);

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failed call to get_parameters**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, check_get_parameters_invalid)
{
    exm::prd::spawn_param_attr spawn_parameter_attributes;
    exm::prd::spawn_param spawn_parameters;
    utils::ProcessStaticAttributes staticAttr;

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_EQ(prdbase->get_parameters(spawn_parameters, spawn_parameter_attributes, staticAttr), StdReturnType::GENERAL_ERROR);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for successful call to get_parameters**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, check_get_parameters_valid)
{
    exm::prd::spawn_param_attr spawn_parameter_attributes;
    exm::prd::spawn_param spawn_parameters;
    utils::ProcessStaticAttributes staticAttr;

    EXPECT_EQ(prdbase->get_parameters(spawn_parameters, spawn_parameter_attributes, staticAttr), StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for successful call to fill_spawn_param**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, check_fill_spawn_param)
{
    exm::prd::spawn_param_attr spawn_parameter_attributes;
    exm::prd::spawn_param spawn_parameters;
    utils::ProcessStaticAttributes staticAttr;

    EXPECT_EQ(prdbase->fill_spawn_param(spawn_parameters, spawn_parameter_attributes, staticAttr), StdReturnType::OK);
}

}   // testing
}   // exm
