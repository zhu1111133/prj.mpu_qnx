//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#define private public
#include "pipc/utils/StringView.hpp"
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sstream>

using namespace testing;
using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup StringView_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StringView_UT
///     :id: TS_UT_StringView
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of StringView.
///
///     **Test Design**
///
///         Construct a new StringView instance, call its methods, and check the results.
///
///     .. doxygengroup:: StringView_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Constructor.**
///
/// **Test Steps**
///  1. Construct StringView.
///  2. Check underlying data.
///
/// **Expected Result:**
///  1. Underlying data is the same as the original data.
///
/// @endverbatim
TEST(StringView_UT, Constructor)
{
    const char* str = "SomeString";
    utils::StringView sw{str};
    EXPECT_EQ(strcmp(sw.data(), str), 0);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check compare operators.**
///
/// **Test Steps**
///  1. Create StringView object.
///  2. Call operator == and !=.
///
/// **Expected Result:**
///  1. StringView is the same as str.
///  2. StringView is not the same as str2.
///
/// @endverbatim
TEST(StringView_UT, CompareOperator)
{
    const char* str  = "SomeString";
    const char* str2 = "OtherString";
    utils::StringView sw{str};
    EXPECT_EQ(sw, pipc::utils::StringView{str});
    EXPECT_NE(sw, pipc::utils::StringView{str2});
}

} // namespace utils_ut
} // namespace test