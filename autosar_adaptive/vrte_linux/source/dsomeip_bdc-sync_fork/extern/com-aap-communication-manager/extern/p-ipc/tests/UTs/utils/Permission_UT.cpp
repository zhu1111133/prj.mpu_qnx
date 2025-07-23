/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define private public
#include "pipc/utils/Permission.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/**
 * @brief Basic function test.
 */
class Permission_UT : public testing::Test
{
public:
    Permission_UT()
    {
    }
};

/**
 * @test Call to operators.
 */
TEST_F(Permission_UT, operators)
{
    // Or operator
    ASSERT_EQ(Permission::kRead | Permission::kWrite, Permission::kReadWrite);

    // And operator
    ASSERT_EQ(Permission::kReadWrite & Permission::kRead, Permission::kRead);

    // Or-assign operator
    Permission permission{Permission::kNone};
    permission |= Permission::kRead;
    ASSERT_EQ(permission, Permission::kRead);
}

} // namespace utils_ut
} // namespace test
