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
/// @file      TimeoutServerServerLock_UT.cpp
/// @brief     Unit tests for the TimeoutServer class
/// @author    Adrian Pass
//====================================================================================

#include "gtest/gtest.h"
#include "utils/TimeoutServer.hpp"
#include "utils/StdReturnType.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include <pthread.h>
#include "TestMacros.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Time.hpp"

namespace exm
{
namespace testing
{
static constexpr uint32_t MAXTIMEOUTS = 100;
static constexpr uint32_t POLLING_MS = 200;
/// @brief   Fixture for additional unit testing of TimeoutServer

/// @page TimeoutServerLock_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  TimeoutServerLock_UT
///      :id: TS_UT_TimeoutServerLock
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
///         This unit test case is to verify functionalities of TimeoutServer class where locking fails.
///
///      **Test Design**
///
///         Google test with mocked interfaces for TimeoutServer class.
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
///      .. doxygenpage:: TimeoutServerLock_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    TimeoutServerLock_UT
class TimeoutServerLock_UT : public ::testing::Test
{
public:
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
    utils::IThread& thread{timeoutServer};
    Mock_ITimeoutNotificator notificator;
};

class FakeNotificator : public utils::ITimeoutNotificator
{
public:
    virtual void TimeoutNotification(void*) override {}
};

/// @page TimeoutServerLock_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Routine When Get Time Fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServerLock_UT, FailsRoutineWhenGetTimeFails)
{
    FailGetTimeIn(1);
    thread.routine();
}

/// @page TimeoutServerLock_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Routine When Incrementing Expectations Fail Due To The Lock Failing**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServerLock_UT, FailsRoutineWhenIncrementingExpectationsFailDueToTheLockFailing)
{
    // We use a fake notificator instead of a mock here as the mock interferes
    // with the locking failure we are trying to produce as GMock internally
    // uses locks too.
    FakeNotificator fakeNotificator;
    utils::ITimeout* timeout;
    ASSERT_OK(timeoutServer.Start());
    ASSERT_OK(timeoutServer.GetNew(timeout));
    ASSERT_OK(timeoutServer.cancel());
    ASSERT_OK(timeoutServer.Join());
    ASSERT_NE(timeout, nullptr);
    ASSERT_OK(timeout->Start(0u, fakeNotificator, nullptr));
    FailLockingIn(3);
    thread.routine();
}

/// @page TimeoutServerLock_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Routine When Timeout Check Fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServerLock_UT, FailsRoutineWhenTimeoutCheckFails)
{
    utils::ITimeout* timeout;
    ASSERT_OK(timeoutServer.Start());
    ASSERT_OK(timeoutServer.GetNew(timeout));
    ASSERT_OK(timeoutServer.cancel());
    ASSERT_OK(timeoutServer.Join());
    ASSERT_NE(timeout, nullptr);
    ASSERT_OK(timeout->Start(0u, notificator, nullptr));
    FailLockingIn(1);
    thread.routine();
}

} // namespace testing
} // namespace exm
