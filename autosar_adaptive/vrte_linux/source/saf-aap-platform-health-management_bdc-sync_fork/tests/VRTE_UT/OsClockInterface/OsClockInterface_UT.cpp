//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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
///      :id: TS_CLASS_OSCLOCKINTERFACE
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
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
    EXPECT_EQ(0, sut_.clockGetTime(CLOCK_MONOTONIC, &ts));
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
    EXPECT_EQ(0, sut_.clockGetRes(CLOCK_MONOTONIC, &ts));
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
    ASSERT_EQ(0, sut_.clockGetTime(CLOCK_MONOTONIC, &deadline));
    EXPECT_EQ(0, sut_.clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline, NULL));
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
