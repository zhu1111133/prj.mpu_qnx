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
/// **Test Case:** Verify behavior of the remove_prefix() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string_view::remove_prefix(size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, RemovePrefix)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox\xAA".                          | with "The Quick Brown Fox\xAA".            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv using entire text & its | sv should be holding correct data & the    |
/// |          | size omitting null character. Using remove_prefix(),| size of sv after using remove_prefix()     |
/// |          | remove specific number of characters. Check if sv is| should match text array with removed prefix|
/// |          | holding specified data & has correct size.          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, RemovePrefix) {
    char const text[] = "The Quick Brown Fox\xAA";
    size_t const textSize = strlen(text) - 1;

    StringView sv(text, textSize);
    sv.remove_prefix(4);
    EXPECT_THAT(sv.data(), StartsWith("Quick Brown Fox"));
    EXPECT_THAT(sv, HasSize(textSize - 4));
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the remove_suffix() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string_view::remove_suffix(size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, RemoveSuffix)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox\xAA".                          | with "The Quick Brown Fox\xAA".            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv using entire text & its | sv should be holding correct data & the    |
/// |          | size omitting null character. Using remove_suffix(),| size of sv after using remove_suffix()     |
/// |          | remove specific number of characters. Check if sv is| should match text array with removed suffix|
/// |          | holding specified data & has correct size.          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, RemoveSuffix) {
    char const text[] = "The Quick Brown Fox\xAA";
    size_t const textSize = strlen(text) - 1;

    StringView sv(text, textSize);
    sv.remove_suffix(4);
    EXPECT_THAT(sv.data(), StartsWith("The Quick Brown Fox"));
    EXPECT_THAT(sv, HasSize(textSize - 4));
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the Swap() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string_view::swap(basic_string_view& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Swap)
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
/// |  2       | Create StringView object sv1 using entire text &    | sv1 should be holding a nullptr, empty &   |
/// |          | empty StringView object sv2 . Using swap(), swap the| have 0 size. sv2 should have expected size,|
/// |          | contents of sv1 & sv2. Check size, content & if     | data & should not be empty.                |
/// |          | sv1 & sv2 are empty.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Swap) {
    char const text[] = "The Quick Brown Fox";
    size_t const textSize = strlen(text);

    StringView sv1(text);
    StringView sv2;

    sv2.swap(sv1);
    EXPECT_THAT(sv2, HasSize(textSize));
    EXPECT_THAT(sv2, Not(IsEmpty()));
    EXPECT_THAT(sv2.data(), text);
    EXPECT_THAT(sv1, HasSize(0));
    EXPECT_THAT(sv1, IsEmpty());
    EXPECT_THAT(sv1.data(), nullptr);
}
}  // namespace core_stringView_ut
