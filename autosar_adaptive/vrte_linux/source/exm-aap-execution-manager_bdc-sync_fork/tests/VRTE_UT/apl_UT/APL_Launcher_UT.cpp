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

#include "../../common/gmock_extra_action.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "apl/ApplicationInstance.hpp"
#include "apl/ApplicationLauncher.hpp" // unit under test
#undef private
#include "../../../deliverables/src/app_launcher/src/Notifiers.hpp"
#include "apl/Operation.hpp"
#include "function_replacement/Mutex.hpp"

#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IAppInstanceLauncher.hpp"
#include "mocks/Mock_IAppInstanceLauncherNotificator.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_IOperation.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

namespace exm
{
namespace testing
{

/// @brief Fixture for Application Launcher unit testing

/// @page APL_Launcher_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_Launcher_UT
///      :id: TS_UT_APL_Launcher
///      :status: accepted
///      :tests: SC_EXM_APL
///
///      **Test Scope**
///
///           This test is used to verify the creation, deletion and usage of application launcher process operations.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APL_Launcher_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: APL_Launcher_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    APL_Launcher_UT
class APL_Launcher_UT : public ::testing::Test
{
public:
    /*! \brief APL_Launcher_UT Test Constructor
     *
     */
    APL_Launcher_UT()
        : executor()
        , criticalError()
        , appError()
        , appInstancePropertiesAccessor()
        , timeoutServer()
        , timeout_notif()
        , notificator()
        , apl(appInstancePropertiesAccessor, executor, criticalError, appError, timeoutServer)
    {
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown() {}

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
        ::testing::Mock::VerifyAndClearExpectations(&timeoutServer);
        ::testing::Mock::VerifyAndClearExpectations(&timeout);
        ::testing::Mock::VerifyAndClearExpectations(&timeout_notif);
        ::testing::Mock::VerifyAndClearExpectations(&notificator2);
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

    /*! \brief ITimeoutServer Interface Mock */
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceLauncherNotificator* notificator;
    Mock_IAppInstanceLauncherNotificator notificator2;

    /*! Apl Launcher */
    exm::apl::ApplicationLauncher apl; // Unit under test

    const AppInstId appid = static_cast<AppInstId>(100);
    const AppInstId resolverId = static_cast<AppInstId>(101);

private:
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Apl Virtual Destructor**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, AplDestructor)
{
    exm::apl::ApplicationLauncher* p_apl = new exm::apl::ApplicationLauncher(
        appInstancePropertiesAccessor, executor, criticalError, appError, timeoutServer);
    delete p_apl;
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initiateStart with Invalid Parameters**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStartInvalidParameters)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    notificator = nullptr;

    rv = app->initiateStart(notificator, StartNotifiers, apl.accessor, *op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartAppInst failure with appCOntainer GetOrCreate failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StartAppInst_appContainerGetOrCreateFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    FailLockingIn(1);

    EXPECT_EQ(apl.accessor.appContainer.GetOrCreate(appid, &app), StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    Mock_IAppInstanceLauncherNotificator notify;
    rv = apl.StartAppInst(appid, &notify);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartAppInst failure with opContainer GetOrCreate failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StartAppInst_opContainerGetOrCreateFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;

    FailLockingIn(1);

    EXPECT_EQ(apl.accessor.opContainer.GetOrCreate(appid, &op), StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    Mock_IAppInstanceLauncherNotificator notify;
    rv = apl.StartAppInst(appid, &notify);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartAppInst failure with op nullptr failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StartAppInst_opNullPtrFailure)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    EXPECT_EQ(apl.accessor.appContainer.GetOrCreate(appid, &app), StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    apl.opContainer.next_free_instance = 80U;
    EXPECT_EQ(apl.opContainer.GetOrCreate(appid, &op), StdReturnType::OK);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(1);

    Mock_IAppInstanceLauncherNotificator notify;
    rv = apl.StartAppInst(appid, &notify);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StopAppInst failure with opContainer GetOrCreate failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StopAppInst_opContainerGetOrCreateFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;

    FailLockingIn(1);

    EXPECT_EQ(apl.accessor.opContainer.GetOrCreate(appid, &op), StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    Mock_IAppInstanceLauncherNotificator notify;
    rv = apl.StopAppInst(appid, &notify);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StopAppInst failure with appContainer GetOrCreate failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StopAppInst_appContainerGetOrCreateFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    FailLockingIn(1);

    EXPECT_EQ(apl.accessor.appContainer.GetOrCreate(appid, &app), StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    Mock_IAppInstanceLauncherNotificator notify;
    rv = apl.StopAppInst(appid, &notify);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StopAppInst failure with op nullptr failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StopAppInst_opNullPtrFailure)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    EXPECT_EQ(apl.accessor.appContainer.GetOrCreate(appid, &app), StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    apl.opContainer.next_free_instance = 80U;
    EXPECT_EQ(apl.opContainer.GetOrCreate(appid, &op), StdReturnType::OK);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(1);

    Mock_IAppInstanceLauncherNotificator notify;
    rv = apl.StopAppInst(appid, &notify);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReportState with appContainer Get failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ReportState_appContainerGetFails)
{
    exm::apl::ApplicationInstance* app = nullptr;

    FailLockingIn(1);

    EXPECT_EQ(apl.accessor.appContainer.Get(appid, &app), StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    apl.ReportState(appid, apl::ApplicationInstance::State::IDLE, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReportState failure with opContainer Get failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ReportState_opContainerGetFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;

    FailLockingIn(1);

    rv = apl.opContainer.Get(appid, &op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    apl.ReportState(appid, exm::apl::ApplicationInstance::State::IDLE, exm::apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReportState failure with op nullptr failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ReportState_opNullPtrFailure)
{
    exm::apl::ApplicationInstance* app = nullptr;

    EXPECT_EQ(apl.accessor.appContainer.GetOrCreate(appid, &app), StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    apl.opContainer.next_free_instance = 80U;
    EXPECT_EQ(apl.opContainer.GetOrCreate(appid, &op), StdReturnType::OK);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(1);

    apl.ReportState(appid, exm::apl::ApplicationInstance::State::IDLE, exm::apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TimeoutNotification failure with opContainer Get failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TimeoutNotification_opContainerGetFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;

    FailLockingIn(1);

    rv = apl.opContainer.Get(appid, &op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    apl.TimeoutNotification(static_cast<void*>(&app));
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TimeoutNotification failure with op nullptr failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TimeoutNotification_opNullptrFailure)
{
    exm::apl::ApplicationInstance* app = nullptr;

    EXPECT_EQ(apl.accessor.appContainer.GetOrCreate(appid, &app), StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    apl.opContainer.next_free_instance = 80U;
    EXPECT_EQ(apl.opContainer.Get(appid, &op), StdReturnType::OK);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(1);

    apl.TimeoutNotification(static_cast<void*>(&app));
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initiateStart with failing operation.Initiate**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStartOperationInitiateFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* No operation ongoing */
    ON_CALL(operation, Get()).WillByDefault(::testing::Return(apl::IOperation::Type::NO_OPERATION));

    /* Let operation.Initialize succeed */
    ON_CALL(operation, Initialize(::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Cancel succeed */
    ON_CALL(operation, Cancel(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Initiate fail */
    EXPECT_CALL(operation, Initiate(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = app->initiateStart(&notificator2, StartNotifiers, apl.accessor, operation);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request InitiateStop with Invalid Parameters**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStopInvalidParameters)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    notificator = nullptr;
    rv = app->initiateStop(notificator, StartNotifiers, apl.accessor, *op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initiateStartOperation cancel failed**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStartOperation_OpCancelFailed)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    // App will be in IDlE State
    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    Mock_IOperation op;
    EXPECT_CALL(op, Cancel(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = app->initiateStartOperation(notificator, StartNotifiers, apl.accessor, op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initiateStop cancel failed**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStop_OpCancelFailed)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    // App will be in IDlE State
    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    Mock_IOperation op;
    EXPECT_CALL(op, Cancel(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = app->initiateStop(&notificator2, StartNotifiers, apl.accessor, op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ChangeStateToIdle complete failed**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ChangeStateToTerminated_OpCancelFailed)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    // App will be in IDlE State
    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    Mock_IOperation op;
    EXPECT_CALL(op, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    app->state = apl::ApplicationInstance::State::TERMINATING;
    rv = app->ChangeStateToTerminated(apl::IProcess::AppTermState::TERM_SUCCESS, StartNotifiers, apl.accessor, op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initiateStartInternal complete failed for already running Process**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStartInternal_OpCancelFailedForAlreadyRunningProcess)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    // App will be in IDlE State
    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    Mock_IOperation op;
    EXPECT_CALL(op, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    //Process is already running
    app->state = exm::apl::ApplicationInstance::State::RUNNING;
    rv = app->initiateStartInternal(StartNotifiers, apl.accessor, op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initiateStartInternal From Terminated Process State**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initiateStartInternalFromTerminatedState)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    Mock_IOperation operation;

    app->state = exm::apl::ApplicationInstance::State::TERMINATED;
    rv = app->initiateStartInternal(StartNotifiers, apl.accessor, operation);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request initializeIPossible MutexLock failed**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, initializeIPossibleMutexLockFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    FailLockingIn(1);

    rv = app->initializeIfPossible(StartNotifiers, apl.accessor, *op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request ChangeState default Switch case**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ChangeStateSwitchDefault)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    const siginfo_t* const errorinfo = nullptr;

    rv = app->ChangeState(
        apl::ApplicationInstance::State::INITIALIZING,
        apl::IProcess::AppTermState::TERM_SUCCESS,
        errorinfo,
        StartNotifiers,
        apl.accessor,
        *op);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request ChangeState from Running to Idle which is not a valid process**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ChangeStateToIdleFromRunningState)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    const siginfo_t* const errorinfo = nullptr;

    app->state = exm::apl::ApplicationInstance::State::RUNNING;
    app->appInfo.isOneShot = true;
    rv = app->ChangeState(
        apl::ApplicationInstance::State::IDLE,
        apl::IProcess::AppTermState::TERM_SUCCESS,
        errorinfo,
        StartNotifiers,
        apl.accessor,
        *op);

    ASSERT_NE(rv, StdReturnType::OK);
    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request ChangeState from Running to Terminated, the process is self terminating**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ChangeStateToTerminatedFromRunningState)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    const siginfo_t* const errorinfo = nullptr;

    app->state = exm::apl::ApplicationInstance::State::RUNNING;
    app->appInfo.isOneShot = true;
    rv = app->ChangeState(
        apl::ApplicationInstance::State::TERMINATED,
        apl::IProcess::AppTermState::TERM_SUCCESS,
        errorinfo,
        StartNotifiers,
        apl.accessor,
        *op);

    ASSERT_NE(rv, StdReturnType::OK);
    VerifyAndClearAllExpectations();
}


/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request ChangeState from Terminating to Terminated**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ChangeStateToTerminatedFromTerminatingState)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    const siginfo_t* const errorinfo = nullptr;

    app->state = exm::apl::ApplicationInstance::State::TERMINATING;
    app->appInfo.isOneShot = true;
    rv = app->ChangeState(
        apl::ApplicationInstance::State::TERMINATED,
        apl::IProcess::AppTermState::TERM_SUCCESS,
        errorinfo,
        StartNotifiers,
        apl.accessor,
        *op);

    ASSERT_EQ(rv, StdReturnType::OK);
    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check that termination is not possible without ongoing stop request**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TerminateIsNotYetPossibleWithoutStopRequest)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    ASSERT_EQ(app->TerminateIs(*op), apl::ApplicationInstance::PossibleRetType::NOT_YET_POSSIBLE);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request NotificatorCall**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, NotificatorCallFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(notificator2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    StartNotifiers.SetCancelNotifier(&notificator2);
    StartNotifiers.Call(apl.accessor);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request NotificatorCall**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, NotificatorCallFail_2)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(
        notificator2, AppInstStatusChanged(::testing::_, ::testing::Eq(AppInstStatus::CANCELLED), ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    ON_CALL(notificator2, AppInstStatusChanged(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    StartNotifiers.SetCancelNotifier(&notificator2);

    StartNotifiers.SetCompleteNotifier(&notificator2, AppInstStatus::TERMINATED);
    StartNotifiers.Call(apl.accessor);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request TimeoutNotification fail**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TimeoutNotification_Fail_1)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR)).Times(1);

    app->TimeoutNotification(apl.accessor, *op);

    VerifyAndClearAllExpectations();
}

// EXPECT_CALL(criticalError, report(rep::ICriticalError::CriticalError::SERVICE_ERROR))
// is invoking pthread_mutex_unlock for 15 times, create dummy critical error interface.

struct CountCriticalError : public rep::ICriticalError
{
    int callCount = 0;
    void report(const CriticalError) { callCount++; }
};

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request TimeoutNotification fail**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TimeoutNotification_Fail_2)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    CountCriticalError countCriticalError;
    apl::ApplicationLauncher ourApl(
        appInstancePropertiesAccessor, executor, countCriticalError, appError, timeoutServer);

    rv = ourApl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Inject mutex failure for TimeoutNotification for code coverage test
    FailUnlockingIn(1);

    app->TimeoutNotification(ourApl.accessor, *op);

    EXPECT_EQ(countCriticalError.callCount, 2);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request TimeoutNotification fail**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TimeoutNotification_Fail_3)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    CountCriticalError countCriticalError;
    apl::ApplicationLauncher ourApl(
        appInstancePropertiesAccessor, executor, countCriticalError, appError, timeoutServer);

    rv = ourApl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Inject mutex failure for TimeoutNotification for code coverage test
    FailLockingIn(1);

    app->TimeoutNotification(ourApl.accessor, *op);

    EXPECT_EQ(countCriticalError.callCount, 1);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request TimeoutNotification operation completion fails**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, TimeoutNotificationOperationCompleteFails)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    CountCriticalError countCriticalError;
    apl::ApplicationLauncher ourApl(
        appInstancePropertiesAccessor, executor, countCriticalError, appError, timeoutServer);

    rv = ourApl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Starting operation ongoing */
    ON_CALL(operation, Get()).WillByDefault(::testing::Return(apl::IOperation::Type::STARTING));

    /* Mock this one */
    ON_CALL(operation, TimeoutExpired()).WillByDefault(::testing::Return());

    /* Let operation.Complete fail */
    ON_CALL(operation, Complete(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::STARTING;

    /* Application is not restarting */
    app->restartFlag = false;

    app->TimeoutNotification(ourApl.accessor, operation);

    EXPECT_EQ(countCriticalError.callCount, 1);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test return when GetOrCreate fail**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test return when GetOrCreate fail  */
TEST_F(APL_Launcher_UT, accessAppConfig_GetOrCreate_Fail_Bad_Case)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Operation* op = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    utils::ApplicationInfo appInfo;
    DependenciesWithAppId dependencies;
    utils::Dependency<AppInstId> dependency(AppInstId::INVALID, utils::DependencyType::RUNNING);

    // Create depdendency application and push it into the dependency vector, which will be returned by the mock
    rv = apl.accessor.appContainer.GetOrCreate(resolverId, &app);
    ASSERT_EQ(rv, StdReturnType::OK);
    dependency.app = resolverId;
    dependency.type = utils::DependencyType::RUNNING;

    ASSERT_OK(dependencies.try_push_back(dependency));

    // Update rv and do the initial check
    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(appInstancePropertiesAccessor, GetAppInfo(appid, ::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgReferee<1>(appInfo), ::testing::Return(StdReturnType::OK)));

    ON_CALL(
        appInstancePropertiesAccessor,
        GetAppDependencies(appid, ::testing::_))
        .WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(dependencies), ::testing::Return(StdReturnType::OK)));

    ON_CALL(
        appInstancePropertiesAccessor,
        GetAppResolvers(appid, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    // Injecting Mutex lock failure
    FailLockingIn(1);

    rv = apl.appContainer.m.Lock();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    rv = app->accessAppConfig(apl.accessor);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover ReInitiate case of operation in ChangeStateToIdle**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover ReInitiate case of operation in ChangeStateToIdle  */
TEST_F(APL_Launcher_UT, ChangeStateToIdle_Reinitiate_Bad_Case)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    ASSERT_EQ(rv, StdReturnType::OK);

    app->restartFlag = true;
    rv = app->ChangeStateToIdle(StartNotifiers, apl.accessor, *op);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during an application start the spawn and operation completion fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during an application start the spawn and operation
 * completion fails  */
TEST_F(APL_Launcher_UT, initializeIfPossibleSpawnAndOperationCompletionFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let the spawn fail */
    EXPECT_CALL(executor, spawn(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    /* Let operation.complete fail */
    EXPECT_CALL(operation, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* We don't want a timeout to be started */
    app->appInfo.isReporting = false;

    /* Application is starting */
    app->state = exm::apl::ApplicationInstance::State::STARTING;

    rv = app->initializeIfPossible(StartNotifiers, apl.accessor, operation);

    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during the start of a reporting application the timeout start and operation completion fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during the start of a reporting application the timeout start
 * and operation completion fails  */
TEST_F(APL_Launcher_UT, initializeIfPossibleStartTimeoutAndOperationCompletionFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let operation.StartTimeout fail */
    EXPECT_CALL(operation, StartTimeout(::testing::_, ::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Let operation.Complete fail */
    EXPECT_CALL(operation, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is starting */
    app->state = exm::apl::ApplicationInstance::State::STARTING;

    rv = app->initializeIfPossible(StartNotifiers, apl.accessor, operation);

    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during the stop of an application the initiation of the operation fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during the stop of an application the initiation of the
 * operation fails  */
TEST_F(APL_Launcher_UT, initiateStopOperationInitiateFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let operation.Initialize succeed */
    ON_CALL(operation, Initialize(::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* No operation ongoing */
    ON_CALL(operation, Get()).WillByDefault(::testing::Return(apl::IOperation::Type::NO_OPERATION));

    /* Let operation.Initialize succeed */
    ON_CALL(operation, Cancel(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Initiate fail */
    EXPECT_CALL(operation, Initiate(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::RUNNING;

    rv = app->initiateStop(&notificator2, StartNotifiers, apl.accessor, operation);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ad_Case: Test to cover case where during initiateStop the function initiateStopInternal fail with FATAL_ERROR**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during initiateStop the function initiateStopInternal fail
 * with FATAL_ERROR */
TEST_F(APL_Launcher_UT, initiateStopinitiateStopInternalFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let operation.Initialize succeed */
    ON_CALL(operation, Initialize(::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* No operation ongoing */
    ON_CALL(operation, Get()).WillByDefault(::testing::Return(apl::IOperation::Type::NO_OPERATION));

    /* Let operation.Initialize succeed */
    ON_CALL(operation, Cancel(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Initiate succeed */
    ON_CALL(operation, Initiate(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Complete fail */
    EXPECT_CALL(operation, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::IDLE;

    rv = app->initiateStop(&notificator2, StartNotifiers, apl.accessor, operation);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during initiateStopInternal and starting state the operation cancelation fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during initiateStopInternal and starting state the operation
 * cancelation fails */
TEST_F(APL_Launcher_UT, initiateStopInternalStartingStateOperationCancelFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let operation.Cancel fail */
    EXPECT_CALL(operation, Cancel(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::STARTING;

    rv = app->initiateStopInternal(
        &notificator2,
        StartNotifiers,
        apl.accessor,
        apl::IOperation::Type::NO_OPERATION,
        operation);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during initiateStopInternal and starting state the operation initiation fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during initiateStopInternal and starting state the operation
 * initiation fails */
TEST_F(APL_Launcher_UT, initiateStopInternalStartingStateOperationInitiateFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let operation.Cancel succeed */
    ON_CALL(operation, Cancel(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Complete fail */
    EXPECT_CALL(operation, Initiate(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::STARTING;

    rv = app->initiateStopInternal(
        &notificator2,
        StartNotifiers,
        apl.accessor,
        apl::IOperation::Type::NO_OPERATION,
        operation);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during initiateStopInternal and starting state the operation completion fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during initiateStopInternal and starting state the operation
 * completion fails */
TEST_F(APL_Launcher_UT, initiateStopInternalStartingStateOperationCompleteFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Let operation.Cancel succeed */
    ON_CALL(operation, Cancel(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Initiate succeed */
    ON_CALL(operation, Initiate(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Let operation.Complete fail */
    EXPECT_CALL(operation, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::STARTING;

    rv = app->initiateStopInternal(
        &notificator2,
        StartNotifiers,
        apl.accessor,
        apl::IOperation::Type::NO_OPERATION,
        operation);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad_Case: Test to cover case where during ChangeStateToRunning the operation completion fails**
///
/// @endverbatim
/// @}
/*! Bad_Case: Test to cover case where during ChangeStateToRunning the operation completion fails */
TEST_F(APL_Launcher_UT, ChangeStateToRunningOperationCompleteFail)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Starting operation ongoing */
    ON_CALL(operation, Get()).WillByDefault(::testing::Return(apl::IOperation::Type::STARTING));

    /* Let operation.Complete fail */
    EXPECT_CALL(operation, Complete(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    /* Application is reporting */
    app->appInfo.isReporting = true;

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::INITIALIZING;

    rv = app->ChangeStateToRunning(StartNotifiers, operation);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ChangeStateToIdle where the current operation is stopping but the application state is not terminating**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, ChangeStateToIdleStoppingButNotTerminating)
{
    StdReturnType rv = StdReturnType::OK;
    exm::apl::ApplicationInstance* app = nullptr;
    exm::apl::Notifiers StartNotifiers(appid);
    Mock_IOperation operation;

    rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    ASSERT_EQ(rv, StdReturnType::OK);

    /* Stopping operation ongoing */
    ON_CALL(operation, Get()).WillByDefault(::testing::Return(apl::IOperation::Type::STOPPING));

    /* Let operation.Complete fail */
    ON_CALL(operation, Complete(::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

    /* Application is running */
    app->state = exm::apl::ApplicationInstance::State::RUNNING;

    /* Application is not restarting */
    app->restartFlag = false;

    rv = app->ChangeStateToIdle(
        StartNotifiers, apl.accessor, operation);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: state_to_string for IDLE state**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringIdle)
{
    apl::ApplicationInstance::State state = apl::ApplicationInstance::State::IDLE;

    const char* rv = apl::ApplicationInstance::state_to_string(state);

    ASSERT_STREQ(rv, "IDLE");

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: state_to_string for STARTING state**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringStarting)
{
    apl::ApplicationInstance::State state = apl::ApplicationInstance::State::STARTING;

    const char* rv = apl::ApplicationInstance::state_to_string(state);

    ASSERT_STREQ(rv, "STARTING");

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: state_to_string for INITIALIZING state**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringInitializing)
{
    apl::ApplicationInstance::State state = apl::ApplicationInstance::State::INITIALIZING;

    const char* rv = apl::ApplicationInstance::state_to_string(state);

    ASSERT_STREQ(rv, "INITIALIZING");

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: state_to_string for RUNNING state**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringRunning)
{
    apl::ApplicationInstance::State state = apl::ApplicationInstance::State::RUNNING;

    const char* rv = apl::ApplicationInstance::state_to_string(state);

    ASSERT_STREQ(rv, "RUNNING");

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: state_to_string for TERMINATING state**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringTerminating)
{
    apl::ApplicationInstance::State state = apl::ApplicationInstance::State::TERMINATING;

    const char* rv = apl::ApplicationInstance::state_to_string(state);

    ASSERT_STREQ(rv, "TERMINATING");

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: state_to_string for TERMINATED**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringTerminated)
{
    apl::ApplicationInstance::State state = apl::ApplicationInstance::State::TERMINATED;

    const char* rv = apl::ApplicationInstance::state_to_string(state);

    ASSERT_STREQ(rv, "TERMINATED");

    VerifyAndClearAllExpectations();
}

/// @page APL_Launcher_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case: state_to_string for unknown state**
///
/// @endverbatim
/// @}
TEST_F(APL_Launcher_UT, StateToStringUnknownState)
{
    const char* rv = apl::ApplicationInstance::state_to_string(
        static_cast<apl::ApplicationInstance::State>(-1));

    ASSERT_STREQ(rv, "unknwown state");

    VerifyAndClearAllExpectations();
}

} // testing
} // exm
