//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "CycleTimeValidator.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "posix/MockOsClockInterface.hpp"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;

/// @brief To compare two struct timespec objects for equality
///
/// @details Used for comparison of two struct timespec objects
/// within GTest: e.g. EXPECT_EQ(timespec1, timespec2)
/// @remark Must be placed outside of any nested namespace
bool operator==(const struct timespec& a, const struct timespec& b)
{
    return (a.tv_sec == b.tv_sec) && (a.tv_nsec == b.tv_nsec);
}

namespace tests
{
namespace unittests
{

/// @brief Unit Test of CycleTimeValidator class
///
/// @page CycleTimeValidatorUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CycleTimeValidator_UT
///      :id: TS_CLASS_CYCLETIMEVALIDATOR
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///
///      **Test Scope**
///
///          This unit test suite is used to verify the specified functional behavior of `CycleTimeValidator` class.
///
///      **Test Design**
///
///      Base for all tests is:
///
///      .. doxygenclass:: tests::unittests::CycleTimeValidator_UT
///        :members:
///        :protected-members:
///        :private-members:
///        :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: CycleTimeValidatorUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class CycleTimeValidator_UT : public ::testing::Test
{
protected:
    /// @brief Unit under test (UUT)
    bosch::vrte::saf::timers::CycleTimeValidator uut_{};
};

/// @page CycleTimeValidatorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that maximum cycle time is returned**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Invoke limitToMaxCycleTime() with a configured    | 50                                       |
/// |          | value smaller than the maximum                    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Invoke limitToMaxCycleTime() with a configured    | 1000                                     |
/// |          | value larger than the maximum                     |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimeValidator_UT, limitCycleTime)
{
    {
        const int64_t configuredCycleTime{50};
        const int64_t maxCycleTime{1000};

        EXPECT_EQ(50, uut_.limitToMaxCycleTime(configuredCycleTime, maxCycleTime));
    }
    {
        const int64_t configuredCycleTime{5000};
        const int64_t maxCycleTime{1000};

        EXPECT_EQ(1000, uut_.limitToMaxCycleTime(configuredCycleTime, maxCycleTime));
    }
}

/// @page CycleTimeValidatorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that the cycle time will be adjusted as specified based on the clock accuracy**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a system clock mock                        |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | mock clockGetRes shall return -1                  |                                          |
/// |          | (not able to get the clock resolution)            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke adjustCycleTimeOnClockAccuracy()           | -1 (a negative value for error shall be  |
/// |          |                                                   | returned, as receiving the clock         |
/// |          |                                                   | failed                                   |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Set the mock's return value for                   |                                          |
/// |          | receiving the clock resolution to zero (success)  |                                          |
/// |          | The value of the timespec object returned as      |                                          |
/// |          | first parameter shall return a timespec struct    |                                          |
/// |          | set to 5 nanoseconds for the tv_nsec element      |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Invoke adjustCycleTimeOnClockAccuracy()           | 10 (configured cycle time is taken over) |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  6       | Set the mock's return value for                   |                                          |
/// |          | receiving the clock resolution to zero (success)  |                                          |
/// |          | The value of the timespec object returned as      |                                          |
/// |          | first parameter shall return a timespec struct    |                                          |
/// |          | set to 100 nanoseconds for the tv_nsec element    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  7       | Invoke adjustCycleTimeOnClockAccuracy()           | 100 (clock accuracy is taken over)       |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimeValidator_UT, adjustCycleTimeOnClockAccuracy)
{
    MockOsClockInterface mock_clock;
    EXPECT_CALL(mock_clock, clockGetRes(_, _)).WillRepeatedly(Return(-1));

    {
        const int64_t period{uut_.adjustCycleTimeOnClockAccuracy(10, mock_clock)};
        EXPECT_EQ(-1, period);
    }

    EXPECT_CALL(mock_clock, clockGetRes(_, _)).WillOnce(DoAll(SetArgPointee<1>(timespec{0, 5}), Return(0)));
    {
        const int64_t period = uut_.adjustCycleTimeOnClockAccuracy(10, mock_clock);
        EXPECT_EQ(10, period);
    }

    EXPECT_CALL(mock_clock, clockGetRes(_, _)).WillOnce(DoAll(SetArgPointee<1>(timespec{0, 100}), Return(0)));
    {
        const int64_t period = uut_.adjustCycleTimeOnClockAccuracy(10, mock_clock);
        EXPECT_EQ(100, period);
    }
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
