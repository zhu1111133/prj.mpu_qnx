/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "pipc/e2e/internal/IntegralUnprotected.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>

using namespace pipc;
using namespace e2e;

/**
 * @brief Basic function test.
 */
class IntegralUnprotected_UT : public testing::Test
{
public:
    /** @brief Unit under Test. */
    IntegralUnprotected<uint8_t> integral{0};
};

/**
 * @test Properly constructed value.
 */
TEST_F(IntegralUnprotected_UT, Constructor)
{
    ASSERT_EQ(integral.val_, 0);
}

/**
 * @test Calls to get.
 */
TEST_F(IntegralUnprotected_UT, get)
{
    // Test with valid value
    uint8_t val = integral.get();
    ASSERT_EQ(val, 0);
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 0);
}

/**
 * @test Calls to reset.
 */
TEST_F(IntegralUnprotected_UT, reset)
{
    integral.reset(2);
    uint8_t val;
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 2);
}

/**
 * @test Calls to add.
 */
TEST_F(IntegralUnprotected_UT, add)
{
    integral.add(1);
    uint8_t val;
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 1);
}

/**
 * @test Calls to sub.
 */
TEST_F(IntegralUnprotected_UT, sub)
{
    integral.sub(1);
    uint8_t val;
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 255);
}
