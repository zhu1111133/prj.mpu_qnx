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
/// **Test Case:** Verify behavior of the find() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find(basic_string_view, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0, the last position from which v can be found and beyond that position.
///     The tested equivalence classes for v are empty substrings and non-empty substrings which are or are not found in sv.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView objects sv, needle & needle2 are|
/// |          | "The Quick Brown Quick". Create another StringView  | created with text array                    |
/// |          | object, needle & assign appropriate test substring  | "A Quick Brown Quick", appropriate test,   |
/// |          | from StringView object sv. Create an empty          | substring & left empty respectively.       |
/// |          | StringView object needle2.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find() method, occurrences of substring needle| Expected occurrence position of substring, |
/// |          | are checked with and without specifying starting    | with or without starting position specified|
/// |          | search position in sv. If substring is found, we    | are returned by find() method.             |
/// |          | check if returned position is correct or out of     |                                            |
/// |          | bounds (npos).                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Using find() method, occurrences of empty substring | Expected occurrence position of empty      |
/// |          | needle2 are checked with specifying a starting      | substring is returned by find() method.    |
/// |          | search position within & outside bounds of sv.      |                                            |
/// |          | If empty substring is found, we check if returned   |                                            |
/// |          | position is within string or outside bounds (npos). |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindStringView) {
    // testing:
    // size_type find(basic_string_view v, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    StringView const needle = sv.substr(4, 5);

    size_t const offset1 = sv.find(needle);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find(needle, 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find(needle, 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find(needle, 5);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find(needle, 17);
    EXPECT_THAT(offset5, StringView::npos);

    size_t const offset6 = sv.find(needle, 1000);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const needle2;

    // An empty string is found everywhere within the string...
    size_t const offset7 = sv.find(needle2, 0);
    EXPECT_THAT(offset7, 0);
    // ...except when the initial offset is outside of the string bounds.
    size_t const offset8 = sv.find(needle2, 1000);
    EXPECT_THAT(offset8, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find() method for a single character.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find(value_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindChar)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0, the last position from which ch can be found and beyond that position.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick".                            | array "A Quick Brown Quick".               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find() method, occurrences of test character  | Expected occurrence position of character, |
/// |          | is checked with and without specifying starting     | with or without starting position specified|
/// |          | search position in sv. If character is found, we    | is returned by find() method.              |
/// |          | check if returned position is correct or out of     |                                            |
/// |          | bounds (npos).                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindChar) {
    // testing:
    // size_type find(CharT ch, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.find('Q');
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find('Q', 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find('Q', 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find('Q', 5);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find('Q', 17);
    EXPECT_THAT(offset5, StringView::npos);

    size_t const offset6 = sv.find('Q', 1000);
    EXPECT_THAT(offset6, StringView::npos);
}

/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find() method when a fixed size char segment is provided.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find(const_pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindSizedCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0, the last position from which the char array at s can be found and beyond that position.
///     The tested equivalence classes for s are empty substrings and non-empty substrings which are or are not found in sv.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView objects sv, needle & needle2 are|
/// |          | "The Quick Brown Quick". Create another StringView  | created with text array                    |
/// |          | object, needle & assign appropriate test substring  | "A Quick Brown Quick", appropriate test,   |
/// |          | from StringView object sv. Create an empty          | substring & left empty respectively.       |
/// |          | StringView object needle2.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find() method, occurrences of test substrings | Expected occurrence position of substring, |
/// |          | like needle are checked specifying starting search  | with starting position & length specified  |
/// |          | position in sv & length of substring to search for. | are returned by find() method.             |
/// |          | If substring is found, we check if returned position|                                            |
/// |          | is correct or out of bounds (npos).                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Using find() method, occurrences of empty substring | Expected occurrence position of empty      |
/// |          | needle2 are checked specifying a starting search    | substring is returned by find() method.    |
/// |          | position in sv. If empty substring is found,        |                                            |
/// |          | we check if returned position is within string      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindSizedCharSegment) {
    // testing:
    // size_type find(CharT const* s, size_type pos, size_type count) const;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.find("Quick Yellow Beard", 0, 5);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find("Quick Yellow Beard", 0, 7);
    EXPECT_THAT(offset2, StringView::npos);

    size_t const offset3 = sv.find("Quick Yellow Beard", 4, 5);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find("Quick Yellow Beard", 5, 5);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find("Quick Yellow Beard", 17, 5);
    EXPECT_THAT(offset5, StringView::npos);

    size_t const offset6 = sv.find("Quick Yellow Beard", 1000, 5);
    EXPECT_THAT(offset6, StringView::npos);

    char const needle[] = "The Quick Brown Quick Blah";
    size_t const needleSize = std::char_traits<char>::length(needle);

    size_t const offset7 = sv.find(needle, 0, needleSize);
    EXPECT_THAT(offset7, StringView::npos);

    char const needle2[] = "";

    // An empty string is found everywhere within the string...
    size_t const offset8 = sv.find(needle2, 0, 0);
    EXPECT_THAT(offset8, 0);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find() method when a char segment is specified.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find(const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0, the last position from which v can be found and beyond that position.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick".                            | array "A Quick Brown Quick".               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find() method, occurrences of test character  | Expected occurrence position of character  |
/// |          | segment is checked with and without specifying      | segment with or without starting position  |
/// |          | starting search position in sv. If character is     | specified is returned by find() method.    |
/// |          | found, we check if returned position is correct or  |                                            |
/// |          | out of bounds (npos).                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindCharSegment) {
    // testing:
    // size_type find(CharT const* s, size_type pos = 0) const;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.find("Quick");
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find("Quick", 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find("Quick", 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find("Quick", 5);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find("Quick", 17);
    EXPECT_THAT(offset5, StringView::npos);

    size_t const offset6 = sv.find("Quick", 1000);
    EXPECT_THAT(offset6, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the reverse find() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::rfind(basic_string_view, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, RFindStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for v are non-empty substrings which are or are not found in sv.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView objects sv, needle & needle2 are|
/// |          | "The Quick Brown Quick". Create StringView objects  | created with text array                    |
/// |          | needle & needle2. Assign appropriate test substring | "A Quick Brown Quick", appropriate test,   |
/// |          | to needle and needle2.                              | substring & left empty respectively.       |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using rfind() method, last occurrences of test      | Expected last occurrence position of       |
/// |          | substrings like needle & needl2 are checked         | substring, with starting position & length |
/// |          | specifying starting search position in sv. If       | specified are returned by rfind() method.  |
/// |          | substring is found, we check if returned position   |                                            |
/// |          | is correct or out of bounds (npos).                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, RFindStringView) {
    // testing:
    // size_type rfind(basic_string_view v, size_type pos = npos) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    StringView const needle = "Quick";

    size_t const offset1 = sv.rfind(needle);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.rfind(needle, StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.rfind(needle, 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.rfind(needle, 17);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.rfind(needle, 16);
    EXPECT_THAT(offset5, 16);

    size_t const offset6 = sv.rfind(needle, 15);
    EXPECT_THAT(offset6, 4);

    size_t const offset7 = sv.rfind(needle, 0);
    EXPECT_THAT(offset7, StringView::npos);

    StringView const needle2 = "The Quick Brown QuickX";

    size_t const offset8 = sv.rfind(needle2, StringView::npos);
    EXPECT_THAT(offset8, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the reverse find() method for a single character.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::rfind(value_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, RFindChar)
///    :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class, Boundary-value and regression test for AZB #68125 and for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for c are characters which are or are not found in sv.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create an empty StringView | array "A Quick Brown Quick". Empty         |
/// |          | object sv2.                                         | StringView object sv2 is created.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using rfind() method, last occurrence of test       | The valid last occurrence position of the  |
/// |          | character is checked with and without specifying    | search character, with or without starting |
/// |          | starting search position in sv & sv2. If character  | position, specified is returned by rfind() |
/// |          | is found, we check if returned position is correct  | method. When not found, the max value npos |
/// |          | or out of bounds (npos).                            | is returned.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, RFindChar) {
    // testing:
    // size_type rfind(CharT c, size_type pos = npos) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.rfind('Q');
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.rfind('Q', StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.rfind('Q', 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.rfind('Q', 16);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.rfind('Q', 15);
    EXPECT_THAT(offset5, 4);

    size_t const offset6 = sv.rfind('Q', 3);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const sv2;
    EXPECT_THAT(sv2.rfind('Q', StringView::npos), StringView::npos);

    const StringView search_const_strview = "/temp";
    EXPECT_THAT(search_const_strview.rfind('/'), 0);

    StringView search_strview = "opt/vrte/etc";
    EXPECT_THAT(search_strview.rfind('/'), 8);  // first instance of '/' starting from the right is at index = 8

    EXPECT_THAT(StringView("Hello, Red Riding Hood, little one, where is Grandma?").rfind(','), 34);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the rfind() method when a fixed size char segment is provided.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::rfind(const_pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, RFindSizedCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for s are non-empty substrings which are or are not found in sv.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView objects sv, needle & needle2 are|
/// |          | "The Quick Brown Quick". Create StringView objects  | created with appropriate text arrays.      |
/// |          | needle & needle2. Assign appropriate test           |                                            |
/// |          | substrings.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using rfind() method, last occurrences of test      | Expected last occurrence position of       |
/// |          | substrings like needle are checked specifying       | substring, with starting position & length |
/// |          | starting search position in sv & length of substring| specified are returned by rfind() method.  |
/// |          | to search for. If substring is found, we check if   |                                            |
/// |          | returned position is correct or out of bounds (npos)|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, RFindSizedCharSegment) {
    // testing:
    // size_type rfind(CharT const* s, size_type pos, size_type count) const;

    StringView const sv = "The Quick Brown Quick";

    char const needle[] = "Quick Yellow Beard";

    size_t const offset1 = sv.rfind(needle, StringView::npos, 5);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.rfind(needle, StringView::npos, 7);
    EXPECT_THAT(offset2, StringView::npos);

    size_t const offset3 = sv.rfind(needle, 21, 5);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.rfind(needle, 17, 5);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.rfind(needle, 16, 5);
    EXPECT_THAT(offset5, 16);

    size_t const offset6 = sv.rfind(needle, 15, 5);
    EXPECT_THAT(offset6, 4);

    size_t const offset7 = sv.rfind(needle, 0, 5);
    EXPECT_THAT(offset7, StringView::npos);

    char const needle2[] = "The Quick Brown QuickX";

    size_t const offset8 = sv.rfind(needle2, StringView::npos, 21);
    EXPECT_THAT(offset8, 0);

    size_t const offset9 = sv.rfind(needle2, StringView::npos, 22);
    EXPECT_THAT(offset9, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the rfind() method when a char segment is specified.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::rfind(const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, RFindCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for s are non-empty substrings which are or are not found in sv.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needle & needle2 with appropriate test substring.   | segments needle & needle2 is created.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using rfind() method, last occurrence of test       | Expected last occurrence position of       |
/// |          | character segment is checked with and without       | character segment with or without starting |
/// |          | specifying starting search position in sv. If       | position specified is returned by rfind()  |
/// |          | character is found, we check if returned position   | method.                                    |
/// |          | is correct or out of bounds (npos).                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, RFindCharSegment) {
    // testing:
    // size_type rfind(CharT const* s, size_type pos = npos) const;

    StringView const sv = "The Quick Brown Quick";
    StringView const sv2;

    char const needle[] = "Quick";

    size_t const offset1 = sv.rfind(needle);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.rfind(needle, StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.rfind(needle, 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.rfind(needle, 17);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.rfind(needle, 16);
    EXPECT_THAT(offset5, 16);

    size_t const offset6 = sv.rfind(needle, 15);
    EXPECT_THAT(offset6, 4);

    size_t const offset7 = sv.rfind(needle, 0);
    EXPECT_THAT(offset7, StringView::npos);

    char const needle2[] = "The Quick Brown QuickX";

    size_t const offset8 = sv.rfind(needle2, StringView::npos);
    EXPECT_THAT(offset8, StringView::npos);

    size_t const offset9 = sv2.rfind(needle, StringView::npos);
    EXPECT_THAT(offset9, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_of() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_of(basic_string_view, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstOfStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for v are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring. | segments needles & needles2 is created.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_of() method, first occurrence of   | Expected first occurrence position of any  |
/// |          | any character in test segments is checked with and  | character in test segment with or without  |
/// |          | without specifying starting search position in sv.  | starting position specified is returned by |
/// |          | If character is found, we check if returned         | find_first_of() method. If not found, npos |
/// |          | position is correct or out of bounds (npos).        | is returned by find_first_of() method.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstOfStringView) {
    // testing:
    // size_type find_first_of(basic_string_view v, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    StringView const needles = "nwQB";

    size_t const offset1 = sv.find_first_of(needles);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_of(needles, 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find_first_of(needles, 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_of(needles, 5);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_first_of(needles, 11);
    EXPECT_THAT(offset5, 13);

    size_t const offset6 = sv.find_first_of(needles, 1000);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const needles2;

    size_t const offset7 = sv.find_first_of(needles2, 0);
    EXPECT_THAT(offset7, StringView::npos);

    size_t const offset8 = sv.find_first_of(needles2, 1000);
    EXPECT_THAT(offset8, StringView::npos);

    StringView const needles3 = "axyz";

    size_t const offset9 = sv.find_first_of(needles3, 10);
    EXPECT_THAT(offset9, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_of() method for a single character.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_of(value_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstOfChar)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for c are chars which are or are not present.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick".                            | array "A Quick Brown Quick".               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_of() method, first occurrence of   | Expected first occurrence position of a    |
/// |          | a particular character is checked with and          | specific character in sv is returned by    |
/// |          | without specifying starting search position in sv.  | find_first_of() method. If not found, npos |
/// |          | If character is found, we check if returned         | is returned by find_first_of() method.     |
/// |          | position is correct or out of bounds (npos).        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstOfChar) {
    // testing:
    // size_type find_first_of(CharT c, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.find_first_of('Q');
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_of('Q', 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find_first_of('Q', 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_of('Q', 5);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find_first_of('Q', 17);
    EXPECT_THAT(offset5, StringView::npos);

    size_t const offset6 = sv.find_first_of('Q', 1000);
    EXPECT_THAT(offset6, StringView::npos);

    size_t const offset7 = sv.find_first_of('X');
    EXPECT_THAT(offset7, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_of() method for a fixed size character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_of(const_pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstOfSizedCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring. | segments needles & needles2 are created.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_of() method, first occurrence of   | Expected first occurrence position in sv of|
/// |          | a particular character is checked specifying        | a specific character from character segment|
/// |          | starting search position in sv & count i.e, number  | needles or needles2 is returned by         |
/// |          | of characters in character segment to search for. If| find_first_of() method. If not found, npos |
/// |          | character is found, we check if returned position is| is returned by find_first_of() method.     |
/// |          | correct. If not, we check for out of bounds (npos). |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstOfSizedCharSegment) {
    // testing:
    // size_type find_first_of(CharT const* s, size_type pos, size_type count) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "nwQB The";

    size_t const offset1 = sv.find_first_of(needles, 0, 4);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_of(needles, 0, 6);
    EXPECT_THAT(offset2, 0);

    size_t const offset3 = sv.find_first_of(needles, 4, 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_of(needles, 5, 4);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_first_of(needles, 11, 4);
    EXPECT_THAT(offset5, 13);

    size_t const offset6 = sv.find_first_of(needles, 1000, 4);
    EXPECT_THAT(offset6, StringView::npos);

    char const needles2[] = "";

    size_t const offset7 = sv.find_first_of(needles2, 0, 0);
    EXPECT_THAT(offset7, StringView::npos);

    size_t const offset8 = sv.find_first_of(needles2, 1000, 0);
    EXPECT_THAT(offset8, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_of() method for a specified character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_of(const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstOfCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring, | segments needles & needles2 are created.   |
/// |          | i.e., needles populated with "nwQB" & needles2      | needles is populated while needles2 is left|
/// |          | is left empty.                                      | empty.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_of() method, first occurrence of   | Expected first occurrence position in sv of|
/// |          | a particular character is checked specifying        | a specific character from character segment|
/// |          | starting search position in sv. If character is     | needles is returned by find_first_of()     |
/// |          | found, we check if returned position is correct.    | method. If not found, npos is returned by  |
/// |          | If not, we check for out of bounds (npos).          | find_first_of() method as expected with    |
/// |          |                                                     | character segment needles2.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstOfCharSegment) {
    // testing:
    // size_type find_first_of(CharT const* s, size_type pos = 0) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "nwQB";

    size_t const offset1 = sv.find_first_of(needles);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_of(needles, 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find_first_of(needles, 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_of(needles, 5);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_first_of(needles, 11);
    EXPECT_THAT(offset5, 13);

    size_t const offset6 = sv.find_first_of(needles, 1000);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const needles2;

    size_t const offset7 = sv.find_first_of(needles2, 0);
    EXPECT_THAT(offset7, StringView::npos);

    size_t const offset8 = sv.find_first_of(needles2, 1000);
    EXPECT_THAT(offset8, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_of() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_of(basic_string_view, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastOfStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for v are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv & sv2 is created with |
/// |          | "The Quick Brown Quick" & sv2 with no data. Create  | text array "A Quick Brown Quick".          |
/// |          | character segments needles & needles2 with          | Character segments needles & needles2      |
/// |          | appropriate test substring, i.e. needles populated  | are created.                               |
/// |          | with "nwQB" & needles2 is left empty.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_of() method, last occurrence of     | Expected last occurrence position of any   |
/// |          | any character in test segments is checked with and  | character in test segment with or without  |
/// |          | without specifying starting search position in sv & | starting position specified is returned by |
/// |          | sv2. If character is found, we check if returned    | find_last_of() method.                     |
/// |          | position is correct or out of bounds (npos).        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastOfStringView) {
    // testing:
    // size_type find_last_of(basic_string_view v, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    StringView const needles = "nwQB";

    size_t const offset1 = sv.find_last_of(needles);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_of(needles, StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.find_last_of(needles, 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.find_last_of(needles, 16);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find_last_of(needles, 15);
    EXPECT_THAT(offset5, 14);

    size_t const offset6 = sv.find_last_of(needles, 12);
    EXPECT_THAT(offset6, 10);

    size_t const offset7 = sv.find_last_of(needles, 9);
    EXPECT_THAT(offset7, 4);

    size_t const offset8 = sv.find_last_of(needles, 3);
    EXPECT_THAT(offset8, StringView::npos);

    StringView const sv2;

    size_t const offset9 = sv2.find_last_of(needles, StringView::npos);
    EXPECT_THAT(offset9, StringView::npos);

    StringView const needles2;

    size_t const offsetA = sv.find_last_of(needles2, StringView::npos);
    EXPECT_THAT(offsetA, StringView::npos);

    size_t const offsetB = sv.find_last_of(needles2, 0);
    EXPECT_THAT(offsetB, StringView::npos);

    size_t const offsetC = sv.find_last_of(needles2, 4);
    EXPECT_THAT(offsetC, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_of() method for a single character.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_of(value_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastOfChar)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, Equivalence class & Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for c are characters which are or are not present.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create StringView object   | array "A Quick Brown Quick". StringView    |
/// |          | sv2 and leave it empty.                             | object sv2 is created empty.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_of() method, last occurrence of     | Expected last occurrence position of a     |
/// |          | a particular character is checked with and          | specific character in sv is returned by    |
/// |          | without specifying starting search position in sv   | find_last_of() method. If not found, npos  |
/// |          | & sv2. If character is found, we check if returned  | is returned by find_last_of() method as    |
/// |          | position is correct or out of bounds (npos).        | seen with sv and sv2.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastOfChar) {
    // testing:
    // size_type find_last_of(CharT c, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.find_last_of('Q');
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_of('Q', StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.find_last_of('Q', 15);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_last_of('Q', 3);
    EXPECT_THAT(offset4, StringView::npos);

    size_t const offset5 = sv.find_last_of('X');
    EXPECT_THAT(offset5, StringView::npos);

    StringView const sv2;

    size_t const offset6 = sv2.find_last_of('Q', 3);
    EXPECT_THAT(offset6, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_of() method for a fixed size character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_of(const_pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastOfSizedCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring. | segments needles & needles2 are created.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_of() method, last occurrence of     | Expected last occurrence position in sv of |
/// |          | a particular character is checked specifying        | a specific character from character segment|
/// |          | starting search position in sv & count of characters| needles or needles2 is returned by         |
/// |          | to search for. If character is found, we check if   | find_last_of() method. If not found, npos  |
/// |          | returned position is correct. If not, we check      | is returned by find_last_of() method.      |
/// |          | for out of bounds (npos).                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastOfSizedCharSegment) {
    // testing:
    // size_type ffind_last_of(CharT const* s, size_type pos, size_type count) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "nwQB ick";

    size_t const offset1 = sv.find_last_of(needles, StringView::npos, 4);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_of(needles, StringView::npos, 6);
    EXPECT_THAT(offset2, 18);

    size_t const offset3 = sv.find_last_of(needles, 21, 4);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.find_last_of(needles, 16, 4);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find_last_of(needles, 15, 4);
    EXPECT_THAT(offset5, 14);

    size_t const offset6 = sv.find_last_of(needles, 12, 4);
    EXPECT_THAT(offset6, 10);

    size_t const offset7 = sv.find_last_of(needles, 9, 4);
    EXPECT_THAT(offset7, 4);

    size_t const offset8 = sv.find_last_of(needles, 3, 4);
    EXPECT_THAT(offset8, StringView::npos);

    char const needles2[] = "";

    size_t const offset9 = sv.find_last_of(needles2, StringView::npos, 0);
    EXPECT_THAT(offset9, StringView::npos);

    size_t const offsetA = sv.find_last_of(needles2, 0, 0);
    EXPECT_THAT(offsetA, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_of() method for a specified character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_of(const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastOfCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring, | segments needles & needles2 are created.   |
/// |          | i.e., needles populated with "nwQB" & needles2      | needles is populated while needles2 is left|
/// |          | is left empty.                                      | empty.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_of() method, last occurrence of     | Expected last occurrence position in sv of |
/// |          | a particular character is checked specifying        | a specific character from character segment|
/// |          | starting search position in sv. If character is     | needles is returned by find_last_of()      |
/// |          | found, we check if returned position is correct.    | method. If not found, npos is returned by  |
/// |          | If not, we check for out of bounds (npos).          | find_last_of() method as expected with     |
/// |          |                                                     | character segment needles2.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastOfCharSegment) {
    // testing:
    // size_type find_last_of(CharT const* s, size_type pos = 0) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "nwQB";

    size_t const offset1 = sv.find_last_of(needles);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_of(needles, StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.find_last_of(needles, 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.find_last_of(needles, 16);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find_last_of(needles, 15);
    EXPECT_THAT(offset5, 14);

    size_t const offset6 = sv.find_last_of(needles, 12);
    EXPECT_THAT(offset6, 10);

    size_t const offset7 = sv.find_last_of(needles, 9);
    EXPECT_THAT(offset7, 4);

    size_t const offset8 = sv.find_last_of(needles, 3);
    EXPECT_THAT(offset8, StringView::npos);

    StringView const needles2;

    size_t const offset9 = sv.find_last_of(needles2, StringView::npos);
    EXPECT_THAT(offset9, StringView::npos);

    size_t const offsetA = sv.find_last_of(needles2, 0);
    EXPECT_THAT(offsetA, StringView::npos);

    size_t const offsetB = sv.find_last_of(needles2, 4);
    EXPECT_THAT(offsetB, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_not_of() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_not_of(basic_string_view, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstNotOfStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for v are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with       |
/// |          | "The Quick Brown Quick". Create  character segments | text array "A Quick Brown Quick".          |
/// |          | needles & needles2 with appropriate test substrings,| Character segments needles & needles2      |
/// |          | i.e. needles populated with "The uick ro" &         | are created.                               |
/// |          | needles2 is left empty.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_not_of() method,first occurrence   | Expected first occurrence of any character |
/// |          | of any character that is not a part of the test     | that is not in test segment is returned by |
/// |          | segment is checked with and without specifying      | find_first_not_of() method. npos is        |
/// |          | starting search position in sv. If character is     | returned when character does not exist or  |
/// |          | found, we check if returned position is correct or  | search is out of bounds i.e., in reference |
/// |          | out of bounds (npos).                               | to needles2.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstNotOfStringView) {
    // testing:
    // size_type find_first_not_of(basic_string_view v, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    StringView const needles = "The uick ro";

    size_t const offset1 = sv.find_first_not_of(needles);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_not_of(needles, 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find_first_not_of(needles, 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_not_of(needles, 5);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_first_not_of(needles, 11);
    EXPECT_THAT(offset5, 13);

    size_t const offset6 = sv.find_first_not_of(needles, 1000);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const needles2;

    size_t const offset7 = sv.find_first_not_of(needles2, 0);
    EXPECT_THAT(offset7, 0);

    size_t const offset8 = sv.find_first_not_of(needles2, 1000);
    EXPECT_THAT(offset8, StringView::npos);

    StringView const needles3 = "The Quick Brown Quick";
    size_t const offset9 = sv.find_first_not_of(needles3);
    EXPECT_THAT(offset9, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_not_of() method for a single character.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_not_of(value_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstNotOfChar)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for c are characters which are or are not present.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with       |
/// |          | "The Quick Brown Quick".                            | text array "A Quick Brown Quick".          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_not_of() method, first occurrence  | Expected first occurrence of any character |
/// |          | of any character that is not the given input        | that is not the given input parameter      |
/// |          | parameter is checked with and without specifying    | is returned by find_first_not_of() method. |
/// |          | starting search position in sv. If character is     | npos is returned when character does not   |
/// |          | found, we check if returned position is correct or  | exist or search is out of bounds.          |
/// |          | out of bounds (npos).                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstNotOfChar) {
    // testing:
    // size_type find_first_not_of(CharT c, size_type pos = 0) const noexcept;

    StringView const sv = "The Quick Brown Quick";
    StringView const sv2 = "Q";

    size_t const offset1 = sv.find_first_not_of('T');
    EXPECT_THAT(offset1, 1);

    size_t const offset2 = sv.find_first_not_of('T', 0);
    EXPECT_THAT(offset2, 1);

    size_t const offset3 = sv.find_first_not_of('Q', 0);
    EXPECT_THAT(offset3, 0);

    size_t const offset4 = sv.find_first_not_of('Q', 4);
    EXPECT_THAT(offset4, 5);

    size_t const offset5 = sv.find_first_not_of('Q', 21);
    EXPECT_THAT(offset5, StringView::npos);

    size_t const offset6 = sv.find_first_not_of('Q', 1000);
    EXPECT_THAT(offset6, StringView::npos);

    size_t const offset7 = sv2.find_first_not_of('Q');
    EXPECT_THAT(offset7, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_not_of() method for a fixed size character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_not_of(const_pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstNotOfSizedCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring. | segments needles & needles2 are created.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_not_of() method, first occurrence  | Expected first occurrence position in sv of|
/// |          | of a character that is not in test character segment| a character from character segment         |
/// |          | is checked specifying starting search position in   | that is not in needles or needles2 is      |
/// |          | sv & count i.e, number of characters in character   | returned by find_first_not_of() method. If |
/// |          | segment to search for. If character is found, we    | not found, npos is returned by             |
/// |          | check if returned position is correct. If not, we   | find_first_not_of() method.                |
/// |          | we check for out of bounds (npos).                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstNotOfSizedCharSegment) {
    // testing:
    // size_type find_first_not_of(CharT const* s, size_type pos, size_type count) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "The uick ro QnwB";

    size_t const offset1 = sv.find_first_not_of(needles, 0, 11);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_not_of(needles, 0, 13);
    EXPECT_THAT(offset2, 10);

    size_t const offset3 = sv.find_first_not_of(needles, 4, 11);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_not_of(needles, 5, 11);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_first_not_of(needles, 11, 11);
    EXPECT_THAT(offset5, 13);

    size_t const offset6 = sv.find_first_not_of(needles, 1000, 11);
    EXPECT_THAT(offset6, StringView::npos);

    char const needles2[] = "";

    size_t const offset7 = sv.find_first_not_of(needles2, 0, 0);
    EXPECT_THAT(offset7, 0);

    size_t const offset8 = sv.find_first_not_of(needles2, 1000, 0);
    EXPECT_THAT(offset8, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_first_not_of() method for a specified character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_first_not_of(const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindFirstNotOfCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and 1000.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create character segments  | array "A Quick Brown Quick". Character     |
/// |          | needles & needles2 with appropriate test substring, | segments needles & needles2 are created.   |
/// |          | i.e., needles populated with "The uick ro" &        | needles is populated while needles2 is left|
/// |          | needles2 is left empty.                             | empty.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_not_of() method, first occurrence  | Expected first occurrence position in sv of|
/// |          | of a character that is not in test                  | a character that is not in test character  |
/// |          | character segment is checked specifying starting    | segment needles is returned by             |
/// |          | search position in sv. If character is found, we    | find_first_not_of() method. If not found,  |
/// |          | check if returned position is correct. If not, we   | npos is returned by find_first_not_of()    |
/// |          | check for out of bounds (npos).                     | method as expected with character segment  |
/// |          |                                                     | needles2.                                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindFirstNotOfCharSegment) {
    // testing:
    // size_type find_first_not_of(CharT const* s, size_type pos = 0) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "The uick ro";

    size_t const offset1 = sv.find_first_not_of(needles);
    EXPECT_THAT(offset1, 4);

    size_t const offset2 = sv.find_first_not_of(needles, 0);
    EXPECT_THAT(offset2, 4);

    size_t const offset3 = sv.find_first_not_of(needles, 4);
    EXPECT_THAT(offset3, 4);

    size_t const offset4 = sv.find_first_not_of(needles, 5);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_first_not_of(needles, 11);
    EXPECT_THAT(offset5, 13);

    size_t const offset6 = sv.find_first_not_of(needles, 1000);
    EXPECT_THAT(offset6, StringView::npos);

    char const needles2[] = "";

    size_t const offset7 = sv.find_first_not_of(needles2, 0);
    EXPECT_THAT(offset7, 0);

    size_t const offset8 = sv.find_first_not_of(needles2, 1000);
    EXPECT_THAT(offset8, StringView::npos);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_not_of() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_not_of(basic_string_view, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastNotOfStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for v are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv & sv2 is created with |
/// |          | "The Quick Brown Quick" & sv2 with no data. Create  | text array "A Quick Brown Quick".          |
/// |          | character segments needles & needles2 with          | Character segments needles & needles2      |
/// |          | appropriate test substring, i.e. needles populated  | are created.                               |
/// |          | with "The uick ro" & needles2 is left empty.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_not_of() method, last occurrence of | Expected last occurrence position of any   |
/// |          | any character that is not in test segments is       | character not in test segments with or     |
/// |          | checked with and without specifying starting search | without starting position specified is     |
/// |          | position in sv & sv2. If character is found, we     | returned by find_last_not_of() method.     |
/// |          | check if returned position is correct or out        | npos is returned if character does not     |
/// |          | of bounds (npos).                                   | exist or search is out of bounds.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastNotOfStringView) {
    // testing:
    // size_type find_last_not_of(basic_string_view v, size_type pos = npos) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    StringView const needles = "The uick ro";

    size_t const offset1 = sv.find_last_not_of(needles);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_not_of(needles, StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.find_last_not_of(needles, 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.find_last_not_of(needles, 16);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find_last_not_of(needles, 15);
    EXPECT_THAT(offset5, 14);

    size_t const offset6 = sv.find_last_not_of(needles, 12);
    EXPECT_THAT(offset6, 10);

    size_t const offset7 = sv.find_last_not_of(needles, 9);
    EXPECT_THAT(offset7, 4);

    size_t const offset8 = sv.find_last_not_of(needles, 3);
    EXPECT_THAT(offset8, StringView::npos);

    StringView const sv2;

    size_t const offset9 = sv2.find_last_not_of(needles, StringView::npos);
    EXPECT_THAT(offset9, StringView::npos);

    StringView const needles2;

    size_t const offsetA = sv.find_last_not_of(needles2, StringView::npos);
    EXPECT_THAT(offsetA, 20);

    size_t const offsetB = sv.find_last_not_of(needles2, 0);
    EXPECT_THAT(offsetB, 0);

    size_t const offsetC = sv.find_last_not_of(needles2, 4);
    EXPECT_THAT(offsetC, 4);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_not_of() method for a single character.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_not_of(value_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastNotOfChar)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for c are characters which are or are not present.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create StringView object   | array "A Quick Brown Quick". StringView    |
/// |          | sv2 and leave it empty. Create StringView object sv3| object sv2 is created empty. StringView is |
/// |          | and populate it with appropriate text array.        | created and populated with "Q".            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_not_of() method, last occurrence of | Expected last occurrence position of a     |
/// |          | a character that is not the input parameter is      | character that is not the input parameter  |
/// |          | checked with and without specifying starting search | for find_last_not_of() method in sv, sv2 & |
/// |          | position in sv, sv2 & sv3. If character is found, we| sv3 is returned. If not found, npos is     |
/// |          | check if returned position is correct or out of     | returned by find_last_not_of() method as   |
/// |          | bounds (npos).                                      | seen with sv, sv2 & sv3.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastNotOfChar) {
    // testing:
    // size_type find_last_not_of(CharT c, size_type pos = npos) const noexcept;

    StringView const sv = "The Quick Brown Quick";

    size_t const offset1 = sv.find_last_not_of('k');
    EXPECT_THAT(offset1, 19);

    size_t const offset2 = sv.find_last_not_of('k', StringView::npos);
    EXPECT_THAT(offset2, 19);

    size_t const offset3 = sv.find_last_not_of('Q', StringView::npos);
    EXPECT_THAT(offset3, 20);

    size_t const offset4 = sv.find_last_not_of('Q', 16);
    EXPECT_THAT(offset4, 15);

    size_t const offset5 = sv.find_last_not_of('Q', 0);
    EXPECT_THAT(offset5, 0);

    StringView const sv2;

    size_t const offset6 = sv2.find_last_not_of('Q', 3);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const sv3 = "Q";

    size_t const offset7 = sv3.find_last_not_of('Q', 0);
    EXPECT_THAT(offset7, StringView::npos);

    size_t const offset8 = sv.find_last_not_of('T');
    EXPECT_THAT(offset8, 20);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_not_of() method for a fixed size character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_not_of(const_pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastNotOfSizedCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create StringView object   | array "A Quick Brown Quick". StringView    |
/// |          | sv2 and leave it empty. Create character segments   | object sv2 is created and left empty.      |
/// |          | needles & needles2 with appropriate test substring. | Character segments needles & needles2      |
/// |          |                                                     | are created.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_not_of() method, last occurrence of | Expected last occurrence position in sv of |
/// |          | a character that is not in the test                 | a character that is not in the test        |
/// |          | character segments is checked specifying starting   | character segments needles or needles2 is  |
/// |          | search position in sv & sv2 along with count of     | returned by find_last_not_of() method. If  |
/// |          | characters to search for. If character is found, we | not found, npos is returned by             |
/// |          | check if position is correct. If not, we check for  | find_last_not_of() method.                 |
/// |          | out of bounds (npos).                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastNotOfSizedCharSegment) {
    // testing:
    // size_type find_last_not_of(CharT const* s, size_type pos, size_type count) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "The uick ro QnwB";

    size_t const offset1 = sv.find_last_not_of(needles, StringView::npos, 11);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_not_of(needles, StringView::npos, 13);
    EXPECT_THAT(offset2, 14);

    size_t const offset3 = sv.find_last_not_of(needles, 15, 11);
    EXPECT_THAT(offset3, 14);

    size_t const offset4 = sv.find_last_not_of(needles, 12, 11);
    EXPECT_THAT(offset4, 10);

    size_t const offset5 = sv.find_last_not_of(needles, 9, 11);
    EXPECT_THAT(offset5, 4);

    size_t const offset6 = sv.find_last_not_of(needles, 3, 11);
    EXPECT_THAT(offset6, StringView::npos);

    StringView const sv2;

    size_t const offset7 = sv2.find_last_not_of(needles, StringView::npos, 11);
    EXPECT_THAT(offset7, StringView::npos);

    char const needles2[] = "";

    size_t const offsetA = sv.find_last_not_of(needles2, StringView::npos, 0);
    EXPECT_THAT(offsetA, 20);

    size_t const offsetB = sv.find_last_not_of(needles2, 0, 0);
    EXPECT_THAT(offsetB, 0);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the find_last_not_of() method for a specified character segment.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::find_last_not_of(const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, FindLastNotOfCharSegment)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and npos.
///     The tested equivalence classes for s are empty and non-empty strings.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object sv with text array,        | StringView object sv is created with text  |
/// |          | "The Quick Brown Quick". Create StringView object   | array "A Quick Brown Quick". StringView    |
/// |          | sv2 and leave it empty. Create character segments   | object sv2 is created is empty. Character  |
/// |          | needles & needles2 with appropriate test substring, | segments needles & needles2 are created.   |
/// |          | i.e., needles populated with "The uick ro" &        | needles is populated while needles2 is     |
/// |          | needles2 is left empty.                             | left empty.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_not_of() method, last occurrence of | Expected last occurrence position in sv of |
/// |          | a character that is not in test character segments  | a character that is not in test character  |
/// |          | is checked specifying starting search position in sv| segment needles or needles2 is returned by |
/// |          | & sv2. If character is found, we check if returned  | find_last_not_of() method. If not found,   |
/// |          | position is correct. If not, we check for           | npos is returned by find_last_not_of()     |
/// |          | out of bounds (npos).                               | method.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, FindLastNotOfCharSegment) {
    // testing:
    // size_type find_last_not_of(CharT const* s, size_type pos = npos) const;

    StringView const sv = "The Quick Brown Quick";

    char const needles[] = "The uick ro";

    size_t const offset1 = sv.find_last_not_of(needles);
    EXPECT_THAT(offset1, 16);

    size_t const offset2 = sv.find_last_not_of(needles, StringView::npos);
    EXPECT_THAT(offset2, 16);

    size_t const offset3 = sv.find_last_not_of(needles, 21);
    EXPECT_THAT(offset3, 16);

    size_t const offset4 = sv.find_last_not_of(needles, 16);
    EXPECT_THAT(offset4, 16);

    size_t const offset5 = sv.find_last_not_of(needles, 15);
    EXPECT_THAT(offset5, 14);

    size_t const offset6 = sv.find_last_not_of(needles, 12);
    EXPECT_THAT(offset6, 10);

    size_t const offset7 = sv.find_last_not_of(needles, 9);
    EXPECT_THAT(offset7, 4);

    size_t const offset8 = sv.find_last_not_of(needles, 3);
    EXPECT_THAT(offset8, StringView::npos);

    StringView const sv2;

    size_t const offset9 = sv2.find_last_not_of(needles, StringView::npos);
    EXPECT_THAT(offset9, StringView::npos);

    char const needles2[] = "";

    size_t const offsetA = sv.find_last_not_of(needles2, StringView::npos);
    EXPECT_THAT(offsetA, 20);

    size_t const offsetB = sv.find_last_not_of(needles2, 0);
    EXPECT_THAT(offsetB, 0);

    size_t const offsetC = sv.find_last_not_of(needles2, 4);
    EXPECT_THAT(offsetC, 4);
}
}  // namespace core_stringView_ut
