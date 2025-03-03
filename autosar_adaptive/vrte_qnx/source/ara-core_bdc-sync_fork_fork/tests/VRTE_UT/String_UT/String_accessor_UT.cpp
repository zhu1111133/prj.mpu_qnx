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
/// **Test Case:** Verify finding a character array in a ``std::string`` & ``core::String`` from a particular position over a length using find method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find(CharT const*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) search for the substring 'testStr' starting from  | contains the substring 'testStr'.          |
/// |          | the position 'pos' (0) till 'count' (testStrLen).   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t found1 = const_std_str.find(testStr, pos, count);
    const size_t found2 = const_core_str.find(testStr, pos, count);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding a character array in a ``std::string`` & ``core::String`` using find method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) search for the substring 'testStr'.               | contains the substring 'testStr'.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindCharArray_Success) {
    const size_t found1 = const_std_str.find(testStr);
    const size_t found2 = const_core_str.find(testStr);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding a ``std::string`` & ``core::String`` in a ``std::string`` & ``core::String`` respectively using rfind method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::rfind(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReverseFindString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Reverse| 'inputStrStd' is found.                    |
/// |          | Search for 'inputStrStd'.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Reverse| & initialized. 'inputStrAra' is found.     |
/// |          | Search for 'inputStrAra'.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) check if the specified String is found or not.    | contains the specified substring.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReverseFindString_Success) {
    const size_t found1 = const_std_str.rfind(inputStrStd);
    const size_t found2 = const_core_str.rfind(inputStrAra);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding a ``character array`` in a ``std::string`` & ``core::String`` from a particular position and length using rfind method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::rfind(CharT const*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReverseFindCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | )reverse search for the substring 'testStr' starting| contains the substring 'testStr'.          |
/// |          | from the position 'pos' (0) till 'count'.           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReverseFindCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t found1 = const_std_str.rfind(testStr, pos, count);
    const size_t found2 = const_core_str.rfind(testStr, pos, count);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding a ``char`` array in a ``std::string`` & ``core::String`` using rfind method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::rfind(CharT const*, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReverseFindCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both Strings    |
/// |          | ) reverse search for the substring 'testStr'.       | contain the substring 'testStr'.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReverseFindCharArray_Success) {
    const size_t found1 = const_std_str.rfind(testStr);
    const size_t found2 = const_core_str.rfind(testStr);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``char`` array in a ``std::string`` & ``core::String`` from a particular position and length using find_first_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_of(CharT const*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstOfCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) search for the first occurrence of substring      | contains first occurrence of the substring |
/// |          | 'testStr' starting from the position 'pos' (0) till | 'testStr'.                                 |
/// |          | 'count'.                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstOfCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t found1 = const_std_str.find_first_of(testStr, pos, count);
    const size_t found2 = const_core_str.find_first_of(testStr, pos, count);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``char`` array in a ``std::string`` & ``core::String`` using find_first_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_of(CharT const*, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstOfCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | )search for the first occurrence of substring.      | contains the substring 'testStr'.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstOfCharArray_Success) {
    const size_t found1 = const_std_str.find_first_of(testStr);
    const size_t found2 = const_core_str.find_first_of(testStr);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``std::string`` & ``core::String`` in a ``std::string`` & ``core::String`` respectively using find_first_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_of(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstOfString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Search | 'inputStrStd' is found.                    |
/// |          | for the first occurrence of a String 'inputStrStd'. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Search | & initialized. 'inputStrAra' is found.     |
/// |          | for the first occurrence of a String 'inputStrAra'. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the first occurrence specified String is | contains the specified substring.          |
/// |          | found or not.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstOfString_Success) {
    const size_t found1 = const_std_str.find_first_of(inputStrStd);
    const size_t found2 = const_core_str.find_first_of(inputStrAra);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``char`` array in a ``std::string`` & ``core::String`` from a particular position and length using find_last_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_of(CharT const*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastOfCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) search for the last occurrence of substring       | contains last occurrence of the substring  |
/// |          | 'testStr' starting from the position 'pos' (0) till | 'testStr'.                                 |
/// |          | 'count'.                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastOfCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t found1 = const_std_str.find_last_of(testStr, pos, count);
    const size_t found2 = const_core_str.find_last_of(testStr, pos, count);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``char`` array in a ``std::string`` & ``core::String`` using find_last_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_of(CharT const*, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastOfCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) search for the last occurrence of substring.      | contains the last occurence of substring   |
/// |          |                                                     | 'testStr'.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastOfCharArray_Success) {
    const size_t found1 = const_std_str.find_last_of(testStr);
    const size_t found2 = const_core_str.find_last_of(testStr);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``std::string`` & ``core::String`` in a ``std::string`` & ``core::String`` respectively using find_last_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_of(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastOfString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Search | 'inputStrStd' is found.                    |
/// |          | for the last occurrence of a String 'inputStrStd'.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Search | & initialized. 'inputStrAra' is found.     |
/// |          | for the last occurrence of a String 'inputStrAra'.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the last occurrence of specified String  | contains the specified substring.          |
/// |          | is found or not.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastOfString_Success) {
    const size_t found1 = const_std_str.find_last_of(inputStrStd);
    const size_t found2 = const_core_str.find_last_of(inputStrAra);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``char`` array that does not belong to the set in a ``std::string`` & ``core::String`` from a particular position and length of search using find_first_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_not_of(CharT const*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstNotOfCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) search for the first occurrence of substring      | does not contains first occurrence of the  |
/// |          | 'testStr' starting from the position 'pos' (0) till | substring 'testStr'.                       |
/// |          | 'count'.                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstNotOfCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t found1 = const_std_str.find_first_not_of(testStr, pos, count);
    const size_t found2 = const_core_str.find_first_not_of(testStr, pos, count);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``char`` array that does not belong to the set in a ``std::string`` & ``core::String`` using find_first_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_not_of(CharT const*, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstNotOfCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ), search for the first occurrence of substring.    | does not contains the first occurence of   |
/// |          |                                                     | substring 'testStr'.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstNotOfCharArray_Success) {
    const size_t found1 = const_std_str.find_first_not_of(testStr);
    const size_t found2 = const_core_str.find_first_not_of(testStr);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``std::string`` & ``core::String`` that does not belong to the set in a ``std::string`` & ``core::String`` respectively using find_first_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_not_of(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstNotOfString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Search | 'inputStrStd' is found.                    |
/// |          | for the first occurrence of a String 'inputStrStd'. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Search | & initialized. 'inputStrAra' is found.     |
/// |          | for the first occurrence of a String 'inputStrAra'. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) check if the first occurrence specified String is | does not contains the specified substring. |
/// |          | found or not.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstNotOfString_Success) {
    const size_t found1 = const_std_str.find_first_not_of(inputStrStd);
    const size_t found2 = const_core_str.find_first_not_of(inputStrAra);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``char`` array that does not belong to the set in a ``std::string`` & ``core::String`` from a particular position and length of search using find_last_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_not_of(CharT const*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastNotOfCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ), search for the last occurrence of substring      | does not contains last occurrence of the   |
/// |          | 'testStr' starting from the position 'pos' (0) till | substring 'testStr'.                       |
/// |          | 'count'.                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastNotOfCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t found1 = const_std_str.find_last_not_of(testStr, pos, count);
    const size_t found2 = const_core_str.find_last_not_of(testStr, pos, count);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``char`` array that does not belong to the set in a ``std::string`` & ``core::String`` using find_last_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_not_of(CharT const*, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastNotOfCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ), search for the last occurrence of substring.     | does not contains the last occurence of    |
/// |          |                                                     | substring 'testStr'.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastNotOfCharArray_Success) {
    const size_t found1 = const_std_str.find_last_not_of(testStr);
    const size_t found2 = const_core_str.find_last_not_of(testStr);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``std::string`` & ``core::String`` that does not belong to the set in a ``std::string`` & ``core::String`` respectively using find_last_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_not_of(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastNotOfCharString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Search | 'inputStrStd' is found.                    |
/// |          | for the last occurrence of a String 'inputStrStd'.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Search | & initialized. 'inputStrAra' is found.     |
/// |          | for the last occurrence of a String 'inputStrAra'.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the last occurrence specified String is  | doest not contains the specified substring.|
/// |          | found or not.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastNotOfCharString_Success) {
    const size_t found1 = const_std_str.find_last_not_of(inputStrStd);
    const size_t found2 = const_core_str.find_last_not_of(inputStrAra);
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``std::string`` & ``core::String`` in a ``std::string`` & ``core::String`` at a position respectively using find method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find(basic_string const&, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindStringUsingPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Search | 'inputStrStd' is found.                    |
/// |          | for 'inputStrStd' for specified position (pos).     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Search | & initialized. 'inputStrAra' is found.     |
/// |          | for 'inputStrAra' for specified position (pos).     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the String |
/// |          | ) check if the specified String is found or not.    | contains the specified substring.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindStringUsingPos_Success) {
    const size_t pos = 0;

    const size_t found1 = const_std_str.find(inputStrStd, pos);
    const size_t found2 = const_core_str.find(inputStrAra, pos);

    EXPECT_EQ(found1, found2);
}

// There's no point in writing macros for these outliers
/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``char`` in a ``std::string`` & ``core::String`` using find_first_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_of(CharT, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstOfChar_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Search | 'testChar' is found.                       |
/// |          | for the first occurrence of a character 'testChar'. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Search | & initialized. 'testChar' is found.        |
/// |          | for the first occurrence of a character 'testChar'. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (strDest & strExemplary| The search is successful & both the strings|
/// |          | ) check if the first occurrence specified char is   | contains the specified character.          |
/// |          | found or not.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstOfChar_Success) {
    const size_t found1 = const_std_str.find_first_of(testChar);
    const size_t found2 = const_core_str.find_first_of(testChar);

    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the extraction of a substring from a ``std::string`` & ``core::String`` is successful.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string ara::core::internal::basic_string::substr(size_type, size_type) const`
///
/// :cpp:func:`ara::core::internal::basic_string::c_str`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_SubstrMethodCheck_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Extract| The substring is storred in substr1.       |
/// |          | the substring in another String variable (substr1). |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Extract| The substring is storred in substr2.       |
/// |          | the substring in another ara core String variable   |                                            |
/// |          | (substr2).                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the sub String variables (substr1 & substr2)| The last character has been added removed. |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_SubstrMethodCheck_Success) {
    const std::string& substr1 = const_std_str.substr();
    const ara::core::String& substr2 = const_core_str.substr();

    IsStringEqual(substr1.c_str(), substr2.c_str());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the Front character from ``std::string`` & ``core::String`` are equal using the front method.
///
/// *Methods under Test:*
///
/// :cpp:func:`CharT& ara::core::internal::basic_string::front()`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FrontOperation_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| The front character for both the strings   |
/// |          | ), Check for the front character using front method.| are equal.                                 |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FrontOperation_Success) {
    IsStringEqual(core_str, std_str);
    EXPECT_EQ(std_str.front(), core_str.front());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the front character from a ``std::string`` & ``core::String`` are equal and cannot be modified using the front method.
///
/// *Methods under Test:*
///
/// :cpp:func:`CharT& ara::core::internal::basic_string::front() const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FrontConst_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| The front character for both the strings   |
/// |          | ), Check for the front character using front method.| are equal and cannot be modified (const).  |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FrontConst_Success) {
    IsStringEqual(const_core_str, const_std_str);
    EXPECT_EQ(const_std_str.front(), const_core_str.front());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the last character from a ``std::string`` & ``core::String`` are equal using back method.
///
/// *Methods under Test:*
///
/// :cpp:func:`CharT& ara::core::internal::basic_string::back()`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_BackOperation_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| The last character for both the strings are|
/// |          | ), Check for the last character using back method.  | equal.                                     |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_BackOperation_Success) {
    EXPECT_EQ(std_str.back(), core_str.back());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the last character from a``std::string`` & ``core::String`` are equal and cannot be modified using back method.
///
/// *Methods under Test:*
///
/// :cpp:func:`CharT& ara::core::internal::basic_string::back() const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_BackConstOperation_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| The last character for both the strings are|
/// |          | ), Check for the last character using back method.  | equal and cannot be modified (const).      |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_BackConstOperation_Success) {
    EXPECT_EQ(const_std_str.back(), const_core_str.back());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the allocator associated with ``std::string`` & ``core::String`` variables are the same using get allocator method.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::get_allocator`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_GetAllocatorOfString_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| The allocator associated with both the     |
/// |          | ),Check for the allocator associated with the String| strings are same.                          |
/// |          | variables are same.                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_GetAllocatorOfString_Success) {
    const auto& allo1 = const_std_str.get_allocator();
    const auto& allo2 = const_core_str.get_allocator();

    EXPECT_EQ(allo1, allo2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``core::StringView`` in a ``core::String`` using the find method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03315` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character pointer(cmp_str) & store String  | A character pointer is created.            |
/// |          | "Test" in it.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core StringView varaible(sv) &        | A stringview(view) created & initialized.  |
/// |          | initialize it with the character pointer(cmp_str).  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String varaible(str) & initialize| A String(str) created & initialized.       |
/// |          | it with another String 'Testing'.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check using find method the position of First       | The StringView(sv) is successfully found & |
/// |          | occurence of 'sv' in 'str'.                         | last occurence of 'sv' in 'str' is 0.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindView_Success) {
    const char* cmp_str = "Test";
    ara::core::StringView sv(cmp_str);
    ara::core::String str = "Testing";
    ara::core::String::size_type pos = str.find(sv);
    ASSERT_EQ(0, pos);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``core::StringView`` from a ``core::String`` using the rfind method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::rfind(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_RFindView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03316` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character pointer(cmp_str) & store String  | A character pointer is created.            |
/// |          | "ting" in it.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core StringView varaible(sv) &        | A stringview(view) created & initialized.  |
/// |          | initialize it with the character pointer(cmp_str).  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String varaible(str) & initialize| A String(str) created & initialized.       |
/// |          | it with another String '__Testing'.                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check using rfind method the position of last       | The StringView(sv) is successfully found & |
/// |          | occurence of 'sv' in str.                           | last occurence of sv in str is 5.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_RFindView_Success) {
    const char* cmp_str = "ting";
    ara::core::StringView sv(cmp_str);
    ara::core::String str = "__Testing";
    ara::core::String::size_type pos = str.rfind(sv);
    ASSERT_EQ(5, pos);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if all the discovery operations in the ``core::String`` succeeds.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find(CharT, size_type) const`
///
/// :cpp:func:`size_type ara::core::internal::basic_string::rfind(CharT, size_type) const`
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_of(CharT, size_type) const`
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_of(CharT, size_type) const`
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_not_of(CharT, size_type) const`
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_not_of(CharT, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindStandard_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "some     | An ara core String variable(s) is created. |
/// |          | String value" to it.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Find various character from the ara core String(s). | The Find operation returns all the correct |
/// |          | Check if all the find operations returns correct    | values, indicating that find works         |
/// |          | values.                                             | correctly with ara core String.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindStandard_Success) {
    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find('t'), Eq(6));
    ASSERT_THAT(s.rfind('t'), Eq(6));
    ASSERT_THAT(s.find_first_of('t'), Eq(6));
    ASSERT_THAT(s.find_first_not_of('t'), Eq(0));
    ASSERT_THAT(s.find_last_of('t'), Eq(6));
    ASSERT_THAT(s.find_last_not_of('t'), Eq(16));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``core::StringView`` in a ``core::String`` using the find method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03315` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(s) is      |
/// |          | "String" to it.                                     | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "some     | An ara core String variable(s) is created. |
/// |          | String value" to it.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Find StringView in ara core String(s) at index 5.   | The Find operation return the correct value|
/// |          | Check if the find operations returns correct value. | indicating that find works correctly with  |
/// |          |                                                     | ara core String.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindStringView_Success) {
    ara::core::StringView const sv = "string";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find(sv), Eq(5));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``core::StringView`` in a ``core::String`` using the rfind method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::rfind(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReverseFindStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03316` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(s) is      |
/// |          | "String" to it.                                     | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "some     | An ara core String variable(s) is created. |
/// |          | String value" to it.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Reverse Find StringView in ara core String(s) at    | The Reverse Find operation returns the     |
/// |          | index 5. Check if the find operations returns       | correct value indicating that find works   |
/// |          | correct value.                                      | correctly with ara core String.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReverseFindStringView_Success) {
    ara::core::StringView const sv = "string";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.rfind(sv), Eq(5));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``core::StringView`` in a ``core::String`` using the find_first_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_of(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstOfStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03317` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a core StringView variable sv. Assign "tv" to| ara core StringView variable sv is created.|
/// |          | it. Create a core String variable s. Assign         | ara core String variable s is created.     |
/// |          | "some string value" to it.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_of() method, position of first     | Position of first occurrence of character  |
/// |          | occurrence of a character specified in StringView sv| belonging to sv in s is returned. npos is  |
/// |          | in String s  with or without specifying starting    | expected when search is out of bounds.     |
/// |          | position in s is returned. We check if the position |                                            |
/// |          | is correct or if character doesn't exist (npos) or  |                                            |
/// |          | search is out of bounds (npos).                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstOfStringView_Success) {
    ara::core::StringView const sv = "tv";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_first_of(sv), Eq(6));
    ASSERT_THAT(s.find_first_of(sv, 6), Eq(6));
    ASSERT_THAT(s.find_first_of(sv, 7), Eq(12));
    ASSERT_THAT(s.find_first_of(sv, 13), Eq(ara::core::String::npos));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``core::StringView`` in a ``core::String`` using the find_last_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_of(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastOfStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03318` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a core StringView variable sv. Assign "tv" to| ara core StringView variable sv is created.|
/// |          | it. Create a core String variable s. Assign         | ara core String variable s is created.     |
/// |          | "some string value" to it.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_of() method, position of last       | Position of last occurrence of character   |
/// |          | occurrence of a character specified in StringView sv| belonging to sv in s is returned. npos is  |
/// |          | in String s with or without specifying starting     | expected when search is out of bounds.     |
/// |          | position in s is returned. We check if the position |                                            |
/// |          | is correct or if character doesn't exist (npos) or  |                                            |
/// |          | search is out of bounds (npos).                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastOfStringView_Success) {
    ara::core::StringView const sv = "tv";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_last_of(sv), Eq(12));
    ASSERT_THAT(s.find_last_of(sv, 11), Eq(6));
    ASSERT_THAT(s.find_last_of(sv, 5), Eq(ara::core::String::npos));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the first occurrence of a ``core::StringView`` not in a ``core::String`` using the find_first_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_first_not_of(basic_string_view\<CharT, Traits>, size_type0) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindFirstNotOfStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03319` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a core StringView variable sv. Assign        | ara core StringView variable sv is created.|
/// |          | "some ring alu" to it. Create a core String variable| ara core String variable s is created.     |
/// |          | s. Assign "some string value" to it.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_first_not_of() method, position of first | Position of first occurrence of character  |
/// |          | occurrence of a character not specified in          | not belonging to sv in s is returned.      |
/// |          | StringView sv in String s with or without specifying|                                            |
/// |          | starting position in s is returned. We check if the |                                            |
/// |          | returned position is correct.                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindFirstNotOfStringView_Success) {
    ara::core::StringView const sv = "some ring alu";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_first_not_of(sv), Eq(6));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify finding the last occurrence of a ``core::StringView`` not in a ``core::String`` using the find_last_not_of method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::find_last_not_of(basic_string_view\<CharT, Traits>, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FindLastNotOfStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03320` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a core StringView variable sv. Assign        | ara core StringView variable sv is created.|
/// |          | "some ring alu" to it. Create a core String         | ara core String variable s is created.     |
/// |          | variable s. Assign "some string value" to it.       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Using find_last_not_of() method, position of last   | Position of last occurrence of character   |
/// |          | occurrence of a character not specified in          | not belonging to sv in s is returned.      |
/// |          | StringView sv in String s with or without specifying|                                            |
/// |          | starting position in s is returned. We check if the |                                            |
/// |          | returned position is correct.                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FindLastNotOfStringView_Success) {
    ara::core::StringView const sv = "some ring alu";

    ara::core::String const s = "some string value";

    ASSERT_THAT(s.find_last_not_of(sv), Eq(12));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the at method returns the correct character from the ``core::String``.
///
/// *Methods under Test:*
///
/// :cpp:func:`CharT& ara::core::internal::basic_string::at(size_type)`
///
/// :cpp:func:`const CharT& ara::core::internal::basic_string::at(size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AtMethodWorks_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface & Boundary value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s1).Initialize  | The ara core String variable is created    |
/// |          | it with a String("Hello World!").                   | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for various places of the character using at  | It should return the character from that   |
/// |          | method.                                             | specific position.                         |
/// |          | For example - s1.at(0).                             | It returns character 'H', hence at operator|
/// |          |                                                     | works.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AtMethodWorks_Success) {
    ara::core::String s1 = "Hello World!";
    char firstWordLetter = s1.at(0);
    char secondWordLetter = s1.at(6);
    char finalChar = s1.at(s1.length() - 1);

    ASSERT_THAT(firstWordLetter, Eq('H'));
    ASSERT_THAT(secondWordLetter, Eq('W'));
    ASSERT_THAT(finalChar, Eq('!'));

    EXPECT_ANY_THROW(s1.at(s1.length()));

    // tests for const variant of at()
    const ara::core::String s2 = "Hello!";
    firstWordLetter = s2.at(0);
    finalChar = s2.at(s2.length() - 1);

    ASSERT_THAT(firstWordLetter, Eq('H'));
    ASSERT_THAT(finalChar, Eq('!'));

    EXPECT_ANY_THROW(s2.at(s2.length()));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the Access operator('[ ]') returns the correct ``char`` from the ``core::String``.
///
/// *Methods under Test:*
///
/// :cpp:func:`CharT& ara::core::internal::basic_string::operator[](size_type)`
///
/// :cpp:func:`CharT const& ara::core::internal::basic_string::operator[](size_type) const`
///
/// :cpp:func:`ara::core::internal::basic_string::length`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AccessOperatorWorks_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s1).Initialize  | The ara core String variable is created    |
/// |          | it with a String("Hello!").                         | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for various places of the character using the | It should return the character from that   |
/// |          | access operator.                                    | specific position.                         |
/// |          | For example - s1[0].                                | It is equal to character 'H', hence the    |
/// |          |                                                     | access operator works.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AccessOperatorWorks_Success) {
    ara::core::String s1 = "Hello!";
    char firstLetter = s1[0];
    ASSERT_THAT(firstLetter, Eq('H'));

    char lastChar = s1[s1.length() - 1];
    ASSERT_THAT(lastChar, Eq('!'));
    EXPECT_NO_THROW(s1[s1.length()]);
    EXPECT_NO_THROW(s1[s1.length() + 2]);

    // tests for const variant of operator []
    const ara::core::String s2 = "World!";
    firstLetter = s2[0];
    ASSERT_THAT(firstLetter, Eq('W'));

    lastChar = s2[s2.length() - 2];
    ASSERT_THAT(lastChar, Eq('d'));
    EXPECT_NO_THROW(s2[s2.length()]);
    EXPECT_NO_THROW(s2[s2.length() + 5]);
}
}  // namespace core_string_ut
