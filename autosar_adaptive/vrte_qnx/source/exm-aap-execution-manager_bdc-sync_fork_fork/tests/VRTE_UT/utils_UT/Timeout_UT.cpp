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
/// @file      Timeout_UT.cpp
/// @brief     Unit tests for the Timeout class
/// @author    Arnaud Riess
//====================================================================================

#include "gtest/gtest.h"
#include "utils/Timeout.hpp"
#include "utils/StdReturnType.hpp"
#include <pthread.h>
#include "TestMacros.hpp"
#include "function_replacement/Time.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServices.hpp"

namespace exm
{
namespace testing
{
/// @brief   Fixture for unit testing of Timeout

/// @page Timeout_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Timeout_UT
///      :id: TS_UT_Timeout
///      :status: accepted
///      :tests: SC_EXM_UTILS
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
///         This unit test case is to verify the functionalities of Timeout class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Timeout class.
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
///      .. doxygenpage:: Timeout_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Timeout_UT
class Timeout_UT : public ::testing::Test
{
public:
    utils::Timeout timeout;
    Mock_ITimeoutServices services;
    Mock_ITimeoutNotificator notificator;
    utils::ITimeoutController& controller{timeout};

    void init()
    {
        controller.init(services);
    }
};

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start If Timeout Is Not Initialized**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartIfTimeoutIsNotInitialized)
{
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenLockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Get Time Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenGetTimeFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::OK));
    FailGetTimeIn(1);
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenUnlockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Interrupting Server Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsStartWhenInterruptingServerFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, InterruptServer()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Start(10u, notificator, nullptr));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel If Timeout Is Not Initialized**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCancelIfTimeoutIsNotInitialized)
{
    EXPECT_ERR(timeout.Cancel());
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCancelWhenLockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Cancel());
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCancelWhenUnlockingFails)
{
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(timeout.Cancel());
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Check If Timeout Is Not Initialized**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCheckIfTimeoutIsNotInitialized)
{
    utils::Time now;
    utils::Time min_abs_time;
    EXPECT_ERR(controller.Check(now, min_abs_time));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Check When Locking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCheckWhenLockingFails)
{
    utils::Time now;
    utils::Time min_abs_time;
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(controller.Check(now, min_abs_time));
}

/// @page Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Check When Unlocking Fails**
///
/// @endverbatim
/// @}
TEST_F(Timeout_UT, FailsCheckWhenUnlockingFails)
{
    utils::Time now;
    utils::Time min_abs_time;
    init();
    EXPECT_CALL(services, Lock()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(services, Unlock()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(controller.Check(now, min_abs_time));
}

} // namespace testing
} // namespace exm
