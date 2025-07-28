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
/// **Test Case:** Verify behavior of the copy() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string_view::copy(pointer, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Copy)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, boundary-value and fault injection based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values are lengths 0 and to the end of the array.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox".                              | with "The Quick Brown Fox".                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv1 using entire text      | StringView object sv1 is created & buf is  |
/// |          | array . Create a character array, buf and fill it   | populated with null characters.            |
/// |          | with null characters.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Using copy() method, copy a substring of specified  | StringView object sv1 should start with    |
/// |          | size to buf from sv1. Check if sv1 starts with      | specific substring & specific index        |
/// |          | specific substring. Check if specific index is      | should hold a null character.              |
/// |          | holding a null character. buf is refilled with  null|                                            |
/// |          | characters.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Using copy() method, copy a substring of size more  | The program aborts with an "out of range"  |
/// |          | than sv1 has to buf from sv1.                       | message.                                   |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Copy) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv1(text);

    constexpr size_t BUFSIZE = 64;
    char buf[BUFSIZE];
    std::fill(buf, buf + BUFSIZE, '\0');

    sv1.copy(buf, 5, 4);
    EXPECT_THAT(buf, StartsWith("Quick"));
    EXPECT_THAT(buf[5], '\0');
    std::fill(buf, buf + BUFSIZE, '\0');

    sv1.copy(buf, 1000, 4);
    EXPECT_THAT(buf, StartsWith("Quick Brown Fox"));
    EXPECT_THAT(buf[15], '\0');
    std::fill(buf, buf + BUFSIZE, '\0');

    sv1.copy(buf, 0, 4);
    EXPECT_THAT(buf[0], '\0');

    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(sv1.copy(buf, 0, sv1.size() + 1),
                 "\\[core-types\\]\\[StringView<T>\\]\\[FATAL\\] copy\\(\\) - out of range since pos > size of view");
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the substr() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string_view ara::core::internal::basic_string_view::substr(size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Substr)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface, boundary-value and fault injection based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary values for pos are 0 and the end of the array.
///     The tested boundary values for count are 0 and npos.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox". Create StringView object sv  | with "The Quick Brown Fox". StringView     |
/// |          | using entire text array.                            | object created and populated.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create StringView object sv1 using method substr()  | StringView object sv1 is created. sv1 has  |
/// |          | for a large count. Check if sv1's data matches      | the same data & size as sv.                |
/// |          | the text array. Check if sv has the same size as sv1|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create StringView object sv2 using method substr()  | StringView object sv2 is created. sv2 is   |
/// |          | for count more than characters in sv. Check if sv2  | empty.                                     |
/// |          | is empty.                                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create StringView object sv3, sv4 & sv5 using method| StringView object sv3,sv4 & sv5 are created|
/// |          | substr()for count around boundary values of         | . sv3,sv4 & sv5 have the expected size &   |
/// |          | characters in sv. Check if the size and contents of | populated data of sv.                      |
/// |          | sv3,sv4 & sv5 are in accordance with correct values.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Attempt to create StringView object sv using method | The program aborts with an "out of range"  |
/// |          | substr() for position beyond size of sv             | message.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Substr) {
    char const text[] = "The Quick Brown Fox";
    StringView const sv(text);

    // count is huge, thus copying size()-pos==size()
    StringView sv1 = sv.substr(0);
    EXPECT_THAT(sv1.data(), text);
    EXPECT_THAT(sv1, HasSize(sv.size()));

    // count==1000, thus copying size()-size()==0
    StringView sv2 = sv.substr(sv.size(), 1000);
    EXPECT_THAT(sv2, IsEmpty());

    // count==14 < size()-4[=19-4=15], thus copying 14
    StringView sv3 = sv.substr(4, 14);
    EXPECT_THAT(sv3, HasSize(14));
    EXPECT_THAT(sv3.data(), StartsWith("Quick Brown Fo"));

    // count==15 <= size()-4[=19-4=15], thus copying 15
    StringView sv4 = sv.substr(4, 15);
    EXPECT_THAT(sv4, HasSize(15));
    EXPECT_THAT(sv4.data(), StartsWith("Quick Brown Fox"));

    // count==16 > size()-4[=19-4=15], thus copying 15
    StringView sv5 = sv.substr(4, 16);
    EXPECT_THAT(sv5, HasSize(15));
    EXPECT_THAT(sv5.data(), StartsWith("Quick Brown Fox"));

    // count==0, thus copying nothing
    StringView sv6 = sv.substr(0, 0);
    EXPECT_THAT(sv6, IsEmpty());

    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(sv.substr(sv.size() + 1),
                 "\\[core-types\\]\\[StringView<T>\\]\\[FATAL\\] substr\\(\\) - out of range since pos > size of view");
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the compare() API for different scenarios.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string_view::compare(basic_string_view) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, CompareWithStringView)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements, Interface & Equivalence class based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The equivalence classes are pairs of StringViews which lead to  Lt(0), Eq(0) & Gt(0).
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView objects sv1-sv9 with different    | StringView objects are created with test   |
/// |          | text arrays. Specify a size if required.            | specific text arrays.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | The compare method is used to compare different     | All cases of Lt(0), Eq(0) & Gt(0) are      |
/// |          | stringView objects. We check for Lt(0) for views    | appropriately covered. All cases are       |
/// |          | that are less than text array, Eq(0) when text      | expected to pass.                          |
/// |          | arrays are equal & Gt(0) for views that are greater |                                            |
/// |          | than the text array.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, CompareWithStringView) {
    // testing:
    // int compare(basic_string_view v) const noexcept;

    StringView const sv1("aaa");
    StringView const sv2("aba");
    StringView const sv3("aab");
    StringView const sv4("axa");
    StringView const sv5("aaab");
    StringView const sv6("aaabbb");
    StringView const sv7("aaabbb", 3);
    StringView const sv8("aaabbb", 4);
    StringView const sv9("aa");

    int const res1 = sv1.compare(sv2);
    EXPECT_THAT(res1, Lt(0));
    int const res2 = sv1.compare(sv3);
    EXPECT_THAT(res2, Lt(0));
    int const res3 = sv1.compare(sv4);
    EXPECT_THAT(res3, Lt(0));
    int const res4 = sv1.compare(sv5);
    EXPECT_THAT(res4, Lt(0));
    int const res5 = sv1.compare(sv6);
    EXPECT_THAT(res5, Lt(0));
    int const res6 = sv1.compare(sv7);
    EXPECT_THAT(res6, Eq(0));
    int const res7 = sv1.compare(sv8);
    EXPECT_THAT(res7, Lt(0));
    int const res8 = sv1.compare(sv9);
    EXPECT_THAT(res8, Gt(0));
    int const res9 = sv5.compare(sv8);
    EXPECT_THAT(res9, Eq(0));

    int const resA = sv2.compare(sv1);
    EXPECT_THAT(resA, Gt(0));
    int const resB = sv3.compare(sv1);
    EXPECT_THAT(resB, Gt(0));
    int const resC = sv4.compare(sv1);
    EXPECT_THAT(resC, Gt(0));
    int const resD = sv5.compare(sv1);
    EXPECT_THAT(resD, Gt(0));
    int const resE = sv6.compare(sv1);
    EXPECT_THAT(resE, Gt(0));
    int const resF = sv7.compare(sv1);
    EXPECT_THAT(resF, Eq(0));
    int const resG = sv8.compare(sv1);
    EXPECT_THAT(resG, Gt(0));
    int const resH = sv9.compare(sv1);
    EXPECT_THAT(resH, Lt(0));
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of all overloads of the compare() method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string_view::compare(size_type, size_type, basic_string_view) const`
///
/// :cpp:func:`int ara::core::internal::basic_string_view::compare(size_type, size_type, basic_string_view, size_type, size_type) const`
///
/// :cpp:func:`int ara::core::internal::basic_string_view::compare(const_pointer) const`
///
/// :cpp:func:`int ara::core::internal::basic_string_view::compare(size_type, size_type, const_pointer) const`
///
/// :cpp:func:`int ara::core::internal::basic_string_view::compare(size_type, size_type, const_pointer, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, Compare)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView objects sv6 & xxx with different  | StringView objects are created with test   |
/// |          | text arrays.                                        | specific text arrays.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | All overloads of the compare method are tested      | All overloads are present and return       |
/// |          | with different scenarios.                           | the same result as the "normal" version.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, Compare) {
    // testing:
    // int compare(size_type pos1, size_type count1, basic_string_view v) const;
    // int compare(size_type pos1, size_type count1, basic_string_view v, size_type pos2, size_type count2) const;
    // int compare(CharT const* s) const;
    // int compare(size_type pos1, size_type count1, CharT const* s) const;
    // int compare(size_type pos1, size_type count1, CharT const* s, size_type count2) const;

    StringView const sv6("aaabbb");

    StringView const xxx("bbxx");

    int const res1 = sv6.compare(4, 2, xxx);
    EXPECT_THAT(res1, Lt(0));
    int const res2 = sv6.compare(4, 2, xxx, 0, 2);
    EXPECT_THAT(res2, Eq(0));
    int const res3 = sv6.compare("aaabbb");
    EXPECT_THAT(res3, Eq(0));
    int const res4 = sv6.compare(4, 2, "bb");
    EXPECT_THAT(res4, Eq(0));
    int const res5 = sv6.compare(4, 2, "bbxx", 2);
    EXPECT_THAT(res5, Eq(0));
}
}  // namespace core_stringView_ut
