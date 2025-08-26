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
/// @file      APW_Requests_UT.cpp
/// @brief     Unit tests for the ApplicationWorker class
/// @author    Arnaud Riess
//====================================================================================

#include "gtest/gtest.h"
#include "gmock_extra_action.hpp"
#include "ExpectationsWrapper.hpp"
#include "TestMacros.hpp"

#include "apw/ApplicationWorker.hpp"       // component under test
#include "apw/ApplicationWorkerConfig.hpp" // component under test

#include "function_replacement/Stdio.hpp"

// mocks
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IAppInstanceLauncher.hpp"
#include "mocks/Mock_IAppInstanceWorkerNotificator.hpp"

#include <pthread.h>

namespace exm
{
namespace testing
{
using ::testing::DoAll;

/// @class    APW_Requests_UT
/// @brief Fixture for Application Worker testing
///
/// @page APW_Requests_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APW_Requests_UT
///      :id: TS_UT_APW_Requests
///      :status: accepted
///      :tests: SC_EXM_APW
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
///         This unit test case is to verify process request.
///
///      **Test Design**
///
///         Google test with mocked interfaces for APW_Requests_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | appInstId           | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `BoundaryAppIDMIN`_                                |
///         |                     |              |                                  | | -1: `FailNotifyOnRequestWithInvalidAppInstId`_                |
///         |                     |              |                                  | | INT16_MAX: `BoundaryAppIDMAX`_                                |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | appInstStatus       | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `BoundaryAppStatusMIN`_                            |
///         |                     |              |                                  | | 0: `FailNotifyOnRequestWithInvalidAppInstId`_                 |
///         |                     |              |                                  | | INT16_MAX: `BoundaryAppStatusMAX`_                            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: APW_Requests_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class APW_Requests_UT : public ::testing::Test
{
public:
    /*! \brief APW Test Constructor
     *
     */
    APW_Requests_UT() : criticalError(), apl(), appworker(apl, criticalError) {}

    /*! \brief APW Set State Test Destructor
     *
     */
    virtual ~APW_Requests_UT()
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
        StdReturnType rv = StdReturnType::OK;
        int ret = pipe(fd);
        ASSERT_EQ(ret, 0);

        local_pipe.read_fd = fd[0];
        local_pipe.write_fd = fd[1];

        rv = appworker.Start(local_pipe);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = appworker.Cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = appworker.Join();
        ASSERT_EQ(rv, StdReturnType::OK);

        close(fd[0]);
        close(fd[1]);
    }

    /*! \brief Setup REP mock to expect no critical error reporting
     *
     *  \return void
     */
    void ExpectNoCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_)).Times(0);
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

    void StartRequest(AppInstId app_id, IAppInstanceLauncherNotificator** apl_notificator)
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoWorkerNotification();
        ExpectNoCriticalErrorReporting();

        EXPECT_CALL(apl, StartAppInst(app_id, ::testing::Ne(nullptr)))
                .Times(1)
                .WillRepeatedly(::testing::DoAll(
                        ::testing::SaveArg<1>(apl_notificator),
                        ::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall),
                        ::testing::Return(StdReturnType::OK)));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = appworker.StartAppInst(app_id, &appInsWorkerNotif1);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }

    void StopRequest(AppInstId app_id, IAppInstanceLauncherNotificator** apl_notificator)
    {
        StdReturnType rv = StdReturnType::OK;
        ExpectNoWorkerNotification();
        ExpectNoCriticalErrorReporting();

        EXPECT_CALL(apl, StopAppInst(app_id, ::testing::Ne(nullptr)))
                .Times(1)
                .WillRepeatedly(::testing::DoAll(
                        ::testing::SaveArg<1>(apl_notificator),
                        ::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall),
                        ::testing::Return(StdReturnType::OK)));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = appworker.StopAppInst(app_id, &appInsWorkerNotif1);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }

    void NotifyRequest(AppInstId app_id, AppInstStatus status, IAppInstanceLauncherNotificator* apl_notificator)
    {
        ExpectNoCallToApl();
        ExpectNoCriticalErrorReporting();

        EXPECT_CALL(
                appInsWorkerNotif1,
                AppInstStatusChanged(app_id, ::testing::Eq(status), ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));

        expectationWaiter.IncrementExpectationsBy(1);

        apl_notificator->AppInstStatusChanged(app_id, status, apl::IProcess::AppTermState::TERM_SUCCESS);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }

    ExpectationsWrapper expectationWaiter;

    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceWorkerNotificator appInsWorkerNotif1;
    Mock_IAppInstanceWorkerNotificator appInsWorkerNotif2;

    /*! \brief Application Launcher Mock */
    Mock_IAppInstanceLauncher apl;

    /*! \brief Component Under Test */
    apw::ApplicationWorker appworker;

    utils::Pipe local_pipe;
    int fd[2];

private:
};

const exm::AppInstId AppIdA = static_cast<exm::AppInstId>(50);
const exm::AppInstId AppIdB = static_cast<exm::AppInstId>(1050);

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing. It is expected no error are thrown**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, DoNothing)
{
    // do nothing
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call request with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, RequestInvalidParam)
{
    StdReturnType rv = StdReturnType::OK;

    {
        ExpectNoCallToApl();
        ExpectNoWorkerNotification();
        ExpectNoCriticalErrorReporting();

        rv = appworker.StartAppInst(AppInstId::FIRST_VALID_ID, nullptr);
        ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);

        rv = appworker.StartAppInst(AppInstId::INVALID, &appInsWorkerNotif1);
        ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);

        rv = appworker.StopAppInst(AppInstId::FIRST_VALID_ID, nullptr);
        ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);

        rv = appworker.StopAppInst(AppInstId::INVALID, &appInsWorkerNotif1);
        ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic start test**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStart)
{
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS + 10;

    for (uint32_t i = 0; i < MAX; i++)
    {
        IAppInstanceLauncherNotificator* apl_notificator = nullptr;

        StartRequest(AppIdA, &apl_notificator);
        NotifyRequest(AppIdA, AppInstStatus::RUNNING, apl_notificator);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic start test failed**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStartFailed)
{
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS + 10;

    for (uint32_t i = 0; i < MAX; i++)
    {
        IAppInstanceLauncherNotificator* apl_notificator = nullptr;

        StartRequest(AppIdA, &apl_notificator);
        NotifyRequest(AppIdA, AppInstStatus::ERROR, apl_notificator);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic start test, wrong appId returned**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStartWrongAppIdNotified)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StartRequest(AppIdA, &apl_notificator);

    {
        ASSERT_NE(AppIdA, AppIdB);

        ExpectNoCallToApl();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = apl_notificator->AppInstStatusChanged(AppIdB, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic start test, wrong state returned**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStartWrongStateNotified)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StartRequest(AppIdA, &apl_notificator);

    {
        ExpectNoCallToApl();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = apl_notificator->AppInstStatusChanged(AppIdA, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic stop test, wrong appId returned**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStopWrongAppIdNotified)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StopRequest(AppIdA, &apl_notificator);

    {
        ASSERT_NE(AppIdA, AppIdB);

        ExpectNoCallToApl();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = apl_notificator->AppInstStatusChanged(AppIdB, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic stop test, wrong state returned**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStopWrongStateNotified)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StopRequest(AppIdA, &apl_notificator);

    {
        ExpectNoCallToApl();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = apl_notificator->AppInstStatusChanged(AppIdA, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check the boundary for start request**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, StartBoundary)
{
    StdReturnType rv = StdReturnType::OK;
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS;
    IAppInstanceLauncherNotificator* apl_notificator[apw::MAX_APP_WORKER_REQUESTS] = {nullptr};
    AppInstId app_id_array[apw::MAX_APP_WORKER_REQUESTS] = {AppInstId::INVALID};

    for (uint32_t i = 0; i < MAX; i++)
    {
        const AppInstId app_id = static_cast<exm::AppInstId>(123 + i);
        app_id_array[i] = app_id;

        StartRequest(app_id, &apl_notificator[i]);
    }

    {
        ExpectNoWorkerNotification();
        ExpectNoCriticalErrorReporting();
        ExpectNoCallToApl();

        const AppInstId app_id = static_cast<exm::AppInstId>(1235);

        rv = appworker.StartAppInst(app_id, &appInsWorkerNotif2);
        ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);

        VerifyAndClearAllExpectations();
    }

    for (uint32_t i = 0; i < MAX; i++)
    {
        NotifyRequest(app_id_array[i], AppInstStatus::RUNNING, apl_notificator[i]);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check the boundary for checking for unexpected termination request**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, StartCheckingForUnexpectedTermBoundary)
{
    StdReturnType rv = StdReturnType::OK;
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS;
    IAppInstanceLauncherNotificator* apl_notificator[apw::MAX_APP_WORKER_REQUESTS] = {nullptr};
    AppInstId app_id_array[apw::MAX_APP_WORKER_REQUESTS] = {AppInstId::INVALID};

    for (uint32_t i = 0; i < MAX; i++)
    {
        const AppInstId app_id = static_cast<exm::AppInstId>(123 + i);
        app_id_array[i] = app_id;

        StartRequest(app_id, &apl_notificator[i]);
    }

    {
        ExpectNoWorkerNotification();
        ExpectNoCriticalErrorReporting();
        ExpectNoCallToApl();

        const AppInstId app_id = static_cast<exm::AppInstId>(1235);

        rv = appworker.StartCheckingForUnexpectedTermination(app_id, &appInsWorkerNotif2);
        ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);

        VerifyAndClearAllExpectations();
    }

    for (uint32_t i = 0; i < MAX; i++)
    {
        NotifyRequest(app_id_array[i], AppInstStatus::ERROR, apl_notificator[i]);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic stop test**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStop)
{
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS + 10;

    for (uint32_t i = 0; i < MAX; i++)
    {
        IAppInstanceLauncherNotificator* apl_notificator = nullptr;

        StopRequest(AppIdA, &apl_notificator);
        NotifyRequest(AppIdA, AppInstStatus::TERMINATED, apl_notificator);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic stop test failed**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BasicStopFailed)
{
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS + 10;

    for (uint32_t i = 0; i < MAX; i++)
    {
        IAppInstanceLauncherNotificator* apl_notificator = nullptr;

        StopRequest(AppIdA, &apl_notificator);
        NotifyRequest(AppIdA, AppInstStatus::ERROR, apl_notificator);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check the boundary for stop request**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, StopBoundary)
{
    StdReturnType rv = StdReturnType::OK;
    const uint32_t MAX = apw::MAX_APP_WORKER_REQUESTS;
    IAppInstanceLauncherNotificator* apl_notificator[apw::MAX_APP_WORKER_REQUESTS] = {nullptr};
    AppInstId app_id_array[apw::MAX_APP_WORKER_REQUESTS] = {AppInstId::INVALID};

    for (uint32_t i = 0; i < MAX; i++)
    {
        const AppInstId app_id = static_cast<exm::AppInstId>(321 + i);
        app_id_array[i] = app_id;

        StopRequest(app_id, &apl_notificator[i]);
    }

    {
        ExpectNoWorkerNotification();
        ExpectNoCriticalErrorReporting();
        ExpectNoCallToApl();

        const AppInstId app_id = static_cast<exm::AppInstId>(1235);

        rv = appworker.StopAppInst(app_id, &appInsWorkerNotif2);
        ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);

        VerifyAndClearAllExpectations();
    }

    for (uint32_t i = 0; i < MAX; i++)
    {
        NotifyRequest(app_id_array[i], AppInstStatus::TERMINATED, apl_notificator[i]);
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report with broken channel (write)**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, ReportBrokenWriteChannel)
{
    StdReturnType rv = StdReturnType::OK;
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;

    {
        StartRequest(AppIdA, &apl_notificator);
    }

    {
        ExpectNoCallToApl();
        ExpectNoCriticalErrorReporting();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::_))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        int ret = close(local_pipe.write_fd);
        ASSERT_EQ(ret, 0);
        fd[1] = -1;

        rv = apl_notificator->AppInstStatusChanged(AppIdA, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_NE(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);
        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report with broken channel (read)**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, ReportBrokenReadChannel)
{
    ExpectNoCallToApl();
    ExpectNoWorkerNotification();

    EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
    expectationWaiter.IncrementExpectationsBy(1);

    int ret = close(local_pipe.read_fd);
    ASSERT_EQ(ret, 0);
    fd[0] = -1;

    expectationWaiter.StartWaiting(60000);
    VerifyAndClearAllExpectations();
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StartAppInst when apl fails**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, FailStartAppInstWhenAPLFails)
{
    EXPECT_CALL(apl, StartAppInst(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(appworker.StartAppInst(AppIdA, &appInsWorkerNotif1));
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StartCheckingForUnexpectedTermination when apl fails**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, FailStartCheckingForUnexpTermWhenAPLFails)
{
    EXPECT_CALL(apl, StartCheckingForUnexpectedTermination(::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(appworker.StartCheckingForUnexpectedTermination(AppIdA, &appInsWorkerNotif1));
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StopAppInst when apl fails**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, FailStopAppInstWhenAPLFails)
{
    EXPECT_CALL(apl, StopAppInst(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(appworker.StopAppInst(AppIdA, &appInsWorkerNotif1));
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Notify on request without handler**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, FailNotifyOnRequestWithoutHandler)
{
    EXPECT_CALL(apl, StartAppInst(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    apw::ApplicationWorkerRequest request;
    EXPECT_OK(request.Start(apl, AppInstId::FIRST_VALID_ID));
    EXPECT_ERR(request.Notify(AppInstId::FIRST_VALID_ID, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS));
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Notify on request with really invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, FailNotifyOnRequestWithReallyInvalidAppInstId)
{
    EXPECT_CALL(apl, StartAppInst(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(appInsWorkerNotif1, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

    apw::ApplicationWorkerRequest request;
    EXPECT_TRUE(request.ReserveIfPossible(&appInsWorkerNotif1));
    AppInstId const invalidId = app_inst_id::FromId(-4);
    EXPECT_OK(request.Start(apl, invalidId));
    EXPECT_ERR(request.Notify(invalidId, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS));
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Notify on request with invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, FailNotifyOnRequestWithInvalidAppInstId)
{
    EXPECT_CALL(apl, StartAppInst(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(appInsWorkerNotif1, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

    apw::ApplicationWorkerRequest request;
    EXPECT_TRUE(request.ReserveIfPossible(&appInsWorkerNotif1));
    AppInstId const invalidId = AppInstId::INVALID;
    EXPECT_OK(request.Start(apl, invalidId));
    EXPECT_ERR(request.Notify(invalidId, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS));
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the appInstId parameter of the AppInstStatusChanged method**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BoundaryAppIDMAX)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StartRequest(AppIdA, &apl_notificator);

    {
        ExpectNoCallToApl();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = apl_notificator->AppInstStatusChanged(static_cast<exm::AppInstId>(INT16_MAX), AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the appInstId parameter of the AppInstStatusChanged method**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BoundaryAppIDMIN)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StartRequest(AppIdA, &apl_notificator);

    {
        ExpectNoCallToApl();
        ExpectNoWorkerNotification();

        EXPECT_CALL(criticalError, report(::testing::Eq(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)))
                .Times(1)
                .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);

        rv = apl_notificator->AppInstStatusChanged(static_cast<exm::AppInstId>(INT16_MIN), AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the appInstStatus parameter of the AppInstStatusChanged method**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BoundaryAppStatusMAX)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StartRequest(AppIdA, &apl_notificator);

    {
        rv = apl_notificator->AppInstStatusChanged(AppIdA, static_cast<exm::AppInstStatus>(INT16_MAX), apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
}

/// @page APW_Requests_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the appInstStatus parameter of the AppInstStatusChanged method**
///
/// @endverbatim
/// @}
TEST_F(APW_Requests_UT, BoundaryAppStatusMIN)
{
    IAppInstanceLauncherNotificator* apl_notificator = nullptr;
    StdReturnType rv = StdReturnType::OK;

    StartRequest(AppIdA, &apl_notificator);

    {
        rv = apl_notificator->AppInstStatusChanged(AppIdA, static_cast<exm::AppInstStatus>(INT16_MIN), apl::IProcess::AppTermState::TERM_SUCCESS);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
}

} // namespace testing
} // namespace exm
