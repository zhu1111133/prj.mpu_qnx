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
/// **Test Case:** Verify erasing a character from a specific index of a ``std::string`` & ``core::String`` using erase method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::erase(size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_EraseMethodUsingPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Erase | A String variable is created & erased at   |
/// |          | at the position 'pos' (0).                          | position 0.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Erase at position 'pos' (0).                        | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_EraseMethodUsingPos_Success) {
    const size_t pos = 0;

    std_str.erase(pos);
    core_str.erase(pos);

    IsStringEqual(core_str, std_str);
    IsStringEmpty(core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify erasing a character from a specific start position iterator of a ``std::string`` & ``core::String`` using the erase method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::erase(const_iterator)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_EraseStringUsingIterator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Erase | A String variable is created & erased from |
/// |          | at the begining of strExemplary.                    | the begining of strExemplary.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Erase at the begining of strDest.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_EraseStringUsingIterator_Success) {
    std_str.erase(std_str.begin());
    core_str.erase(core_str.begin());

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify erasing a set of characters from a specific start iterator to a specific end iterator of a ``std::string`` & ``core::String`` using erase method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::erase(const_iterator, const_iterator)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_EraseUsingIterator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Erase  | A String variable is created & erased from |
/// |          | from the begining & till the end of strExemplary.   | the begining, till the end of strExemplary.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Erase from the begining & till the end of strDest.  | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_EraseUsingIterator_Success) {
    std_str.erase(std_str.begin(), std_str.end());
    core_str.erase(core_str.begin(), core_str.end());

    IsStringEqual(core_str, std_str);
    IsStringEmpty(core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a ``std::string`` & ``core::String`` from a particular position and length of replacements in a ``std::string`` & ``core::String`` respectively using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(size_type, size_type, basic_string const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceBasicUsingPosAndCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Replace| A String variable is replaced from the pos |
/// |          | from a specific position (pos), till count          | (0), till count (testStrLen).              |
/// |          | (testStrLen).                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace from a specific position (pos), till count  | from the pos(0), till count (testStrLen).  |
/// |          | (testStrLen).                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceBasicUsingPosAndCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    std_str.replace(pos, count, inputStrStd);
    core_str.replace(pos, count, inputStrAra);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a ``std::string`` & ``core::String`` from a particular start and stop iterator in a ``std::string`` & ``core::String`` respectively using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, basic_string const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceUsingIterator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Replace| A String variable is replaced with         |
/// |          | from the begining of strExemplary + pos, till count | 'inputStrStd'.                             |
/// |          | + strExemplary with 'inputStrStd'.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace from the begining of strDest + pos, till    | with 'inputStrAra'.                        |
/// |          | strDest + count with 'inputStrAra'.                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceUsingIterator_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    std_str.replace(std_str.begin() + pos, std_str.begin() + count, inputStrStd);
    core_str.replace(core_str.begin() + pos, core_str.begin() + count, inputStrAra);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a portion of ``std::string`` & ``core::String`` from a particular start and stop iterator in a ``std::string`` & ``core::String`` respectively using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class InputIt> basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, InputIt, InputIt)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceStringUsingTwoIterators_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (input). Initialize it | A String variable created and initialized  |
/// |          | with another String variable(testStr).              | with testStr.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary). Replace| A String variable is replaced with         |
/// |          | from the begining of strExemplary + pos, till count | 'input'.                                   |
/// |          | + strExemplary with input.begin() till input.end(). |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace from the begining of strDest + pos, till    | with 'input'.                              |
/// |          | strDest + count with input.begin() till input.end().|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceStringUsingTwoIterators_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const std::string input(testStr);

    std_str.replace(std_str.begin() + pos, std_str.begin() + count, input.begin(), input.end());
    core_str.replace(core_str.begin() + pos, core_str.begin() + count, input.begin(), input.end());

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a portion of a character array from a particular position and length of replacement in a ``std::string`` & ``core::String`` using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(size_type, size_type, CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharArrayUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary).Replace| A String variable is replaced with a       |
/// |          | the portion of strExemplary defined by count & pos  | portion of testStr.                        |
/// |          | with the substring of testStr defined by count2.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is replaced   |
/// |          | Replace the portion of strDest defined by count &   | with 'testStr'.                            |
/// |          | pos with the substring of testStr defined by count2.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharArrayUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;

    std_str.replace(pos, count, testStr, count2);
    core_str.replace(pos, count, testStr, count2);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a portion of ``character array`` from a starting point till another index of a substring in a ``std::string`` & ``core::String``using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharArrayUsingCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary).Replace| A String variable is replaced with a       |
/// |          | the portion of strExemplary defined by count & pos  | portion of testStr.                        |
/// |          | with the substring of testStr defined by count2.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is replaced   |
/// |          | Replace the portion of strDest defined by count &   | with 'testStr'.                            |
/// |          | pos with the substring of testStr defined by count2.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharArrayUsingCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;

    std_str.replace(std_str.begin() + pos, std_str.begin() + count, testStr, count2);
    core_str.replace(core_str.begin() + pos, core_str.begin() + count, testStr, count2);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a portion of ``character array`` from a starting position/iterator till another iterator or length of replacement of a substring in a ``std::string`` & ``core::String`` using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharArrUsingIterator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Replace| A String variable is replaced with a       |
/// |          | the portion of strExemplary defined by count & pos  | portion of testStr.                        |
/// |          | with the substring of testStr.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace the portion of strDest defined by count &   | with 'testStr'.                            |
/// |          | pos with the substring of testStr.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharArrUsingIterator_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    std_str.replace(std_str.begin() + pos, std_str.begin() + count, testStr);
    core_str.replace(core_str.begin() + pos, core_str.begin() + count, testStr);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a sequence of characters from a starting position till length of replacement in a ``std::string`` & ``core::String`` using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(size_type, size_type, size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Replace| A String variable is replaced with the     |
/// |          | the portion of strExemplary defined by count(number | character (testChar), count2 times.        |
/// |          | of character to be replaced) starting from pos. The |                                            |
/// |          | number of times the testChar is to be replaced is   |                                            |
/// |          | defined by count2.                                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace the portion of strDest defined by count     | with 'testChar'.                           |
/// |          | (number of character to be replaced) starting from  |                                            |
/// |          | pos. The number of times the testChar is to be      |                                            |
/// |          | replaced is defined by count2.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;

    std_str.replace(pos, count, count2, testChar);
    core_str.replace(pos, count, count2, testChar);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a sequence of characters from a starting iterator to an end iterator with a length of replacement in a ``std::string`` & ``core::String`` using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharIteratorUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Replace| A String variable is replaced with the     |
/// |          | the portion of strExemplary defined by count(number | character (testChar), count2 times.        |
/// |          | of character to be replaced) starting from pos. The |                                            |
/// |          | number of times the testChar is to be replaced is   |                                            |
/// |          | defined by count2.                                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace the portion of strDest defined by count     | with 'testChar'.                           |
/// |          | (number of character to be replaced) starting from  |                                            |
/// |          | pos. The number of times the testChar is to be      |                                            |
/// |          | replaced is defined by count2.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharIteratorUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const size_t count2 = testStrLen;

    std_str.replace(std_str.begin() + pos, std_str.begin() + count, count2, testChar);
    core_str.replace(core_str.begin() + pos, core_str.begin() + count, count2, testChar);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing an initializer list from a starting iterator to an end iterator in a ``std::string`` & ``core::String`` using replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, std::initializer_list<CharT>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InitializerListReplaceCharUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an Initializer list of char type(input).     | An Initializer list is created and         |
/// |          | Initialize the list with another String "testChar". | initialized with 'testChar'.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary). Replace| A String variable is replaced with the     |
/// |          | the portion of strExemplary defined by count(number | initializer list (input), count2 times.    |
/// |          | of character to be replaced) starting from pos with |                                            |
/// |          | 'input'. Thenumber of times the testChar is to be   |                                            |
/// |          | replaced is defined by count2.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is replaced   |
/// |          | Replace the portion of strDest defined by count     | with the initializer list (input), count2  |
/// |          | (number of character to be replaced) starting from  | times.                                     |
/// |          | pos with 'input'. The number of times the testChar  |                                            |
/// |          | is to be replaced is defined by count2.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InitializerListReplaceCharUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = 1;
    const std::initializer_list<char> input{testChar};

    std_str.replace(std_str.begin() + pos, std_str.begin() + count, input);
    core_str.replace(core_str.begin() + pos, core_str.begin() + count, input);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the pop back method of the last character to a ``std::string`` & ``core::String`` is successful.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::pop_back`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_PopBackCharToString_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| The last character has been added removed. |
/// |          | ), use pop_back method to remove the last character.|                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_PopBackCharToString_Success) {
    std_str.pop_back();
    core_str.pop_back();

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``core::String`` is replaced by a ``core::StringView`` using the replace method taking a position and a length.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(size_type, size_type, basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03312` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Replace the String view(strView) to core String(str)| The ara core String variable is replaced   |
/// |          | using the replace method from 0 till testStrLen.    | with core String View variable and copied  |
/// |          | Check if the String(strDest) is copied correctly.   | correctly.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharArray_Success) {
    TestStringCopiedOnce(funReplaceMethodShortened3);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing a portion of a ``core::String`` with a ``core::StringView`` using the replace method taking two positions and two sizes.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::replace(size_type pos1, size_type n1, T const& t, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharArrayUsingStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03313`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Replace the String view(strView) to core String(str)| The ara core String variable is replaced   |
/// |          | using the replace method from 0 till testStrLen.    | with core String View variable and copied  |
/// |          | Check if the String(strDest) is copied correctly.   | correctly.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharArrayUsingStringView_Success) {
    TestStringCopiedOnce(funReplaceMethodShortened5);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the replace method by replacing a ``core String`` with a ``core::StringView`` using two iterators.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceCharArrayUsingIterators_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03314`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Replace the String view(strView) to core String(str)| The ara core String variable is replaced   |
/// |          | using the replace method using iterators from begin | with core String View variable and copied  |
/// |          | to end. Check if the String(strDest) is copied      | correctly.                                 |
/// |          | correctly.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceCharArrayUsingIterators_Success) {
    TestStringCopiedOnce(funReplaceMethodIterators);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the implicit conversion of a ``core::String`` to a ``core::StringView`` using the operator basic_string_view.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string_view ara::core::internal::basic_string::operator basic_string_view\<CharT, Traits>() const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ImplicitConversionToStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03301`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "my String| An ara core String variable(s) is created &|
/// |          | " to it.                                            | assigned.                                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core StringView variable(sv). Assign s| The new StringView value is equal to       |
/// |          | (String variable)to it.                             | "my String".                               |
/// |          | Check if the value of ara core StringView is equal  |                                            |
/// |          | to ara core String ("my String").                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ImplicitConversionToStringView_Success) {
    ara::core::String s = "my string";

    ara::core::StringView sv = s;

    ASSERT_THAT(sv, Eq("my string"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing into ``core::String`` with a ``character array`` at a particular position and length using the replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(size_type, size_type, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceStandard_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "test     | An ara core String variable(sv) is created.|
/// |          | stuff!" in it.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Perform Replace operation in the core String        | The new value of String(s) is equal to     |
/// |          | variable to replace String(s) at index 5 with "code"| "test code!".                              |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to String ("test code!").                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceStandard_Success) {
    ara::core::String s = "test stuff!";
    s.replace(5, 5, "code");

    ASSERT_THAT(s, Eq("test code!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing into ``core::String`` with a ``core::StringView`` at a particular position and length using the replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(size_type, size_type, basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03312` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(sv) is     |
/// |          | "stringview" in it.                                 | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "test     | An ara core String variable(sv) is created.|
/// |          | stuff!" in it.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Perform Replace operation in the core String        | The new value of String(s) is equal to     |
/// |          | variable to replace partially String(s) at index 5  | "test stringview!".                        |
/// |          | with the StringView Variable(sv).                   |                                            |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to String ("test stringview!").              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceStringView_Success) {
    ara::core::StringView const sv = "stringview";

    ara::core::String s = "test stuff!";
    s.replace(5, 5, sv);

    ASSERT_THAT(s, Eq("test stringview!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing into ``core::String`` with a partial ``character array`` at a particular position and length using the replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::replace(size_type, size_type, T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceStringViewPart_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03313`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array(text).Assign "a char array"| A character array(text) is created.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "test     | An ara core String variable(sv) is created.|
/// |          | stuff!" in it.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Perform Replace operation in the core String        | The new value of String(s) is equal to     |
/// |          | variable to replace partially String(s) at index 5  | "test char!".                              |
/// |          | with partial character array(text).                 |                                            |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to String ("test char!").                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceStringViewPart_Success) {
    char const text[] = "a char array";

    ara::core::String s = "test stuff!";
    s.replace(5, 5, text, 2, 4);

    ASSERT_THAT(s, Eq("test char!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify replacing into ``core::String`` with a partial ``core::StringView`` with iterators using the replace method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::replace(const_iterator, const_iterator, basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReplaceViaIterators_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03314`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(sv) is     |
/// |          | "stringview" in it.                                 | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "test     | An ara core String variable(sv) is created.|
/// |          | stuff!" in it.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Perform Replace operation in the core String        | The new value of String(s) is equal to     |
/// |          | variable to replace partially String(s) using       | "test stringview!".                        |
/// |          | iterator with partial StringView variable(sv).      |                                            |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to String ("test stringview!").              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReplaceViaIterators_Success) {
    ara::core::StringView const sv = "stringview";

    ara::core::String s = "test stuff!";
    ara::core::String::const_iterator i1 = s.begin() + 5;
    ara::core::String::const_iterator i2 = s.begin() + 10;
    s.replace(i1, i2, sv);

    ASSERT_THAT(s, Eq("test stringview!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if ``char`` array copied from ``core::String`` is the same using copy method.
///
/// *Methods under Test:*
///
/// :cpp:func:`size_type ara::core::internal::basic_string::copy(CharT*, size_type, size_type) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyMethodWorks_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface, Fault injection & Boundary value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String object (s1). Initialize it| The ara core String variable is created &  |
/// |          | with "Hello World!".                                | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a character array(arr1) and copy a part of   | The array variable is created &            |
/// |          | s1 into it                                          | correctly initialized.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a character array(arr2) and copy the end of  | The array variable is created &            |
/// |          | s1 into it                                          | correctly initialized.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a character array(arr2) and try to copy past | The program aborts                         |
/// |          | the end of s1 into it                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyMethodWorks_Success) {
    ara::core::String s1 = "Hello World!";
    char arr1[5];
    s1.copy(arr1, 5);
    ASSERT_THAT(0, memcmp(arr1, "Hello", sizeof(arr1)));

    char arr2[6];
    s1.copy(arr2, 6, 6);
    ASSERT_THAT(0, memcmp(arr2, "World!", sizeof(arr2)));

    char arr3[4];
    EXPECT_ANY_THROW(s1.copy(arr3, 4, s1.length() + 1));
}
}  // namespace core_string_ut
