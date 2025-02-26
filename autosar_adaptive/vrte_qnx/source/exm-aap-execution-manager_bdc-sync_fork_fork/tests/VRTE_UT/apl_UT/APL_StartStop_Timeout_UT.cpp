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
/// @file      APL_StartStopApp_Timeout_UT.cpp
/// @brief     APL Test Cases
/// @author    Arnaud Riess
//====================================================================================

#include "../../common/gmock_extra_action.hpp"
#include "gtest/gtest.h"

#include "apl/ApplicationLauncher.hpp"       // component under test
#include "apl/ApplicationLauncherConfig.hpp" // component under test
#include "utils/TimeoutServer.hpp"           // component under test

#include "TestSettings.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IAppInstanceLauncherNotificator.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IExecutor.hpp"

#include <pthread.h>

namespace exm
{
namespace testing
{

/// @brief Fixture for Application Launcher testing, with timeout monitoring

/// @page APL_StartStop_Timeout_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_StartStop_Timeout_UT
///      :id: TS_UT_APL_StartStop_Timeout
///      :status: accepted
///      :tests: SC_EXM_APW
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
///         This unit test case is to verify process request.
///
///      **Test Design**
///
///         Google test with mocked interfaces for APL_StartStop_Timeout_UT class.
///          More detail about what is being tested and why...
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
///      .. doxygenpage:: APL_StartStop_Timeout_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    APL_StartStop_Timeout_UT
class APL_StartStop_Timeout_UT : public ::testing::Test
{
public:
    static constexpr uint32_t TIMEOUT_POLL = 100;

    /*! \brief APL Test Constructor
     *
     */
    APL_StartStop_Timeout_UT()
            : executor(),
              criticalError(),
              appError(),
              appInstancePropertiesAccessor(),
              timeoutServer(TIMEOUT_POLL),
              apl(appInstancePropertiesAccessor, executor, criticalError, appError, timeoutServer, sesReporter)
    {
    }

    /*! \brief APL Set State Test Destructor
     *
     */
    virtual ~APL_StartStop_Timeout_UT()
    {
        // intentionally left blank
    }

    virtual void SetUp()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = timeoutServer.Start();
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    virtual void TearDown()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = timeoutServer.cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeoutServer.Join();
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    /*! \brief Setup REP mock to expect no critical error reporting
     *
     *  \return void
     */
    void ExpectNoCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_)).Times(0);
    }

    /*! \brief Setup REP mock to expect no application error reporting
     *
     *  \return void
     */
    void ExpectNoApplicationErrorReporting()
    {
        EXPECT_CALL(appError, report(::testing::_, ::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup Notificator mock to expect no application start/stop notification
     *
     *  \return void
     */
    void ExpectNoApplicationNotification()
    {
        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);
        EXPECT_CALL(appInstanceNotificator2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup EXE mock to expect no spawn of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoSpawnOfAppInstId()
    {
        EXPECT_CALL(executor, spawn(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup EXE mock to expect no termination of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoTermOfAppInstId()
    {
        EXPECT_CALL(executor, terminate(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup EXE mock to expect no kill of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoKillOfAppInstId()
    {
        EXPECT_CALL(executor, terminateForced(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup IExecutor mock to expect no call to it at all
     *
     *  \return void
     */
    void ExpectNoCallToIExecutor()
    {
        ExpectNoSpawnOfAppInstId();
        ExpectNoTermOfAppInstId();
        ExpectNoKillOfAppInstId();
    }

    /*! \brief Setup MFE mock to expect no call to it at all
     *
     *  \return void
     */
    void ExpectNoCallToMFE()
    {
        EXPECT_CALL(appInstancePropertiesAccessor, GetAppDependencies(::testing::_, ::testing::_)).Times(0);
        EXPECT_CALL(appInstancePropertiesAccessor, GetAppResolvers(::testing::_, ::testing::_)).Times(0);
        // EXPECT_CALL(appInstancePropertiesAccessor, GetAppInfo(::testing::_, ::testing::_)).Times(0);TODO: create functions for expect
        // once or twice and adapt UTs
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&executor);
        ::testing::Mock::VerifyAndClearExpectations(&appError);
        ::testing::Mock::VerifyAndClearExpectations(&criticalError);
        ::testing::Mock::VerifyAndClearExpectations(&appInstancePropertiesAccessor);
        ::testing::Mock::VerifyAndClearExpectations(&appInstanceNotificator);
        ::testing::Mock::VerifyAndClearExpectations(&appInstanceNotificator2);
    }

    void ConfigureAppInfo(exm::AppInstId app_id, utils::ApplicationInfo& appInfo)
    {
        ON_CALL(appInstancePropertiesAccessor, GetAppInfo(app_id, ::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::OK)));

        ON_CALL(appInstancePropertiesAccessor, GetAppDependencies(app_id, ::testing::_))
                .WillByDefault(::testing::Return(StdReturnType::OK));
    }

    const uint32_t START_TIMEOUT = 123456;
    const uint32_t STOP_TIMEOUT = 654321;
    void StartAppNoDependency(const exm::AppInstId app_id, Mock_IAppInstanceLauncherNotificator& notificator)
    {
        StdReturnType rv = StdReturnType::OK;

        // #### Step 0: Start request
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();

            utils::ApplicationInfo ApplicationInfoA;
            ApplicationInfoA.isOneShot = false;
            ApplicationInfoA.isReporting = true;
            ApplicationInfoA.start_timeout = START_TIMEOUT;
            ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

            ConfigureAppInfo(app_id, ApplicationInfoA);
            ON_CALL(executor, spawn(::testing::Eq(app_id), ::testing::_)).WillByDefault(::testing::Return(StdReturnType::OK));

            EXPECT_CALL(executor, spawn(::testing::Eq(app_id), ::testing::Eq(true))).Times(1);

            rv = apl.StartAppInst(app_id, &notificator);
            ASSERT_EQ(rv, StdReturnType::OK);

            VerifyAndClearAllExpectations();
        }
        // #### Step 1: Report Running
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            EXPECT_CALL(
                    notificator,
                    AppInstStatusChanged(
                            ::testing::Eq(app_id),
                            ::testing::Eq(AppInstStatus::RUNNING),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);

            apl.running(app_id);

            VerifyAndClearAllExpectations();
        }
    }
    void StopAppNoDependency(const exm::AppInstId app_id, Mock_IAppInstanceLauncherNotificator& notificator)
    {
        StdReturnType rv = StdReturnType::OK;

        // #### Step 2: Stop Request
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();
            ExpectNoCallToMFE();
            EXPECT_CALL(executor, terminate(::testing::Eq(app_id), ::testing::_)).Times(1);

            rv = apl.StopAppInst(app_id, &notificator);
            ASSERT_EQ(rv, StdReturnType::OK);

            VerifyAndClearAllExpectations();
        }
        // #### Step 3: Report Terminating
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            apl.terminating(app_id);

            VerifyAndClearAllExpectations();
        }
        // #### Step 4: Report Terminated
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            EXPECT_CALL(
                    notificator,
                    AppInstStatusChanged(
                            ::testing::Eq(app_id),
                            ::testing::Eq(AppInstStatus::TERMINATED),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);

            apl.terminated(app_id, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

            VerifyAndClearAllExpectations();
        }
    }
    void StartAppNoDependency_OneShot(const exm::AppInstId app_id, Mock_IAppInstanceLauncherNotificator& notificator)
    {
        StdReturnType rv = StdReturnType::OK;

        // #### Step 0: Start request
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();

            utils::ApplicationInfo ApplicationInfoA;
            ApplicationInfoA.isOneShot = true;
            ApplicationInfoA.isReporting = true;
            ApplicationInfoA.start_timeout = START_TIMEOUT;
            ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

            ConfigureAppInfo(app_id, ApplicationInfoA);

            EXPECT_CALL(executor, spawn(::testing::Eq(app_id), ::testing::Eq(true)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));

            rv = apl.StartAppInst(app_id, &notificator);
            ASSERT_EQ(rv, StdReturnType::OK);

            VerifyAndClearAllExpectations();
        }

        // #### Step 1: Report Running
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            EXPECT_CALL(
                    notificator,
                    AppInstStatusChanged(
                            ::testing::Eq(app_id),
                            ::testing::Eq(AppInstStatus::RUNNING),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);

            apl.running(app_id);

            VerifyAndClearAllExpectations();
        }

        // #### Step 3: Report Terminated
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            apl.terminated(app_id, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

            VerifyAndClearAllExpectations();
        }
    }
    void StartAppNoDependency_OneShotNotReporting(const exm::AppInstId app_id, Mock_IAppInstanceLauncherNotificator& notificator)
    {
        StdReturnType rv = StdReturnType::OK;

        // #### Step 0: Start request
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();

            utils::ApplicationInfo ApplicationInfoA;
            ApplicationInfoA.isOneShot = true;
            ApplicationInfoA.isReporting = false;
            ApplicationInfoA.start_timeout = START_TIMEOUT;
            ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

            ConfigureAppInfo(app_id, ApplicationInfoA);

            EXPECT_CALL(executor, spawn(::testing::Eq(app_id), ::testing::Eq(false)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));

            EXPECT_CALL(
                    notificator,
                    AppInstStatusChanged(
                            ::testing::Eq(app_id),
                            ::testing::Eq(AppInstStatus::RUNNING),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);

            rv = apl.StartAppInst(app_id, &notificator);
            ASSERT_EQ(rv, StdReturnType::OK);

            apl.running(app_id);

            VerifyAndClearAllExpectations();
        }

        // #### Step 4: Report Terminated
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            apl.terminated(app_id, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

            VerifyAndClearAllExpectations();
        }
    }

    /*! \brief EXE Interface Mock */
    ::testing::NiceMock<Mock_IExecutor> executor;

    /*! \brief REP Interface Mock */
    ::testing::NiceMock<Mock_ICriticalError> criticalError;

    /*! \brief REP Interface Mock */
    ::testing::NiceMock<Mock_IApplicationError> appError;

    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> appInstancePropertiesAccessor;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceLauncherNotificator appInstanceNotificator;
    Mock_IAppInstanceLauncherNotificator appInstanceNotificator2;

    /*! \brief TimeoutServer in use */
    utils::TimeoutServer<EXMD_MAXTIMEOUTS> timeoutServer; // template parameter MAX_TIMEOUTS value

    /*! \brief SesReporter object */
    ses::SesReporter sesReporter;

    /*! \brief Component Under Test */
    apl::ApplicationLauncher apl;

private:
};

const exm::AppInstId NotConfiguredApp = static_cast<exm::AppInstId>(12345678);
const exm::AppInstId ConfiguredAppA = static_cast<exm::AppInstId>(50);
constexpr int MAX_APP_INSTANCE = apl::MAX_SUPPORTED_APP;

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TimeoutNotification with nullptr**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, TimeOutNotificationInvalidParameters)
{

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)).Times(1);

    apl.TimeoutNotification(nullptr);
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request stop of an application that is actually already IDLE**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopIdleApp)
{
    // #### Step 0: Stop request of an app that wasn't started at all
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK); // It is ok to stop an app that is already stopped.

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Start and Stop
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
        StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop request of an app that was already started at least once
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK); // It is ok to stop an app that is already stopped.

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Stop request of an app that was already started at least once, but with a different notificator
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator2,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);
        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator2);
        ASSERT_EQ(rv, StdReturnType::OK); // It is ok to stop an app that is already stopped.

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application that is actually already RUNNING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartWhileRunningApp)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0, 1: Make app running
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Start request again
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);
        EXPECT_CALL(appInstanceNotificator2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
    // #### Step 3: Start request again, but with a different notificator
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator2,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);
        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator2);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with no dependency**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartStopAppNoDependency)
{
    // test multiple start/stop cycles for the same application
    // perform the test several time with several notificators

    StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);

    StartAppNoDependency(ConfiguredAppA, appInstanceNotificator2);
    StopAppNoDependency(ConfiguredAppA, appInstanceNotificator2);

    StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    StopAppNoDependency(ConfiguredAppA, appInstanceNotificator2);
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of N different application with no dependency (sequential)**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartStopAppNoDependency_Max_Sequential)
{
    for (int i = 0; i < MAX_APP_INSTANCE; i++)
    {
        AppInstId app_id = static_cast<AppInstId>(1000 + i);

        StartAppNoDependency(app_id, appInstanceNotificator);
        StopAppNoDependency(app_id, appInstanceNotificator);
    }

    // the last one shall fail ...
    {
        StdReturnType rv = StdReturnType::OK;
        AppInstId app_id_last = static_cast<AppInstId>(1000 + MAX_APP_INSTANCE);

        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(3);

        rv = apl.StartAppInst(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);

        rv = apl.StartCheckingForUnexpectedTermination(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);

        rv = apl.StopAppInst(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of N different application with no dependency (sequential)**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartStopAppNoDependency_Max_Mixed)
{
    for (int i = 0; i < MAX_APP_INSTANCE; i++)
    {
        AppInstId app_id = static_cast<AppInstId>(1000 + i);

        StartAppNoDependency(app_id, appInstanceNotificator);
    }

    for (int i = 0; i < MAX_APP_INSTANCE; i++)
    {
        AppInstId app_id = static_cast<AppInstId>(1000 + i);

        StopAppNoDependency(app_id, appInstanceNotificator);
    }

    // the last one shall fail ...
    {
        StdReturnType rv = StdReturnType::OK;
        AppInstId app_id_last = static_cast<AppInstId>(1000 + MAX_APP_INSTANCE);

        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(2);

        rv = apl.StartAppInst(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);

        rv = apl.StopAppInst(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with no dependency, spawn fails**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartAppNoDependencySpawnFails)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: spawn fails
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::ERROR),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: check if we can heal from the previous error
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
        StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with no dependency**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartAppNoDependencyNoReporting)
{
    // repeat twice, to ensure the app is in the correct state when it is finished (i.e. startable again)
    for (int i = 0; i < 2; i++)
    {
        // #### Step 0: Start Request
        {
            StdReturnType rv = StdReturnType::OK;

            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();

            utils::ApplicationInfo ApplicationInfoA;
            ApplicationInfoA.isOneShot = false;
            ApplicationInfoA.isReporting = false;
            ApplicationInfoA.start_timeout = START_TIMEOUT;
            ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

            ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

            EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(false)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));

            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(ConfiguredAppA),
                            ::testing::Eq(AppInstStatus::RUNNING),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);

            rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
            ASSERT_EQ(rv, StdReturnType::OK);

            apl.running(ConfiguredAppA);

            VerifyAndClearAllExpectations();
        }

        // #### Step 1: Stop Request
        {
            StdReturnType rv = StdReturnType::OK;

            // #### Step 2: Stop Request

            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();
            ExpectNoCallToMFE();

            EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

            rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
            ASSERT_EQ(rv, StdReturnType::OK);

            VerifyAndClearAllExpectations();
        }

        // #### Step 2: Report Terminated
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoCallToIExecutor();
            ExpectNoCallToMFE();

            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(ConfiguredAppA),
                            ::testing::Eq(AppInstStatus::TERMINATED),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);

            apl.terminating(ConfiguredAppA);
            apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

            VerifyAndClearAllExpectations();
        }
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start during the INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartWhileInitializing)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Now that we are in the INITIALIZING state, initiate a new start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator2);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Report Running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator2,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request stop during the TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopWhileTerminating)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0, 1: Make app running
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Now we are terminating: Re-request stop
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(appInstanceNotificator2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator2);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator2,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request stop during the INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopWhileInitializing)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Now we are in INITIALIZING, Request a stop
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(appInstanceNotificator2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_)).Times(0);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator2);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Now we report terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator2,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report RUNNING during IDLE, RUNNING, TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, ReportRunningBadCase)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step -1: start/stop the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
        StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 0: Report RUNNING during IDLE state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Make app running
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Report RUNNING during RUNNING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 5: Report RUNNING during TERMINATING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 6: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report TERMINATING during IDLE,INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, ReportTerminatingBadCase1)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step -1: start/stop the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
        StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 0: Report TERMINATING during IDLE state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Report TERMINATING during INITIALIZING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report TERMINATING during IDLE,INITIALIZING,TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, ReportTerminatingBadCase2)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Terminating during running (good case)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 0: Report TERMINATING during TERMINATING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stop twice during RUNNING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopTwiceWhileRunning)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2.1: Stop Request - second time
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stop twice during INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopTwiceWhileInitializing)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Now we are INITIALIZING, Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2.1: Stop Request - second time
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start during TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StartWhileTerminating)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: start the app
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: re-start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 5: Report Terminated - we expect the application to restart
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start during RUNNING, after a stop request - restart**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopStartWhileRunning)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: re-start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 5: Report Terminated - we expect the application to restart
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    // #### Step 6: Report Running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start one shot app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, OneShot)
{
    // #### Step 1: start the one shot app, it will stop automatically
    {
        StartAppNoDependency_OneShot(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start one shot app, not reporting**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, OneShotNotReporting)
{
    // #### Step 1: start the one shot app, it will stop automatically
    {
        StartAppNoDependency_OneShotNotReporting(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report RUNNING, while INITIALIZING, after Stop**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, ReportRunningAfterStop)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Now we are INITIALIZING, Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3.1: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report RUNNING, while INITIALIZING, after Restart**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, ReportRunningAfterRestart)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Now we are INITIALIZING, Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2.1: ... but we decide to restart
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        ON_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true))).WillByDefault(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3.1: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Report Terminated - we expect the application to restart
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    // #### Step 5: Report Running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate during RUNNING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, TerminateWhileRunning)
{
    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Report TERMINATED during RUNNING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: start the app again
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Crash during RUNNING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, CrashWhileRunning)
{
    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Report TERMINATED during RUNNING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Ne(nullptr)))
                .Times(1);

        siginfo_t siginfo;
        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_FAILURE, &siginfo);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: start the app again
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Crash during INITALIZING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, CrashWhileInitializing)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = START_TIMEOUT;
        ApplicationInfoA.stop_timeout = STOP_TIMEOUT;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        ON_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::_)).WillByDefault(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true))).Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Report TERMINATED (crash) during INITALIZING state
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Ne(nullptr)))
                .Times(1);
        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::ERROR),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_FAILURE)))
                .Times(1);

        siginfo_t siginfo;
        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_FAILURE, &siginfo);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: start the app again
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stop a restart request**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, StopRestartRequest)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: re-start request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: re-stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 5: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 6: Report Terminated - we expect the application NOT to restart
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report Terminating without a stop request, and then stop**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Timeout_UT, ReportTerminateWithoutStopRequest)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Report Terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(ConfiguredAppA),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Stop Request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Report Terminated - we expect the application NOT to restart
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

// END

} // namespace testing
} // namespace exm
