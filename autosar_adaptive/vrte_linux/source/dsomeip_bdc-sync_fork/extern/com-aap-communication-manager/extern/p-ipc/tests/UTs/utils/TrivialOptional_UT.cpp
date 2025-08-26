/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "pipc/utils/TrivialOptional.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/*************************************************

                    OPTIONAL UTS

*************************************************/

/**
 * @brief Basic function test.
 */
class TrivialOptional_UT : public testing::Test
{
public:
    /** @brief Unit under Test. */
    TrivialOptional<int> optional;
};

/**
 * @test Dereference operators
 */
TEST_F(TrivialOptional_UT, DereferenceOperators)
{
    optional = 42;
    ASSERT_EQ(*optional, 42);

    struct MyStruct
    {
        int val;
    };
    MyStruct myStruct{42};
    TrivialOptional<MyStruct> otherOptional{myStruct};
    ASSERT_EQ(otherOptional->val, 42);
}

/**
 * @test Value constructor operator.
 */
TEST_F(TrivialOptional_UT, ValueConstructor)
{
    TrivialOptional<int> newOptional{42};
    ASSERT_TRUE(newOptional);
    ASSERT_EQ(*newOptional, 42);
}

/**
 * @test Emplacement with a value.
 */
TEST_F(TrivialOptional_UT, Value_Emplace)
{
    // Normal construction
    optional.emplace(42);
    ASSERT_EQ(*optional, 42);
}

/**
 * @test Copy assignment with a value.
 */
TEST_F(TrivialOptional_UT, Value_CopyAssignment)
{
    int val = 42;

    // Copy assignment
    optional = val;
    ASSERT_EQ(*optional, 42);
}

/**
 * @test Move assignment with a value.
 */
TEST_F(TrivialOptional_UT, Value_MoveAssignment)
{
    int val = 42;

    // Move assignment
    optional = std::move(val);
    ASSERT_EQ(*optional, 42);
}

/**
 * @test Comparison operator.
 */
TEST_F(TrivialOptional_UT, Comparison)
{
    TrivialOptional<int> otherOptional;

    // Two empty optionals
    ASSERT_EQ(optional, otherOptional);

    // One empty optional and one valid
    optional.emplace(42);
    ASSERT_NE(optional, otherOptional);

    // Two valid same optionals
    otherOptional.emplace(42);
    ASSERT_EQ(optional, otherOptional);
}

/**
 * @test Calls to hasValue and reset.
 */
TEST_F(TrivialOptional_UT, hasValue_reset)
{
    ASSERT_FALSE(optional.hasValue());
    optional = 42;
    ASSERT_TRUE(optional.hasValue());
    optional.reset();
    ASSERT_FALSE(optional.hasValue());
}

} // namespace utils_ut
} // namespace test
