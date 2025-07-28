//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      PJIF_14622_UT.cpp
 *  \brief     APL Test Cases
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#include "APL_Base_UT.hpp"

namespace exm
{
namespace testing
{

/// @class    APL_PJIF_14622_UT
/// @brief Fixture for APL testing
///
/// @page APL_PJIF_14622_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_PJIF_14622_UT
///      :id: TS_UT_APL_PJIF_14622
///      :status: accepted
///      :tests: SC_EXM_APL
///
///      **Test Scope**
///
///           This unit test case is to verify the process operations based on the timeout.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APL_Operation_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: APL_PJIF_14622_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class APL_PJIF_14622_UT: public APL_Base_UT
{
    public:
    private:
};


/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start request on a Process that is TERMINATING (with stop request)**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, StartWhileTerminating_WithStopRequest)
{
    StdReturnType rv = StdReturnType::OK;
    AppContainer appA(ConfiguredAppA);
    mfeHelper.addApp(&appA);

    // go to terminating state with a stop request
    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        ReportRunning(appA, expectNothing);
        Stop(appA, expectedTerms, false);
        ReportTerminating(appA);
    }

    // re-start
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        // current stop operation gets cancelled
        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::Eq(appA.appid), ::testing::Eq(AppInstStatus::CANCELLED), ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
            .Times(1);

        rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // report terminated
    {
        std::vector<AppContainer*> expectedSpawns = {&appA};

        ReportTerminated(appA, expectedSpawns, expectNothing, false);
    }

    ReportRunning(appA, expectNothing);
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start request on a Process that is TERMINATING (terminating on its own)**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, StartWhileTerminating_WithoutStopRequest)
{
    StdReturnType rv = StdReturnType::OK;
    AppContainer appA(ConfiguredAppA);
    mfeHelper.addApp(&appA);

    // go to running state
    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        ReportRunning(appA, expectNothing);
    }

    // report terminating without stop request
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(appError, report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR), ::testing::Eq(appA.appid), ::testing::_))
            .Times(1);

        apl.terminating(appA.appid);

        VerifyAndClearAllExpectations();
    }

    // start again
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // report terminated
    {
        std::vector<AppContainer*> expectedSpawns = {&appA};

        ReportTerminated(appA, expectedSpawns, expectNothing, false);
    }

    ReportRunning(appA, expectNothing);
}




/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate OneShot Reporting With StopRequest**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_OneShot_Reporting_WithStopRequest)
{
    AppContainer appA(ConfiguredAppA, true, true);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        ReportRunning(appA, expectNothing);
        Stop(appA, expectedTerms, false);
        ReportTerminating(appA);
    }

    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::Eq(appA.appid), ::testing::Eq(AppInstStatus::TERMINATED), ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
            .Times(1);

        apl.terminated(appA.appid, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate Deamon Reporting With StopRequest**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_Deamon_Reporting_WithStopRequest)
{
    AppContainer appA(ConfiguredAppA, true, false);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        ReportRunning(appA, expectNothing);
        Stop(appA, expectedTerms);
        ReportTerminating(appA);
        ReportTerminated(appA, expectNothing, expectNothing);
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate OneShot NonReporting With StopRequest**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_OneShot_NonReporting_WithStopRequest)
{
    AppContainer appA(ConfiguredAppA, false, true);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        Stop(appA, expectedTerms);
    }

    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::Eq(appA.appid), ::testing::Eq(AppInstStatus::TERMINATED), ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
            .Times(1);

        apl.terminating(appA.appid);
        apl.terminated(appA.appid, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate Deamon NonReporting With StopRequest**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_Deamon_NonReporting_WithStopRequest)
{
    AppContainer appA(ConfiguredAppA, false, false);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        Stop(appA, expectedTerms);
    }

    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::Eq(appA.appid), ::testing::Eq(AppInstStatus::TERMINATED), ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
            .Times(1);

        apl.terminating(appA.appid);
        apl.terminated(appA.appid, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate OneShot Reporting SelfTerminating**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_OneShot_Reporting_SelfTerminating)
{
    AppContainer appA(ConfiguredAppA, true, true);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};

        Start(appA, expectedSpawns);
        ReportRunning(appA, expectNothing);
        ReportTerminating(appA);
        ReportTerminated(appA, expectNothing, expectNothing, false);
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate Deamon Reporting SelfTerminating**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_Deamon_Reporting_SelfTerminating)
{
    AppContainer appA(ConfiguredAppA, true, false);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
        ReportRunning(appA, expectNothing);
        ReportTerminatingUnexpected(appA);
        ReportTerminatedUnexpected(appA, false);
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate OneShot NonReporting SelfTerminating**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_OneShot_NonReporting_SelfTerminating)
{
    AppContainer appA(ConfiguredAppA, false, true);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        std::vector<AppContainer*> expectedTerms = {&appA};

        Start(appA, expectedSpawns);
    }

    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        apl.terminating(appA.appid);
        apl.terminated(appA.appid, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_PJIF_14622_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Terminate Deamon NonReporting SelfTerminating**
///
/// @endverbatim
/// @}
TEST_F(APL_PJIF_14622_UT, Terminate_Deamon_NonReporting_SelfTerminating)
{
    AppContainer appA(ConfiguredAppA, false, false);
    mfeHelper.addApp(&appA);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};

        Start(appA, expectedSpawns);
        ReportTerminatedUnexpected(appA, false);
    }
}


}
}
