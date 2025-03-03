/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define private public
#include "pipc/utils/DeferredWriter.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>
#include <iostream>

#define TEST_DATA uint64_t

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/**
 * @brief Basic function test.
 */
class DeferredWriter_UT : public testing::Test
{
public:
    DeferredWriter_UT()
    {
    }
};

/**
 * @test Basic test.
 */
TEST_F(DeferredWriter_UT, BasicTest)
{
    utils::DeferredWriter<TEST_DATA> test;

    // Initial value 0
    test.write(0);

    // Read by reference twice, should be the same address
    {
        auto& tmp = test.read();
        auto& tmp2 = test.read();
        ASSERT_EQ(&tmp, &tmp2);
    }

    // Get the reference and overwrite it, reference shall stay 0
    {
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 0);
        test.write(tmp + 1);
        ASSERT_EQ(tmp, 0);
    }

    // Next read shall return 1
    {
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 1);
    }

    // Write twice, read shall receive the last write
    {
        test.write(42);
        test.write(43);
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 43);
    }

    // Write with assignment operator, rval ref
    {
        test = 55;
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 55);
    }

    // Write with assignment operator, lval ref
    {
        TEST_DATA x = 55;
        test = x;
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 55);
    }
}

} // namespace utils_ut
} // namespace test
