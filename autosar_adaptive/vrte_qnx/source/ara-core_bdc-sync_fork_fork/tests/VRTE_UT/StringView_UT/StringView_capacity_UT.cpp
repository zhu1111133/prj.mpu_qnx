//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock-matchers.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstring>
#include <sstream>

#include "common/gmock_matchers.h"
EXCLUDE_COVERAGE_END

#include "ara/core/string_view.h"

using ::testing::Eq;
using ::testing::Ge;
using ::testing::Gt;
using ::testing::IsEmpty;
using ::testing::IsNull;
using ::testing::Le;
using ::testing::Lt;
using ::testing::Not;
using ::testing::StartsWith;

using ara::core::StringView;

extern "C" void abort_handler(int signo);
template class ara::core::internal::basic_string_view<char>;
namespace core_stringView_ut {
/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the size() and length() APIs return identical values.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::length`
///
/// :cpp:func:`ara::core::internal::basic_string_view::size`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, SizeAndLengthAreIdentical)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox".                              | with "The Quick Brown Fox".                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv1 starting from specific | sv1 & sv2 should have a size equal to it's |
/// |          | index of text array & an empty StringView object    | lengths                                    |
/// |          | sv2 . Check if sv1 & sv2 have a size equal to it's  |                                            |
/// |          | lengths using length().                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, SizeAndLengthAreIdentical) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv1(text + 4);
    EXPECT_THAT(sv1, HasSize(sv1.length()));

    StringView const sv2;
    EXPECT_THAT(sv2, HasSize(0));
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the IsEmpty() method.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Empty)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox".                              | with "The Quick Brown Fox".                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv1 using entire text & an | sv1 should not be empty & sv2 should be    |
/// |          | empty StringView object sv2. Check if sv1 is not    | empty.                                     |
/// |          | empty by inverting output of method IsEmpty() &     |                                            |
/// |          | check if sv2 is empty using same method             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Empty) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv1(text);
    EXPECT_THAT(sv1, Not(IsEmpty()));

    StringView const sv2;
    EXPECT_THAT(sv2, IsEmpty());
}
}  // namespace core_stringView_ut
