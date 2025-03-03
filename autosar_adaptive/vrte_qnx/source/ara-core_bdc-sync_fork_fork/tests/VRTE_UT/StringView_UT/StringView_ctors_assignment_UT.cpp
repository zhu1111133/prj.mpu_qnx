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

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief Unit/Component/Binary Tests of StringView class
///
/// @defgroup StringView_Unit_Test StringView Unit/Component/Binary Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StringViewTest
///     :id: TS_UT_TS_CT_TS_BT_STRINGVIEW
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_STRINGVIEW
///     :tests: SWS_CORE_02001, SC_ARA_CORE_STATICVIEW, SWS_AUTOSAR_CORETYPES_EXT_222469, SWS_AUTOSAR_CORETYPES_EXT_222473, SB_CORETYPES, PUB_CORE_STRINGVIEW_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of the basic_string_view<> type implementation. All members and methods of the class together
///          with the non-member public APIs in the ``string_view.h`` file are tested, including its public "StringView" type-alias.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygengroup:: StringView_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim

// Explicitly instantiate the StringView template, so that gcov instruments
// all member functions, even those that are never executed.
template class ara::core::internal::basic_string_view<char>;
namespace core_stringView_ut {
/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of default constructor of StringView.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string_view::basic_string_view()`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, DefaultConstructor)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an empty StringView object sv using default  | An empty StringView object sv is created   |
/// |          | constructor.                                        | using default constructor                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if size of created stringView sv is zero      | StringView sv size should be zero          |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if stringView sv is empty                     | StringView sv should be empty              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if data pointer of created stringView sv is   | Data pointer of StringView sv size         |
/// |          | null                                                | should be null                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, DefaultConstructor) {
    StringView const sv;
    EXPECT_THAT(sv, HasSize(0));
    EXPECT_THAT(sv, IsEmpty());
    EXPECT_THAT(sv.data(), IsNull());
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the construction of a StringView object using an input array and a size.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string_view::basic_string_view(const_pointer, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, ConstructFromArrayWithSize)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirement, Interface and Boundary-value based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The tested boundary value is the value 0 for the size.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox". Size of text is then assigned| with "The Quick Brown Fox". Calculated     |
/// |          | to totalLen using strlen()                          | length of text is assigned to totalLen.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a StringView object sv1 using entire text    | StringView object sv1 is created.          |
/// |          | array with size totalLen                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if size of stringView sv1 is the same as      | Size of StringView sv1 should be same as   |
/// |          | totalLen. Check if data pointer of created          | totalLen. Data pointer of StringView sv1   |
/// |          | stringView sv1 is the same as text array.           | should be the same as text array.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create a StringView object sv2 using entire text but| StringView object sv2 is created only with |
/// |          | only with size 3                                    | first 3 characters of text array           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if size of stringView sv2 is three.           | Size of StringView sv1 should be 3.        |
/// |          | Check if data pointer of created stringView sv2 is  | Data pointer of StringView sv2 should be   |
/// |          | the same as text array.                             | the same as text array                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create a character array, textWithNuls and populate | A character array, textWithNuls created &  |
/// |          | it with text with null characters. Size of text     | populated with text with null characters.  |
/// |          | without trailing null character is assigned to      | Calculated length of text is assigned to   |
/// |          | realLen.                                            | realLen.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create a StringView object sv3 using entire text    | StringView object sv3 is created           |
/// |          | array with size realLen.                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Check if size of stringView sv3 is the same as      | Size of StringView sv1 should be same as   |
/// |          | realLen.                                            | realLen.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Create a StringView object sv4 using entire text    | StringView object sv4 is created           |
/// |          | with size 0                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  10      | Check if size of created stringView sv4 is zero, if | StringView sv4 size should be zero, sv4    |
/// |          | sv4 is empty & if the data pointer of sv4 is same as| should be empty and data pointer of sv4    |
/// |          | text array.                                         | should be the same as text array           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, ConstructFromArrayWithSize) {
    char const text[] = "The Quick Brown Fox";
    size_t const totalLen = strlen(text);

    StringView const sv1(text, totalLen);
    EXPECT_THAT(sv1, HasSize(totalLen));
    EXPECT_THAT(sv1.data(), text);

    StringView const sv2(text, 3);
    EXPECT_THAT(sv2, HasSize(3));
    EXPECT_THAT(sv2.data(), text);

    char const textWithNuls[] = "The\0Quick\0Brown\0Fox";
    size_t const realLen = sizeof(textWithNuls) - 1;  // discard trailing NUL
    StringView const sv3(text, realLen);
    EXPECT_THAT(sv3, HasSize(realLen));

    StringView const sv4(text, 0);
    EXPECT_THAT(sv4, HasSize(0));
    EXPECT_THAT(sv4, IsEmpty());
    EXPECT_THAT(sv4.data(), text);
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the construction of a StringView object using an input array without passing a size.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string_view::basic_string_view(const_pointer)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, ConstructFromArrayWithoutSize)
///   :project: ara-core
///
/// *Test Strategy:*
///
///     This is a Requirement, Equivalence class and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222469`.
///     The equivalence classes tested are a valid input array and a nullptr.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array, text and populate it with | A character array, text created & populated|
/// |          | "The Quick Brown Fox". Size of text is then assigned| with "The Quick Brown Fox". Calculated     |
/// |          | to totalLen using strlen()                          | length of text is assigned to totalLen.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a StringView object sv1 using entire text    | StringView object sv1 is created. Size of  |
/// |          | array with size totalLen. Check if size of sv1      | StringView sv1 should be same as totalLen. |
/// |          | matches totalLen. Check if data pointer of sv1 is   | Data pointer of sv1 should be the same as  |
/// |          | the same as text array                              | text array                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an empty StringView object sv2 using nullptr.| StringView object sv2 is created. Size of  |
/// |          | Check if size of sv2 is 0, sv2 is empty & data      | StringView sv1 should be same as totalLen. |
/// |          | pointer of sv2 is a nullptr.                        | Data pointer of sv1 should be the same as  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, ConstructFromArrayWithoutSize) {
    char const text[] = "The Quick Brown Fox";
    size_t const totalLen = strlen(text);

    StringView const sv1(text);
    EXPECT_THAT(sv1, HasSize(totalLen));
    EXPECT_THAT(sv1.data(), text);

    StringView const sv2(nullptr);
    EXPECT_THAT(sv2, HasSize(0));
    EXPECT_THAT(sv2, IsEmpty());
    EXPECT_THAT(sv2.data(), IsNull());
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the copy construction of a StringView instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string_view::basic_string_view(const basic_string_view&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, CopyConstructor)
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
/// |  2       | Create StringView object sv1 using entire text.     | StringView objects sv1 & sv2 are created.  |
/// |          | Create StringView object sv2 using constructor with | StringView sv2 should have same size & data|
/// |          | input as sv1. Check if sv2 has the same size as sv1 | of sv1.                                    |
/// |          | and if the their contents are also the same.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, CopyConstructor) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv1(text);
    StringView const sv2(sv1);
    EXPECT_THAT(sv2, HasSize(sv1.size()));
    EXPECT_EQ(sv2.data(), sv1.data());
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the copy assignment operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string_view& ara::core::internal::basic_string_view::operator=(const basic_string_view&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, AssignmentOperator)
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
/// |  2       | Create StringView object sv1 using entire text.     | StringView objects sv1 & sv2 are created.  |
/// |          | Create empty StringView object sv2 & use assignment | StringView sv2 should have same size & data|
/// |          | operator "=" to copy sv1 to sv2. Check if sv2 has   | of sv1.                                    |
/// |          | the same size of sv1 and if the their contents      |                                            |
/// |          | are also the same.                                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim

TEST(StringViewTest, AssignmentOperator) {
    char const text[] = "The Quick Brown Fox";

    StringView const sv1(text);
    StringView sv2;

    sv2 = sv1;
    EXPECT_THAT(sv2, HasSize(sv1.size()));
    EXPECT_THAT(sv2.data(), sv1.data());
}
}  // namespace core_stringView_ut
