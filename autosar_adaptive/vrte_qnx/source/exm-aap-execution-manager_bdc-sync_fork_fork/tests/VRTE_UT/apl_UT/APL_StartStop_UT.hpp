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
/// @file      APL_StartStop_UT.hpp
/// @brief     Unit tests for the ApplicationLauncher class
/// @author    Arnaud Riess
//====================================================================================


#ifndef APL_STARTSTOP_UT_HPP_INCLUDED
#define APL_STARTSTOP_UT_HPP_INCLUDED

#include "../../common/gmock_extra_action.hpp"
#include "gtest/gtest.h"

#include "apl/ApplicationLauncher.hpp" // component under test

#include "function_replacement/Mutex.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IAppInstanceLauncherNotificator.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

#include <pthread.h>

namespace exm
{
namespace testing
{

/// @page APL_StartStop_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_StartStop_UT
///      :id: TS_UT_APL_StartStop_H
///      :status: accepted
///      :tests: SC_EXM_APW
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
///         Google test with mocked interfaces for APL_StartStop_UT class.
//           More detail about what is being tested and why...
///
///      **Test cases**
///
///      .. doxygenpage:: APL_StartStop_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class APL_StartStop_UT
/// @brief Fixture for Application Launcher testing
class APL_StartStop_UT : public ::testing::Test
{
public:
    /*! \brief APL Test Constructor
     *
     */
    APL_StartStop_UT()
            : executor(),
              criticalError(),
              appError(),
              appInstancePropertiesAccessor(),
              timeoutServer(),
              timeout_notif(nullptr),
              apl(appInstancePropertiesAccessor, executor, criticalError, appError, timeoutServer, sesReporter)
    {
    }

    /*! \brief APL Set State Test Destructor
     *
     */
    virtual ~APL_StartStop_UT()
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
        ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::OK));
        ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::OK));
        ON_CALL(timeoutServer, GetNew(::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));
    }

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

    /*! \brief Setup REP mock to expect critical error reporting
     *
     *  \return void
     */
    void ExpectCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_)).Times(1);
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
        ::testing::Mock::VerifyAndClearExpectations(&timeoutServer);
        ::testing::Mock::VerifyAndClearExpectations(&timeout);
    }

    void ConfigureAppInfo(exm::AppInstId app_id, utils::ApplicationInfo& appInfo)
    {
        ON_CALL(appInstancePropertiesAccessor, GetAppInfo(app_id, ::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::OK)));

        ON_CALL(appInstancePropertiesAccessor, GetAppDependencies(app_id, ::testing::_))
                .WillByDefault(::testing::Return(StdReturnType::OK));

        ON_CALL(appInstancePropertiesAccessor, GetAppResolvers(app_id, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::OK));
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

            EXPECT_CALL(timeout, Start(::testing::Eq(START_TIMEOUT), ::testing::_, ::testing::_)).Times(1);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

            EXPECT_CALL(timeout, Cancel()).Times(1);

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

            EXPECT_CALL(executor, terminate(::testing::Eq(app_id), ::testing::Eq(true))).Times(1);

            EXPECT_CALL(timeout, Start(::testing::Eq(STOP_TIMEOUT), ::testing::_, ::testing::_)).Times(1);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

            EXPECT_CALL(timeout, Cancel()).Times(0);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

            EXPECT_CALL(timeout, Cancel()).Times(1);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

            apl.terminated(app_id, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

            VerifyAndClearAllExpectations();
        }
    }
    void StopAppForcedNoDependency(const exm::AppInstId app_id, Mock_IAppInstanceLauncherNotificator& notificator)
    {
        StdReturnType rv = StdReturnType::OK;

        // #### Step 2: Stop Request
        {
            ExpectNoCriticalErrorReporting();
            ExpectNoApplicationErrorReporting();
            ExpectNoApplicationNotification();
            ExpectNoCallToMFE();

            EXPECT_CALL(executor, terminateForced(::testing::Eq(app_id), ::testing::Eq(true))).Times(1);

            EXPECT_CALL(timeout, Start(::testing::Eq(STOP_TIMEOUT), ::testing::_, ::testing::_)).Times(1);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

            EXPECT_CALL(timeout, Cancel()).Times(0);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

            EXPECT_CALL(timeout, Cancel()).Times(1);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

            ConfigureAppInfo(app_id, ApplicationInfoA);

            EXPECT_CALL(executor, spawn(::testing::Eq(app_id), ::testing::Eq(true)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));

            EXPECT_CALL(timeout, Cancel()).Times(0);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);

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

            EXPECT_CALL(timeout, Cancel()).Times(1);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

            EXPECT_CALL(timeout, Cancel()).Times(0);

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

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

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

            EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);

            EXPECT_CALL(timeout, Cancel()).Times(0);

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

    /*! \brief ITimeoutServer Interface Mock */
    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;
    ::testing::NiceMock<Mock_ITimeout> timeout;
    utils::ITimeoutNotificator* timeout_notif;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceLauncherNotificator appInstanceNotificator;
    Mock_IAppInstanceLauncherNotificator appInstanceNotificator2;

    /*! \brief Component Under Test */
    apl::ApplicationLauncher apl;

    /*! \brief SesReporter object */
    ses::SesReporter sesReporter;

private:
};

const exm::AppInstId NotConfiguredApp = static_cast<exm::AppInstId>(12345678);
const exm::AppInstId ConfiguredAppA = static_cast<exm::AppInstId>(50);
constexpr int MAX_APP_INSTANCE = apl::MAX_SUPPORTED_APP;
} // namespace testing
} // namespace exm

#endif // APL_STARTSTOP_UT_HPP_INCLUDED
