#include "gtest/gtest.h"
#include <stdint.h>
#define private public
#include "utils/Time.hpp"
#undef private
#include "function_replacement/Time.hpp"

namespace prd
{
namespace testing
{
class UTILS_Time : public ::testing::Test
{
public:
    UTILS_Time() {}


    ~UTILS_Time() noexcept override
    {
    } 
    utils::Time timer1;
    utils::Time timer2;
    utils::Time otherTimer;
};

TEST_F(UTILS_Time, Now)
{
    bool rv = true;

    rv = timer1.now();
    ASSERT_EQ(rv, true);
    rv = timer2.now();
    ASSERT_EQ(rv, true);
    struct timespec tp;
    ASSERT_EQ(clock_gettime(CLOCK_MONOTONIC, &tp), 0);

    ASSERT_GE(timer2.get_ms(), timer1.get_ms());
}

TEST_F(UTILS_Time, set)
{
    bool rv = true;

    rv = timer1.set(1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer1.get_ms(), 1U);

    rv = timer1.set(utils::Time::MSEC_MAX);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer1.get_ms(), utils::Time::MSEC_MAX);

    rv = timer1.set(utils::Time::MSEC_MAX + 1);
    ASSERT_NE(rv, true);
}

TEST_F(UTILS_Time, accumulateMs)
{
    bool rv = true;

    rv = timer1.accumulate(1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer1.get_ms(), 1U);

    rv = timer1.accumulate(1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer1.get_ms(), 2U);

    rv = timer1.accumulate(utils::Time::MSEC_MAX);
    ASSERT_NE(rv, true);

    rv = timer2.accumulate(utils::Time::MSEC_MAX);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), utils::Time::MSEC_MAX);

    rv = timer2.accumulate(1);
    ASSERT_NE(rv, true);
}

TEST_F(UTILS_Time, accumulateTime)
{
    bool rv = true;

    rv = timer1.set(1);
    ASSERT_EQ(rv, true);
    rv = timer2.accumulate(timer1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), 1U);

    rv = timer2.accumulate(timer1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), 2U);

    rv = timer2.accumulate(timer2);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), 4U);
}

TEST_F(UTILS_Time, NowAndSleep)
{
    ASSERT_EQ(otherTimer.set(100), true);
    ASSERT_EQ(timer1.now(), true);
    ASSERT_EQ(otherTimer.relative_sleep(), true);
    ASSERT_EQ(timer2.now(), true);
}

TEST_F(UTILS_Time, accumulate_WithInvalidArguments)
{
    bool rv = true;
    rv= timer1.set(0);
    ASSERT_EQ(rv, true);

    uint64_t other_ms_time= timer1.MSEC_MAX + 1U;
    rv = timer1.accumulate(other_ms_time)  ;
    ASSERT_EQ(rv, false);

}

TEST_F(UTILS_Time, accumulateUs_WithInvalidArguments)
{
    bool rv = true;
    rv= timer1.set(0);
    ASSERT_EQ(rv, true);

    uint64_t other_ms_time= timer1.USEC_MAX + 1U;
    rv = timer1.accumulate_us(other_ms_time);
    ASSERT_EQ(rv, false);

}

TEST_F(UTILS_Time, accumulateUs_WithDataOverflow)
{
    bool rv = true;
    rv= timer1.set(timer1.MSEC_MAX);
    ASSERT_EQ(rv, true);

    uint64_t other_ms_time= timer1.USEC_MAX;
    rv = timer1.accumulate_us(other_ms_time);
    ASSERT_EQ(rv, false);

}


TEST_F(UTILS_Time, Assignment)
{
    utils::Time left, right;
    right.now();
    left = right;

    left = left;
}

TEST_F(UTILS_Time, Min)
{
    utils::Time left, right;
    right.now();
    left = right;
    EXPECT_TRUE(left.greater_or_equal_than(right));
    utils::Time::min(left, right);

    left.set(right.get_ms() + 1u);
    EXPECT_TRUE(left.greater_or_equal_than(right));    
    utils::Time::min(left, right);

    left.set(right.get_ms() - 1u);
    EXPECT_FALSE(left.greater_or_equal_than(right));    
    utils::Time::min(left, right);
}

TEST_F(UTILS_Time, relative_sleepFailed)
{
    FailNanosleepIn(1);
    utils::Time time;

    EXPECT_FALSE(time.relative_sleep());
}


TEST_F(UTILS_Time, accumulate_usOverflow)
{
    utils::Time left;
    const uint64_t test_data = UINT64_MAX - 2000u;
    EXPECT_GE(utils::Time::USEC_MAX, test_data);

    left.set(2u);
    left.accumulate_us(test_data);
}

TEST_F(UTILS_Time, AccumulateMs)
{
    auto rv = timer1.accumulate(1u);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer1.get_ms(), 1u);

    rv = timer1.accumulate(1u);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer1.get_ms(), 2u);

    rv = timer1.accumulate(utils::Time::MSEC_MAX);
    ASSERT_NE(rv, true);

    rv = timer2.accumulate(utils::Time::MSEC_MAX);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), utils::Time::MSEC_MAX);

    rv = timer2.accumulate(1u);
    ASSERT_NE(rv, true);
}

TEST_F(UTILS_Time, AccumulateTime)
{
    auto rv = true;

    rv = timer1.set(1u);
    ASSERT_EQ(rv, true);
    rv = timer2.accumulate(timer1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), 1u);

    rv = timer2.accumulate(timer1);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), 2u);

    rv = timer2.accumulate(timer2);
    ASSERT_EQ(rv, true);
    ASSERT_EQ(timer2.get_ms(), 4u);
}

TEST_F(UTILS_Time, Accumulate_WithInvalidArguments)
{
    auto rv = true;
    rv= timer1.set(0);
    ASSERT_EQ(rv, true);

    uint64_t other_ms_time= timer1.MSEC_MAX + 1U;
    rv = timer1.accumulate(other_ms_time)  ;
    ASSERT_EQ(rv, false);

}

TEST_F(UTILS_Time, AccumulateUs_WithInvalidArguments)
{
    bool rv = true;
    rv= timer1.set(0);
    ASSERT_EQ(rv, true);

    uint64_t other_ms_time= timer1.USEC_MAX + 1U;
    rv = timer1.accumulate(other_ms_time);
    ASSERT_EQ(rv, false);

}

TEST_F(UTILS_Time, AccumulateUs_WithDataOverflow)
{
    bool rv = true;
    rv= timer1.set(timer1.MSEC_MAX);
    ASSERT_EQ(rv, true);

    uint64_t other_ms_time= timer1.USEC_MAX;
    rv = timer1.accumulate(other_ms_time);
    ASSERT_EQ(rv, false);

}

} // namespace testing
} // namespace prd
