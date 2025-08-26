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
/// @file      PJIF_14622_UT.cpp
/// @brief     APL Test Cases
/// @author    Arnaud Riess
//====================================================================================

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
///      :tags:
///         test_equi_class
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
///         This unit test case is to verify the process operations based on the timeout.
///
///      **Test Design**
///
///         Google test with mocked interfaces for APL_Operation_UT class.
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
///      .. doxygenpage:: APL_PJIF_14622_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class APL_PJIF_14622_UT : public APL_Base_UT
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
        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        EXPECT_GT(apl.GetApplicationState(appA.appid), -1);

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

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(appA.appid),
                       ::testing::_))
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

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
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

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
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

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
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

} // namespace testing
} // namespace exm
