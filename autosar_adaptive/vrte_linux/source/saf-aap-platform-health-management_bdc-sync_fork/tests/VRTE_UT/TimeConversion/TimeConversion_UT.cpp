//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte;
using namespace bosch::vrte::saf::timers;

namespace tests
{
namespace unittests
{
namespace timeconversion_ut
{
/// @brief Unit Test of TimeConversion class
///
/// @page TimeConversionUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TimeConversion_UT
///      :id: TS_CLASS_TIME-CONVERSION
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///
///      **Test Scope**
///
///          This unit test case is to verify the time conversion APIs
///
///      **Test Design**
///
///          Google test with mocked interfaces for TimeConversion class.
///
///      **Test cases**
///
///      .. doxygenpage:: TimeConversionUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class TimeConversion_UT : public ::testing::Test
{
public:
    TimeConversion_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~TimeConversion_UT()
    {
    }
};

/// @page TimeConversionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify convertMilliSecToNanoSec method by passing different millisecond inputs**
///
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                       |    Expected Result                         |
/// +==========+==========================================================+============================================+
/// |  1       |Test with a normal millisecond value (100.01)             |nanosecond value = 100010000                |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  2       |Test with input millisecond value greater than UINT_MAX   |nanosecond value = 18446744073709551615     |
/// |          |such as (18446744073709551615.0 + 1234.5)                 |                                            |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  3       |Test with input millisecond value as a negative value     |nanosecond value = 0                        |
/// |          |such as (-10.0203)                                        |                                            |
/// +----------+----------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(TimeConversion_UT, ValidateConvertMillisecToNanosec)
{
    NanoSecondType returnedNanoSeconds;

    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(100.01);

    EXPECT_EQ(returnedNanoSeconds, 100010000);

    // Pass value greater than UINT_MAX as input
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(18446744073709551615.0 + 1234.5);

    EXPECT_EQ(returnedNanoSeconds, 18446744073709551615U);

    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(-10.0203);

    EXPECT_EQ(returnedNanoSeconds, 0);
}

/// @page TimeConversionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify convertNanoSecToMilliSec method by passing different nanosecond inputs**
///
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                       |    Expected Result                         |
/// +==========+==========================================================+============================================+
/// |  1       |Test with a normal nanosecond value (100010000)           |millisecond value = 100.01                  |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  2       |Test with zero input nanosecond                           |millisecond value = 0                       |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  3       |Test with max value of nanosecond                         |millisecond value = 1.84467e+13             |
/// +----------+----------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(TimeConversion_UT, ValidateConvertNanoSecToMilliSec)
{
    double returnedMilliSeconds;

    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(100010000U);

    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 100.01);

    // Passed value is 0
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(0U);

    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 0.0);

    // Passed value is UINT64_MAX
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(UINT64_MAX);

    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 18446744073709.551);
}

}  // namespace timeconversion_ut 
}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    // Run all tests
    retval = RUN_ALL_TESTS();
    return retval;
}