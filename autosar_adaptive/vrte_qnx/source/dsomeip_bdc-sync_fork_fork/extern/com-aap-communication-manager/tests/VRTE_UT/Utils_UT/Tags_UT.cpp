//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
// hint: For functions with constexpr, coverage cannot be taken,
// so remove constexpr and perform the test.
#define constexpr
#include "utils/Tags.hpp"
#undef constexpr

#include "gtest/gtest.h"

using namespace ::testing;
using namespace ::com::utils;

namespace com
{
namespace testing
{
/// @defgroup Tags_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Tags_UT
///     :id: TS_UT_TAGS
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          Testing of Tags.
///
///      **Test Design**
///
///          Construct the NoLock structs, use the operator, and check the result.
///
///     .. doxygengroup:: Tags_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Tags_UT : public ::testing::Test
{
};

/// @addtogroup Tags_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test equality operator**
///
/// **Test Steps**
///
///  1. Check if nolock1 and nolock2 are equal.
///
/// **Expected Result**
///
///  1. nolock1 and nolock2 are made equal by the equality operator.
///
/// @endverbatim
TEST_F(Tags_UT, EqualityOperator)
{
    struct NoLock nolock1, nolock2;
    EXPECT_TRUE(nolock1 == nolock2);
}

} // namespace testing
} // namespace com
