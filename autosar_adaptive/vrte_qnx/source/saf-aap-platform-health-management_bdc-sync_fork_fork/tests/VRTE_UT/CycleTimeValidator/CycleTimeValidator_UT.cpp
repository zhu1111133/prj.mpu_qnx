//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) 2021 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "CycleTimeValidator.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "posix/MockOsClockInterface.hpp"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;

using namespace bosch::vrte::saf::timers;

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
///      :id: TS_UT_CYCLETIMEVALIDATOR
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///      :tags:
///         test_equi_class,
///         test_interface,
///         test_fault_inj,
///         test_boundary,
///         no_test_req_based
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
///      **Test Method Rationales**
///
///          As there are no dedicated requirements for this data structure, requirements based testing method is not
///          applicable.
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
/// |  5       | Invoke adjustCycleTimeOnClockAccuracy(10)         | 10 (configured cycle time is taken over) |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  6       | Set the mock's return value for                   |                                          |
/// |          | receiving the clock resolution to zero (success)  |                                          |
/// |          | The value of the timespec object returned as      |                                          |
/// |          | first parameter shall return a timespec struct    |                                          |
/// |          | set to 100 nanoseconds for the tv_nsec element    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  7       | Invoke adjustCycleTimeOnClockAccuracy(10)         | 100 (clock accuracy is taken over)       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  8       | Set the mock's return value for                   |                                          |
/// |          | receiving the clock resolution to zero (success)  |                                          |
/// |          | The value of the timespec object returned as      |                                          |
/// |          | first parameter shall return a timespec struct    |                                          |
/// |          | set to 2000 nanoseconds for the tv_nsec element   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  9       | Invoke adjustCycleTimeOnClockAccuracy(INT64_MAX)  | INT64_MAX (clock accuracy is taken over) |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  10      | Set the mock's return value for                   |                                          |
/// |          | receiving the clock resolution to zero (success)  |                                          |
/// |          | The value of the timespec object returned as      |                                          |
/// |          | first parameter shall return a timespec struct    |                                          |
/// |          | set to 1 nanoseconds for the tv_nsec element      |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  11      | Invoke adjustCycleTimeOnClockAccuracy(INT64_MIN)  | 1 (clock accuracy is taken over)         |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimeValidator_UT, adjustCycleTimeOnClockAccuracy)
{
    MockOsClockInterface mock_clock;
    EXPECT_CALL(mock_clock, clockGetRes(_)).WillRepeatedly(Return(-1));

    {
        const int64_t period{uut_.adjustCycleTimeOnClockAccuracy(10, mock_clock)};
        EXPECT_EQ(-1, period);
    }

    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(timespec{0, 5}), Return(0)));
    {
        const int64_t period = uut_.adjustCycleTimeOnClockAccuracy(10, mock_clock);
        EXPECT_EQ(10, period);
    }

    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(timespec{0, 100}), Return(0)));
    {
        const int64_t period = uut_.adjustCycleTimeOnClockAccuracy(10, mock_clock);
        EXPECT_EQ(100, period);
    }

    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(timespec{0, 2000}), Return(0)));
    {
        const int64_t period = uut_.adjustCycleTimeOnClockAccuracy(INT64_MAX, mock_clock);
        EXPECT_EQ(INT64_MAX, period);
    }

    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(timespec{0, 1}), Return(0)));
    {
        const int64_t period = uut_.adjustCycleTimeOnClockAccuracy(INT64_MIN, mock_clock);
        EXPECT_EQ(1, period);
    }
}

/// @page CycleTimeValidatorUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify clock accuracy of get clock resolution**
///
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                       |    Expected Result                         |
/// +==========+==========================================================+============================================+
/// |  1       |Test with a timespec nanosecond value (100)               |nanosecond value = -1                       |
/// |          | (mock clockGetRes shall return -1)                       | (get clock res error)                      |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  2       |Test with timespec nanosecond value 0,100                 |nanosecond value = 0, 100                   |
/// |          | (mock clockGetRes shall return 0)                        |                                            |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  3       |Test with timespec nanosecond <timespec::tv_nsec>max()    |nanosecond value = <timespec::tv_nsec>max() |
/// |          | (mock clockGetRes shall return 0)                        |                                            |
/// +----------+----------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimeValidator_UT, getMonotonicClockAccuracy)
{
    MockOsClockInterface mock_clock;
    struct timespec clockRes;
    // 1
    clockRes.tv_sec = 0;
    clockRes.tv_nsec = 100;
    EXPECT_CALL(mock_clock, clockGetRes(_)).WillRepeatedly(Return(-1));
    EXPECT_EQ(-1, CycleTimeValidator::getMonotonicClockAccuracy(mock_clock));
    // 2
    clockRes.tv_sec = 1;
    clockRes.tv_nsec = 0;
    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(clockRes), Return(0)));
    EXPECT_EQ(clockRes.tv_nsec, CycleTimeValidator::getMonotonicClockAccuracy(mock_clock));

    clockRes.tv_sec = 20;
    clockRes.tv_nsec = 100;
    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(clockRes), Return(0)));
    EXPECT_EQ(clockRes.tv_nsec, CycleTimeValidator::getMonotonicClockAccuracy(mock_clock));
    // 3
    clockRes.tv_sec = 10;
    clockRes.tv_nsec = std::numeric_limits<decltype(timespec::tv_nsec)>::max();
    EXPECT_CALL(mock_clock, clockGetRes(_)).WillOnce(DoAll(SetArgPointee<0>(clockRes), Return(0)));
    EXPECT_EQ(clockRes.tv_nsec, CycleTimeValidator::getMonotonicClockAccuracy(mock_clock));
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
