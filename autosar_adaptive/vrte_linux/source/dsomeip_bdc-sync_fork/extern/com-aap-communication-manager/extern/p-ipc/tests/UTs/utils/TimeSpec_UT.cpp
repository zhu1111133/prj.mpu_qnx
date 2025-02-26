/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
/**
 * @brief Function tests for semaphores on QNX.
 *
 * Runs a couple of assumptions as prerequisites of how the semaphores work
 * on QNX (as this could change in later versions).
 */
class TestSpec_UT : public ::testing::Test
{
public:
    TestSpec_UT()
    {
    }

    /** @brief Unit Under Test. */
    TimeSpec timeSpec;
};

/**
 * @test Calls to wait.
 */
TEST_F(TestSpec_UT, Constructor_Destructor)
{
    // initCurrentTime calls setCurrentTime which is throwable. See corresponding test for more details.
    EXPECT_NO_THROW(TimeSpec tm1{true});
    TimeSpec tm2{false};
}

/**
 * @test test incr function with seconds
 */
TEST_F(TestSpec_UT, incrS)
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

/**
 * @test test incr function with milliseconds
 */
TEST_F(TestSpec_UT, incrMs)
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
TEST_F(TestSpec_UT, get)
{
    timeSpec.time_ = {0, 300};
    auto result    = timeSpec.get();
    EXPECT_EQ(result.tv_sec, 0);
    EXPECT_EQ(result.tv_nsec, 300);
}

/**
 * @test test incr function with milliseconds
 */
TEST_F(TestSpec_UT, setCurrentTime)
{
    // @TODO: redirect clock_gettime to an system call interface. Then this std function call can be mocked. For now a
    // no throw expectation is enough, as this function is throwable.
    EXPECT_NO_THROW(timeSpec.setCurrentTime());
}

} // namespace utils_ut
} // namespace test
