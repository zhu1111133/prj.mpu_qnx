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
/// **Test Case:** Verify that the concatenating assignment of ``ara::core::String`` & ``std::string`` instances with instances of their self-type results in equality.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator+=(basic_string const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompoundAssignEmptyStrToSelf_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Append| A String variable is created & initialized.|
/// |          | this variable with another String type variable     |                                            |
/// |          | (inputCharStd)using compound assignment operator(+=)|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Append this variable with another String variable   | initialized.                               |
/// |          | (inputCharAra)using compound assignment operator(+=)|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary) are equal or not.                     | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompoundAssignEmptyStrToSelf_CompareStdStr) {
    empty_std_str += inputCharStd;
    empty_core_str += inputCharAra;

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the compound assignment of ``ara::core::String`` & ``std::string`` instances with the same ``const char*`` results in their equality.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator+=(CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompoundAssignConstCharStr_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Append | A String variable is created & initialized.|
/// |          | this variable with another String type variable     |                                            |
/// |          | (testStr)using compound assignment operator(+=).    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with another String variable   | initialized.                               |
/// |          | (testStr) using compound assignment operator(+=).   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompoundAssignConstCharStr_CompareStdStr) {
    empty_std_str += testStr;
    empty_core_str += testStr;

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the compound assignment of ``ara::core::String`` & ``std::string`` instances with the same ``std::initializer_list<char>`` results in their equality.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator+=(std::initializer_list<CharT>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompoundAssignInitializerListChar_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an Initializer list for Char type (input)    | An Initializer list is created, which is   |
/// |          | initialized with a single character (testChar).     | initialized with a single character.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary). Append | A String variable is created & initialized.|
/// |          | this variable with the created list (input) using   |                                            |
/// |          | compound assignment operator(+=).                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with the created list (input)  | initialized.                               |
/// |          | using compound assignment operator(+=).             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompoundAssignInitializerListChar_CompareStdStr) {
    const std::initializer_list<char> input{testChar};

    empty_std_str += input;
    empty_core_str += input;

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that updating ``ara::core::String`` & ``std::string`` instances with ``append()`` API using the same size and character inputs makes them equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharUsingCount_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Append| A String variable is created & appended    |
/// |          | this variable with character type variable(testChar)| with the 'testChar'.                       |
/// |          | populating count (5) times.                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Append this variable with a character type variable | appended with the 'testChar'.              |
/// |          | (testChar) populating count (5) times.              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharUsingCount_CompareStdStr) {
    const size_t count = 5;

    empty_std_str.append(count, testChar);
    empty_core_str.append(count, testChar);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::Abort()`` is called when the ``append(ptr, position, count)`` API is passed a null-pointer.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(CharT const*, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStrPositionCount_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface, Fault Injection and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara::core::String (str). Initialize the   | A Basic string variable is created &       |
/// |          | variable with another string("sample").             | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use append method on str with a nullptr, pos and    |Abort is called when null pointer is passed.|
/// |          | count.                                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStrPositionCount_NullPointerCheck) {
    ara::core::internal::basic_string<char> str{"sample"};
    signal(SIGABRT, &abort_handler);
    EXPECT_EXIT(str.append(nullptr, 2, 1), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] append\\(ptr, pos, cnt\\) - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::Abort()`` is called when the ``append(ptr, count)`` API is passed a null-pointer.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStrCount_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface, Fault Injection and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic_string variable (str). Initialize the| A Basic string variable is created &       |
/// |          | variable with another string("sample").             | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use append method on str with a nullptr and count.  |Abort is called when null pointer is passed.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStrCount_NullPointerCheck) {
    ara::core::internal::basic_string<char> str{"sample"};
    signal(SIGABRT, &abort_handler);
    EXPECT_EXIT(str.append(nullptr, 2), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] append\\(ptr, cnt\\) - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::Abort()`` is called when the ``append(ptr)`` API is passed a null-pointer.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStr_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface, Fault Injection and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic_string variable (str). Initialize the| A Basic string variable is created &       |
/// |          | variable with another string("sample").             | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use append method on str with a nullptr.            |Abort is called when null pointer is passed.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStr_NullPointerCheck) {
    ara::core::internal::basic_string<char> str{"sample"};
    signal(SIGABRT, &abort_handler);
    EXPECT_EXIT(str.append(nullptr), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] append\\(ptr\\) - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::String`` & ``std::string`` behave identically when calling ``append(basic_string&, size_t, size_t)``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(basic_string const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStringUsingCountPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Append | A String variable is created & appended    |
/// |          | this variable with another String type variable     | with the 'inputCharStd'.                   |
/// |          | (inputCharStd) with starting position as pos (0) &  |                                            |
/// |          | the number of character as count.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with a another String type     | appended with the 'inputCharAra'.          |
/// |          | variable (inputCharAra) with starting position as   |                                            |
/// |          | pos (0) & the number of character as count.         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStringUsingCountPos_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    empty_std_str.append(inputCharStd, pos, count);
    empty_core_str.append(inputCharAra, pos, count);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::String`` & ``std::string`` behave identically when calling ``append(std::basic_string)``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(internal_type const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendBasicStringInternalTypeToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic String type variable for char type   | A basic String variable is created & is    |
/// |          | (input) initialized with a String (testStr).        | initialized with a String.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary). Append | A String variable is created & initialized.|
/// |          | this variable with 'input'.                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with 'input'.                  | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendBasicStringInternalTypeToString_Success) {
    const std::basic_string<char> input{testStr};

    empty_std_str.append(input);
    empty_core_str.append(input);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::String`` & ``std::string`` behave identically when calling ``append(std::basic_string&, size_type, size_type)``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(internal_type const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendInternalTypeUsingPosCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic String type variable for char type   | A basic String variable is created & is    |
/// |          | (input) initialized with a String (testStr).        | initialized with a String.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary). Append | A String variable is created & initialized.|
/// |          | this variable with 'input' starting from pos (0) &  |                                            |
/// |          | the number of character as count.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with 'input' starting from pos | initialized.                               |
/// |          | (0) & the number of character as count.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendInternalTypeUsingPosCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;
    const std::basic_string<char> input{testStr};

    empty_std_str.append(input, pos, count);
    empty_core_str.append(input, pos, count);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::String`` & ``std::string`` behave identically when calling ``append(char*, size_type)``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayUsingcount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Append | A String variable is created & appended    |
/// |          | this variable with character type variable(testStr).| with the 'testStr'.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with a character type variable | appended with the 'testStr'.               |
/// |          | (testStr).                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayUsingcount_Success) {
    const size_t count = testStrLen;

    empty_std_str.append(testStr, count);
    empty_core_str.append(testStr, count);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::String`` & ``std::string`` behave identically when calling ``append(size_type, char)``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharUsingCountEqualsTestStrLen_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary). Append | A String variable is created & appended    |
/// |          | this variable with character type variable(testChar)| with the 'testChar'.                       |
/// |          | populating count equals to the length of String.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Append this variable with a character type variable | appended with the 'testChar'.              |
/// |          | (testChar) populating count (testStrLen) times.     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharUsingCountEqualsTestStrLen_Success) {
    const size_t count = testStrLen;

    empty_std_str.append(count, testChar);
    empty_core_str.append(count, testChar);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::String`` & ``std::string`` behave identically when calling ``append`` with iterators.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class InputIt> basic_string& ara::core::internal::basic_string::append(InputIt first, InputIt last)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendIterator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (input) initialized    | A String variable is created, which is     |
/// |          | with the 'testStr'.                                 | initialized testStr.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary)         | A String variable is created, which is     |
/// |          | initialized with the sub String of 'input' using    | initialized with the sub String of input.  |
/// |          | String.begin() & String.end().                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest)   | The String variable is created, which is   |
/// |          | initialized with the sub String of 'input' using    | initialized with the sub String of input   |
/// |          | String.begin() & String.end().                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendIterator_Success) {
    const std::string input(testStr);

    empty_std_str.append(input.begin(), input.end());
    empty_core_str.append(input.begin(), input.end());

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``append`` overload taking a std::string and a count parameter exists and behaves as expected.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(basic_string const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendBasicStringUsingCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic String variable (input) initialized  | A basic String variable is created, which  |
/// |          | with the 'testStr'.                                 | is initialized testStr.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary).        | A String variable is created.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest)   | The String variable is created, which is   |
/// |          | Append the basic String 'input' to the strDest using| appended with the basic String variable    |
/// |          | count.                                              | input.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendBasicStringUsingCount_Success) {
    const std::basic_string<char> input{testStr};
    const size_t count = testStrLen;

    empty_std_str.append(input, count);
    empty_core_str.append(input, count);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a single Character to a ``core::String`` and ``std::string`` using insert(char) with position and count.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharUsingPosAndCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Insert| A String variable is created & initialized.|
/// |          | this variable with 'testChar' starting from pos (0) |                                            |
/// |          | & the number of char as count (testStrLen).         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Insert this variable with 'testChar' starting from  | initialized.                               |
/// |          | pos(0) & the number of char as count(testStrLen).   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharUsingPosAndCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    empty_std_str.insert(pos, count, testChar);
    empty_core_str.insert(pos, count, testChar);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a Character array to a ``core::String`` and ``std::string`` using insert(char*) with index and count.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharArrayUsingPosAndCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Insert| A String variable is created & initialized.|
/// |          | this variable with 'testStr' starting from pos (0)  |                                            |
/// |          | & the number of char as count (testStrLen).         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Insert this variable with 'testStr' starting from   | initialized.                               |
/// |          | pos(0) & the number of char as count(testStrLen).   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharArrayUsingPosAndCount_Success) {
    const size_t pos = 0;
    const size_t count = testStrLen;

    empty_std_str.insert(pos, testStr, count);
    empty_core_str.insert(pos, testStr, count);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a ``core::String`` to a ``core::String`` & inserting a ``std::string`` to a ``std::string`` using insert method with index
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, basic_string const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertBasicUsingPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary). Insert| A String variable is created & initialized.|
/// |          | this variable with 'inputStrStd' starting from pos  |                                            |
/// |          | (0).                                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest).     | The ara core String variable is created &  |
/// |          | Insert this variable with 'inputStrAra' starting    | initialized.                               |
/// |          | from pos(0).                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertBasicUsingPos_Success) {
    const size_t pos = 0;

    empty_std_str.insert(pos, inputStrStd);
    empty_core_str.insert(pos, inputStrAra);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a single Character to a ``core::String`` and ``std::string`` using insert method with iterator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(const_iterator, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharUsingIterator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary)        | A String variable is created, which is     |
/// |          | initialized with a character 'testChar' from begin()| initialized with a character 'testChar'.   |
/// |          | of strExemplary.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest)      | The String variable is created, which is   |
/// |          | initialized with with a character 'testChar' from   | initialized with a character 'testChar'.   |
/// |          | begin() of strDest.                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharUsingIterator_Success) {
    empty_std_str.insert(empty_std_str.begin(), testChar);
    empty_core_str.insert(empty_core_str.begin(), testChar);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a single Character to a ``core::String`` and ``std::string`` using insert method with position and count.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(const_iterator, size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharIteratorUsingCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary)        | A String variable is created, which is     |
/// |          | initialized with a character 'testChar' from begin()| initialized with a character 'testChar'    |
/// |          | of strExemplary, specify the number of copies to be | from the begining.                         |
/// |          | inserted with 'countArbitrary' (5).                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest)      | The String variable is created, which is   |
/// |          | initialized with with a character 'testChar' from   | initialized with a character 'testChar'.   |
/// |          | begin() of strDest, specify the number of copies to | from the begining.                         |
/// |          | be inserted with 'countArbitrary' (5).              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharIteratorUsingCount_Success) {
    const size_t countArbitrary = 5;

    empty_std_str.insert(empty_std_str.begin(), countArbitrary, testChar);
    empty_core_str.insert(empty_core_str.begin(), countArbitrary, testChar);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting into a ``core::String`` and ``std::string`` using iterator positions.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class InputIt> iterator ara::core::internal::basic_string::insert(const_iterator, InputIt, InputIt)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertIteratorString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a String type variable (input) initialized   | A String variable (input) is created &     |
/// |          | with a String (testStr).                            | initialized with a String.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String variable (strExemplary). Insert | A String variable is created & initialized |
/// |          | this variable with 'input' from the starting        | with insertion of another String varibale. |
/// |          | iterator to the ending iterator of the 'input'.     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (strDest).  | The ara core String variable is created &  |
/// |          | Insert this variable with 'input'from the starting  | initialized with insertion of another      |
/// |          | iterator to the ending iterator of the 'input'.     | String varibale.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertIteratorString_Success) {
    std::string input(testStr);

    empty_std_str.insert(empty_std_str.begin(), input.cbegin(), input.cend());
    empty_core_str.insert(empty_core_str.begin(), input.cbegin(), input.cend());

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a char to a ``std::string`` & ``core::String`` using the push_back method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::push_back(CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_PushBackCharToString_Success)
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
/// |  3       | In both the String variables (strDest & strExemplary| testChar has been added succesfully.       |
/// |          | ), add a character(testChar) using push_back method.|                                            |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_PushBackCharToString_Success) {
    std_str.push_back(testChar);
    core_str.push_back(testChar);

    IsStringEqual(core_str, std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``core::StringView`` to a ``core::String`` using the += operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator+=(basic_string_view<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03307` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(str).Initialize  | An ara core variable (str) is created &    |
/// |          | this String with String 'testStr'.                  | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Append the String view(strView) to core String(str).| The String view variable is appended to    |
/// |          | Check if the String(strDest) is copied correctly.   | core String variable and copied correctly. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorView_Success) {
    TestStringCopiedOnce(funAppendOperator);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``core::StringView`` to a ``core::String`` multiple times using the += operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator+=(basic_string_view<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorViewDouble_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03307` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(str).Initialize  | An ara core variable (str) is created &    |
/// |          | this String with String 'testStr'.                  | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Append the String view(strView) to core String(str).| The String view variable is appended to    |
/// |          | Check twice if the String(strDest) is copied        | core String variable and copied correctly  |
/// |          | correctly.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorViewDouble_Success) {
    TestStringCopiedTwice(funAppendOperator);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``core::StringView`` variable to ``core::String`` using the append method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(basic_string_view<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOpView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03308` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(str).Initialize  | An ara core variable (str) is created &    |
/// |          | this String with String 'testStr'.                  | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Append the String view(strView) to core String(str) | The String view variable is appended to    |
/// |          | using the append method.Check if the String(strDest)| core String variable and copied correctly. |
/// |          | is copied correctly.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOpView_Success) {
    TestStringCopiedOnce(funAppendMethod);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``char`` array is appended to a String using append method taking a position and length argument.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<!std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::append(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayParameterized_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03309` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (str) is created.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Append the Char array in the core String(strDest)   | The ara core String variable is appended & |
/// |          | till testStrLen using the append method.Check if the| it is copied correctly.                    |
/// |          | String(strDest) is copied correctly.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayParameterized_Success) {
    TestStringCopiedOncePositional(funAppendMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``Character Array`` to another ``core::String`` multiple times using the append method taking a position and length argument.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<!std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::append(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayDouble_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03309` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (str) is created.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Append the Char array twice in the core String      | The ara core String variable is appended & |
/// |          | (strDest) till testStrLen using the append method.  | it is copied correctly.                    |
/// |          | Check if the String(strDest) is copied correctly.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayDouble_Success) {
    TestStringCopiedTwicePositional(funAppendMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``character array`` to a ``core::String`` using the append method taking a position and length argument in a loop.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<!std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::append(T const& t, size_type pos, size_type n = npos)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayCorrect_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03309` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use nested for loop to iterate over all the possible| All the possible values of testStr has been|
/// |          | values of 'testStr', check if each value has been   | itterated and checked. The values has been |
/// |          | copied correctly and is equal to the strDest.       | copied correctly & is equal to strDest.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if it is not throwing any exception.          | It does not throw any exception.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayCorrect_Success) {
    TestStringCopiedOnceLoopValid(funAppendMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``character array`` to a ``core::String`` & ``std::string`` using the append method taking a position and length with a position larger than the string length.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<!std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::append(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayParametrizedOutsideBoundsPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Boundary value & Interface-based test, for :need:`SWS_CORE_03309` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String 'exemplary' and assign the sub  | A String variable is created and assigned  |
/// |          | String of testStrStr.                               | with substring of testStrStr.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another std String 'fromAra' and assign the  | A String variable is created and assigned  |
/// |          | substring of 'strDest'.                             | with substring of strDest.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the substrings (exemplary & fromAra)  | Both the substrings are equal.             |
/// |          | are equal.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayParametrizedOutsideBoundsPos_Success) {
    TestStringOutsideBoundsPos(funAppendMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``character array`` to a ``core::String`` & ``std::string`` using the append method taking a position and length with a length larger than the string length.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<!std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::append(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayParametrizedOutsideBoundsSize_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Boundary value & Interface-based test, for :need:`SWS_CORE_03309` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create two size type variables(pos & size) & assign | pos & size is created & initialized.       |
/// |          | pos = 0 & size = pos + length of string.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the substrings of strDest & testStrStr| Both the substrings are equal.             |
/// |          | are equal or not.                                   |                                            |
/// |          | Check if the String is copied correctly.            | String is copied correctly.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayParametrizedOutsideBoundsSize_Success) {
    TestStringOutsideBoundsSize(funAppendMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``core::StringView`` to a ``core::String`` using the assign method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03305` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String view 'strView' variable & | A core String(strView) is created &        |
/// |          | assign the String 'testStr' to the variable.        | assigned with 'testStr'.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Append the String view(strView) to core String(str) | The String view variable is appended to    |
/// |          | using the append method.Check if the String(strDest)| core String variable and copied correctly. |
/// |          | is copied correctly.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignView_Success) {
    TestStringCopiedOnce(funAssignMethodStringView);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``character array`` correctly by iterating over all the possible values of substring to a ``core::String`` using the assign operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::assign(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignCharArrayCorrect_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03306` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use nested for loop to iterate over all the possible| All the possible values of testStr has been|
/// |          | values of 'testStr', check if each value has been   | itterated and checked. The values has been |
/// |          | copied correctly and is equal to the strDest.       | copied correctly & is equal to strDest.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if it is not throwing any exception.          | It does not throw any exception.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignCharArrayCorrect_Success) {
    /// See the details of funAssignMethodPositional
    TestStringCopiedOnceLoopValid(funAssignMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``std::string`` to a ``core::String`` using the assign method taking a position and a size with a position larger than the string length.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::assign(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignCharArrayParametrizedOutsideBoundsPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Boundary value & Interface-based test, for :need:`SWS_CORE_03306` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std String 'exemplary' and assign the sub  | A String variable is created and assigned  |
/// |          | String of 'testStrStr'.                             | with substring of testStrStr.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another std String 'fromAra' and assign the  | A String variable is created and assigned  |
/// |          | substring of 'strDest'.                             | with substring of strDest.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both of the substrings (exemplary &        | Both the substrings are equal.             |
/// |          | fromAra) are equal.                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignCharArrayParametrizedOutsideBoundsPos_Success) {
    TestStringOutsideBoundsPos(funAssignMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``std::string`` to a ``core::String`` using the assign method taking a position and a size with a size larger than the string length.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::assign(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignCharArrayParametrizedOutsideBoundsSize_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Boundary value & Interface-based test, for :need:`SWS_CORE_03306` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create two size type variables(pos & size) & assign | pos & size is created & initialized.       |
/// |          | pos = 0 & size = pos + length of String.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the substrings of strDest & testStrStr| Both the substrings are equal.             |
/// |          | are equal or not.                                   |                                            |
/// |          | Check if the String is copied correctly.            | String is copied correctly.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignCharArrayParametrizedOutsideBoundsSize_Success) {
    TestStringOutsideBoundsSize(funAssignMethodPositional);
}

// TODO: Test if 2nd assigmnent has only one copy

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify during insertion of a ``core::StringView`` to a ``core::String`` that an exception is thrown when we go out of bounds using the insert method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type pos, basic_string_view<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharArrayParametrizedOutsideBoundsPos_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface, Fault Injection & Boundary value based test, for :need:`SWS_CORE_03310` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create two size type variables(pos & size) & assign | pos & size is created & initialized.       |
/// |          | pos = testStrLen & size = 1.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the case where size is expected to be greater | An exception is thrown when we go out of   |
/// |          | than 0, and if not, it throws an exception.         | bounds as the size is lesser than 0.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharArrayParametrizedOutsideBoundsPos_Success) {
    TestStringOutsideBoundsPosThrows(funInsertMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify insertion of a ``core::StringView`` to a ``core::String`` using the insert method taking a position and a size where the size is larger than the string length
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type pos, basic_string_view<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharArrayParametrizedOutsideBoundsSize_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface, Boundary value & Boundary based test, for :need:`SWS_CORE_03310` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create two size type variables(pos & size) & assign | pos & size is created & initialized.       |
/// |          | pos = 0 & size = pos + length of String.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the substrings of strDest & testStrStr| Both the substrings are equal.             |
/// |          | are equal or not.                                   |                                            |
/// |          | Check if the String is copied correctly.            | String is copied correctly.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharArrayParametrizedOutsideBoundsSize_Success) {
    TestStringOutsideBoundsSize(funInsertMethodPositional);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify insertion of a ``core::StringView`` to a ``core::String`` using the insert method taking a char array, two positions and a size.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::insert(size_type, T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharArrayFromBegining_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03311` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(strDest).        | An ara core variable (strDest) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the String is copied once correctly.       | String is copied correctly.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharArrayFromBegining_Success) {
    TestStringCopiedOnce(funInsertMethodShortened);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``character array`` to a ``core::String`` with specific count using the assign method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignStandard_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(s).              | A String object(s) is created.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign "my text" to the String variable(s) created. | Both the Strings are equal, which proves   |
/// |          | Check whether the value of 's' is equal to "my text"| that the assign method works correctly.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignStandard_Success) {
    ara::core::String s;
    s.assign("my text", 7);

    ASSERT_THAT(s, Eq("my text"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``ara::core::Abort`` method is called when assign method is used with a null pointer in place of a ``character array``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(CharT const*, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignStringCountPosition_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface & Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic_string variable (str). Initialize the| A Basic string variable is created &       |
/// |          | variable with another string("sample").             | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use assign method on str with a nullptr, pos and    |Abort is called when null pointer is passed.|
/// |          | count. On passing a null pointer, the abort function|                                            |
/// |          | is called with a message.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignStringCountPosition_NullPointerCheck) {
    ara::core::internal::basic_string<char> str{"sample"};
    signal(SIGABRT, &abort_handler);
    EXPECT_EXIT(str.assign(nullptr, 2, 1), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] assign\\(ptr, pos, cnt\\) - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``ara::core::Abort`` method is called when the assign method taking a count argument is used with a null pointer in-place of a ``character array``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_String& ara::core::internal::basic_string::assign(CharT const*, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignStringCount_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface & Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic_string variable (str). Initialize the| A Basic string variable is created &       |
/// |          | variable with another string("sample").             | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use assign method on str with a nullptr and count.  |Abort is called when null pointer is passed.|
/// |          | On passing a null pointer, the abort function is    |                                            |
/// |          | called with a message.                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignStringCount_NullPointerCheck) {
    ara::core::internal::basic_string<char> str{"sample"};
    signal(SIGABRT, &abort_handler);
    EXPECT_EXIT(str.assign(nullptr, 2), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] assign\\(ptr, cnt\\) - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``ara::core::Abort`` method is called when assign method is used with a null pointer in place of a ``character array``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignString_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface & Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a basic_string variable (str). Initialize the| A Basic string variable is created &       |
/// |          | variable with another string("sample").             | Initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use assign method on str with a nullptr.            |Abort is called when null pointer is passed.|
/// |          | On passing a null pointer, the abort function is    |                                            |
/// |          | called with a message.                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignString_NullPointerCheck) {
    ara::core::internal::basic_string<char> str{"sample"};
    signal(SIGABRT, &abort_handler);
    EXPECT_EXIT(str.assign(nullptr), testing::KilledBySignal(SIGABRT), "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] assign\\(ptr\\) - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``core::StringView`` to a ``core::String`` using the assign method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignFromStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03305` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core StringView variable(sv). Assign  | A StringView object(sv) is created & value |
/// |          | "my stringview" to the above variable.              | is assigned.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Use assign   | An ara core String object(s) is created &  |
/// |          | method to assign StringView(sv) value to the core   | StringView value(sv) is assigned to it.    |
/// |          | String variable(s).                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the value of ara core String(s) is    | Value of ara core String(s) is equal to    |
/// |          | equal to "my stringview".                           | "my stringview", which confirms that the   |
/// |          |                                                     | assign method works correctly.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignFromStringView_Success) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s;
    s.assign(sv);

    ASSERT_THAT(s, Eq("my stringview"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify partially assigning a ``core::StringView`` to a ``core::String`` using the assign method taking a position and length argument.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::assign(T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignFromStringViewPart_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03306` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core StringView variable(sv). Assign  | A StringView object(sv) is created & value |
/// |          | "my stringview" to the above variable.              | is assigned.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Use assign   | An ara core String object(s) is created &  |
/// |          | method to assign StringView(sv) value to the core   | StringView value(sv) is partially assigned |
/// |          | String variable(s) partially,from index 3 to index 6| to it.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the value of ara core String(s) is    | Value of ara core String(s) is equal to    |
/// |          | equal to "String".                                  | "String", which confirms that the assign   |
/// |          |                                                     | method works correctly for partial         |
/// |          |                                                     | assignment.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignFromStringViewPart_Success) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s;
    s.assign(sv, 3, 6);

    ASSERT_THAT(s, Eq("string"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``core::String`` to a partial ``core::String`` using the assign method taking a position and a size argument.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(basic_string const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignEmptyStringCopyPartOfAraCoreString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(sv). Assign      | An ara core String object(sv) is created & |
/// |          | "my String" to the above variable.                  | value is assigned.                         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Use assign   | An ara core String object(s) is created &  |
/// |          | method to assign StringView(sv) value to the core   | StringView value(sv) is partially assigned |
/// |          | String variable(s) partially,from index 3 to index 6| to it.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the value of ara core String(s) is    | Value of ara core String(s) is equal to    |
/// |          | equal to "String".                                  | "String", which confirms that the assign   |
/// |          |                                                     | method works correctly for partial         |
/// |          |                                                     | assignment of ara core String variable.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignEmptyStringCopyPartOfAraCoreString_Success) {
    ara::core::String const sv = "my string";

    ara::core::String s;
    s.assign(sv, 3, 6);

    ASSERT_THAT(s, Eq("string"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a partial ``std::string`` to a ``core::String`` using the assign method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::assign(internal_type const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignEmptyStringCopyPartOfStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(sv). Assign "my String"| A std String object(sv) is created & value |
/// |          | to the above variable.                              | is assigned.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Use assign   | An ara core String object(s) is created &  |
/// |          | method to assign StringView(sv) value to the core   | StringView value(sv) is partially assigned |
/// |          | String variable(s) partially,from index 3 to index 6| to it.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the value of ara core String(s) is    | Value of ara core String(s) is equal to    |
/// |          | equal to "String".                                  | "String", which confirms that the assign   |
/// |          |                                                     | method works correctly for partial         |
/// |          |                                                     | assignment of std String variable.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignEmptyStringCopyPartOfStdString_Success) {
    std::string const sv = "my string";

    ara::core::String s;
    s.assign(sv, 3, 6);

    ASSERT_THAT(s, Eq("string"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``core::String`` to an empty ``core::String`` with iterators using the assign method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class InputIt> basic_string& ara::core::internal::basic_string::assign(InputIt, InputIt)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignEmptyStringCopyStringBetweenIterators_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(sv). Assign "my String"| A std String object(sv) is created & value |
/// |          | to the above variable.                              | is assigned.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Use assign   | An ara core String object(s) is created &  |
/// |          | method to assign StringView(sv) value to the core   | StringView value(sv) is assigned to it.    |
/// |          | String variable(s) from begin to end of sv.         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the value of ara core String(s) is    | Value of ara core String(s) is equal to    |
/// |          | equal to "my String".                               | "my String", which confirms that the assign|
/// |          |                                                     | method works correctly for assignment of   |
/// |          |                                                     | std String variable.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignEmptyStringCopyStringBetweenIterators_Success) {
    ara::core::String const sv = "my string";

    ara::core::String s;
    s.assign(sv.begin(), sv.end());

    ASSERT_THAT(s, Eq("my string"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``char`` array to a ``core::String`` using the append method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStandard_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(s).Assign "test "| An ara core String object(s) is created &  |
/// |          | to the above variable.                              | value is assigned.                         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Append "my text" to the above ara core String(s).   | ara core String is appended by "my text".  |
/// |          | Check if the value of String(s) is appended by the  | The new String value is equal to "test my  |
/// |          | String("my text").                                  | text".                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStandard_Success) {
    ara::core::String s = "test ";
    s.append("my text");

    ASSERT_THAT(s, Eq("test my text"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``core::StringView`` to a ``core::String`` using the append method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(basic_string_view<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03308` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core StringView variable(sv). Assign  | An ara core StringView object(s) is created|
/// |          | "my stringview" to the above variable.              | & value is assigned.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Assign "test"| ara core String is appended by StringView  |
/// |          | to it. Append StringView variable(sv) to the above  | variable("my stringview").                 |
/// |          | ara core String(s). Check if the value of String(s) | The new String value is equal to "test my  |
/// |          | is appended by the StringView and now equals to     | stringview".                               |
/// |          | "test my stringview".                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStringView_Success) {
    ara::core::StringView const sv = "my stringview";

    ara::core::String s = "test ";
    s.append(sv);

    ASSERT_THAT(s, Eq("test my stringview"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a partial ``character array`` to a ``core::String`` using the append method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::append(CharT const*, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStringViewPart_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array(text). Assign "my char     | A character array(text) is created & value |
/// |          | array" to the above variable.                       | is assigned.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Assign "test"| ara core String is appended by partial     |
/// |          | to it. Append character array(text) to the above ara| character array("char").                   |
/// |          | core String(s) from index 3 & 4 characters("char"). |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the value of String(s) is appended by the  | The new String value is equal to "test     |
/// |          | partial character array & now equals to "test char".| char".                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStringViewPart_Success) {
    char const text[] = "my char array";

    ara::core::String s = "test ";
    s.append(text, 3, 4);

    ASSERT_THAT(s, Eq("test char"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify appending a ``std::string`` to a ``core::String`` using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator+=(internal_type const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperator_AraCoreStringConcatenateStdStringToEnd_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "test".   | A String variable(s) is created & assigned.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create std String variable(c). Assign "c" to it.    | The new String value is equal to "test c". |
/// |          | Append the core String(s) with std String(c).       |                                            |
/// |          | Check if the value of ara core String is equal to   |                                            |
/// |          | "test c".                                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperator_AraCoreStringConcatenateStdStringToEnd_Success) {
    ara::core::String s = "test ";
    std::string const c = "c";

    s += c;

    ASSERT_THAT(s, Eq("test c"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a ``character array`` to a ``core::String`` using the insert method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, const CharT*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertStandard_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "test !". | An ara core String variable(s) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Perform insert operation in the core String variable| The new value of String(s) is equal to     |
/// |          | to place the String ("text") at position 5.         | "test text!".                              |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to ara core String ("test text!").           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertStandard_Success) {
    ara::core::String s = "test !";
    s.insert(5, "text");

    ASSERT_THAT(s, Eq("test text!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the insert method taking a ``character array`` aborts when a nullptr is passed.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, const CharT*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertStandard_Abort)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface-based & Fault Injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "test !". | An ara core String variable(s) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Pass nullptr to insert operation                    | Explicit Program abort.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertStandard_Abort) {
    ara::core::String s = "test !";

    ASSERT_DEATH(s.insert(4,nullptr), "insert\\(\\index, ptr\\)\\ - nullptr passed");
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting an ``initializer list`` to a ``core::String`` using the insert method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(const_iterator, std::initializer_list\<CharT>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_Insert_IntoAraCoreString_AddCharsFromInitializerListAtBeginning)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable(s). Assign "test!".  | An ara core String variable(s) is created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Perform Insert operation in the core String variable| The new value of String(s) is equal to     |
/// |          | to place the character array ({'t', 'e', 'x', 't'}) | "test text!".                              |
/// |          | from the begining of the String(s).                 |                                            |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to ara core String ("test text!").           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_Insert_IntoAraCoreString_AddCharsFromInitializerListAtBeginning) {
    ara::core::String s = " test!";
    s.insert(s.begin(), {'t', 'e', 'x', 't'});

    ASSERT_THAT(s, Eq("text test!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if SIGABRT is triggered when attempting to insert a ``core::StringView`` into a ``core::String`` at positions that are out of bounds.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename = typename std::enable_if\<std::is_convertible\<T const&, basic_string_view\<CharT, Traits>>::value && !std::is_convertible\<T const&, CharT const*>::value>::type> basic_string& ara::core::internal::basic_string::insert(size_type, T const&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_Insert_StringViewIntoString_AbortDueToOutOfBoundary_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface-based test, for :need:`SWS_CORE_03311`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core String variable s & assign "test!"   | An ara core String variable(s) is created. |
/// |          | to it. Create a StringView object sv and assign     | StringView object sv is created.           |
/// |          | character array "test" to it. Register signal       | Signal abort registered to abort_handler.  |
/// |          | abort to abort_handler.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Attempt to trigger a SIGABRT by inserting StringView| SIBABRT is expected to be triggered in all |
/// |          | sv into String s from a specific position of sv into| test cases.                                |
/// |          | a specific position in s.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Attempt to insert a StringView into String s from   | No SIGABRT is expected to be triggered.    |
/// |          | valid indices pos1 and pos2.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_Insert_StringViewIntoString_AbortDueToOutOfBoundary_Success) {
    ara::core::String s = " test!";
    ara::core::StringView const sv = "test";

    signal(SIGABRT, &abort_handler);

    EXPECT_EXIT(s.insert(10, sv, 1), testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[String<T>\\]\\[FATAL\\] insert\\(\\) - Passed insertion index 1 is out of range*");
    EXPECT_EXIT(s.insert(1, sv, 10), testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[String<T>\\]\\[FATAL\\] insert\\(\\) - Passed insertion index 2 is out of range*");
    EXPECT_NO_FATAL_FAILURE(s.insert(0, sv, 0));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a ``core::StringView`` to a ``core::String`` using the insert method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertStringView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03310` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an core StringView variable(sv). Assign      | An ara core StringView variable(sv) is     |
/// |          | "stringview".                                       | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "test!" in| An ara core String variable(sv) is created.|
/// |          | it.                                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Perform Insert operation in the core String variable| The new value of String(s) is equal to     |
/// |          | to place the StringView variable(sv) at index 5.    | "test stringview!".                        |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to ara core String ("test stringview!").     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertStringView_Success) {
    ara::core::StringView const sv = "stringview";

    ara::core::String s = "test !";
    s.insert(5, sv);

    ASSERT_THAT(s, Eq("test stringview!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inserting a partial ``character array`` to a ``core::String`` using the insert method.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, const basic_string&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InsertCharArrayPart_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03311` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a character array(text).Assign "a char array"| A character array(text) is created.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an core String variable(s). Assign "test!" in| An ara core String variable(sv) is created.|
/// |          | it.                                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Perform Insert operation in the core String variable| The new value of String(s) is equal to     |
/// |          | to place the character array(text) at index 5.      | "test char!".                              |
/// |          | Check if the new value of ara core String(s) is     |                                            |
/// |          | equals to ara core String ("test char!").           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InsertCharArrayPart_Success) {
    char const text[] = "a char array";

    ara::core::String s = "test !";
    s.insert(5, text, 2, 4);

    ASSERT_THAT(s, Eq("test char!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an instance of ``std::initializer_list<char>`` can be inserted into an ``ara::core::String``.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(const_iterator, std::initializer_list\<CharT>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, insertFun_iterator_iniList)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an empty ara::core::String variable          | The empty string variables are             |
/// |          | empty_core_str and an empty std::string variable    | created.                                   |
/// |          | empty_std_str.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an std::initializer_list<char> input         | The std::initializer_list<char> input is   |
/// |          | variable from the character 'c'.                    | created with the value 'c'.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Insert the input into empty_core_str and            | The input is inserted into the empty       |
/// |          | empty_std_str using the insert() method.            | strings using the insert() method.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if empty_core_str and empty_std_str are equal | The strings are equal.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, insertFun_iterator_iniList) {
    const std::initializer_list<char> input{testChar};

    empty_std_str.insert(empty_std_str.begin(), input);
    empty_core_str.insert(empty_core_str.begin(), input);

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``insert`` overload taking two positions and a String as arguments is present and works.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::insert(size_type, const basic_string&, size_type, size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, insertFun_pos1_T_pos2)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Insert the test_string from position 1 into std_str | The test_string is inserted into the       |
/// |          | and core_str at position 2.                         | strings at position 2.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if std_str and core_str are equal.            | The strings are equal.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, insertFun_pos1_T_pos2) {
    const size_t pos = 0;

    std_str.insert(pos + 2, inputStrStd, pos + 1);
    core_str.insert(pos + 2, inputStrAra, pos + 1);

    IsStringEqual(core_str, std_str);
}
}  // namespace core_string_ut
