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
/// @file      APL_StartStop_UT.cpp
/// @brief     Unit tests for the ApplicationLauncher class
/// @author    Arnaud Riess
//====================================================================================

#include "APL_StartStop_UT.hpp"

namespace exm
{
namespace testing
{
using ::testing::DoAll;

/// @brief Fixture for Application Launcher testing

/// @page APL_StartStop_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_StartStop_UT
///      :id: TS_UT_APL_StartStop
///      :status: accepted
///      :tests: SC_EXM_APL
///      :tags:
///         no_test_equi_class,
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
///         More detail about what is being tested and why...
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test case: Request start, stop and checking unexpected termination of an application with wrong parameters**
///
///      .. doxygenpage:: APL_StartStop_Timeout_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartStopCheckingUnexpTermInvalidParameters)
{
    StdReturnType rv = StdReturnType::OK;

    ExpectNoCriticalErrorReporting();
    ExpectNoApplicationErrorReporting();
    ExpectNoApplicationNotification();
    ExpectNoCallToIExecutor();
    ExpectNoCallToMFE();

    rv = apl.StartAppInst(AppInstId::INVALID, &appInstanceNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    rv = apl.StartAppInst(AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_NE(rv, StdReturnType::OK);

    rv = apl.StopAppInst(AppInstId::INVALID, &appInstanceNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    rv = apl.StopAppInst(AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_NE(rv, StdReturnType::OK);

    rv = apl.StartCheckingForUnexpectedTermination(AppInstId::INVALID, &appInstanceNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    rv = apl.StartCheckingForUnexpectedTermination(AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with GetNew timeout server fail**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartInstanceInitiateStart_GetNew_Fail)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start request
    {
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        // FATAL ERROR from GetNew for Code Coverage
        ON_CALL(timeoutServer, GetNew(::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::FATAL_ERROR)));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with Accessor Failed**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, appInstancePropertiesAccessorFail)
{
    StdReturnType rv = StdReturnType::OK;
    // #### Step 0: Start app with invalid information
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        utils::ApplicationInfo appInfo;

        ON_CALL(appInstancePropertiesAccessor, GetAppInfo(ConfiguredAppA, ::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::GENERAL_ERROR)));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start during the INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartWhileInitializing_StartTimeoutFailed)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start request
    {
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;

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
        ExpectNoCallToIExecutor();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
        EXPECT_CALL(timeout, Cancel()).Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator2);
        ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request Stop  during IDLE - Timeoutserver fails**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopInstanceGetNewTimeoutServerFailed)
{
    StdReturnType rv = StdReturnType::OK;
    // #### Step 0: Stop request for Idle process
    {
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        // FATAL ERROR returned for GetNew for code coverage
        ON_CALL(timeoutServer, GetNew(::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::FATAL_ERROR)));

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate Failed**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, TerminateFailed)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start an application
    StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);

    // #### Step 1: Stop an application
    ON_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

    rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    apl.terminating(ConfiguredAppA);

    EXPECT_CALL(
            appInstanceNotificator,
            AppInstStatusChanged(
                    ::testing::Eq(ConfiguredAppA),
                    ::testing::Eq(AppInstStatus::TERMINATED),
                    ::testing::Eq(apl::IProcess::AppTermState::TERM_FAILURE)))
            .Times(1);

    apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_FAILURE, nullptr);

    VerifyAndClearAllExpectations();
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: start timeout fails during Starting the app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartAppTimeoutStartFailed)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start an application
    {
        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::ERROR),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StopAppInst StartTimeoutFailed**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopTimeoutFailed)
{
    StdReturnType rv = StdReturnType::OK;
    timeout_notif = nullptr;

    // #### Step 0: Start an application

    StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);

    // #### Step 1: Request to stop and timeout fails to start

    ExpectNoApplicationNotification();
    ExpectNoCallToMFE();

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(timeout, Cancel()).Times(0);

    rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: PRT reports invalid appId**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ProcessStateReportingForUnknownApp)
{
    ExpectNoApplicationErrorReporting();
    ExpectNoApplicationNotification();
    ExpectNoCallToIExecutor();
    ExpectNoCallToMFE();

    ON_CALL(appInstancePropertiesAccessor, GetAppDependencies(NotConfiguredApp, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
    ON_CALL(appInstancePropertiesAccessor, GetAppResolvers(NotConfiguredApp, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
    ON_CALL(appInstancePropertiesAccessor, GetAppInfo(NotConfiguredApp, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)).Times(6);

    // first we call the reporting interface with INVALID
    apl.running(AppInstId::INVALID);
    apl.terminating(AppInstId::INVALID);
    apl.terminated(AppInstId::INVALID, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

    // then we call the reporting interface with
    apl.running(NotConfiguredApp);
    apl.terminating(NotConfiguredApp);
    apl.terminated(NotConfiguredApp, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application that is not provided by MFE**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartStopNotConfiguredApp)
{
    StdReturnType rv = StdReturnType::OK;

    ExpectNoCriticalErrorReporting();
    ExpectNoApplicationErrorReporting();
    ExpectNoApplicationNotification();
    ExpectNoCallToIExecutor();

    ON_CALL(appInstancePropertiesAccessor, GetAppDependencies(NotConfiguredApp, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
    ON_CALL(appInstancePropertiesAccessor, GetAppResolvers(NotConfiguredApp, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
    ON_CALL(appInstancePropertiesAccessor, GetAppInfo(NotConfiguredApp, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

    rv = apl.StartAppInst(NotConfiguredApp, &appInstanceNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request stop of an application that is actually already IDLE**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopIdleApp)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application that is actually already RUNNING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartWhileRunningApp)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with no dependency**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartStopAppNoDependency)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of N different application with no dependency (sequential)**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartStopAppNoDependency_Max_Sequential)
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

        EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(2);

        rv = apl.StartAppInst(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);

        rv = apl.StopAppInst(app_id_last, &appInstanceNotificator);
        ASSERT_NE(rv, StdReturnType::OK);
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of N different application with no dependency (sequential)**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartStopAppNoDependency_Max_Mixed)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with no dependency, spawn fails**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartAppNoDependencySpawnFails)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an application with no dependency**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartAppNoDependencyNoReporting)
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

            ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

            EXPECT_CALL(timeout, Cancel()).Times(1);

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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start during the INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartWhileInitializing)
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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(1);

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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request stop during the TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopWhileTerminating)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request stop during the INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopWhileInitializing)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report RUNNING during IDLE, RUNNING, TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportRunningBadCase)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report TERMINATING during IDLE,INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportTerminatingBadCase1)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report TERMINATING during IDLE,INITIALIZING,TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportTerminatingBadCase2)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stop twice during RUNNING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopTwiceWhileRunning)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stop twice during INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopTwiceWhileInitializing)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start during TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartWhileTerminating)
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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start during RUNNING, after a stop request - restart**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopStartWhileRunning)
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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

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

        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start one shot app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, OneShot)
{
    // #### Step 1: start the one shot app, it will stop automatically
    {
        StartAppNoDependency_OneShot(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start one shot app, not reporting**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, OneShotNotReporting)
{
    // #### Step 1: start the one shot app, it will stop automatically
    {
        StartAppNoDependency_OneShotNotReporting(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report RUNNING, while INITIALIZING, after Stop**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportRunningAfterStop)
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report RUNNING, while INITIALIZING, after Restart**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportRunningAfterRestart)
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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Now we are INITIALIZING, request Stop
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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(1); // timeout of the previous start request is cancelled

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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        ON_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true))).WillByDefault(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(1);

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

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(1);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate during RUNNING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, TerminateWhileRunning)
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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: start the app again
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Crash during RUNNING. This situation occurs when a process is unexpected terminated. *
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, CrashWhileRunning)
{
    // #### Step 1: start the app, so that it is already loaded
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 2: Report TERMINATED (crash) during RUNNING state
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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Crash during INITALIZING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, CrashWhileInitializing)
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

        EXPECT_CALL(timeout, Start(::testing::Eq(START_TIMEOUT), ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stop a restart request**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StopRestartRequest)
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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report Terminating without a stop request, and then stop**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportTerminateWithoutStopRequest)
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

    // #### Step 3: Report Terminated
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

        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report Terminating without a stop request, and then stop**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StoppingTimeout)
{
    StdReturnType rv = StdReturnType::OK;
    timeout_notif = nullptr;
    void* app_inst = nullptr;

    // #### Step 0: Start an application
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 1: Request it to stop
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
                .Times(1)
                .WillRepeatedly(::testing::DoAll(
                        ::testing::SaveRefPointee<1>(&timeout_notif),
                        ::testing::SaveArg<2>(&app_inst),
                        ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(timeout, Cancel()).Times(0);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Report terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Timeout fires
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::EXIT_TIMEOUT), ::testing::Eq(ConfiguredAppA), ::testing::_))
                .Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(::testing::Eq(ConfiguredAppA), ::testing::_, ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(executor, terminateForced(::testing::Eq(ConfiguredAppA), ::testing::Eq(true))).Times(1);

        timeout_notif->TimeoutNotification(app_inst);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Process terminates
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

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.terminated(ConfiguredAppA, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: Check if the app can be healed
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
        StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Stopping timeout : terminateForced() fails, hence report critical error**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StoppingTimeout_terminateForcedFails)
{
    StdReturnType rv = StdReturnType::OK;
    timeout_notif = nullptr;
    void* app_inst = nullptr;

    // #### Step 0: Start an application
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 1: Request it to stop
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
                .Times(1)
                .WillRepeatedly(::testing::DoAll(
                        ::testing::SaveRefPointee<1>(&timeout_notif),
                        ::testing::SaveArg<2>(&app_inst),
                        ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(timeout, Cancel()).Times(0);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Report terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Timeout fires
    {
        ExpectNoCallToMFE();
        ExpectCriticalErrorReporting();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::EXIT_TIMEOUT), ::testing::Eq(ConfiguredAppA), ::testing::_))
                .Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(::testing::Eq(ConfiguredAppA), ::testing::_, ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(0);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        ON_CALL(executor, terminateForced(::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        timeout_notif->TimeoutNotification(app_inst);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report start timeout**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartingTimeout)
{
    StdReturnType rv = StdReturnType::OK;
    timeout_notif = nullptr;
    void* app_inst = nullptr;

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
        ApplicationInfoA.numberOfRestartAttempts = 0;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
                .Times(1)
                .WillRepeatedly(::testing::DoAll(
                        ::testing::SaveRefPointee<1>(&timeout_notif),
                        ::testing::SaveArg<2>(&app_inst),
                        ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(timeout, Cancel()).Times(0);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // #### Step 1: Report Timeout
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::ENTER_TIMEOUT), ::testing::Eq(ConfiguredAppA), ::testing::_))
                .Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::ERROR),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        timeout_notif->TimeoutNotification(app_inst);

        VerifyAndClearAllExpectations();
    }

    // #### Step 2: Report Running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 3: Stop the application
    {
        StopAppForcedNoDependency(ConfiguredAppA, appInstanceNotificator);
    }

    // #### Step 4: Check if the app can be healed
    {
        StartAppNoDependency(ConfiguredAppA, appInstanceNotificator);
        StopAppNoDependency(ConfiguredAppA, appInstanceNotificator);
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Report running of an non reporting app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportRunningNonReportingApp)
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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request Terminating for Non reporting app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, ReportTerminatingNonReportingApp)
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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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
    // #### Step 2: Stop Request
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
    // #### Step 3: report terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        apl.terminating(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }

    // #### Step 4: report terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(1);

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

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request restart of an non reporting application after termination**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, RestartNonReportingApp)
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

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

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

    // #### Step 2: Stop Request
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        EXPECT_CALL(executor, terminate(::testing::Eq(ConfiguredAppA), ::testing::_)).Times(1);

        rv = apl.StopAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
    // #### Step 3: Terminated
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();
        ExpectNoCallToMFE();

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(1);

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
    // #### Step 4: we decide to restart
    {
        StdReturnType rv = StdReturnType::OK;
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = false;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        ON_CALL(executor, spawn(::testing::Eq(ConfiguredAppA), ::testing::Eq(true))).WillByDefault(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(timeout, Cancel()).Times(0);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        apl.running(ConfiguredAppA);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request start of an non reporting application that is already RUNNING**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, StartWhileRunningNonReportingApp)
{
    StdReturnType rv = StdReturnType::OK;

    // #### Step 0: Start Request for non reporting app
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = false;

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
    // #### Step 2: Start request again
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoCallToIExecutor();

        utils::ApplicationInfo ApplicationInfoA;
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = false;

        ConfigureAppInfo(ConfiguredAppA, ApplicationInfoA);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(ConfiguredAppA),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(ConfiguredAppA, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case: TimeoutNotification with non initialized application**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_UT, TimeoutNotificationNonInitializedApp)
{
    apl::ApplicationInstance appInstance;

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    apl.TimeoutNotification(static_cast<void*>(&appInstance));

    VerifyAndClearAllExpectations();
}

/////////////////////////////////////////////////// TEST CASE OVERVIEW ////////////////////////////////////////////////////////////

// test multpile start/stop of different application sequentially                       StartStopAppNoDependency_Max_Sequential
// test multpile start/stop of different application parallely                          StartStopAppNoDependency_Max_Mixed
// test max number of application that can be started                                   StartStopAppNoDependency_Max_Sequential,
// StartStopAppNoDependency_Max_Mixed test kill() fails                                                                    PJIF-14421 test
// terminate() fails                                                               PJIF-14421 an app is requested to stop, but it reports
// running before reporting terminating     ReportRunningAfterStop an app is requested to restart, but it reports running before reporting
// terminating  ReportRunningAfterRestart multiple start/stop sequences for one application StartStopAppNoDependency Start/Stop timeout
// StartingTimeout, StoppingTimeout all kind of timeout issues                                                           PJIF-14421 one shot
// application                                                                 OneShot one shot application, not reporting
// OneShotNotReporting stop a restart request                                                               StopRestartRequest Accessor
// fails                                                                       PJIF-14421 Timeout fails PJIF-14421

// test dependencies
//   - cyclic start dependencies   (bad case)   APL_StartStop_UT_Dependencies.StartCircularDependency_AB,
//   APL_StartStop_UT_Dependencies.StartCircularDependency_ABC
//   - cyclic stop dependencies    (bad case)   PJIF-12525
//   - restart a Process that has dependencies  APL_StartStop_UT_Dependencies.AneedsB_RestartA

// test for app that will report
//   - stop while IDLE                                               (good case)  StopIdleApp
//   - stop while STARTING                                           (good case)  APL_StartStop_UT_Dependencies.StopWhileStarting
//   - stop while INITIALIZING                                       (good case)  StopWhileInitializing
//   - stop while RUNNING                                            (good case)  StartStopAppNoDependency
//   - stop while TERMINATING                                        (good case)  StopWhileTerminating
//   - stop while TERMINATING - app returned TERMINATING on its own  (good case)  ReportTerminateWithoutStopRequest
//   - stop twice while INITALIZING - app didn't report TERMINATING  (good case)  StopTwiceWhileInitializing
//   - stop twice while RUNNING - app didn't report TERMINATING      (good case)  StopTwiceWhileRunning
//   - start while IDLE                                              (good case)  StartStopAppNoDependency
//   - start while STARTING                                          (good case)  APL_StartStop_UT_Dependencies.StartWhileStarting
//   - start while INITIALIZING                                      (good case)  StartWhileInitializing
//   - start while RUNNING                                           (good case)  StartWhileRunningApp
//   - start while RUNNING (STOPPING op already initiated)           (good case)  StopStartWhileRunning
//   - start while TERMINATING                                       (good case)  StartWhileTerminating,
//   T_APL_PJIF_14622.StartWhileTerminating_WithStopRequest
//   - terminate while INITIALIZING                                  (bad case)   PJIF-14421
//   - terminate while RUNNING                                       (bad case)   TerminateWhileRunning
//   - terminate while TERMINATING                                   (good case)  StartStopAppNoDependency
//   - terminate while INITIALIZING (crash)                          (bad case)   CrashWhileInitializing
//   - terminate while RUNNING (crash)                               (bad case)   CrashWhileRunning
//   - terminate while TERMINATING (crash)                           (bad case)   PJIF-14421
//   - report RUNNING while IDLE                                     (bad case)   ReportRunningBadCase
//   - report RUNNING while STARTING                                 (bad case)   APL_StartStop_UT_Dependencies.ReportRunningWhileStarting
//   - report RUNNING while RUNNING                                  (bad case)   ReportRunningBadCase
//   - report RUNNING while TERMINATING                              (bad case)   ReportRunningBadCase
//   - report TERMINATING while IDLE                                 (bad case)   ReportTerminatingBadCase1
//   - report TERMINATING while STARTING                             (bad case) APL_StartStop_UT_Dependencies.ReportTerminatingWhileStarting
//   - report TERMINATING while INITIALIZING                         (bad case)   ReportTerminatingBadCase1
//   - report TERMINATING while TERMINATING                          (bad case)   ReportTerminatingBadCase2

// test for app that won't report
//   - stop while IDLE                (good case)  StopIdleApp
//   - stop while STARTING            (good case)  APL_StartStop_UT_Dependencies.StopNonReportingWhileStarting
//   - stop while RUNNING             (good case)  StartAppNoDependencyNoReporting
//   - start while IDLE               (good case)  StartAppNoDependencyNoReporting
//   - start while RUNNING            (good case)  PJIF-14421
//   - terminate while RUNNING        (good case)  StartAppNoDependencyNoReporting
//   - report RUNNING                 (bad case)   PJIF-14421
//   - report TERMINATING             (bad case)   PJIF-14421
//   - restart                        (good case)  PJIF-14421

} // namespace testing
} // namespace exm
