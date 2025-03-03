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
#include "utils/Placeholder.hpp"
#undef constexpr

#include "gtest/gtest.h"

using namespace ::testing;
using namespace ::com::utils;

namespace com
{
namespace testing
{
/// @defgroup Placeholder_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Placeholder_UT
///     :id: TS_UT_PLACEHOLDER
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          Testing of Placeholder.
///
///      **Test Design**
///
///          Construct the Placeholder structs, use the operator, and check the result.
///
///     .. doxygengroup:: Placeholder_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Placeholder_UT : public ::testing::Test
{
};

/// @addtogroup Placeholder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test equality operator**
///
/// **Test Steps**
///
///  1. Check if placeholder1 and placeholder2 are equal.
///
/// **Expected Result**
///
///  1. placeholder1 and placeholder2 are made equal by the equality operator.
///
/// @endverbatim
TEST_F(Placeholder_UT, EqualityOperator)
{
    Placeholder placeholder1, placeholder2;
    EXPECT_TRUE(placeholder1 == placeholder2);
}

} // namespace testing
} // namespace com
