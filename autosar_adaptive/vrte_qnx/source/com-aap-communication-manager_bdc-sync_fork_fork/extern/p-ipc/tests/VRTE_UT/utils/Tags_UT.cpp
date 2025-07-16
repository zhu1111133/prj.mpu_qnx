//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#include "pipc/utils/Tags.hpp"

#include <iostream>
#include <gtest/gtest.h>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup UT_Tags_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Tags_UT
///     :id: TS_UT_TAGS
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///      **Test Scope**
///
///          These tests check the correct implementation of the Tag(struct NoLock).
///
///      **Test Design**
///
///          Calls the operator on the Tag(struct NoLock) instance.
///
///     .. doxygengroup:: UT_Tags_Test_Cases
///         :project: PIPC
/// @endverbatim
class Tags_UT : public testing::Test
{
};

/// @addtogroup UT_Tags_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NoLock Operater Equal**
///
/// **Test Steps**
///
///  Create and compare two NoLock instances.
///
/// **Expected Result**
///
///  The comparison results return equal(true).
///
/// @endverbatim
TEST_F(Tags_UT, NoLockOperaterEqual)
{
    NoLock NoLockOperater1;
    NoLock NoLockOperater2;

    EXPECT_EQ(NoLockOperater1 == NoLockOperater2, true);
}

} // namespace utils_ut
} // namespace test
