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
/// @file      Base_UT.hpp
/// @brief     APL Test Cases base
/// @author    Arnaud Riess
//====================================================================================

#ifndef APL_BASE_UT_HPP_INCLUDED
#define APL_BASE_UT_HPP_INCLUDED

#include "MfeHelper.hpp"
#include "gmock_extra_action.hpp"
#include "gtest/gtest.h"

#include "apl/ApplicationLauncher.hpp"       // component under test
#include "apl/ApplicationLauncherConfig.hpp" // component under test

#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IAppInstanceLauncherNotificator.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

namespace exm
{
namespace testing
{

/// @brief  Fixture for APL testing
class APL_Base_UT : public ::testing::Test
{
public:
    /*! \brief APL Test Constructor
     *
     */
    APL_Base_UT()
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
    virtual ~APL_Base_UT()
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

        ON_CALL(appInstancePropertiesAccessor, GetAppInfo(::testing::_, ::testing::_))
                .WillByDefault(::testing::Invoke(&mfeHelper, &MfeHelper::GetAppInfo));
        ON_CALL(appInstancePropertiesAccessor, GetAppDependencies(::testing::_, ::testing::_))
                .WillByDefault(::testing::Invoke(&mfeHelper, &MfeHelper::GetAppDependencies));
        ON_CALL(appInstancePropertiesAccessor, GetAppResolvers(::testing::_, ::testing::_))
                .WillByDefault(::testing::Invoke(&mfeHelper, &MfeHelper::GetAppResolvers));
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
        EXPECT_CALL(appInstancePropertiesAccessor, GetAppInfo(::testing::_, ::testing::_)).Times(0);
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
        ::testing::Mock::VerifyAndClearExpectations(&timeoutServer);
        ::testing::Mock::VerifyAndClearExpectations(&timeout);
    }

    /*! \brief EXE Interface Mock */
    Mock_IExecutor executor;

    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;

    /*! \brief REP Interface Mock */
    Mock_IApplicationError appError;

    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> appInstancePropertiesAccessor;

    /*! \brief ITimeoutServer Interface Mock */
    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;
    ::testing::NiceMock<Mock_ITimeout> timeout;
    utils::ITimeoutNotificator* timeout_notif;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceLauncherNotificator appInstanceNotificator;

    /*! \brief Component Under Test */
    apl::ApplicationLauncher apl;

    /*! \brief SesReporter object */
    ses::SesReporter sesReporter;

    MfeHelper mfeHelper;

    void Start(AppContainer& appContainer, std::vector<AppContainer*>& expectedSpawns, bool notify = true)
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        for (auto app : expectedSpawns)
        {
            EXPECT_CALL(executor, spawn(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        if (!appContainer.isReporting && notify)
        {
            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(appContainer.appid),
                            ::testing::Eq(AppInstStatus::RUNNING),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);
        }

        rv = apl.StartAppInst(appContainer.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        if (!appContainer.isReporting && notify)
            apl.running(appContainer.appid);

        VerifyAndClearAllExpectations();
    }

    void ReStart(AppContainer& appContainer, std::vector<AppContainer*>& expectedTerms)
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        for (auto app : expectedTerms)
        {
            EXPECT_CALL(executor, terminate(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appContainer.appid),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(2);

        rv = apl.StopAppInst(appContainer.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = apl.StartAppInst(appContainer.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    void StartAgain(AppContainer& appContainer, std::vector<AppContainer*>& expectedSpawns)
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        for (auto app : expectedSpawns)
        {
            EXPECT_CALL(executor, spawn(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appContainer.appid),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        if (!appContainer.isReporting)
        {
            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(appContainer.appid),
                            ::testing::Eq(AppInstStatus::RUNNING),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);
        }

        rv = apl.StartAppInst(appContainer.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    void
    Stop(AppContainer& appContainer,
         std::vector<AppContainer*>& expectedTerms,
         bool isAlreadyTerminated = false,
         bool isOperationOngoing = false)
    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        for (auto app : expectedTerms)
        {
            EXPECT_CALL(executor, terminate(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        if (isAlreadyTerminated)
        {
            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(appContainer.appid),
                            ::testing::Eq(AppInstStatus::TERMINATED),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);
        }

        if (isOperationOngoing)
        {
            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(appContainer.appid),
                            ::testing::Eq(AppInstStatus::CANCELLED),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);
        }

        rv = apl.StopAppInst(appContainer.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    void ReportRunning(AppContainer& appContainer, std::vector<AppContainer*>& expectedSpawns)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        for (auto app : expectedSpawns)
        {
            EXPECT_CALL(executor, spawn(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appContainer.appid),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.running(appContainer.appid);

        VerifyAndClearAllExpectations();
    }

    void ReportTerminating(AppContainer& appContainer)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        apl.terminating(appContainer.appid);

        VerifyAndClearAllExpectations();
    }

    void ReportTerminatingUnexpected(AppContainer& appContainer)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(appContainer.appid),
                       ::testing::_))
                .Times(1);

        apl.terminating(appContainer.appid);

        VerifyAndClearAllExpectations();
    }

    void ReportTerminated(
            AppContainer& appContainer,
            std::vector<AppContainer*>& expectedSpawns,
            std::vector<AppContainer*>& expectedTerms,
            bool notify = true)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        for (auto app : expectedSpawns)
        {
            EXPECT_CALL(executor, spawn(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        for (auto app : expectedTerms)
        {
            EXPECT_CALL(executor, terminate(::testing::Eq(app->appid), ::testing::Eq(app->isReporting)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(StdReturnType::OK));
        }

        // In this test setup, we consider the ideal case, where one shot application ONLY terminate by themselve and not because of a stop
        // request. That's why when a one shot application terminates, we won't expect any termination notification.
        if (!appContainer.isOneShot && notify)
        {
            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(appContainer.appid),
                            ::testing::Eq(AppInstStatus::TERMINATED),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);
        }

        apl.terminated(appContainer.appid, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    void ReportTerminatedUnexpected(AppContainer& appContainer, bool notify = true)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        if (notify)
        {
            EXPECT_CALL(
                    appInstanceNotificator,
                    AppInstStatusChanged(
                            ::testing::Eq(appContainer.appid),
                            ::testing::Eq(AppInstStatus::TERMINATED),
                            ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                    .Times(1);
        }

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
                       ::testing::Eq(appContainer.appid),
                       ::testing::_))
                .Times(1);

        apl.terminated(appContainer.appid, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    void ReportCrashWhileInitializing(AppContainer& appContainer)
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appContainer.appid),
                        ::testing::Eq(AppInstStatus::ERROR),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_FAILURE)))
                .Times(1);

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
                       ::testing::Eq(appContainer.appid),
                       ::testing::_))
                .Times(1);

        apl.terminated(appContainer.appid, apl::IProcess::AppTermState::TERM_FAILURE, nullptr);

        VerifyAndClearAllExpectations();
    }

    std::vector<AppContainer*> expectNothing;

    const exm::AppInstId ConfiguredAppA = static_cast<exm::AppInstId>(1000);
    const exm::AppInstId ConfiguredAppB = static_cast<exm::AppInstId>(2000);
    const exm::AppInstId ConfiguredAppC = static_cast<exm::AppInstId>(3000);
    const exm::AppInstId ConfiguredAppD = static_cast<exm::AppInstId>(4000);

private:
};

} // namespace testing
} // namespace exm
#endif
