//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
/// @copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include "OsClockInterface.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::_;
using ::testing::Return;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of OsClockInterface class
///
/// @page OsClockInterfaceUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: OsClockInterface_UT
///      :id: TS_UT_OSCLOCKINTERFACE
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///      :tags:
///         no_test_req_based,
///         no_test_boundary,
///         no_test_equi_class,
///         test_interface,
///         no_test_fault_inj
///
///      **Test Scope**
///
///          This unit test suite is used to verify the specified functional behavior of `OsClockInterface` class.
///
///      **Test Design**
///
///      Base for all tests is:
///
///      .. doxygenclass:: tests::unittests::OsClockInterface_UT
///        :members:
///        :protected-members:
///        :private-members:
///        :project: Platform_Health_Management
///
///      **Test Method Rationales**
///
///         As there are no dedicated requirements for this clock abstraction, requirements based testing method is not
///         applicable. This clock abstraction is only a wrapper around POSIX system calls, there is no additional logic
///         to test. Therefore, neither boundary testing nor equivalence class testing can be applied.
///
///      **Test cases**
///
///      .. doxygenpage:: OsClockInterfaceUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class OsClockInterface_UT : public ::testing::Test
{
protected:
    /// @brief unit under test (UUT) is bosch::vrte::saf::timers::OsClockInterface
    bosch::vrte::saf::timers::OsClockInterface sut_{};
};

/// @page OsClockInterfaceUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that clockGetTime() invokes the POSIX free system call clock_gettime() by default as it would be
/// invoked from the productive embedded code.**
///
/// @endverbatim
/// @}
TEST_F(OsClockInterface_UT, clockGetTime)
{
    struct timespec ts
    {
    };
    EXPECT_EQ(0, sut_.clockGetTime(&ts));
}

/// @page OsClockInterfaceUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that clockGetRes() calls the POSIX free system call clock_getres() by default as it would be
/// invoked from the productive embedded code.**
///
/// @endverbatim
/// @}
TEST_F(OsClockInterface_UT, clockGetRes)
{
    struct timespec ts
    {
    };
    EXPECT_EQ(0, sut_.clockGetRes(&ts));
}

/// @page OsClockInterfaceUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that clockNanosleep() calls the POSIX free system call clock_nanosleep() by default as it would
/// be invoked from the productive embedded code.**
///
/// @endverbatim
/// @}
TEST_F(OsClockInterface_UT, clockNanosleep)
{
    struct timespec deadline
    {
    };
    ASSERT_EQ(0, sut_.clockGetTime(&deadline));
    EXPECT_EQ(0, sut_.clockNanosleep(TIMER_ABSTIME, &deadline, NULL));
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
