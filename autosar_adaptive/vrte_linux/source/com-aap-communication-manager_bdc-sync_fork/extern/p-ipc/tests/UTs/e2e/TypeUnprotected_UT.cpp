/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "pipc/e2e/internal/TypeUnprotected.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>

using namespace pipc;
using namespace e2e;

struct TestStruct
{
    TestStruct() = default;

    TestStruct(uint64_t val) noexcept : val(val)
    {
    }

    uint64_t val;
};

/**
 * @brief Basic function test.
 */
class TypeUnprotected_UT : public testing::Test
{
public:
    TypeUnprotected_UT()
    {
    }

    /** @brief Unit under Test. */
    TypeUnprotected<TestStruct> type;
};

/**
 * @test Calls to construct.
 */
TEST_F(TypeUnprotected_UT, construct)
{
    TestStruct copied;

    // Construct with an init value
    type.construct(static_cast<uint64_t>(0));
    ASSERT_TRUE(type.check());
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);

    // Construct with an object
    type.construct(copied);
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);

    // Construct with a const object
    const TestStruct blub{2};
    type.construct(blub);
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 2);
}


/**
 * @test Calls to check & copy.
 */
TEST_F(TypeUnprotected_UT, check_copy)
{
    TestStruct copied;

    // Construct with an init value
    type.construct(static_cast<uint64_t>(0));
    ASSERT_TRUE(type.check());
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);
}
