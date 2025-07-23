//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <limits>

#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::TestWithParam;
using ::testing::Values;

using namespace bosch::vrte;
using namespace bosch::vrte::saf::timers;

namespace tests
{
namespace unittests
{
// clang-format off
/// @brief Unit Test of TimeConversion class
///
/// @page TimeConversionUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TimeConversion_UT
///      :id: TS_UT_TIME-CONVERSION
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
///          This unit test case is to verify the time conversion APIs
///
///      **Test Design**
///
///          Google test with mocked interfaces for TimeConversion class.
///
///      **Test Method Rationales**
///
///          As there are no dedicated requirements for time conversions, requirements based testing method is not
///          applicable.
///
///        +----------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | Method                     | Test Method     | Details                           | Test case reference                                             |
///        +============================+=================+===================================+=================================================================+
///        | convertToNanoSec()         | Boundary,       | | - Success                       | | `ValidateConvertToNanoSec`_                                   |
///        |                            | Fault Injection,| |   - min: 0                      | |                                                               |
///        |                            | Interface,      | |   - mid: 3.001s, 0.001s         | |                                                               |
///        |                            | Equivalence     | |   - max: <long>max() of ns      | |                                                               |
///        |                            |                 | | - Failure:                      | | `ValidateConvertToNanoSec`_                                   |
///        |                            |                 | |   - less than zero              | |                                                               |
///        |                            |                 | |   - <long>max() of sec          | |                                                               |
///        +----------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | convertMilliSecToNanoSec() | Interface,      | | - Success                       | | `ValidateConvertMillisecToNanosec`_                           |
///        |                            | Fault Injection,| |   - min: 0                      | |                                                               |
///        |                            | Boundary,       | |   - mid: 100.01                 | |                                                               |
///        |                            | Equivalence,    | |   - max: UINT64_MAX / 1000000ns | |                                                               |
///        |                            |                 | | - Failure:                      | | `ValidateConvertMillisecToNanosec`_                           |
///        |                            |                 | |   - less than zero              | |                                                               |
///        |                            |                 | |   - greater than                | |                                                               |
///        |                            |                 | |     UINT64_MAX / 1000000ns      | |                                                               |
///        +----------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | convertNanoSecToMilliSec() | Interface,      | | - Success                       | | `ValidateConvertNanoSecToMilliSec`_                           |
///        |                            | Equivalence,    | |   - min: 0                      | |                                                               |
///        |                            | Boundary        | |   - mid: 100010000U             | |                                                               |
///        |                            |                 | |   - max: UINT64_MAX             | |                                                               |
///        +----------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: TimeConversionUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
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
/// **Test case: Verify ConvertToNanoSec method by passing different timespec inputs**
/// _`ValidateConvertToNanoSec`
///
/// ========= ================================================= =============================
/// Test Step         Description                                    Expected Result
/// ========= ================================================= =============================
///    1       sec: 3, nsec: 1000000                            nsec: 3000000000U + 1000000U
///    2       sec: 0, nsec: 1000000                            nsec: 1000000U
///    3       sec: 3, nsec: 0                                  nsec: 3000000000U
///    4       sec: <timespec::tv_sec>min(), nsec: 0            nsec: 0U
///    5       sec: 0, nsec: <timespec::tv_nsec>min()           nsec: 0U
///    6       sec: <timespec::tv_sec>max(), nsec: 0            nsec: 0U
///    7       sec: 0, nsec: <timespec::tv_nsec>max()           nsec: <long>max()
///    8       sec: 10000000000, nsec: <timespec::tv_nsec>max() nsec: 0U
/// ========= ================================================= =============================
///
/// @endverbatim
/// @}
class TimeConversion_UT_Parameterized : public ::testing::TestWithParam<std::tuple<timespec, uint64_t>>
{
};

TEST_P(TimeConversion_UT_Parameterized, ValidateConvertToNanoSec)
{
    NanoSecondType returnedNanoSeconds;
    returnedNanoSeconds = TimeConversion::convertToNanoSec(std::get<0>(GetParam()));
    EXPECT_EQ(returnedNanoSeconds, (std::get<1>(GetParam())));
}

INSTANTIATE_TEST_CASE_P(
    ConvertToNanoSecTests, TimeConversion_UT_Parameterized,
    ::testing::Values(std::make_tuple((timespec){3, 1000000}, static_cast<NanoSecondType>(3000000000U + 1000000U)),
                      std::make_tuple((timespec){0, 1000000}, 1000000U), std::make_tuple((timespec){3, 0}, 3000000000U),
                      std::make_tuple((timespec){std::numeric_limits<decltype(timespec::tv_sec)>::min(), 0}, 0U),
                      std::make_tuple((timespec){0, std::numeric_limits<decltype(timespec::tv_nsec)>::min()}, 0U),
                      std::make_tuple((timespec){std::numeric_limits<decltype(timespec::tv_sec)>::max(), 0}, 0U),
                      std::make_tuple((timespec){0, std::numeric_limits<decltype(timespec::tv_nsec)>::max()},
                                      std::numeric_limits<long>::max()),
                      std::make_tuple((timespec){10000000000, std::numeric_limits<decltype(timespec::tv_nsec)>::max()},
                                      0U)));

/// @page TimeConversionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify convertMilliSecToNanoSec method by passing different millisecond inputs**
/// _`ValidateConvertMillisecToNanosec`
///
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                       |    Expected Result                         |
/// +==========+==========================================================+============================================+
/// |  1       |Test with a normal millisecond value (o)                  |nanosecond value = 0                        |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  2       |Test with a normal millisecond value (1)                  |nanosecond value = 1000000                  |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  3       |Test with a normal millisecond value (100.01)             |nanosecond value = 100010000                |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  4       |Test with a normal millisecond value(UINT64_MAX/1000000ns)|nanosecond value = UINT64_MAX               |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  5       |Test with input millisecond value greater than UINT64_MAX |nanosecond value = UINT64_MAX               |
/// |          |such as (UINT64_MAX + 1234.5)                             |                                            |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  6       |Test with input millisecond value as a negative value     |nanosecond value = 0                        |
/// |          |such as (-10.0203)                                        |                                            |
/// +----------+----------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(TimeConversion_UT, ValidateConvertMillisecToNanosec)
{
    NanoSecondType returnedNanoSeconds;

    // 1
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(0);
    EXPECT_EQ(returnedNanoSeconds, 0);

    // 2
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(1);
    EXPECT_EQ(returnedNanoSeconds, 1000000);

    // 3
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(100.01);
    EXPECT_EQ(returnedNanoSeconds, 100010000);

    // 4
    double nanoSeconds = static_cast<double>(std::numeric_limits<NanoSecondType>::max()) / 1000000.0;
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(nanoSeconds);
    EXPECT_EQ(returnedNanoSeconds, UINT64_MAX);

    // 5
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(static_cast<double>(UINT64_MAX) + 1234.5);
    EXPECT_EQ(returnedNanoSeconds, UINT64_MAX);

    // 6
    returnedNanoSeconds = TimeConversion::convertMilliSecToNanoSec(-10.0203);
    EXPECT_EQ(returnedNanoSeconds, 0);
}

/// @page TimeConversionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify convertNanoSecToMilliSec method by passing different nanosecond inputs**
/// _`ValidateConvertNanoSecToMilliSec`
///
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                       |    Expected Result                         |
/// +==========+==========================================================+============================================+
/// |  1       |Test with a normal nanosecond value (100010000)           |millisecond value = 100.01                  |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  2       |Test with zero input nanosecond                           |millisecond value = 0                       |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  3       |Test with 1 nanosecond                                    |millisecond value = 0.000001                |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  4       |Test with 1000000U nanosecond                             |millisecond value = 1                       |
/// +----------+----------------------------------------------------------+--------------------------------------------+
/// |  5       |Test with max value of nanosecond                         |millisecond value = 1.84467e+13             |
/// +----------+----------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(TimeConversion_UT, ValidateConvertNanoSecToMilliSec)
{
    double returnedMilliSeconds{0};
    // 1
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(100010000U);
    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 100.01);

    // 2
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(0U);
    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 0.0);

    // 3
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(1U);
    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 0.000001);

    // 4
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(1000000U);
    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 1);

    // 5
    returnedMilliSeconds = TimeConversion::convertNanoSecToMilliSec(std::numeric_limits<NanoSecondType>::max());
    EXPECT_DOUBLE_EQ(returnedMilliSeconds, 18446744073709.551);
}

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