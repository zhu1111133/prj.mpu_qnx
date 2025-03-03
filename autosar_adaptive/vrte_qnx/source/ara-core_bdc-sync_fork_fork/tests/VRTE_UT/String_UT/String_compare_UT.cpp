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

#include "String_UT_common.h"

namespace core_string_ut {
/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Comparing ``std::string`` & ``core::String`` from a particular position & search-length in a ``std::string`` & ``core::String`` using compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, basic_string const&) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareStringUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Compare| On comparison, both the strings are same.  |
/// |          | the String variable with 'inputStrStd', starting    |                                            |
/// |          | from pos (0) till count (testStrLen).               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Compare| & initialized.                             |
/// |          | the ara core String variable with 'inputStrAra',    | On comparison, both the strings are same.  |
/// |          | starting from pos (0) till count (testStrLen).      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the result of both the comparison is     | are same.                                  |
/// |          | same or not.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareStringUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    const int found1 = const_std_str.compare(pos, count, inputStrStd);
    const int found2 = const_core_str.compare(pos, count, inputStrAra);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Comparing ``std::string`` & ``core::String`` from a particular position & search-length of the sub-string in a ``std::string`` & ``core::String`` using compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, basic_string const&, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareStringUsingTwoPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Compare| On comparison, both the strings are same.  |
/// |          | strExemplary starting from pos (0) till count with  |                                            |
/// |          | 'inputStrStd', starting from pos (0) till count     |                                            |
/// |          | (testStrLen).                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Compare| & initialized.                             |
/// |          | strDeststarting from pos (0) till count with        | On comparison, both the strings are same.  |
/// |          | 'inputStrAra', starting from pos (0) till count     |                                            |
/// |          | (testStrLen).                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the result of both the comparison is     | are same.                                  |
/// |          | same or not.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareStringUsingTwoPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t pos2 = 0;
    const size_t count2 = testStrLen;

    const int found1 = const_std_str.compare(pos, count, inputStrStd, pos2, count2);
    const int found2 = const_core_str.compare(pos, count, inputStrAra, pos2, count2);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Comparing ``std::string`` from a particular position & search-length in a ``std::string`` & ``core::String`` using compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, internal_type const&) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareInternalTypeUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic String variable of char type (input).| A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Compare| On comparison, both the strings are same.  |
/// |          | the String variable with 'input', starting from pos |                                            |
/// |          | (0) till count (testStrLen).                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Compare| & initialized.                             |
/// |          | the ara core String variable with 'input', starting | On comparison, both the strings are same.  |
/// |          | from pos (0) till count (testStrLen).               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the result of both the comparison is     | are same.                                  |
/// |          | same or not.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareInternalTypeUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    const std::basic_string<char> input{testStr};

    const int found1 = const_std_str.compare(pos, count, input);
    const int found2 = const_core_str.compare(pos, count, input);

    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Comparing ``std::string`` from a particular position & search-length of the sub-string in a ``std::string`` & ``core::String`` using compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, internal_type const&, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareInternalTypeUsingTwoPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic String variable of char type (input).| A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Compare| On comparison, both the strings are same.  |
/// |          | strExemplary starting from pos (0) till count with  |                                            |
/// |          | 'input', starting from pos (0) till count           |                                            |
/// |          | (testStrLen).                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Compare| & initialized.                             |
/// |          | strDeststarting from pos (0) till count with 'input'| On comparison, both the strings are same.  |
/// |          | ,starting from pos (0) till count (testStrLen).     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the result of both the comparison is     | are same.                                  |
/// |          | same or not.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareInternalTypeUsingTwoPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t pos2 = 0;
    const size_t count2 = testStrLen;

    const std::basic_string<char> input{testStr};

    const int found1 = const_std_str.compare(pos, count, input, pos2, count2);
    const int found2 = const_core_str.compare(pos, count, input, pos2, count2);

    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Comparing ``character array`` from a particular position & search-length in a ``std::string`` & ``core::String`` using compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, CharT const*) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Compare| On comparison, both the strings are same.  |
/// |          | the String variable with 'testStr', starting from   |                                            |
/// |          | pos (0) till count (testStrLen).                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Compare| & initialized.                             |
/// |          | the ara core String variable with 'testStr',        | On comparison, both the strings are same.  |
/// |          | starting from pos (0) till count (testStrLen).      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the result of both the comparison is     | are same.                                  |
/// |          | same or not.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    const int found1 = const_std_str.compare(pos, count, testStr);
    const int found2 = const_core_str.compare(pos, count, testStr);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Comparing ``character array`` from a particular position & search-length of the sub-string in a ``std::string`` & ``core::String`` using compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, CharT const*, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareCharArrayUsingPosTwoCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Compare| On comparison, both the strings are same.  |
/// |          | strExemplary starting from pos (0) till count       |                                            |
/// |          | (testStrLen) with 'testStr' but only count2         |                                            |
/// |          | characters.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Compare| & initialized.                             |
/// |          | strDest starting from pos (0) till count(testStrLen)| On comparison, both the strings are same.  |
/// |          | with 'testStr' but only count2 characters.          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the result of both the comparison is     | are same.                                  |
/// |          | same or not.                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareCharArrayUsingPosTwoCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;

    const int found1 = const_std_str.compare(pos, count, testStr, count2);
    const int found2 = const_core_str.compare(pos, count, testStr, count2);

    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if ``core::String`` and ``core::StringView`` can be compared using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(basic_string_view\<CharT, Traits>) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareStringWithStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03321` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character pointer(testing) & store String  | A character pointer is created.            |
/// |          | "Testing" in it.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core StringView varaible(view) &      | A stringview(view) created & initialized.  |
/// |          | initialize it with another String 'testing'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String varaible(str) & initialize| A String(str) created & initialized.       |
/// |          | it with another String 'testing'.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check using compare method if both the strings(view | Both the substrings are equal.             |
/// |          | & str) are are equal or not.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareStringWithStringView_Success) {
    const char* testing = "Testing";
    ara::core::StringView view(testing);
    ara::core::String str(testing);
    EXPECT_EQ(str.compare(view), 0);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing a subset of a ``core::String`` with a full ``core::StringView`` using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, basic_string_view\<CharT, Traits>) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareUsingPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03322` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core StringView variable(view).       | A StringView variable is created and is    |
/// |          | Initialize it with a specific character at pos (1)  | initialized with a character of String.    |
/// |          | of String 'testStrStr'.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String varaible(str) & initialize| A String(str) created & initialized.       |
/// |          | it with another String 'testStr'.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check using compare method if both the strings(view | Both the Strings are equal.                |
/// |          | & str) are equal when 'str' compared only from pos  |                                            |
/// |          | till count with view.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareUsingPos_Success) {
    ara::core::String str("1  Two three");
    ara::core::StringView view("Two three");

    EXPECT_EQ(0, str.compare(3, str.size(), view));
}


/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing a subset of a ``core::String`` and a subset of ``core::StringView`` using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> int ara::core::internal::basic_string::compare(size_type, size_type, T const&, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03323` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character pointer(testing) & store String  | A character pointer is created.            |
/// |          | "Testing" in it.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core StringView variable(view).       | A StringView variable is created and is    |
/// |          | Initialize it with the character pointer(testing).  | initialized with the char pointer(testing).|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable(str) & initialize| A String(str) created & initialized.       |
/// |          | it with the character pointer(testing).             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check using compare method if both the strings(view | Both the substrings are equal.             |
/// |          | & str) are equal when 'str' compared with the subset|                                            |
/// |          | of StringView(view).                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareString_Success) {
    const char* testing = "Testing";
    ara::core::StringView view(testing);
    ara::core::String str(testing);
    EXPECT_EQ(str.compare(4, 3, view, 4, 3), 0);
    EXPECT_EQ(str.compare(4, 3, testing, 4, 3), 0);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing a ``core::String`` with a ``character array`` using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(internal_type const&) const`
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, internal_type const&, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareStandard_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s1). Assign "String".| An ara core String variable(sv) is created.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare the ara core String(s1) with String "String"| The new value of String(s) is equal to     |
/// |          | Check if the comparison returns 0.                  | The comparison returns 0, indicating the   |
/// |          |                                                     | that the two strings are equal.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareStandard_Success) {
    ara::core::String s1 = "string";
    ASSERT_THAT(s1.compare("string"), Eq(0));

    ASSERT_THAT(s1.compare(1, 3, "trip", 0, 3), Eq(0));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing a ``core::String`` with a ``core::StringView`` using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(basic_string_view\<CharT, Traits>) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_Compare_WithStringViewNotEqual_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, , for :need:`SWS_CORE_03321` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(sv) is     |
/// |          | "stringview" to it.                                 | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s1). Assign "string".| An ara core String variable(s1) is created.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare the ara core String(s1) with StringView(sv) | The comparison returns a negative value,   |
/// |          | If the String s1 is lexicographically less than     | indicating the that the two strings are    |
/// |          | StringView - sv, the result will return a negative  | not equal and s1 is lexicographically less |
/// |          | value. If both Strings are Equal it will return 0 & | than sv.                                   |
/// |          | If s1 is greater than sv, the result will return a  |                                            |
/// |          | positive value.                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an core String variable(s1). Assign "tring". | The comparison returns a positive value(1) |
/// |          | Compare the ara core String(s1) with StringView(sv).| indicating the that the two strings are    |
/// |          |                                                     | not equal.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_Compare_WithStringViewNotEqual_Success) {
    ara::core::StringView const sv = "stringview";

    ara::core::String const s1 = "string";
    ASSERT_THAT(s1.compare(sv), Lt(0));

    ara::core::String const s2 = "tring";
    ASSERT_THAT(s2.compare(sv), Eq(1));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing a substring of a ``core::String`` with a ``core::StringView`` using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::internal::basic_string::compare(size_type, size_type, basic_string_view\<CharT, Traits>) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ComparePartWithStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03322` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(sv) is     |
/// |          | "String" to it.                                     | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s1). Assign "a String| An ara core String variable(s1) is created.|
/// |          | var" to it.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare the ara core String(s1) with StringView(sv) | The comparison returns 0, indicating the   |
/// |          | partially from index 2 to index 6.                  | that the two strings are equal.            |
/// |          | Check if the comparison returns 0.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ComparePartWithStringView_Success) {
    ara::core::StringView const sv = "string";

    ara::core::String s1 = "a string var";
    ASSERT_THAT(s1.compare(2, 6, sv), Eq(0));
}

// A simple String class that implicitly converts to ara::core::StringView
namespace {
class MyText {
    char* mText;

   public:
    explicit MyText(char const* text) : mText(strdup(text)) {
    }

    ~MyText() {
        free(mText);
    }

    MyText(MyText const&) = delete;
    MyText(MyText&&) = delete;
    MyText& operator=(MyText const&) = delete;
    MyText& operator=(MyText&&) = delete;

    operator ara::core::StringView() const noexcept {
        return mText;
    }
};

}  // namespace

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing a ``core::String`` with a type that is implicitly convertible to ``core::StringView`` using the compare method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> int ara::core::internal::basic_string::compare(size_type, size_type, T const&, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ComparePartWithStringViewPart_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03323` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a String (text). Assign "text with String    | A core String variable(text) is created.   |
/// |          | seq" to it.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s1). Assign "a String| An ara core String variable(s1) is created.|
/// |          | var" to it.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare the ara core String(s1) with String(text)   | The comparison returns 0, indicating the   |
/// |          | partially from index 2 to index 6.                  | that the two strings are equal.            |
/// |          | Check if the comparison returns 0.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ComparePartWithStringViewPart_Success) {
    MyText text("text with string seq");

    ara::core::String s1 = "a string var";
    ASSERT_THAT(s1.compare(2, 6, text, 10, 6), Eq(0));
}
}  // namespace core_string_ut
