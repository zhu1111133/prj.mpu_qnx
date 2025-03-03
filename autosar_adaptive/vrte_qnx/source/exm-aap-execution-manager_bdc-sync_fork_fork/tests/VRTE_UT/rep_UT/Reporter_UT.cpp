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
/// @file      Reporter_UT.cpp
/// @brief     Unit tests for the Reporter class
/// @author    David Sperber
//====================================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "rep/Reporter.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IMutex.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Mutex.hpp"

namespace exm
{
namespace rep
{
bool error_critical_called = false;
bool error_app_called = false;

void ErrorCritical(ICriticalError::CriticalError errortype, utils::IMutex& fdlock)
{
    (void)errortype; // suppress unused variable warning
    (void)fdlock;    // suppress unused variable warning
    error_critical_called = true;
}

void ErrorApp(IApplicationError::ApplicationError errortype, AppInstId appid, const void* const errordata, utils::IMutex& fdlock)
{
    (void)errortype; // suppress unused variable warning
    (void)appid;     // suppress unused variable warning
    (void)errordata; // suppress unused variable warning
    (void)fdlock;    // suppress unused variable warning
    error_app_called = true;
}
} // namespace rep
namespace testing
{

/// @brief Fixture for Reporter unit testing
///
/// @page Reporter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Reporter_UT
///      :id: TS_UT_Reporter
///      :status: accepted
///      :tests:
///         SC_EXM_REP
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
///         This component test is focusing on Reporterss.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Reporter_UT class.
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
///      .. doxygenpage:: Reporter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Reporter_UT
class Reporter_UT : public ::testing::Test
{
public:
    Mock_IExecInstanceStaticDataAccessor accessor_mock;
    utils::Mutex lock;
    rep::Reporter rep{accessor_mock, lock};

    virtual void SetUp()
    {
        // return OK to reach else block in report function
        EXPECT_CALL(accessor_mock, GetExecutableName(AppInstId::FIRST_VALID_ID, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));
        // return !OK to reach if block in report function
        EXPECT_CALL(accessor_mock, GetExecutableName(AppInstId::INVALID, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));
    }
};

/// @page Reporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing, no error expected**
///
/// @endverbatim
/// @}
TEST_F(Reporter_UT, DoNothing)
{
    // do nothing, appart of calling the constructor/destructor
}

/// @page Reporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Checks critical error report**
///
/// @endverbatim
/// @}
TEST_F(Reporter_UT, CheckCriticalError)
{

    rep.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::GENERAL_ERROR), "GENERAL_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::INVALID_ARGUMENT), "INVALID_ARGUMENT");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::INVALID_STATE);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::INVALID_STATE), "INVALID_STATE");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::MUTEX_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::MUTEX_ERROR), "MUTEX_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE), "OUT_OF_RESOURCE");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::POSIX_ERROR), "POSIX_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::SERVICE_ERROR), "SERVICE_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::STARTUP_ERROR);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::STARTUP_ERROR), "STARTUP_ERROR");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(rep::ICriticalError::CriticalError::TIMEOUT);
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(rep::ICriticalError::CriticalError::TIMEOUT), "TIMEOUT");
    ASSERT_TRUE(rep::error_critical_called);

    rep.report(static_cast<rep::ICriticalError::CriticalError>(9));
    ASSERT_STREQ(exm::rep::ICriticalError::errorToString(static_cast<rep::ICriticalError::CriticalError>(9)), "Unknown Error");
    ASSERT_TRUE(rep::error_critical_called);
}

/// @page Reporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Checks application error report**
///
/// @endverbatim
/// @}
TEST_F(Reporter_UT, CheckAppError)
{
    const void* const errordata = nullptr;

    rep.report(rep::IApplicationError::ApplicationError::GENERAL_ERROR, AppInstId::INVALID, errordata);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::GENERAL_ERROR), "GENERAL_ERROR");
    ASSERT_FALSE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::GENERAL_ERROR, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::GENERAL_ERROR), "GENERAL_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::ENTER_TIMEOUT, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::ENTER_TIMEOUT), "ENTER_TIMEOUT");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::EXIT_TIMEOUT, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::EXIT_TIMEOUT), "EXIT_TIMEOUT");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(
            rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION),
            "UNEXPECTED_TERMINATION");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(
            rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR),
            "CHANGE_TO_RUNNING_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(
            rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR),
            "CHANGE_TO_TERMINATING_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(
            rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR),
            "TERMINATE_TIMEOUT_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::TERMINATE_ERROR, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::TERMINATE_ERROR), "TERMINATE_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(rep::IApplicationError::ApplicationError::FATAL_ERROR, AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(rep::IApplicationError::ApplicationError::FATAL_ERROR), "FATAL_ERROR");
    ASSERT_TRUE(rep::error_app_called);

    rep.report(static_cast<rep::IApplicationError::ApplicationError>(9), AppInstId::FIRST_VALID_ID, nullptr);
    ASSERT_STREQ(rep::IApplicationError::errorToString(static_cast<rep::IApplicationError::ApplicationError>(9)), "Unknown Error");
    ASSERT_TRUE(rep::error_app_called);
}

} // namespace testing
} // namespace exm
