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
/// **Test Case:** Verify behavior of the element access operator using an index.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::operator[]`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, IndexOperator)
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
/// |  2       | Create StringView object sv using entire text.      | StringView objects sv1. Elements at various|
/// |          | Check elements at various indices of sv.            | indices of sv should match with expected   |
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, IndexOperator) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv(text);
    EXPECT_THAT(sv[0], 'T');
    EXPECT_THAT(sv[1], 'h');
    EXPECT_THAT(sv[18], 'x');
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the At() method by passing both valid and invalid indices.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::at`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, At)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Fault Injection & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and the end of the array.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox".                              | with "The Quick Brown Fox".                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv using entire text.      | StringView objects sv1. Elements at various|
/// |          | Check elements at various indexes of sv using at(). | indexes of sv should match with expected   |
/// |          |                                                     | value. Out of scope indexes should result  |
/// |          |                                                     | in an "out_of_range" Abort                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, At) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv(text);
    EXPECT_THAT(sv.at(0), 'T');
    EXPECT_THAT(sv.at(1), 'h');
    EXPECT_THAT(sv.at(18), 'x');

    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(sv.at(19),
                 "\\[core-types\\]\\[StringView<T>\\]\\[FATAL\\] at\\(pos\\) - out of range since pos >= size of view");
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the Front() method to access the first character.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::front`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Front)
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
/// |  2       | Create StringView object sv starting from the index | First character in view should be expected.|
/// |          | 4 of size 5. Check if first character is the        | In this particular test, "Q"               |
/// |          | expected output using front().                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Front) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv(text + 4, 5);
    EXPECT_THAT(sv.front(), 'Q');
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the Back() method to access the last character.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::back`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Back)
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
/// |  2       | Create StringView object sv starting from the index | Last character in view should be expected. |
/// |          | 4 of size 5. Check if last character is the         | In this particular test, "k"               |
/// |          | expected output using back().                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Back) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv(text + 4, 5);
    EXPECT_THAT(sv.back(), 'k');
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the Data() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::data`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Data)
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
/// |  2       | Create StringView object sv starting from specific  | sv should be holding the specific substring|
/// |          | index of text array. Check if sv starts with the    | and the size of sv should match with the   |
/// |          | expected substring & if sv has the same size of the | expected size of the substring.            |
/// |          | the substring.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Data) {
    char const text[] = "The Quick Brown Fox";
    size_t const textSize = strlen(text);

    StringView const sv(text + 4);
    EXPECT_THAT(sv.data(), StartsWith("Quick Brown Fox"));
    EXPECT_THAT(sv, HasSize(textSize - 4));
}
}  // namespace core_stringView_ut
