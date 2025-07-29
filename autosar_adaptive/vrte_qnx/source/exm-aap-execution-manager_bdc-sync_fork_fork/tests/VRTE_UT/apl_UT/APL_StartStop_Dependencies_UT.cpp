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
/// @file      APL_StartStop_Dependencies_UT.cpp
/// @brief     APL Test Cases
/// @author    Arnaud Riess
//====================================================================================

#include "APL_Base_UT.hpp"

namespace exm
{
namespace testing
{

/// @brief Fixture for Application Launcher testing

/// @page APL_StartStop_Dependencies_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_StartStop_Dependencies_UT
///      :id: TS_UT_APL_StartStop_Dependencies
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
///         Google test with mocked interfaces for APL_StartStop_Dependencies_UT class.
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
///      .. doxygenpage:: APL_StartStop_Dependencies_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    APL_StartStop_Dependencies_UT
class APL_StartStop_Dependencies_UT : public APL_Base_UT
{
public:
private:
};

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start Processes without dependency**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, SimpleStartWithoutDependency)
{
    printf("sizeof(apl::ApplicationLauncher)=%lu\n", sizeof(apl::ApplicationLauncher));

    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, start A again, B reports running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWhileStarting)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        StartAgain(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, stop A, B reports running, then start A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopWhileStarting)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, stop A, B reports running, then start A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopNonReportingWhileStarting)
{
    AppContainer appA(ConfiguredAppA, false, false); // appA is non-reporting
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;

        // we won't notify RUNNING for this non reporting app, because it still has dependencies that are not met.
        Start(appA, expectedSpawns, false);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::CANCELLED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::TERMINATED),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        rv = apl.StopAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, A reports running, B reports running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, ReportRunningWhileStarting)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    // appA wrongly reports running
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR),
                       ::testing::Eq(appA.appid),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.running(appA.appid);

        VerifyAndClearAllExpectations();
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, A reports terminating, B reports running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, ReportTerminatingWhileStarting)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    // appA wrongly reports terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
                       ::testing::Eq(appA.appid),
                       ::testing::Eq(nullptr)))
                .Times(1);

        apl.terminating(appA.appid);

        VerifyAndClearAllExpectations();
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, B reports running, restart A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, AneedsB_RestartA)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appA};
        ReStart(appA, expectedTerms);
    }

    {
        ReportTerminating(appA);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportTerminated(appA, expectedSpawns, expectNothing, false);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, B crashes**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsB_Bcrashes)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        ReportCrashWhileInitializing(appB);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Terminated, start A, start B, B crashes**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithTerminatedDependency_AneedsB_Bcrashes)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB, true, true); // reporting and one-shot

    appA.DependsOn(appB, utils::DependencyType::TERMINATED);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }

    // appB crashes
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();

        EXPECT_CALL(
                appError,
                report(::testing::Eq(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
                       ::testing::Eq(appB.appid),
                       ::testing::_))
                .Times(1);

        apl.terminated(appB.appid, apl::IProcess::AppTermState::TERM_FAILURE, nullptr);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, B reports wrong value**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsB_BwronglyReports)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

// Will be fixed in PJIF-15906
#if 0
    // appB wrongly reports terminating
    {
        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        EXPECT_CALL(appInstanceNotificator, AppInstStatusChanged(::testing::Eq(appB.appid), ::testing::Eq(AppInstStatus::ERROR)))
            .Times(1);

        EXPECT_CALL(appError, report(::testing::Eq(rep::IApplicationError::ApplicationError::REPORTING_ERROR), ::testing::Eq(appB.appid), ::testing::Eq(nullptr)))
            .Times(1);

        apl.terminating(appB.appid);

        VerifyAndClearAllExpectations();
    }
#endif
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A (NR), start B (NR)**
///
/// @endverbatim
/// @}
// Will be fixed by PJIF-16359
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsB_NonReporting)
{
    AppContainer appA(ConfiguredAppA, false, false);
    AppContainer appB(ConfiguredAppB, false, false);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns, false);
    }
    {
        std::vector<AppContainer*> expectedSpawns = {&appB, &appA};
        Start(appB, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start A, start B, B reports running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsB_1)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start B, start A, B reports running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsB_2)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, start B, B reports running, start A, A reports running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsB_3)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running, B needs C Running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsBneedsC)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appB.DependsOn(appC, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appC};
        Start(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Terminated, start A, start B, B reports running/terminating, B terminates**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithTerminatedDependency_AneedsB)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB, true, true); // reporting and one-shot

    appA.DependsOn(appB, utils::DependencyType::TERMINATED);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    for (int i = 0; i < 2; i++)
    {
        {
            std::vector<AppContainer*> expectedSpawns;
            Start(appA, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns = {&appB};
            Start(appB, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns;
            ReportRunning(appB, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns = {&appA};
            ReportTerminated(appB, expectedSpawns, expectNothing);
        }

        {
            std::vector<AppContainer*> expectedSpawns;
            std::vector<AppContainer*> expectedTerms = {&appA};

            ReportRunning(appA, expectedSpawns);

            Stop(appA, expectedTerms, false);
            ReportTerminating(appA);
            ReportTerminated(appA, expectedSpawns, expectNothing);
        }

        // Restart appA. Now the dependency should be already resolved.
        {
            std::vector<AppContainer*> expectedSpawns = {&appA};
            Start(appA, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns;
            std::vector<AppContainer*> expectedTerms = {&appA};

            ReportRunning(appA, expectedSpawns);

            Stop(appA, expectedTerms, false);
            ReportTerminating(appA);
            ReportTerminated(appA, expectedSpawns, expectNothing);
        }

        {
            std::vector<AppContainer*> expectedTerms;
            Stop(appB, expectedTerms, true);
        }
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Terminated, start A, start B, B terminates (non reporting)**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithTerminatedDependency_AneedsB_nonReporting)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB, false, true); // non-reporting and one-shot

    appA.DependsOn(appB, utils::DependencyType::TERMINATED);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    for (int i = 0; i < 2; i++)
    {
        {
            std::vector<AppContainer*> expectedSpawns;
            Start(appA, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns = {&appB};
            Start(appB, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns = {&appA};
            ReportTerminated(appB, expectedSpawns, expectNothing);
        }

        {
            std::vector<AppContainer*> expectedSpawns;
            std::vector<AppContainer*> expectedTerms = {&appA};

            ReportRunning(appA, expectedSpawns);

            Stop(appA, expectedTerms, false);
            ReportTerminating(appA);
            ReportTerminated(appA, expectedSpawns, expectNothing);
        }

        // Restart appA. Now the dependency should be already resolved.
        {
            std::vector<AppContainer*> expectedSpawns = {&appA};
            Start(appA, expectedSpawns);
        }

        {
            std::vector<AppContainer*> expectedSpawns;
            std::vector<AppContainer*> expectedTerms = {&appA};

            ReportRunning(appA, expectedSpawns);

            Stop(appA, expectedTerms, false);
            ReportTerminating(appA);
            ReportTerminated(appA, expectedSpawns, expectNothing);
        }

        {
            std::vector<AppContainer*> expectedTerms;
            Stop(appB, expectedTerms, true);
        }
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Terminated, B needs C Terminated**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithTerminatedDependency_AneedsBneedsC)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB, true, true);
    AppContainer appC(ConfiguredAppC, true, true);

    appA.DependsOn(appB, utils::DependencyType::TERMINATED);
    appB.DependsOn(appC, utils::DependencyType::TERMINATED);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appC};
        Start(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        ReportTerminated(appC, expectedSpawns, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportTerminated(appB, expectedSpawns, expectNothing);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B and C Running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_AneedsBandC)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appA.DependsOn(appC, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appC};
        Start(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: B and C need A Running**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_BandCneedA)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);

    appB.DependsOn(appA, utils::DependencyType::RUNNING);
    appC.DependsOn(appA, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appC, &appB};
        ReportRunning(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B Running C Terminated**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithMixedDependency_AneedsBandC)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC, true, true);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appA.DependsOn(appC, utils::DependencyType::TERMINATED);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appC};
        Start(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
        ReportTerminated(appC, expectedSpawns, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: B needs A Running and C needs A Terminated**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithMixedDependency_BandCneedA)
{
    AppContainer appA(ConfiguredAppA, true, true);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);

    appB.DependsOn(appA, utils::DependencyType::RUNNING);
    appC.DependsOn(appA, utils::DependencyType::TERMINATED);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        ReportRunning(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appC};
        ReportTerminated(appA, expectedSpawns, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appB, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary: A needs many app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartDependencyBoundary_AneedsMany)
{
    constexpr uint32_t MAX = apl::MAX_SUPPORTED_DEPENDENCIES;
    AppContainer appA(ConfiguredAppA);
    std::vector<AppContainer*> apps;

    mfeHelper.addApp(&appA);

    for (uint32_t i = 0; i < MAX; i++)
    {
        AppContainer* app = new AppContainer(static_cast<exm::AppInstId>(1500 + i));
        apps.push_back(app);
        appA.DependsOn(*app, utils::DependencyType::RUNNING);
        mfeHelper.addApp(app);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    for (auto app : apps)
    {
        std::vector<AppContainer*> expectedSpawns = {app};
        Start(*app, expectedSpawns);
    }

    for (uint32_t i = 0; i < MAX - 1; i++)
    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(*apps[i], expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(*apps[MAX - 1], expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }

    for (auto app : apps)
    {
        delete app;
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary: A needs too much app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartDependencyBoundary_TooMuchDependencies)
{
    constexpr uint32_t MAX = apl::MAX_SUPPORTED_DEPENDENCIES + 1;
    AppContainer appA(ConfiguredAppA);
    std::vector<AppContainer*> apps;

    mfeHelper.addApp(&appA);

    for (uint32_t i = 0; i < MAX; i++)
    {
        AppContainer* app = new AppContainer(static_cast<exm::AppInstId>(1500 + i));
        apps.push_back(app);
        appA.DependsOn(*app, utils::DependencyType::RUNNING);
        mfeHelper.addApp(app);
    }

    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

        VerifyAndClearAllExpectations();
    }

    for (auto app : apps)
    {
        delete app;
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary: Many app need A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartDependencyBoundary_ManyNeedA)
{
    constexpr uint32_t MAX = apl::MAX_SUPPORTED_RESOLVERS;
    AppContainer appA(ConfiguredAppA);
    std::vector<AppContainer*> apps;

    mfeHelper.addApp(&appA);

    for (uint32_t i = 0; i < MAX; i++)
    {
        AppContainer* app = new AppContainer(static_cast<exm::AppInstId>(1500 + i));
        apps.push_back(app);
        app->DependsOn(appA, utils::DependencyType::RUNNING);
        mfeHelper.addApp(app);
    }

    for (auto app : apps)
    {
        std::vector<AppContainer*> expectedSpawns;
        Start(*app, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }

    {
        ReportRunning(appA, apps);
    }

    for (auto app : apps)
    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(*app, expectedSpawns);
    }

    for (auto app : apps)
    {
        delete app;
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary: Too much app need A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartDependencyBoundary_TooMuchResolvers)
{
    constexpr uint32_t MAX = apl::MAX_SUPPORTED_RESOLVERS + 1;
    AppContainer appA(ConfiguredAppA);
    std::vector<AppContainer*> apps;

    mfeHelper.addApp(&appA);

    for (uint32_t i = 0; i < MAX; i++)
    {
        AppContainer* app = new AppContainer(static_cast<exm::AppInstId>(1500 + i));
        apps.push_back(app);
        app->DependsOn(appA, utils::DependencyType::RUNNING);
        mfeHelper.addApp(app);
    }

    for (auto app : apps)
    {
        std::vector<AppContainer*> expectedSpawns;
        Start(*app, expectedSpawns);
    }

    {
        StdReturnType rv = StdReturnType::OK;

        ExpectNoCriticalErrorReporting();
        ExpectNoApplicationErrorReporting();
        ExpectNoApplicationNotification();
        ExpectNoCallToIExecutor();

        rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
        ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

        VerifyAndClearAllExpectations();
    }

    for (auto app : apps)
    {
        delete app;
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary: Many app need A and A needs many app**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartDependencyBoundary_ManyResolversAndDependencies)
{
    constexpr uint32_t MAX_RESOLVERS = apl::MAX_SUPPORTED_RESOLVERS;
    constexpr uint32_t MAX_DEPENDENCIES = apl::MAX_SUPPORTED_DEPENDENCIES;
    AppContainer appA(ConfiguredAppA);
    std::vector<AppContainer*> ResolvedApps;
    std::vector<AppContainer*> ResolvingApps;

    mfeHelper.addApp(&appA);

    // fill the resolvers
    for (uint32_t i = 0; i < MAX_RESOLVERS; i++)
    {
        AppContainer* app = new AppContainer(static_cast<exm::AppInstId>(1500 + i));
        ResolvedApps.push_back(app);
        app->DependsOn(appA, utils::DependencyType::RUNNING);
        mfeHelper.addApp(app);
    }

    // fill the dependencies
    for (uint32_t i = 0; i < MAX_DEPENDENCIES; i++)
    {
        AppContainer* app = new AppContainer(static_cast<exm::AppInstId>(2500 + i));
        ResolvingApps.push_back(app);
        appA.DependsOn(*app, utils::DependencyType::RUNNING);
        mfeHelper.addApp(app);
    }

    // start the resolved apps
    for (auto app : ResolvedApps)
    {
        std::vector<AppContainer*> expectedSpawns;
        Start(*app, expectedSpawns);
    }

    // start appA
    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    // start the resolving apps
    for (auto app : ResolvingApps)
    {
        std::vector<AppContainer*> expectedSpawns = {app};
        Start(*app, expectedSpawns);
    }

    // all resolving app report running
    for (uint32_t i = 0; i < MAX_DEPENDENCIES - 1; i++)
    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(*ResolvingApps[i], expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(*ResolvingApps[MAX_DEPENDENCIES - 1], expectedSpawns);
    }

    // appA reports running
    {
        ReportRunning(appA, ResolvedApps);
    }

    for (auto app : ResolvedApps)
    {
        delete app;
    }

    for (auto app : ResolvingApps)
    {
        delete app;
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Circular dependency: A needs B, B needs A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartCircularDependency_AB)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appB.DependsOn(appA, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Circula dependency: A needs B, B needs C, C needs A**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartCircularDependency_ABC)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appB.DependsOn(appC, utils::DependencyType::RUNNING);
    appC.DependsOn(appA, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B and C Running, which both again need D Running / Stop dependency handling**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopWithRunningDependency_AneedsBandCNeedsD)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);
    AppContainer appD(ConfiguredAppD);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appA.DependsOn(appC, utils::DependencyType::RUNNING);

    appB.DependsOn(appD, utils::DependencyType::RUNNING);

    appC.DependsOn(appD, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);
    mfeHelper.addApp(&appD);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appD};
        Start(appD, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB, &appC};
        ReportRunning(appD, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appA};
        Stop(appA, expectedTerms);
    }

    {
        Stop(appB, expectNothing);
    }

    {
        Stop(appC, expectNothing);
    }

    {
        Stop(appD, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appB, &appC};
        ReportTerminating(appA);
        ReportTerminated(appA, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appB);
        ReportTerminated(appB, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appD};
        ReportTerminating(appC);
        ReportTerminated(appC, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appD);
        ReportTerminated(appD, expectNothing, expectNothing);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B and C Running, which both again need D Running / Stop dependency handling / Inverted order**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopWithRunningDependency_AneedsBandCNeedsDInverted)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);
    AppContainer appD(ConfiguredAppD);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appA.DependsOn(appC, utils::DependencyType::RUNNING);

    appB.DependsOn(appD, utils::DependencyType::RUNNING);

    appC.DependsOn(appD, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);
    mfeHelper.addApp(&appD);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appD};
        Start(appD, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB, &appC};
        ReportRunning(appD, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }

    {
        Stop(appD, expectNothing);
    }

    {
        Stop(appC, expectNothing);
    }

    {
        Stop(appB, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appA};
        Stop(appA, expectedTerms);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appB, &appC};
        ReportTerminating(appA);
        ReportTerminated(appA, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appC);
        ReportTerminated(appC, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appD};
        ReportTerminating(appB);
        ReportTerminated(appB, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appD);
        ReportTerminated(appD, expectNothing, expectNothing);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B and C Running, which both again need D Running / Stop dependency handling / Self-terminating**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopWithRunningDependency_AneedsBandCNeedsDSelfTerminatingA)
{
    AppContainer appA(ConfiguredAppA, true, true);
    AppContainer appB(ConfiguredAppB);
    AppContainer appC(ConfiguredAppC);
    AppContainer appD(ConfiguredAppD);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appA.DependsOn(appC, utils::DependencyType::RUNNING);

    appB.DependsOn(appD, utils::DependencyType::RUNNING);

    appC.DependsOn(appD, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);
    mfeHelper.addApp(&appD);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appD};
        Start(appD, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB, &appC};
        ReportRunning(appD, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }

    {
        ReportTerminated(appA, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appB};
        Stop(appB, expectedTerms);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appC};
        Stop(appC, expectedTerms);
    }

    {
        Stop(appD, expectNothing);
    }

    {
        ReportTerminating(appB);
        ReportTerminated(appB, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appD};
        ReportTerminating(appC);
        ReportTerminated(appC, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appD);
        ReportTerminated(appD, expectNothing, expectNothing);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B and C Running, which both again need D Running / Stop dependency handling / Non-Reporting**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopWithRunningDependency_AneedsBandCNeedsDNonReporting)
{
    AppContainer appA(ConfiguredAppA, false, false);
    AppContainer appB(ConfiguredAppB, false, false);
    AppContainer appC(ConfiguredAppC, false, false);
    AppContainer appD(ConfiguredAppD, false, false);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appA.DependsOn(appC, utils::DependencyType::RUNNING);

    appB.DependsOn(appD, utils::DependencyType::RUNNING);

    appC.DependsOn(appD, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);
    mfeHelper.addApp(&appD);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns, false);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appB, expectNothing, false);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appC, expectNothing, false);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB, &appC, &appD};
        Start(appD, expectedSpawns, true);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appC, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns;
        ReportRunning(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appA};
        Stop(appA, expectedTerms);
    }

    {
        Stop(appB, expectNothing);
    }

    {
        Stop(appC, expectNothing);
    }

    {
        Stop(appD, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appB, &appC};
        ReportTerminating(appA);
        ReportTerminated(appA, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appB);
        ReportTerminated(appB, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appD};
        ReportTerminating(appC);
        ReportTerminated(appC, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appD);
        ReportTerminated(appD, expectNothing, expectNothing);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B / Successive stop requests**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StopWithRunningDependency_AneedsBSuccessiveStopRequests)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        ReportRunning(appB, expectedSpawns);
    }

    {
        ReportRunning(appA, expectNothing);
    }

    {
        Stop(appB, expectNothing);
    }

    {
        Stop(appB, expectNothing, false, true);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appA};
        Stop(appA, expectedTerms);
    }

    {
        std::vector<AppContainer*> expectedTerms = {&appB};
        ReportTerminating(appA);
        ReportTerminated(appA, expectNothing, expectedTerms);
    }

    {
        ReportTerminating(appB);
        ReportTerminated(appB, expectNothing, expectNothing);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B (one shot) and C (one shot). B terminates before A can get started.**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependency_Aneeds1ShotBneeds1ShotCandBterminatesFirst)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB, true, true);
    AppContainer appC(ConfiguredAppC, true, true);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);
    appB.DependsOn(appC, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);
    mfeHelper.addApp(&appC);

    {
        std::vector<AppContainer*> expectedSpawns = {&appC};
        Start(appC, expectedSpawns);
    }

    {
        ReportRunning(appC, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        ReportRunning(appB, expectNothing);
    }

    {
        ReportTerminated(appB, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A needs B (one shot). B terminates before A gets started.**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, StartWithRunningDependencyAneedsOneShotBandBterminatesFirst)
{
    AppContainer appA(ConfiguredAppA);
    AppContainer appB(ConfiguredAppB, true, true);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        ReportRunning(appB, expectNothing);
    }

    {
        ReportTerminated(appB, expectNothing, expectNothing);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appA};
        Start(appA, expectedSpawns);
    }
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails for reporting process without dependencies**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, SpawnFailsForReportingProcess)
{
    AppContainer appA(ConfiguredAppA, true, false); // reporting, daemon

    mfeHelper.addApp(&appA);

    ExpectNoCriticalErrorReporting();

    EXPECT_CALL(executor, spawn(::testing::Eq(appA.appid), ::testing::Eq(appA.isReporting)))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(appError, report(::testing::_, ::testing::_, ::testing::_)).Times(0);

    EXPECT_CALL(
            appInstanceNotificator,
            AppInstStatusChanged(
                    ::testing::Eq(appA.appid),
                    ::testing::Eq(AppInstStatus::ERROR),
                    ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
            .Times(1);

    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(1);
    EXPECT_CALL(timeout, Cancel()).Times(1);

    auto rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails for non-reporting process without dependencies**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, SpawnFailsForNonReportingProcess)
{
    AppContainer appA(ConfiguredAppA, false, false); // non-reporting, daemon

    mfeHelper.addApp(&appA);

    ExpectNoCriticalErrorReporting();

    EXPECT_CALL(executor, spawn(::testing::Eq(appA.appid), ::testing::Eq(appA.isReporting)))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(appError, report(::testing::_, ::testing::_, ::testing::_)).Times(0);

    EXPECT_CALL(
            appInstanceNotificator,
            AppInstStatusChanged(
                    ::testing::Eq(appA.appid),
                    ::testing::Eq(AppInstStatus::ERROR),
                    ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
            .Times(1);

    EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(timeout, Cancel()).Times(0);

    auto rv = apl.StartAppInst(appA.appid, &appInstanceNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_StartStop_Dependencies_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails for non-reporting process after dependencies are met**
///
/// @endverbatim
/// @}
TEST_F(APL_StartStop_Dependencies_UT, SpawnFailsForNonReportingProcessWhileWaitingforDependency)
{
    AppContainer appA(ConfiguredAppA, false, false);
    AppContainer appB(ConfiguredAppB, true, false);

    appA.DependsOn(appB, utils::DependencyType::RUNNING);

    mfeHelper.addApp(&appA);
    mfeHelper.addApp(&appB);

    {
        std::vector<AppContainer*> expectedSpawns;
        Start(appA, expectedSpawns, false);
    }

    {
        std::vector<AppContainer*> expectedSpawns = {&appB};
        Start(appB, expectedSpawns);
    }

    {
        ExpectNoCriticalErrorReporting();

        // expect only one cancel timeout for B, but not for A as it is non-reporting
        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);
        EXPECT_CALL(timeout, Cancel()).Times(1);

        EXPECT_CALL(appError, report(::testing::_, ::testing::_, ::testing::_)).Times(0);

        EXPECT_CALL(executor, spawn(::testing::Eq(appA.appid), ::testing::Eq(appA.isReporting)))
                .Times(1)
                .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appA.appid),
                        ::testing::Eq(AppInstStatus::ERROR),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        EXPECT_CALL(
                appInstanceNotificator,
                AppInstStatusChanged(
                        ::testing::Eq(appB.appid),
                        ::testing::Eq(AppInstStatus::RUNNING),
                        ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS)))
                .Times(1);

        apl.running(appB.appid);

        VerifyAndClearAllExpectations();
    }
}
} // namespace testing
} // namespace exm
