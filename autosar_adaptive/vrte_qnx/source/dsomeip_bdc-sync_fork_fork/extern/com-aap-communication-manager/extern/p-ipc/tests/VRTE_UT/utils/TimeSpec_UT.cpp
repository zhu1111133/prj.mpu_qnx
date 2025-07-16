//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#define private public
#include "pipc/utils/TimeSpec.hpp"
#undef private

#include <chrono>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace testing;
using namespace pipc;
using namespace utils;

using namespace std::chrono_literals;

namespace test
{
namespace utils_ut
{
/// @defgroup TimeSpec_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TimeSpec_UT
///     :id: TS_UT_TimeSpec
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of TimeSpec.
///
///     **Test Design**
///
///         Construct a new TimeSpec instance, call its methods, and check the results.
///
///     .. doxygengroup:: TimeSpec_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class TimeSpec_UT : public ::testing::Test
{
public:
    TimeSpec_UT()
    {
    }

    /** @brief Unit Under Test. */
    TimeSpec timeSpec;
};

/**
 * @test Calls to wait.
 */
TEST_F(TimeSpec_UT, Constructor_Destructor)
{
    // initCurrentTime calls setCurrentTime which is throwable. See corresponding test for more details.
    EXPECT_NO_THROW(TimeSpec tm1{true});
    TimeSpec tm2{false};
}

/// @addtogroup TimeSpec_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the maximum value of tv_sec**
///
/// **Test Steps**
///  1. Set tv_sec to the maximum value and tv_nsec to 0.
///  2. Call incr.
///  3. Verify the result.
///
/// **Expected Result:**
///  1. It completes without error.
///  2. Set the maximum value to the tv_sec variable.
///
/// @endverbatim
TEST_F(TimeSpec_UT, incrS_checkMaximumValue)
{
    timeSpec.time_ = {std::numeric_limits<time_t>::max(), 0};
    timeSpec.incr(1s);
    EXPECT_EQ(timeSpec.time_.tv_sec, std::numeric_limits<time_t>::max());
    EXPECT_EQ(timeSpec.time_.tv_nsec, 0);
}

/**
 * @test test incr function with seconds
 */
TEST_F(TimeSpec_UT, incrS)
{
    timeSpec.time_ = {0, 0};
    timeSpec.incr(1000000000s);
    EXPECT_EQ(timeSpec.time_.tv_sec, 1000000000);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 0);

    timeSpec.time_ = {3, 500};
    timeSpec.incr(1s);
    EXPECT_EQ(timeSpec.time_.tv_sec, 4);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 500);

    timeSpec.time_ = {2000, 99999};
    timeSpec.incr(0s);
    EXPECT_EQ(timeSpec.time_.tv_sec, 2000);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 99999);
}

/// @addtogroup TimeSpec_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the maximum values of tv_sec and tv_nsec**
///
/// **Test Steps**
///  1. Set tv_sec to 0 and tv_nsec to 1000000000.
///  2. Call incr.
///  3. Verify the result.
///  4. Set tv_sec and tv_nsec to 999999999 for the next test.
///  5. Call incr.
///  6. Verify the result.
///  7. Set tv_sec to the maximum value and tv_nsec to 999999999 for the next test.
///  8. Call incr.
///  9. Verify the result.
///
/// **Expected Result:**
///  1. It completes without error.
///  2. tv_sec is set to 1 and tv_nsec is set to 999999999.
///  3. The next test will set tv_sec to 1000000009 and tv_nsec to 998999999.
///  4. The next test will set tv_sec to the maximum value and tv_nsec to 999999999.
///
/// @endverbatim
TEST_F(TimeSpec_UT, incrMs_checkMaximumValue)
{
    timeSpec.time_ = {0, 1000000000};
    timeSpec.incr(1000ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, 1);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 999999999);

    timeSpec.time_ = {999999999, 999999999};
    timeSpec.incr(9999ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, 1000000009);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 998999999);

    timeSpec.time_ = {std::numeric_limits<time_t>::max(), 999999999};
    timeSpec.incr(9999ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, std::numeric_limits<time_t>::max());
    EXPECT_EQ(timeSpec.time_.tv_nsec, 999999999);
}

/**
 * @test test incr function with milliseconds
 */
TEST_F(TimeSpec_UT, incrMs)
{
    timeSpec.time_ = {0, 300};
    timeSpec.incr(0ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, 0);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 300);

    timeSpec.time_ = {0, 300};
    timeSpec.incr(1000ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, 1);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 300);

    timeSpec.time_ = {0, 0};
    timeSpec.incr(999999999ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, 999999);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 999000000);

    timeSpec.time_ = {0, 0};
    timeSpec.incr(1000000000ms);
    EXPECT_EQ(timeSpec.time_.tv_sec, 1000000);
    EXPECT_EQ(timeSpec.time_.tv_nsec, 0);
}

/**
 * @test test incr function with milliseconds
 */
TEST_F(TimeSpec_UT, get)
{
    timeSpec.time_ = {0, 300};
    auto result    = timeSpec.get();
    EXPECT_EQ(result.tv_sec, 0);
    EXPECT_EQ(result.tv_nsec, 300);
}

/**
 * @test test incr function with milliseconds
 */
TEST_F(TimeSpec_UT, setCurrentTime)
{
    // @TODO: redirect clock_gettime to an system call interface. Then this std function call can be mocked. For now a
    // no throw expectation is enough, as this function is throwable.
    EXPECT_NO_THROW(timeSpec.setCurrentTime());
}

} // namespace utils_ut
} // namespace test
