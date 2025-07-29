/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "pipc/utils/Optional.hpp"
#undef private

// Other includes
#include "MockClass.hpp"

#include <gtest/gtest.h>
#include <iostream>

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
class Optional_UT : public testing::Test
{
public:
    Optional_UT()
    {
        MockClass::ResetCounters();
    }

    ~Optional_UT()
    {
        // Whatever we have done, final constructor count
        // always needs to match destructor count
        optional.reset();
        otherOptional.reset();
        size_t constructorSum = MockClass::ConstructorCnt + MockClass::CopyConstructorCnt
                                + MockClass::MoveConstructorCnt;
        EXPECT_EQ(constructorSum, MockClass::DestructorCnt);
    }

    /** @brief Unit under Test. */
    Optional<MockClass> optional;
    Optional<MockClass> otherOptional;
};

/**
 * @test Copy constructor.
 */
TEST_F(Optional_UT, CopyConstructor)
{
    // Copy constructor with empty optional
    {
        Optional<MockClass> newOptional{otherOptional};
    }

    // Copy constructor with valid optional
    {
        otherOptional.emplace(43);
        Optional<MockClass> newOptional{otherOptional};
        ASSERT_TRUE(newOptional);
        ASSERT_TRUE(otherOptional);
        ASSERT_EQ(newOptional->id, 43);
        ASSERT_EQ(otherOptional->id, 43);
        ASSERT_FALSE(otherOptional->movedFrom);
        EXPECT_CALL(*newOptional, destructor);
    }

    EXPECT_CALL(*otherOptional, destructor);
}

/**
 * @test Copy assignment operator.
 */
TEST_F(Optional_UT, CopyAssignment)
{
    optional.emplace(42);

    // Copy assignment with empty optional
    EXPECT_CALL(*optional, destructor);
    optional = otherOptional;

    // Copy assignment with valid optional
    otherOptional.emplace(43);
    optional = otherOptional;
    ASSERT_TRUE(optional);
    ASSERT_TRUE(otherOptional);
    ASSERT_EQ(optional->id, 43);
    ASSERT_EQ(otherOptional->id, 43);
    ASSERT_FALSE(otherOptional->movedFrom);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(*otherOptional, destructor);
}

/**
 * @test Move constructor operator.
 */
TEST_F(Optional_UT, MoveConstructor)
{
    // Move constructor with empty optional
    {
        Optional<MockClass> newOptional{std::move(otherOptional)};
    }

    // Move constructor with valid optional
    {
        otherOptional.emplace(43);
        Optional<MockClass> newOptional{std::move(otherOptional)};
        ASSERT_TRUE(newOptional);
        ASSERT_TRUE(otherOptional->movedFrom);
        ASSERT_EQ(newOptional->id, 43);
        ASSERT_EQ(otherOptional->id, 43);
        EXPECT_CALL(*newOptional, destructor);
    }

    EXPECT_CALL(*otherOptional, destructor);
}

/**
 * @test Move constructor operator.
 */
TEST_F(Optional_UT, MoveAssignment)
{
    optional.emplace(42);

    // Move assignment with empty optional
    EXPECT_CALL(*optional, destructor);
    optional = std::move(otherOptional);

    // Move assignment with valid optional
    otherOptional.emplace(43);
    optional = std::move(otherOptional);
    ASSERT_TRUE(optional);
    ASSERT_TRUE(otherOptional->movedFrom);
    ASSERT_EQ(optional->id, 43);
    ASSERT_EQ(otherOptional->id, 43);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(*otherOptional, destructor);
}

/**
 * @test Move constructor operator.
 */
TEST_F(Optional_UT, ValueConstructor)
{
    auto tmp = MockClass{};

    Optional<MockClass> newOptional{tmp};
    ASSERT_TRUE(newOptional);

    EXPECT_CALL(tmp, destructor);
    EXPECT_CALL(*newOptional, destructor);
}

/**
 * @test Emplacement with a value.
 */
TEST_F(Optional_UT, Value_Emplace)
{
    // Normal construction
    optional.emplace(42);
    ASSERT_EQ(optional->id, 42);
    ASSERT_EQ(MockClass::ConstructorCnt, 1);
    ASSERT_EQ(MockClass::CopyConstructorCnt, 0);
    ASSERT_EQ(MockClass::MoveConstructorCnt, 0);
    ASSERT_EQ(MockClass::DestructorCnt, 0);

    // Reset & copy construction
    EXPECT_CALL(*optional, destructor);
    MockClass copyMe{43};
    optional.emplace(copyMe);
    ASSERT_EQ(optional->id, 43);
    ASSERT_EQ(copyMe.id, 43);
    ASSERT_FALSE(copyMe.movedFrom);
    ASSERT_EQ(MockClass::ConstructorCnt, 2);
    ASSERT_EQ(MockClass::CopyConstructorCnt, 1);
    ASSERT_EQ(MockClass::MoveConstructorCnt, 0);
    ASSERT_EQ(MockClass::DestructorCnt, 1);

    // Reset & move construction
    MockClass moveMe{44};
    EXPECT_CALL(*optional, destructor);
    optional.emplace(std::move(moveMe));
    ASSERT_EQ(optional->id, 44);
    ASSERT_EQ(moveMe.id, 44);
    ASSERT_TRUE(moveMe.movedFrom);
    ASSERT_EQ(MockClass::ConstructorCnt, 3);
    ASSERT_EQ(MockClass::CopyConstructorCnt, 1);
    ASSERT_EQ(MockClass::MoveConstructorCnt, 1);
    ASSERT_EQ(MockClass::DestructorCnt, 2);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(copyMe, destructor);
    EXPECT_CALL(moveMe, destructor);
}

/**
 * @test Copy assignment with a value.
 */
TEST_F(Optional_UT, Value_CopyAssignment)
{
    // Copy assignment
    MockClass copyMe{42};
    optional = copyMe;
    ASSERT_EQ(copyMe.id, 42);
    ASSERT_EQ(optional->id, 42);
    ASSERT_FALSE(copyMe.movedFrom);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(copyMe, destructor);
}

/**
 * @test Move assignment with a value.
 */
TEST_F(Optional_UT, Value_MoveAssignment)
{
    // Move assignment
    MockClass moveMe{43};
    optional = std::move(moveMe);
    ASSERT_EQ(moveMe.id, 43);
    ASSERT_EQ(optional->id, 43);
    ASSERT_TRUE(moveMe.movedFrom);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(moveMe, destructor);
}

/**
 * @test Comparison operator.
 */
TEST_F(Optional_UT, Comparison)
{
    // Two empty optionals
    ASSERT_EQ(optional, otherOptional);

    // One empty optional and one valid
    optional.emplace(42);
    ASSERT_NE(optional, otherOptional);

    // Two valid same optionals
    otherOptional.emplace(42);
    ASSERT_EQ(optional, otherOptional);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(*otherOptional, destructor);
}

/*************************************************

            VOID OPTIONAL UTS

*************************************************/

/**
 * @brief Basic function test.
 */
class VoidOptional_UT : public testing::Test
{
public:
    /** @brief Unit under Test. */
    Optional<void> optional;
    Optional<void> otherOptional;
};

/**
 * @test Emplacement.
 */
TEST_F(VoidOptional_UT, Emplace)
{
    ASSERT_FALSE(optional);
    bool value = true;

    // Normal construction
    optional.emplace(true);
    ASSERT_TRUE(optional);

    // Reset & copy construction
    value = false;
    optional.emplace(value);
    ASSERT_FALSE(optional);

    // Reset & move construction
    value = true;
    optional.emplace(std::move(value));
    ASSERT_TRUE(optional);
}

/**
 * @test Assignment.
 */
TEST_F(VoidOptional_UT, Assignment)
{
    ASSERT_FALSE(optional);
    bool value = true;

    optional = value;
    ASSERT_TRUE(optional);

    optional = false;
    ASSERT_FALSE(optional);

    optional = std::move(value);
    ASSERT_TRUE(optional);

    optional = otherOptional;
    ASSERT_FALSE(optional);
}

/**
 * @test Comparison operator.
 */
TEST_F(VoidOptional_UT, Comparison)
{
    ASSERT_EQ(optional, otherOptional);
    optional = true;
    ASSERT_NE(optional, otherOptional);
    otherOptional = true;
    ASSERT_EQ(optional, otherOptional);
}

/**
 * @test Call to reset.
 */
TEST_F(VoidOptional_UT, reset)
{
    ASSERT_FALSE(optional);
    optional = true;
    ASSERT_TRUE(optional);
    optional.reset();
    ASSERT_FALSE(optional);
}

} // namespace utils_ut
} // namespace test
