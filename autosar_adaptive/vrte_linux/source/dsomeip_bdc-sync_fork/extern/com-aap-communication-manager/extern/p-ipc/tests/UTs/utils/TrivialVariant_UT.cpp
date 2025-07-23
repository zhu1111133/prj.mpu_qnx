/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "pipc/utils/TrivialVariant.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/**
 * @brief Basic function test.
 */
class TrivialVariant_UT : public testing::Test
{
public:
    /** @brief Unit under Test. */
    TrivialVariant<int> optional;
};

/**
 * @test Constructor and Destructor
 */
TEST_F(TrivialVariant_UT, Constructor_Destructor)
{
    ASSERT_TRUE(std::is_default_constructible<TrivialVariant<int>>::value);
    ASSERT_TRUE(std::is_trivially_destructible<TrivialVariant<int>>::value);
}

/**
 * @test comparison operator
 */
TEST_F(TrivialVariant_UT, comparisonOperator)
{
    ASSERT_TRUE(
        (std::is_same<decltype(std::declval<TrivialVariant<int>>().operator==(TrivialVariant<int>())), bool>::value));

    TrivialVariant<int, bool> variant1;
    variant1.emplace(5);
    TrivialVariant<int, bool> variant2;
    variant2.emplace(5);
    TrivialVariant<int, bool> variant3;
    variant3.emplace(false);

    EXPECT_EQ(variant1, variant2);
    EXPECT_FALSE(variant1 == variant3);
}

/**
 * @test TrivialVariant emplace() test
 */
TEST_F(TrivialVariant_UT, emplace)
{
    TrivialVariant<int, bool, char, double> variant1;
    variant1.emplace(5);
    EXPECT_EQ(variant1.idx_, 0);
    variant1.emplace(false);
    EXPECT_EQ(variant1.idx_, 1);
    variant1.emplace('t');
    EXPECT_EQ(variant1.idx_, 2);
    variant1.emplace(0.1);
    EXPECT_EQ(variant1.idx_, 3);
    variant1.emplace(5.0);
    EXPECT_EQ(variant1.idx_, 3);
}

/**
 * @test TrivialVariant get() test
 */
TEST_F(TrivialVariant_UT, get)
{
    TrivialVariant<int, bool> variant1;
    variant1.emplace(1);
    auto result1 = variant1.get<int>();
    ASSERT_TRUE((std::is_same<decltype(result1), int>::value));
    EXPECT_EQ(result1, 1);
    auto result2 = variant1.get<bool>();
    ASSERT_TRUE((std::is_same<decltype(result2), bool>::value));
    EXPECT_EQ(result2, true);
}

} // namespace utils_ut
} // namespace test
