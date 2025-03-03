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
/// @file      ProcessDriverBase_UT.cpp
/// @brief     Unit tests for the ProcessDriverBase class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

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
#include "function_replacement/CondVar.hpp"

#include "function_replacement/Mutex.hpp"
#include "function_replacement/Signal.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/Time.hpp"
#include "function_replacement/Wait.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Sched.hpp"
#include "function_replacement/SysConf.hpp"
#include "function_replacement/Unistd.hpp"
#include "UnrecoverableStateAccessor.hpp"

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
        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission; // init shared memory
    }
    virtual StdReturnType spawn(const AppInstId app_id, const bool isReporting) override
    {
        (void)app_id;
        (void)isReporting;
        return StdReturnType::OK;
    }
    virtual StdReturnType terminate(const AppInstId app_id, const bool isReporting) override
    {
        (void)app_id;
        (void)isReporting;
        return StdReturnType::OK;
    }
    virtual StdReturnType terminateForced(const AppInstId app_id, const bool isReporting) override
    {
        (void)app_id;
        (void)isReporting;
        return StdReturnType::OK;
    }
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

class ProcessDriverBaseOverride_Test : public ProcessDriverBase_Test
{
public:
    ProcessDriverBaseOverride_Test(
            rep::ICriticalError& rep,
            fds::IProcessFd& procFd,
            fds::IFileDescriptor& fdGetter,
            IExecInstanceStaticDataAccessor& stat,
            IResourceGroupStaticDataAccessor& resGrpstat)
            : ProcessDriverBase_Test::ProcessDriverBase_Test(rep, procFd, fdGetter, stat, resGrpstat)
    {
        // left empty
    }
    virtual StdReturnType initResourceGroupOsService() override
    {
        return StdReturnType::OK;
    }
    virtual StdReturnType initAllResourceGroups() override
    {
        return StdReturnType::OK;
    }
};
} // namespace prd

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
///      :tags:
///         test_equi_class,
///         no_test_boundary,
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
///         This unit test case is to verify the functionalities of ProcessDriverBase_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ProcessDriverBase_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDriverBase_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDriverBase_UT
class ProcessDriverBase_UT : public ::testing::Test
{
public:
    ProcessDriverBase_UT() : m_error(), m_procFd(), m_fileDsc(), m_stat(), m_iprocess() {}

    virtual ~ProcessDriverBase_UT() {}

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
        prdbaseOverride = new prd::ProcessDriverBaseOverride_Test(m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat);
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
        delete prdbaseOverride;
    }

    Mock_ICriticalError m_error;
    Mock_IProcessFd m_procFd;
    Mock_IFileDescriptor m_fileDsc;
    Mock_IExecInstanceStaticDataAccessor m_stat;
    Mock_IResourceGroupStaticDataAccessor m_resGrpstat;
    Mock_IExecInfo m_execInfo;
    Mock_IProcess m_iprocess;

    prd::ProcessDriverBase_Test* prdbase;
    prd::ProcessDriverBaseOverride_Test* prdbaseOverride;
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
    prdbase->cancelTerminationTracking.store(false);
    prdbase->iprocess = nullptr;

    StdReturnType rv = prdbase->cancel();
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
    ASSERT_EQ(prdbase->cancelTerminationTracking.load(), false);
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
    prdbase->cancelTerminationTracking.store(false);
    prdbase->iprocess = &m_iprocess;
    prdbase->stateReporter.isStarted = false;
    prdbase->stateReporter.cancelStateReporter.store(false);

    StdReturnType rv = prdbase->cancel();
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
    ASSERT_EQ(prdbase->cancelTerminationTracking.load(), true);
    ASSERT_EQ(prdbase->stateReporter.cancelStateReporter.load(), false);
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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);

    FailClockNanosleepIn(2);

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

    EXPECT_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_)).Times(1).WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);

    prdbase->handleTermination(info, appid);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails because resetPid is called before**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_resetPidFails)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;

    prdbase->execinfo.appContainer.next_free_instance = 0;

    prdbase->iexecinfo->resetPid(appid);

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);

    prdbase->handleTermination(info, appid);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination fails due to resetPid failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_resetPidFails2)
{

    AppInstId appid = AppInstId::FIRST_VALID_ID;
    prdbase->iexecinfo = &m_execInfo;
    siginfo_t info;

    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;

    EXPECT_CALL(m_execInfo, getAppId(::testing::_)).Times(1).WillOnce(::testing::Return(AppInstId::FIRST_VALID_ID));

    EXPECT_CALL(m_execInfo, resetPid(::testing::_)).Times(1).WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    EXPECT_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::OK)));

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

    prdbase->stateReporter.stateNotif.ring.amountOfData = prd::NOTIFICATION_RING_DEPTH;

    EXPECT_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::OK)));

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

    prdbase->stateReporter.stateNotif.ring.amountOfData = prd::NOTIFICATION_RING_DEPTH - 1;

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

    ASSERT_EQ(StdReturnType::OK, prdbase->iexecinfo->getPid(appid, info.si_pid));
    info.si_status = SIGTERM;

    prdbase->handleTermination(info, appid);

    // Making double sure we've hit the call to iexecinfo->resetPid
    ASSERT_EQ(StdReturnType::INVALID_STATE, prdbase->iexecinfo->getPid(appid, info.si_pid));
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: handleTermination sets unrecoverable state for unexpected termination for SM**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, handleTermination_UnexpectedTermSM)
{
    // ANOTHER alternative termination state for code coverage
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    siginfo_t info;
    info.si_pid = 815;
    utils::ApplicationInfo appInfo;
    appInfo.isReporting = true;
    appInfo.role = utils::ApplicationInfo::Role::SM;

    prdbase->iexecinfo->setPidUnsafe(appid, info.si_pid);
    prdbase->stateReporter.nOfProcesses = 1;

    ASSERT_EQ(StdReturnType::OK, prdbase->iexecinfo->getPid(appid, info.si_pid));

    ON_CALL(m_stat, GetAppInfo(::testing::_, ::testing::_))
            .WillByDefault(DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::OK)));

    prdbase->handleTermination(info, appid);

    // TODO: Making sure we've hit the call to set unrecoverable state with expected param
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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);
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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(2);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(2);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(2);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);

    prdbase->routine();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case:routine fails due to be cancelled**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, routine_Cancelled)
{
    prdbase->iprocess = &m_iprocess;
    prdbase->cancelTerminationTracking.store(true);

    EXPECT_CALL(m_error, report(::testing::_)).Times(0);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(0);

    FailKillIn(1);
    errno = ESRCH;
    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal succeeds**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_Success)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    bool isReporting = false;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    SuccessKillIn(1);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(0);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(0);

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal succeeds when DirectReportState succeeds**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_DirectReportStateSucceeds)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 15; // 15 = SIGTERM
    bool isReporting = false;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    EXPECT_OK(prdbase->stateReporter.Start(&m_iprocess));

    EXPECT_CALL(m_iprocess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(2));

    ASSERT_OK(prdbase->stateReporter.Cancel());
    EXPECT_OK(prdbase->stateReporter.Join());

    SuccessKillIn(1);

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: sendSignal succeeds when DirectReportState fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, sendSignal_DirectReportStateFails)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 15; // 15 = SIGTERM
    bool isReporting = false;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    EXPECT_OK(prdbase->stateReporter.Start(&m_iprocess));

    // Make the CondVar in the RingBuffer fail.
    FailCondSignalIn(1);
    EXPECT_CALL(m_iprocess, GetApplicationState(::testing::_)).Times(1).WillOnce(::testing::Return(1));

    ASSERT_OK(prdbase->stateReporter.Cancel());
    EXPECT_OK(prdbase->stateReporter.Join());

    SuccessKillIn(1);

    StdReturnType rv = prdbase->sendSignal(appId, signo, isReporting);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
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
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_EQ(prdbase->get_parameters(spawn_parameters, staticAttr, listEnvAndArg), StdReturnType::GENERAL_ERROR);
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
    staticAttr.argvCount = 0;
    staticAttr.envCount = 0;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    EXPECT_EQ(prdbase->get_parameters(spawn_parameters, staticAttr, listEnvAndArg), StdReturnType::OK);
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

    utils::vector<const char*, utils::MAX_ARGUMENTS> OptInternal;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    static_cast<void>(OptInternal.try_push_back(const_cast<char*>("dummy")));

    staticAttr.argvCount = 1;
    staticAttr.execArgv = OptInternal.data();
    staticAttr.envCount = 1;
    staticAttr.execArgv = OptInternal.data();

    EXPECT_EQ(prdbase->fill_spawn_param(spawn_parameters, staticAttr, listEnvAndArg), StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test for successful call to start. initResourceGroupOsService and initAllResourceGroups are overridden to avoid errors.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_successOverride)
{
    StdReturnType rv = prdbaseOverride->start(&m_iprocess, nullptr);
    ASSERT_EQ(rv, StdReturnType::OK);

    prdbaseOverride->cancel();
    prdbaseOverride->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure due to thterm thread already running. initResourceGroupOsService and initAllResourceGroups are overridden
/// to avoid errors.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_thtermCreateFailsOverride)
{
    prdbaseOverride->thterm.threadRunning = true;

    StdReturnType rv = prdbaseOverride->start(&m_iprocess, nullptr);

    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    prdbaseOverride->thterm.threadRunning = false;
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for failure due to stateReporter already being started. initResourceGroupOsService and initAllResourceGroups are
/// overridden to avoid errors.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, start_stateReporterStartFailsOverride)
{
    prdbaseOverride->thterm.threadRunning = false;
    prdbaseOverride->stateReporter.isStarted = true;

    StdReturnType rv = prdbaseOverride->start(&m_iprocess, nullptr);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    prdbaseOverride->stateReporter.isStarted = false;
    prdbaseOverride->cancel();
    prdbaseOverride->join();
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check directSendSignal success**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, directSendSignal_Success)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    SuccessKillIn(1);

    StdReturnType rv = prdbase->directSendSignal(pid, signo);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page ProcessDriverBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check directSendSignal fail**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverBase_UT, directSendSignal_Fail)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    Integer signo = 0;
    pid_t pid = 0;

    prdbase->iexecinfo->setPidUnsafe(appId, pid);

    FailKillIn(1);

    StdReturnType rv = prdbase->directSendSignal(pid, signo);
    ASSERT_NE(rv, StdReturnType::OK);
}

} // namespace testing
} // namespace exm
