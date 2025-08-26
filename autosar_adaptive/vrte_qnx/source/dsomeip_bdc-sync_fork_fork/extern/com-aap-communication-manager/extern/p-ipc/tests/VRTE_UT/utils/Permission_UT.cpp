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
/// @defgroup Permission_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Permission_UT
///     :id: TS_UT_Permission
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///     **Test Design**
///
///         Basic function test.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: not applicable. No equi classes identified. 
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     .. doxygengroup:: Permission_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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
    ASSERT_EQ(utils::bitwise_or(Permission::kRead, Permission::kWrite), Permission::kReadWrite);

    // And operator
    ASSERT_EQ(utils::bitwise_and(Permission::kReadWrite, Permission::kRead), Permission::kRead);

    // Or-assign operator
    Permission permission{Permission::kNone};
    utils::bitwise_or_assign(permission, Permission::kRead);
    ASSERT_EQ(permission, Permission::kRead);
}

} // namespace utils_ut
} // namespace test
