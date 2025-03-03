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
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``cbegin`` in a ``std::string`` & ``core::String`` are equal and cannot be modified.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::cbegin`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CBeginOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The first character pointed by the iterator|
/// |          | ), Check for the first character pointing by the    | in both the strings are equal and cannot be|
/// |          | iterator are equal.                                 | modified (const).                          |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CBeginOperation_Success) {
    const auto& cit1 = const_std_str.cbegin();
    const auto& cit2 = const_core_str.cbegin();
    IsStringEqual(const_core_str, const_std_str);
    EXPECT_EQ(*cit1, *cit2);
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(*cit2)>::type>::value);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``cend`` in a ``std::string`` & ``core::String`` are equal and cannot be modified.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::cend`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CEndOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The last character pointed by the iterator |
/// |          | ), Check for the last character pointing by the     | in both the strings are equal and cannot be|
/// |          | iterator are equal.                                 | modified (const).                          |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CEndOperation_Success) {
    const auto& cit1 = const_std_str.cend() - 1;
    const auto& cit2 = const_core_str.cend() - 1;
    IsStringEqual(const_core_str, const_std_str);
    EXPECT_EQ(*cit1, *cit2);
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(*cit2)>::type>::value);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``rbegin`` in a ``std::string`` & ``core::String`` are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::rbegin`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReverseBeginOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The first character pointed by the iterator|
/// |          | ), Check for the first character pointing by the    | in both the reversed strings are equal.    |
/// |          | iterator in a reverse String are equal.             |                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReverseBeginOperation_Success) {
    const auto& cit1 = std_str.rbegin();
    const auto& cit2 = core_str.rbegin();
    IsStringEqual(core_str, std_str);
    EXPECT_EQ(*cit1, *cit2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``rbegin`` in a ``std::string`` & ``core::String`` are equal and cannot be modified when the function is called on a const String.
///
/// *Methods under Test:*
///
/// :cpp:func:`const_reverse_iterator ara::core::internal::basic_string::rbegin() const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstReverseBeginOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The first character pointed by the iterator|
/// |          | ), Check for the first character pointing by the    | in both the reversed strings are equal and |
/// |          | iterator in a reverse String are equal & storred in | cannot be modified (const).                |
/// |          | a const.                                            |                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstReverseBeginOperation_Success) {
    EXPECT_EQ(*const_std_str.rbegin(), *const_core_str.rbegin());
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(*const_core_str.rbegin())>::type>::value);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``crbegin`` in a ``std::string`` & ``core::String`` are equal and cannot be modified.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::crbegin`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CReverseBeginOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The first character pointed by the iterator|
/// |          | ), Check for the first character pointing by the    | in both the reversed strings are equal and |
/// |          | iterator in a reverse String are equal & storred in | cannot be modified (const).                |
/// |          | a constant.                                         |                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CReverseBeginOperation_Success) {
    EXPECT_EQ(*const_std_str.crbegin(), *const_core_str.crbegin());
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(*const_core_str.crbegin())>::type>::value);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``rend`` in a ``std::string`` & ``core::String`` are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::rend`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReverseEndOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The last character pointed by the iterator |
/// |          | ), Check for the last character pointing by the     | in both the reversed strings are equal.    |
/// |          | iterator in a reverse String are equal.             |                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReverseEndOperation_Success) {
    const auto& cit1 = std_str.rend() - 1;
    const auto& cit2 = core_str.rend() - 1;
    IsStringEqual(core_str, std_str);
    EXPECT_EQ(*cit1, *cit2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``rend`` in a ``std::string`` & ``core::String`` are equal and cannot be modified when the function is called on a const String.
///
/// *Methods under Test:*
///
/// :cpp:func:`const_reverse_iterator ara::core::internal::basic_string::rend() const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ConstReverseEndOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The last character pointed by the iterator |
/// |          | ), Check for the last character pointing by the     | in both the reversed strings are equal and |
/// |          | iterator in a reverse String are equal & storred in | cannot be modified (const).                |
/// |          | a const.                                            |                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ConstReverseEndOperation_Success) {
    EXPECT_EQ(*const_std_str.rend(), *const_core_str.rend());
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(*const_core_str.rend())>::type>::value);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the the characters pointed to by the iterator returned by ``crend`` in a ``std::string`` & ``core::String`` are equal and cannot be modified.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::crend`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CReverseEndOperation_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The last character pointed by the iterator |
/// |          | ), Check for the last character pointing by the     | in both the reversed strings are equal and |
/// |          | iterator in a reverse String are equal & stored in  | cannot be modified (const).                |
/// |          | a constant.                                         |                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CReverseEndOperation_Success) {
    EXPECT_EQ(*const_std_str.crend(), *const_core_str.crend());
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(*const_core_str.crend())>::type>::value);
}
}  // namespace core_string_ut
