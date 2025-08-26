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
/// **Test Case:** Verify if a self-appended BasicString is the same as a self-appended std:string using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd). Initialize it| A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize it with 'strStd' + 'strStd'.             | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'str' + 'str'.                   | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorString_Success) {
    const std::string strStd(testStr);
    const std::string strExemplary = strStd + strStd;

    const ara::core::String str(testStr);
    const ara::core::String strDest = str + str;

    IsStringEqual(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``std::string`` & ``core::String`` appended on right with the same character array are the same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorCharArrayToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize it with 'strStd' + 'testStr'.            | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'str' + 'testStr'.               | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorCharArrayToString_Success) {
    EXPECT_EQ(const_std_str + testStr, const_core_str + testStr);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``std::string`` & ``core::String`` appended on right with another ``std::string`` are the same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorStdStringToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize it with 'strStd' + 'strStd'.             | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'str' + 'strStd'.                | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorStdStringToString_Success) {
    EXPECT_EQ(const_std_str + const_std_str, const_core_str + const_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``std::string`` & ``core::String`` appended on right with a char are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator> const&, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorCharToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize it with 'strStd' + 'testChar'.           | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'str' + 'testChar'.              | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorCharToString_Success) {
    EXPECT_EQ(const_std_str + testChar, const_core_str + testChar);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``std::string`` & ``core::String`` appended on left with another ``std::string`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorLeftCharArrayToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize it with 'testStr' + 'strStd '.           | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'testStr'+'str'.                 | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorLeftCharArrayToString_Success) {
    EXPECT_EQ(testStr + const_std_str, testStr + const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``std::string`` & ``core::String`` appended on left with another ``std::string`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(std::basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendOperatorStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize the first String 'strStd' +'strStd '.    | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'strStd'+ 'str'.                 | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendOperatorStdString_Success) {
    EXPECT_EQ(const_std_str + const_std_str, const_std_str + const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``std::string`` & ``core::String`` appended on left with an rvalue ``std::string`` & ``core::String`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator>&&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendRValueToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize the first String String("test ")+'strStd'| initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with String ("test ") + 'str'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendRValueToString_Success) {
    const std::string strStd(testStr);
    const std::string strExemplary = std::string("test ") + strStd;

    const ara::core::String str(testStr);
    const ara::core::String strDest = ara::core::String("test ") + str;

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``std::string`` & ``core::String`` appended on right with an rvalue ``std::string`` & ``core::String`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator>&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendStringToRValue_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize the first String with 'strStd' +         | initialized.                               |
/// |          | String("test ").                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with 'str' + String ("test ").        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendStringToRValue_Success) {
    const std::string strStd(testStr);
    const std::string strExemplary = strStd + std::string(" test");

    const ara::core::String str(testStr);
    const ara::core::String strDest = str + ara::core::String(" test");

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if an rvalue ``std::string`` & ``core::String`` appended with another rvalue ``std::string`` & ``core::String`` respectively are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator>&&, basic_string\<CharT, Traits, Allocator>&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendRValueStrToRValueStr_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | The std String variable is created &       |
/// |          | Initialize the first String with concatenation of   | initialized with concatenated String.      |
/// |          | ("test1 ") + (" test2").                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable (strDest).       | An ara core String variable is created &   |
/// |          | Initialize it with concatenation of ("test1 ") +    | initialized with concatenated String.      |
/// |          | (" test2").                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendRValueStrToRValueStr_Success) {
    const std::string strExemplary = std::string("test1 ") + std::string(" test2");

    const ara::core::String strDest = ara::core::String("test1 ") + ara::core::String(" test2");

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character array`` appended on right with an rvalue ``std::string`` & ``core::String`` are the same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(CharT const*, basic_string\<CharT, Traits, Allocator>&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharArrayToRValueStr_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | The std String variable is created &       |
/// |          | Initialize the first String with 'testStr' +        | initialized.                               |
/// |          | String("test ").                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable (strDest).       | The ara core String variable is created    |
/// |          | Initialize it with 'testStr' + String ("test ").    | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharArrayToRValueStr_Success) {
    const std::string strExemplary = testStr + std::string(" test");

    const ara::core::String strDest = testStr + ara::core::String(" test");

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character`` appended on the right with a ``std::string`` & ``core::String`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(CharT, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strStd).Initialize it | A String variable is created & initialized.|
/// |          | with another String 'testStr'.                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another std String variable (strExemplary).  | The std String variable is created &       |
/// |          | Initialize the first String with a char 'testChar' +| initialized.                               |
/// |          | 'strStd'.                                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str). Initialize| An ara core String variable is created &   |
/// |          | it with another String 'testStr'.                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another ara core String variable (strDest).  | The ara core String variable is created    |
/// |          | Initialize it with a character 'testChar' + 'str'.  | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharToString_Success) {
    const std::string strStd(testStr);
    const std::string strExemplary = testChar + strStd;

    const ara::core::String str(testStr);
    const ara::core::String strDest = testChar + str;

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a character appended on the right with an rvalue ``std::string`` & ``core::String`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(CharT, basic_string\<CharT, Traits, Allocator>&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendCharToRValueStr_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | The std String variable is created &       |
/// |          | Initialize the first String with a char 'testChar' +| initialized.                               |
/// |          | String("test ").                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable (strDest).       | The ara core String variable is created    |
/// |          | Initialize it with a character 'testChar'           | & initialized.                             |
/// |          | concatenated(+) with ara core String ("test ").     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendCharToRValueStr_Success) {
    const std::string strExemplary = testChar + std::string(" test");

    const ara::core::String strDest = testChar + ara::core::String(" test");

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character array`` appended on the left with an rvalue ``std::string`` & ``core::String`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator>&&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendRValueStrToCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | The std String variable is created &       |
/// |          | Initialize the first String with a String("test ")  | initialized.                               |
/// |          | concatenated (+) 'testStr'.                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable (strDest).       | The ara core String variable is created    |
/// |          | Initialize the first String with ara core String    | & initialized.                             |
/// |          | ("test ") concatenated(+) with String 'testStr'.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendRValueStrToCharArray_Success) {
    const std::string strExemplary = std::string(" test") + testStr;

    const ara::core::String strDest = ara::core::String(" test") + testStr;

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character`` appended on the left with an rvalue ``std::string`` & ``core::String`` are same using the append operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(basic_string\<CharT, Traits, Allocator>&&, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AppendRValueStrToChar_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (strExemplary).        | The std String variable is created &       |
/// |          | Initialize the first String with a String("test ")  | initialized.                               |
/// |          | concatenated (+) a character 'testChar'.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable (strDest).       | The ara core String variable is created    |
/// |          | Initialize the first String with ara core String    | & initialized.                             |
/// |          | ("test ") concatenated(+) with a char 'testChar'.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | Both the String variables are equal.       |
/// |          | strExemplary) are same.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AppendRValueStrToChar_Success) {
    const std::string strExemplary = std::string("test ") + testChar;

    const ara::core::String strDest = ara::core::String("test ") + testChar;

    EXPECT_EQ(strDest, strExemplary);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the equal-to operator returns success on comparison of 2 ``std::string`` and ``core::String`` instances respectively.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator==(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorEqualsToString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(strExe). Initialize the| The std String variable is created &       |
/// |          | first String with another String(testStr).          | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare(==) the String variables (strExe == strExe).| The result is stored in retExemplary.      |
/// |          | Store the result(true) in retExemplary.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare(==) the String variables (str == str).      | The result is stored in retTested.         |
/// |          | Store the result(true) in retTested.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorEqualsToString_Success) {
    EXPECT_EQ(const_std_str == const_std_str, const_core_str == const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
///
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the not-equal-to operator returns success on comparison of 2 ``std::string`` and ``core::String`` instances respectively.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator!=(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorNotEqualsString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(strExe). Initialize the| The std String variable is created &       |
/// |          | first String with another String(testStr).          | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare(!=) the String variables (strExe != strExe).| The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare(!=) the String variables (str != str).      | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorNotEqualsString_Success) {
    EXPECT_EQ(const_std_str != const_std_str, const_core_str != const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the less-than operator returns success on comparison of 2 ``std::string`` and ``core::String`` instances respectively.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorLessThanString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(strExe). Initialize the| The std String variable is created &       |
/// |          | first String with another String(testStr).          | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare(<) the String variables (strExe < strExe).  | The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare(<) the String variables (str < str).        | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorLessThanString_Success) {
    EXPECT_EQ(const_std_str < const_std_str, const_core_str < const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the less-than-or-equal-to operator returns success on comparison of 2 ``std::string`` and ``ore::String`` instances respectively.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<=(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorLessThanEqualsString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(strExe). Initialize the| The std String variable is created &       |
/// |          | first String with another String(testStr).          | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare(<=) the String variables (strExe <= strExe).| The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare(<=) the String variables (str <= str).      | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorLessThanEqualsString_Success) {
    EXPECT_EQ(const_std_str <= const_std_str, const_core_str <= const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the greater-than operator returns success on comparison of 2 ``std::string`` and ``core::String`` instances respectively.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorGreaterThanString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(strExe). Initialize the| The std String variable is created &       |
/// |          | first String with another String(testStr).          | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare(>) the String variables (strExe > strExe).  | The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare(>) the String variables (str > str).        | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorGreaterThanString_Success) {
    EXPECT_EQ(const_std_str > const_std_str, const_core_str > const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the greater-than-or-equal-to operator returns success on comparison of 2 ``std::string`` and ``core::String`` instances respectively.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>=(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorGreaterThanEqualsString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable(strExe). Initialize the| The std String variable is created &       |
/// |          | first String with another String(testStr).          | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare(>=) the String variables (strExe >= strExe).| The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare(>=) the String variables (str >= str).      | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorGreaterThanEqualsString_Success) {
    EXPECT_EQ(const_std_str >= const_std_str, const_core_str >= const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the equal-to operator returns success on comparison of a ``std::string`` and ``core::String`` instance with the same contents.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator==(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorEqualsToStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std String variables(strExe & strStd).   | The std String variables are created &     |
/// |          | Initialize both with another String(testStr).       | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare both the strings strExe == strStd.          | The result is stored in retExemplary.      |
/// |          | Store the result(true) in retExemplary.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare both the strings str == strStd.             | The result is stored in retTested.         |
/// |          | It will return true. Store the result in retTested. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorEqualsToStdString_Success) {
    EXPECT_EQ(const_std_str == const_std_str, const_core_str == const_std_str);
    EXPECT_EQ(const_std_str == const_std_str, const_std_str == const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the not-equal-to operator returns success on comparison of a ``std::string`` and ``core::String`` instance with different contents.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator!=(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorNotEqualsToStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (const_std_str).       | The std String variable is created &       |
/// |          | Initialize with another String(testStr).            | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable (str).           | The ara core String variable is created    |
/// |          | Initialize with another String(testStr).            | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare const_std_str with itself and               | Both will return false.                    |
/// |          | const_core_str.                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorNotEqualsToStdString_Success) {
    EXPECT_EQ(const_std_str != const_std_str, const_core_str != const_std_str);
    EXPECT_EQ(const_std_str != const_std_str, const_std_str != const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the less-than operator returns the same value on comparison of a ``std::string`` and ``core::String`` instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorLessThanStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std String variables(strExe & strStd).   | The std String variables are created &     |
/// |          | Initialize both with another String(testStr).       | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare both the strings strExe < strStd.           | The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare both the strings str < strStd.              | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorLessThanStdString_Success) {
    EXPECT_EQ(const_std_str < const_std_str, const_core_str < const_std_str);
    EXPECT_EQ(const_std_str < const_std_str, const_std_str < const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the less-than-or-equal-to operator returns the same value on comparison of a ``std::string`` and ``core::String`` instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<=(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorLessThanEqualsToStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std String variables(strExe & strStd).   | The std String variables are created &     |
/// |          | Initialize both with another String(testStr).       | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare both the strings strExe <= strStd.          | The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare both the strings str <= strStd.             | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorLessThanEqualsToStdString_Success) {
    EXPECT_EQ(const_std_str <= const_std_str, const_core_str <= const_std_str);
    EXPECT_EQ(const_std_str <= const_std_str, const_std_str <= const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the greater-than operator returns the same value on comparison of a ``std::string`` and ``core::String`` instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorGreaterThanStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std String variables(strExe & strStd).   | The std String variables are created &     |
/// |          | Initialize both with another String(testStr).       | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare both the strings strExe > strStd.           | The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare both the strings str > strStd.              | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorGreaterThanStdString_Success) {
    EXPECT_EQ(const_std_str > const_std_str, const_core_str > const_std_str);
    EXPECT_EQ(const_std_str > const_std_str, const_std_str > const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the greater-than-or-equal-to operator returns the same value on comparison of a ``std::string`` and ``core::String`` instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>=(basic_string\<CharT, Traits, Allocator> const&, std::basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOperatorGreaterThanEqualsToStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std String variables(strExe & strStd).   | The std String variables are created &     |
/// |          | Initialize both with another String(testStr).       | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare both the strings strExe >= strStd.          | The result is stored in retExemplary.      |
/// |          | Store the result(false) in retExemplary.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | the first String with another String(testStr).      | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare both the strings str >= strStd.             | The result is stored in retTested.         |
/// |          | It will return false. Store the result in retTested.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOperatorGreaterThanEqualsToStdString_Success) {
    EXPECT_EQ(const_std_str >= const_std_str, const_core_str >= const_std_str);
    EXPECT_EQ(const_std_str >= const_std_str, const_std_str >= const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the equality comparison operator returns success on comparison of a ``character array`` on the left and a ``std::string`` and ``core::String`` on the right & vice-versa.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator==(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator==(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOpEqualsToCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std String variables(strExe). Initialize | The std String variable is created &       |
/// |          | it with another String(testStr).                    | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare both the strings testStr == strExe.         | The result is stored in retExemplary.      |
/// |          | Store the result(true) in retExemplary.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core String variable (str).Initialize | The ara core String variable is created    |
/// |          | it with another String(testStr).                    | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare both the strings testStr == str. It will    | The result is stored in retTested.         |
/// |          | return true. Store the result in retTested.         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the bool variables (retExemplary &    | Both the boolean variables are equal.      |
/// |          | retTested) are equal.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOpEqualsToCharArray_Success) {
    EXPECT_EQ(testStr == const_std_str, testStr == const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the inequality comparison operator returns success on comparison of a ``character array`` on the left and a ``std::string`` and ``core::String`` on the right & vice-versa.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator!=(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator!=(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOpNotEqualsToCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String (const_std_str) and an ara core | The std String variable is created &       |
/// |          | String variable (const_core_str). Initialize it     | initialized.                               |
/// |          | with char pointer testStr.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare const_std_str and const_core_str with       | Both the boolean variables are equal.      |
/// |          | testStr. Using Operator!=                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare testStr with const_std_str and              | Both the boolean variables are equal.      |
/// |          | const_core_str. Using Operator!=                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOpNotEqualsToCharArray_Success) {
    EXPECT_EQ(testStr != const_std_str, testStr != const_core_str);
    EXPECT_EQ(const_std_str != testStr, const_core_str != testStr);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the less-than comparison operator(<) returns success on comparison of a ``character array`` on the left and a ``std::string`` and ``core::String`` on the right & vice-versa.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOpLessThanCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String (const_std_str) and an ara core | The std String variable is created &       |
/// |          | String variable (const_core_str). Initialize it     | initialized.                               |
/// |          | with char pointer testStr.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare const_std_str and const_core_str with       | Both the boolean variables are equal.      |
/// |          | testStr. Using Operator<                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare testStr with const_std_str and              | Both the boolean variables are equal.      |
/// |          | const_core_str. Using Operator<                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOpLessThanCharArray_Success) {
    EXPECT_EQ(testStr < const_std_str, testStr < const_core_str);
    EXPECT_EQ(const_std_str < testStr, const_core_str < testStr);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the less-than-equal-to comparison operator returns success on comparison of a ``character array`` on the left and a ``std::string`` and ``core::String`` on the right & vice-versa.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<=(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator<=(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOpLessThanEqualsToCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String (const_std_str) and an ara core | The std String variable is created &       |
/// |          | String variable (const_core_str). Initialize it     | initialized.                               |
/// |          | with char pointer testStr.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare const_std_str and const_core_str with       | Both the boolean variables are equal.      |
/// |          | testStr. Using Operator<=                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare testStr with const_std_str and              | Both the boolean variables are equal.      |
/// |          | const_core_str. Using Operator<=                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOpLessThanEqualsToCharArray_Success) {
    EXPECT_EQ(testStr <= const_std_str, testStr <= const_core_str);
    EXPECT_EQ(const_std_str <= testStr, const_core_str <= testStr);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the greater-than comparison operator returns success on comparison of a ``character array`` on the left and a ``std::string`` and ``core::String`` on the right & vice-versa.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOpGreaterThanCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String (const_std_str) and an ara core | The std String variable is created &       |
/// |          | String variable (const_core_str). Initialize it     | initialized.                               |
/// |          | with char pointer testStr.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare const_std_str and const_core_str with       | Both the boolean variables are equal.      |
/// |          | testStr. Using Operator>                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare testStr with const_std_str and              | Both the boolean variables are equal.      |
/// |          | const_core_str. Using Operator>                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOpGreaterThanCharArray_Success) {
    EXPECT_EQ(testStr > const_std_str, testStr > const_core_str);
    EXPECT_EQ(const_std_str > testStr, const_core_str > testStr);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the greater-than-equal-to comparison operator returns success on comparison of a ``character array`` on the left and a ``std::string`` and ``core::String`` on the right & vice-versa.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>=(CharT const*, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator>=(basic_string\<CharT, Traits, Allocator> const&, CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CompareOpGreaterThanEqualsToCharArray_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String (const_std_str) and an ara core | The std String variable is created &       |
/// |          | String variable (const_core_str). Initialize it     | initialized.                               |
/// |          | with char pointer testStr.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare const_std_str and const_core_str with       | Both the boolean variables are equal.      |
/// |          | testStr. Using Operator>=                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare testStr with const_std_str and              | Both the boolean variables are equal.      |
/// |          | const_core_str. Using Operator>=                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CompareOpGreaterThanEqualsToCharArray_Success) {
    EXPECT_EQ(const_std_str >= testStr, const_core_str >= testStr);
    EXPECT_EQ(testStr >= const_std_str, testStr >= const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the stream-extraction operator used on instances of ``std::string`` & ``core::String`` with an empty istream leads to the same result.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::internal::operator>>(std::basic_istream\<CharT, Traits>&, basic_string\<CharT, Traits, Allocator>&)`
///
/// :cpp:func:`ara::core::internal::basic_string::data`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_OperatorInputStreamEmptyString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an std String(strExe). Initialize this String| A std String is created.                   |
/// |          | with another String(testStr).                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String(str). Initialize this     | A core String is created.                  |
/// |          | String with another String(testStr).                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an istringstream object(iss).                | iss is stream that reads from the content. |
/// |          |                                                     | But it is not initialized with any input   |
/// |          |                                                     | data. Hence any operation following this   |
/// |          |                                                     | will not be changed.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Use the stream extraction operator(>>) to extract   | Does not read the data for storage in the  |
/// |          | data from the stringstreams(iss) & store it in the  | strExe & str. Hence the value remains      |
/// |          | strExe & str respectively.                          | unchanged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the strings(str & strExe) are equal.  | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_OperatorInputStreamEmptyString_Success) {
    std::string strExe{testStr};
    ara::core::String str{testStr};
    IsStringEqual(str, strExe);  // both should be testStr

    {
        std::istringstream iss;
        iss >> str;
    }
    {
        std::istringstream iss;
        iss >> strExe;
    }

    // since they were passed to empty istringstreams, both should still contain test_str
    IsStringEqual(str, strExe);
    EXPECT_THAT(str.data(), StrEq(testStr));
    EXPECT_THAT(strExe.data(), StrEq(testStr));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the stream-extraction operator used on instances of ``std::string`` & ``core::String`` with a non-empty istream leads to the same results.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::internal::operator>>(std::basic_istream\<CharT, Traits>&, basic_string\<CharT, Traits, Allocator>&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_InputStreamNotEmpty_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an std String(strExe). Initialize this String| A std String is created.                   |
/// |          | with another String(testStr).                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String(str). Initialize this     | A core String is created.                  |
/// |          | String with another String(testStr).                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an istringstream object(iss). Initialize this| iss is stream that reads from the content  |
/// |          | String with another String(testStr).                | of 'testStr'.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Use the stream extraction operator(>>) to extract   | Reads the data and stores it in the strExe.|
/// |          | data from the stringstreams(iss) & store it in the  | & str.                                     |
/// |          | strExe & str respectively.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the strings(str & strExe) are equal.  | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_InputStreamNotEmpty_Success) {
    std::string strExe;
    ara::core::String str;
    {
        std::istringstream iss(testStr);
        iss >> strExe;
    }
    {
        std::istringstream iss(testStr);
        iss >> str;
    }
    IsStringEqual(str, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ara::core::getline method used on instances of ``ara::core::String`` behaves identically to the std:: equivalents.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::getline(std::basic_istream\<CharT, Traits>&, internal::basic_string\<CharT, Traits, Allocator>&, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_GetlineStreamInternalStrDelimiter_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std istringstream object(iss1 & iss2).   | The std istringstream variable is created &|
/// |          | Initialize it with another String(testStr).'iss1' & | initialized.                               |
/// |          | 'iss2' are stream that reads from the content of    |                                            |
/// |          | 'testStr'.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an empty String(strExe). This String will be | An empty String is created.                |
/// |          | used to store the result of the extraction from the |                                            |
/// |          | stringstream.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an empty ara core basic String of char type  | An empty String is created.                |
/// |          | (str). This String will be used to store the result |                                            |
/// |          | of the extraction from the stringstream.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Use the getline method to read a line from the input| Reads the data and stores it in the strExe.|
/// |          | stream iss1 & iss2 and store it in the strExe & str | & str until delimiter is encountered.      |
/// |          | respectively. The getline method will read the      |                                            |
/// |          | character from iss1 & iss2 until it encounters the  |                                            |
/// |          | delimiter or reaches the end of the stream.         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the strings(str & strExe) are equal.  | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_GetlineStreamInternalStrDelimiter_Success) {
    std::string strExe;
    std::istringstream iss1(testStr);
    std::getline(iss1, strExe, testDelim);

    ara::core::internal::basic_string<char> str;
    std::istringstream iss2(testStr);
    ara::core::getline(iss2, str, testDelim);

    IsStringEqual(str, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character array`` is read and moved into a ``std::string`` and ``core::String`` using the getline method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::getline(std::basic_istream\<CharT, Traits>&&, internal::basic_string\<CharT, Traits, Allocator>&, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_GetlineStreamMoveInternalStrDelimiter_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an empty String(strExe). This String will be | An empty String is created.                |
/// |          | used to store the result of the extraction from the |                                            |
/// |          | stringstream.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an empty ara core basic String of char type  | An empty String is created.                |
/// |          | (str). This String will be used to store the result |                                            |
/// |          | of the extraction from the stringstream.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Use the getline method to read a line from the input| Reads the data and stores it in the strExe.|
/// |          | stream without explicitly declaring and store it in | & str until delimiter is encountered.      |
/// |          | the strExe & str respectively. The getline method   |                                            |
/// |          | will read the character by creating a temporary     |                                            |
/// |          | std::istringstream until it encounters the delimiter|                                            |
/// |          | or reaches the end of the stream.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the strings(str & strExe) are equal.  | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_GetlineStreamMoveInternalStrDelimiter_Success) {
    std::string strExe;
    std::getline(std::istringstream(testStr), strExe, testDelim);

    ara::core::internal::basic_string<char> str;
    ara::core::getline(std::istringstream(testStr), str, testDelim);

    IsStringEqual(str, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character array`` is read and moved into a ``std::string`` and ``core::String`` using the getline method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::getline(std::basic_istream\<CharT, Traits>&, internal::basic_string\<CharT, Traits, Allocator>&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_GetlineInternalStrDelimiter_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two std istringstream object(iss1 & iss2).   | The std istringstream variable is created &|
/// |          | Initialize it with another String(testStr).'iss1' & | initialized.                               |
/// |          | 'iss2' are stream that reads from the content of    |                                            |
/// |          | 'testStr'.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an empty String(strExe). This String will be | An empty String is created.                |
/// |          | used to store the result of the extraction from the |                                            |
/// |          | stringstream.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an empty ara core basic String of char type  | An empty String is created.                |
/// |          | (str). This String will be used to store the result |                                            |
/// |          | of the extraction from the stringstream.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Use the getline method to read a line from the input| Reads the data and stores it in the strExe.|
/// |          | stream iss1 & iss2 and store it in the strExe & str |                                            |
/// |          | respectively. The getline method will read the      |                                            |
/// |          | character from iss1 & iss2.                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the strings(str & strExe) are equal.  | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_GetlineInternalStrDelimiter_Success) {
    std::string strExe;
    std::istringstream iss1(testStr);
    std::getline(iss1, strExe);

    ara::core::internal::basic_string<char> str;
    std::istringstream iss2(testStr);
    ara::core::getline(iss2, str);

    IsStringEqual(str, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a ``character array`` is read and moved into a ``std::string`` and ``core::String`` using the getline method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::getline(std::basic_istream\<CharT, Traits>&&, internal::basic_string\<CharT, Traits, Allocator>&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_GetlineInternalStr_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an empty String(strExe). This String will be | An empty String is created.                |
/// |          | used to store the result of the extraction from the |                                            |
/// |          | stringstream.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an empty ara core basic String of char type  | An empty String is created.                |
/// |          | (str). This String will be used to store the result |                                            |
/// |          | of the extraction from the stringstream.            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Use the getline method to read a line without       | Reads the data and stores it in the strExe.|
/// |          | explicitly declaring and store it in the strExe &   |                                            |
/// |          | str respectively. The getline method will read the  |                                            |
/// |          | character by creating a temporary std::istringstream|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the strings(str & strExe) are equal.  | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_GetlineInternalStr_Success) {
    std::string strExe;
    std::getline(std::istringstream(testStr), strExe);

    ara::core::internal::basic_string<char> str;
    ara::core::getline(std::istringstream(testStr), str);

    IsStringEqual(str, strExe);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the hash value are equal for same ``std::string`` and ``core::String`` using the std::hash specialization for both types.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::String const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_HashingAlgorithm_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an std String(strExe). Initialize this String| A std String is created.                   |
/// |          | with another String(testStr).                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String(str). Initialize this     | A core String is created.                  |
/// |          | String with another String(testStr).                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Use std hash to calculate the hash value for strExe.| Hash value is created for strExe and       |
/// |          | Store the hash value in res1.                       | stored in res1.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Use the same hash functor to calculate the hash     | Hash value is created for str and stored   |
/// |          | value for strExe. Store the hash value in res1.     | in res2.                                   |
/// |          | strExe & str respectively.                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the returned values(res1 & res2) are  | Both the returned has values are equal.    |
/// |          | equal.                                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_HashingAlgorithm_Success) {
    const std::string strExe(testStr);
    const auto res1 = std::hash<std::string>{}(strExe);

    const ara::core::String str(testStr);
    const auto res2 = std::hash<ara::core::String>{}(str);

    EXPECT_EQ(res1, res2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a hash value can be calculated for ``core::String`` using its std::hash specialization
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::String const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_HashingSpecializationDefault_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String(test). Initialize this    | A core String is created.                  |
/// |          | String with a String("lol").                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use std hash to calculate the hash value. Check if  | The test confirms that the Hashing succeed.|
/// |          | the hashing succeeds.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_HashingSpecializationDefault_Success) {
    ara::core::String test = "lol";
    EXPECT_TRUE(std::hash<decltype(test)>{}(test));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if hashing is successful using a specialized Allocator for a ``core::String`` using the hash operator.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_HashingSpecializationAllocator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String(test2). Initialize this   | An ara core String is created.             |
/// |          | String with a String("lol") using std Allocator.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use std hash to calculate the hash value. Check if  | The test confirms that the Hashing succeed.|
/// |          | the hashing succeeds.                               | with std Allocator.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_HashingSpecializationAllocator_Success) {
    ara::core::BasicString<std::allocator<char>> test2 = "lol";
    EXPECT_TRUE(std::hash<decltype(test2)>{}(test2));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if hashing is successful using a scoped Allocator Adaptor for a ``core::String`` using the hash operator.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_HashingSpecializationScopedAllocator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String(test3). Initialize this   | An ara core String is created & Initialized|
/// |          | String with a String("lol") using std scoped        |                                            |
/// |          | Allocator adaptor.                                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use std hash to calculate the hash value. Check if  | The test confirms that the Hashing succeed |
/// |          | the hashing succeeds.                               | with std Allocator.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_HashingSpecializationScopedAllocator_Success) {
    ara::core::BasicString<std::scoped_allocator_adaptor<std::allocator<char>, std::allocator<int>>> test3 = "lol";
    EXPECT_TRUE(std::hash<decltype(test3)>{}(test3));
}

template <typename T>
struct AllocatorWrapper {
    typedef T value_type;
    std::allocator<T> inner;

    T* allocate(std::size_t n) {
        return inner.allocate(n);
    }

    void deallocate(T* p, std::size_t n) noexcept {
        inner.deallocate(p, n);
    }
};

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if hashing is successful using a custom Allocator for a ``core::String`` using the hash operator.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_StdHashSpecializationCustomAllocator_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String(test4). Initialize this   | An ara core String is created & Initialized|
/// |          | String with a String("lol") using AllocatorWrapper. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use std hash to calculate the hash value. Check if  | The test confirms that the Hashing succeed |
/// |          | the hashing succeeds.                               | with Allocator Wrapper.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_StdHashSpecializationCustomAllocator_Success) {
    ara::core::BasicString<AllocatorWrapper<char>> test4 = "lol";
    EXPECT_TRUE(std::hash<decltype(test4)>{}(test4));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if hashing of two ``core::String`` with custom allocator having the same value are equal using the hash operator.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_StdHashSpecializationCustomAllocatorEqual_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Basic String(FirstString) with   | An ara core String(FirstString) is created |
/// |          | Custom Allocator wrapper. Initialize this String    | & Initialized.                             |
/// |          | with a String("Some text goes here").               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core Basic String(SecondString)  | An ara core String(SecondString) is created|
/// |          | with Custom Allocator wrapper.Initialize this String| & Initialized.                             |
/// |          | with the same String("Some text goes here").        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Use std hash to calculate the hash value. Check if  | The test confirms that the Hashing succeed |
/// |          | the hashing of the two Strings succeeds & are equal.| with Allocator Wrapper & returns the same  |
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_StdHashSpecializationCustomAllocatorEqual_Success) {
    ara::core::BasicString<AllocatorWrapper<char>> FirstString = "Some text goes here";
    ara::core::BasicString<AllocatorWrapper<char>> SecondString = "Some text goes here";

    std::hash<decltype(FirstString)> hasher{};
    EXPECT_EQ(hasher(FirstString), hasher(SecondString));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the hashes of two ``core::String`` with custom allocator and different values are not equal using the hash operator.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& s) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_StdHashSpecializationCustomAllocatorNotEqual_ReturnValueNotEqual)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Basic String(FirstString) with   | An ara core String(FirstString) is created |
/// |          | Custom Allocator wrapper. Initialize this String    | & Initialized.                             |
/// |          | with a String("Some text goes here").               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core Basic String(SecondString)  | An ara core String(SecondString) is created|
/// |          | with Custom Allocator wrapper.Initialize this String| & Initialized.                             |
/// |          | with the String("Another text goes here").          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Use std hash to calculate the hash value. Check if  | The test confirms that the Hashing succeed |
/// |          | the hashing of the two Strings succeeds but are     | with Allocator Wrapper & returns the       |
/// |          | not equal.                                          | different value.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_StdHashSpecializationCustomAllocatorNotEqual_ReturnValueNotEqual) {
    ara::core::BasicString<AllocatorWrapper<char>> FirstString = "Some text goes here";
    ara::core::BasicString<AllocatorWrapper<char>> SecondString = "Another text goes here";

    std::hash<decltype(FirstString)> hasher{};
    EXPECT_NE(hasher(FirstString), hasher(SecondString));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify swapping two ``core::String`` using the swap method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename Allocator> void ara::core::swap(BasicString\<Allocator>&, BasicString\<Allocator>&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_SwapTwoStrings_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03296` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222472`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(str1). Initialize| A String variable(str1) is created and is  |
/// |          | it with another String(testStr).                    | initialized with another String(testStr).  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(str2). Initialize| A String(str2) created & initialized.      |
/// |          | it with another String(testStr2).                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check using swap method if both the strings(str1 &  | Both the Strings are equal.                |
/// |          | str2) are equal when swapped.                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_SwapTwoStrings_Success) {
    ara::core::String str1(testStr);
    ara::core::String str2(testStr2);

    ara::core::swap(str1, str2);
    EXPECT_STREQ(str1.c_str(), testStr2);
    EXPECT_STREQ(str2.c_str(), testStr);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify comparing two empty ``core::String`` using the equality comparison operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator==(basic_string<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> bool ara::core::internal::operator!=(basic_string\<CharT, Traits, Allocator> const&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ComparisonOperatorsWork_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two ara core empty String variable (s1 & s2).| The ara core String variables are created. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check whether both the created strings are equal or | Both the strings are equal as they are     |
/// |          | not.                                                | empty.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create another ara core String variable (s3) &      | The ara core String variable is created &  |
/// |          | Initialize it with String ("hello").                | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if s3 is not equals to s1.                    | s3 is not equals to s1.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ComparisonOperatorsWork_Success) {
    ara::core::String s1;
    ara::core::String s2;
    ASSERT_THAT(s1, Eq(s2));

    ara::core::String s3 = "hello";
    ASSERT_THAT(s1, Ne(s3));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the correct streamed result of the ``core::String`` using the stream insertion operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_ostream\<CharT, Traits>& ara::core::internal::operator\<\<(std::basic_ostream\<CharT, Traits>&, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ToStreamWorks_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s).Initialize it| The ara core String variable is created    |
/// |          | with a String("The Quick Brown Fox").               | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ostringstream variable(out) and stream the| The ostringstream variable is created &    |
/// |          | above String.                                       | streams out the ara core String(s).        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Using str method check for the outstreamed String.  | The outstreamed String is equal to         |
/// |          |                                                     | "The Quick Brown Fox".                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ToStreamWorks_Success) {
    ara::core::String s = "The Quick Brown Fox";

    std::ostringstream out;
    out << s;
    std::string result = out.str();

    ASSERT_THAT(result, Eq("The Quick Brown Fox"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the correct result of ``core::String`` upon chaining using the stream extraction operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class CharT, class Traits, class Allocator> std::basic_istream\<CharT, Traits>& ara::core::internal::operator>>(std::basic_istream\<CharT, Traits>&,basic_string\<CharT, Traits, Allocator>&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_FromStreamChainingInputs_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface & Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472`.
///
/// ========= ================================================ ====================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ====================================
///   Setup   Create 2 test strings & result string instances 
///           together with a std::istringstream object.
///     1     Create the istringstream instance using the 1st  The 1st test string value used to
///           testing string, and then pass the result string  create the istringstream instance is
///           object using the extraction operator>> overload  captured in the result string.
///     2     Clear the stringstream instance, set its content The 2nd test string value must now
///           using the 2nd test string and repeat step 1 with also be present in the result
///           the extraction operator>> overload               string.
///     3     Compare the value inside the result string with  The check must return EQUAL.
///           the 2nd test string
/// ========= ================================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_FromStreamChainingInputs_Success) {
    std::string test_str1 = "Hello,";
    std::string test_str2 = " World!";
    ara::core::String result_str {""};

    std::istringstream input_stream(test_str1);
    input_stream >> result_str;  // pass test_str1 i.e "Hello,"
    input_stream.clear();

    input_stream.str(test_str2);
    input_stream >> result_str;  // pass test_str2 i.e " World!"

    // result string should now contain test_str2 i.e "World!"
    ASSERT_THAT(result_str, Eq("World!"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify swapping two ``core::String`` instances using the swap method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename Allocator> void ara::core::swap(BasicString\<Allocator>&, BasicString\<Allocator>&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_SwapOverloadWorks_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s1).Initialize  | The ara core String variable is created    |
/// |          | it with a String("The Quick Brown Fox").            | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another.ara core String variable (s2).       | The ara core String variable is created    |
/// |          | Initialized with a "Jumps Over the Lazy Dog".       | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Swap both the strings using std swap method.        | The two strings are swapped and now -      |
/// |          | Check for the result of both the strings.           | s2 is equal to "The Quick Brown Fox"  &    |
/// |          |                                                     | s1 is equal to "Jumps Over the Lazy Dog".  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_SwapOverloadWorks_Success) {
    ara::core::String s1 = "The Quick Brown Fox";
    ara::core::String s2 = "Jumps Over the Lazy Dog";

    using std::swap;
    swap(s1, s2);

    ASSERT_THAT(s1, Eq("Jumps Over the Lazy Dog"));
    ASSERT_THAT(s2, Eq("The Quick Brown Fox"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that concatenating a char and a String works.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits, typename Allocator> basic_string\<CharT, Traits, Allocator> ara::core::internal::operator+(CharT, basic_string\<CharT, Traits, Allocator> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, globOperatorAppend_char_str)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Append the const_std_str and const_core_str         | The const_std_str and const_core_str are   |
/// |          | to testChar using the + operator.                   | appended to testChar.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the appended strings are equal.            | The strings are equal.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, globOperatorAppend_char_str) {
    EXPECT_EQ(testChar + const_std_str, testChar + const_core_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the strConvHelper calls Abort when a null pointer is passed to it in place of relevant function pointer.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename TRet, typename Ret = TRet, typename... Base> Ret ara::core::strConvHelper(ara::core::StringView, TRet (*c_str_conv_f)(const char*, char**, Base...), const char*, std::size_t*, Base...)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_strConvHelperAborts_NullPointerCheck)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface & Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a const char pointer (str).Initialize it with| The char pointer variable is created       |
/// |          | a String("sample").                                 | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for a nullptr check failed when strConvHelper | Program Abort                              |
/// |          | method is called with StringView ("ara::core::stol")|                                            |
/// |          | and address of std::strtol as null pointer.         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_strConvHelperAborts_NullPointerCheck) {

    const char* str = "sample";
    std::size_t pos = 1;
    auto func_ptr =  &std::strtol;
    func_ptr =  nullptr;
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(ara::core::strConvHelper(ara::core::StringView("ara::core::stol"), func_ptr, str, &pos, 1),
                 "\\[core-types\\]\\[String<T>\\]\\[FATAL\\] ara::core::stol: c_str_conv_f nullptr check failed");
}

/// @brief Unit/Component/Binary Tests of the String class "to_string()" API for unsigned types
///
/// @page StringUnitComponentBinaryTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StringTestToStringUnsignedInteger/0
///     :id: TS_UT_TS_CT_TS_BT_STRINGTOSTRINGUNSIGNEDINTEGER
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_STRING
///     :tests: SC_ARA_CORE_CONTAINERS, SB_CORETYPES, PUB_CORE_STRING_INTERFACE, SWS_AUTOSAR_CORETYPES_EXT_222472
///     :tags: test_equi_class, test_interface
///
///      **Test Goal:**
///
///          Verify the behaviour of the ``to_string()`` API for unsigned types, including ``unsigned int``, ``unsigned long`` and ``unsigned long long``.
///
///     **Method under Test:**
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(unsigned, const Allocator&)`
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(unsigned long, const Allocator&)`
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(unsigned long long, const Allocator&)`
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: StringToStringUnsignedIntegerUnitComponentBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}
template <typename T>
class StringTestToStringUnsignedInteger : public testing::Test {
   protected:
    StringTestToStringUnsignedInteger() : zero_(0), pos_no_(12345) {
    }
    T zero_;
    T pos_no_;
};

using UnsignedIntegerType = ::testing::Types<unsigned, unsigned long, unsigned long long>;
TYPED_TEST_SUITE(StringTestToStringUnsignedInteger, UnsignedIntegerType);

// ara::core::to_string unsigned integer
/// @page StringToStringUnsignedIntegerUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``to_string()`` API succeeds and converts ``unsigned`` data types to ``core::String``.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TYPED_TEST(StringTestToStringUnsignedInteger, CheckToStringWork_UnsignedInteger_Successful)
///    :project: ara-core
///    :outline:
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s). Assign this | The ara core String variable is created    |
/// |          | variable to use to_string(0), where 0 is an instance| & assigned the unsigned integer value.     |
/// |          | of an unsigned data type. Use another unsigned      |                                            |
/// |          | integer values to verify.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check whether the unsigned integer value is changed | The unsigned integer value has been changed|
/// |          | to String.                                          | to String.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Repeat steps 1&2 using a polymorphic_allocator      | The unsigned integer value has been changed|
/// |          | instance for the String and the to_string calls     | to String using memory from the Allocator. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
TYPED_TEST(StringTestToStringUnsignedInteger, CheckToStringWork_UnsignedInteger_Successful) {
    TypeParam zero = this->zero_;
    TypeParam pos_no = this->pos_no_;
    const ara::core::String s = ara::core::to_string(zero);
    ASSERT_THAT(s.size(), Eq(1));
    ASSERT_THAT(s, Eq("0"));
    const ara::core::String spos = ara::core::to_string(pos_no);
    ASSERT_THAT(spos.size(), Eq(5));
    ASSERT_THAT(spos, Eq("12345"));

    {
        ara::core::pmr::safe_memory_resource res{1024};
        ara::core::pmr::polymorphic_allocator<char> alloc{&res};

        const PmrString s = ara::core::to_string(zero, alloc);
        ASSERT_THAT(s.size(), Eq(1));
        ASSERT_THAT(s, Eq("0"));
        const PmrString spos = ara::core::to_string(pos_no, alloc);
        ASSERT_THAT(spos.size(), Eq(5));
        ASSERT_THAT(spos, Eq("12345"));
    }
}

/// @brief Unit/Component/Binary Tests of the String class "to_string()" API for signed types
///
/// @page StringUnitComponentBinaryTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StringTestToStringSignedInteger/0
///     :id: TS_UT_TS_CT_TS_BT_STRINGTOSTRINGSIGNEDINTEGER
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_STRING
///     :tests: SC_ARA_CORE_CONTAINERS, SB_CORETYPES, PUB_CORE_STRING_INTERFACE, SWS_AUTOSAR_CORETYPES_EXT_222472
///     :tags: test_equi_class, test_interface
///
///      **Test Goal:**
///
///          Verify the behaviour of the ``to_string()`` API for signed types, including ``int``, ``long``, and ``long long``.
///
///     **Method under Test:**
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(int, const Allocator&)`
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(long, const Allocator&)`
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(long long, const Allocator&)`
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: StringToStringSignedIntegerUnitComponentBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}
template <typename T>
class StringTestToStringSignedInteger : public testing::Test {
   protected:
    StringTestToStringSignedInteger() : zero_(0), pos_no_(12345), neg_no_(-12345) {
    }
    T zero_;
    T pos_no_;
    T neg_no_;
};

using SignedIntegerType = ::testing::Types<int, long, long long>;
TYPED_TEST_SUITE(StringTestToStringSignedInteger, SignedIntegerType);

// ara::core::to_string signed integer
/// @page StringToStringSignedIntegerUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``to_string()`` API succeeds in converting ``signed-integer`` type data to a ``core::String``.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TYPED_TEST(StringTestToStringSignedInteger, CheckToStringWork_SignedInteger_Successful)
///    :project: ara-core
///    :outline:
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s). Assign this | The ara core String variable is created    |
/// |          | variable to use to_string(0), where 0 is a signed   | & assigned the signed integer value.       |
/// |          | integer value. Use another signed integer values to |                                            |
/// |          | verify.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check whether the Signed Integer is changed to      | The Signed Integer value has been change to|
/// |          | String.                                             | String.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Repeat steps 1&2 using a polymorphic_allocator      | The signed integer value has been changed  |
/// |          | instance for the String and the to_string calls     | to String using memory from the Allocator. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
TYPED_TEST(StringTestToStringSignedInteger, CheckToStringWork_SignedInteger_Successful) {
    TypeParam zero = this->zero_;
    TypeParam pos_no = this->pos_no_;
    TypeParam neg_no = this->neg_no_;
    const ara::core::String s = ara::core::to_string(zero);
    ASSERT_THAT(s.size(), Eq(1));
    ASSERT_THAT(s, Eq("0"));
    const ara::core::String spos = ara::core::to_string(pos_no);
    ASSERT_THAT(spos.size(), Eq(5));
    ASSERT_THAT(spos, Eq("12345"));
    const ara::core::String sneg = ara::core::to_string(neg_no);
    ASSERT_THAT(sneg.size(), Eq(6));
    ASSERT_THAT(sneg, Eq("-12345"));

    {
        ara::core::pmr::safe_memory_resource res{1024};
        ara::core::pmr::polymorphic_allocator<char> alloc{&res};

        const PmrString s = ara::core::to_string(zero, alloc);
        ASSERT_THAT(s.size(), Eq(1));
        ASSERT_THAT(s, Eq("0"));
        const PmrString spos = ara::core::to_string(pos_no, alloc);
        ASSERT_THAT(spos.size(), Eq(5));
        ASSERT_THAT(spos, Eq("12345"));
        const PmrString sneg = ara::core::to_string(neg_no, alloc);
        ASSERT_THAT(sneg.size(), Eq(6));
        ASSERT_THAT(sneg, Eq("-12345"));
    }
}

/// @brief Unit/Component/Binary Tests of the String class "to_string()" API for floating point types
///
/// @page StringUnitComponentBinaryTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StringTestToStringFloatingPoint/0
///     :id: TS_UT_TS_CT_TS_BT_STRINGTOSTRINGFLOATINGPOINT
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_STRING
///     :tests: SC_ARA_CORE_CONTAINERS, SB_CORETYPES, PUB_CORE_STRING_INTERFACE, SWS_AUTOSAR_CORETYPES_EXT_222472
///     :tags: test_equi_class, test_interface
///
///      **Test Goal:**
///
///          Verify the behaviour of the ``to_string()`` API for floating types, including ``float``, ``double``, and ``long double``.
///
///     **Method under Test:**
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(float, const Allocator&)`
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(double, const Allocator&)`
///
///      :cpp:func:`template\<typename Allocator = std::allocator\<char>> BasicString\<Allocator> ara::core::to_string(long double, const Allocator&)`
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: StringToStringFloatingPointUnitComponentBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}
template <typename T>
class StringTestToStringFloatingPoint : public testing::Test {
   protected:
    StringTestToStringFloatingPoint() : zero_(0), pos_no_(12345), neg_no_(-12345) {
    }
    T zero_;
    T pos_no_;
    T neg_no_;
};

using FloatingPointType = ::testing::Types<float, double, long double>;
TYPED_TEST_SUITE(StringTestToStringFloatingPoint, FloatingPointType);

// ara::core::to_string floating point
/// @page StringToStringFloatingPointUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the ``to_string()`` API succeeds and converts ``Floating Point`` type data to ``core::String``.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TYPED_TEST(StringTestToStringFloatingPoint, CheckToStringWork_FloatingPoint_Successful)
///    :project: ara-core
///    :outline:
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable (s). Assign this | The ara core String variable is created    |
/// |          | variable to use to_string(0). where 0 is floating   | & assign the value.                        |
/// |          | point value. Use another floating point values to   |                                            |
/// |          | verify.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check whether the Floating Point value is changed   | The Floating Point value has been change   |
/// |          | to String.                                          | to String.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Repeat steps 1&2 using a polymorphic_allocator      | The Floating Point value has been changed  |
/// |          | instance for the String and the to_string calls     | to String using memory from the Allocator. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TYPED_TEST(StringTestToStringFloatingPoint, CheckToStringWork_FloatingPoint_Successful) {
    TypeParam zero = this->zero_;
    TypeParam pos_no = this->pos_no_;
    TypeParam neg_no = this->neg_no_;
    const ara::core::String s = ara::core::to_string(zero);
    ASSERT_THAT(s.size(), Eq(8));
    ASSERT_THAT(s, Eq("0.000000"));
    const ara::core::String spos = ara::core::to_string(pos_no);
    ASSERT_THAT(spos.size(), Eq(12));
    ASSERT_THAT(spos, Eq("12345.000000"));
    const ara::core::String sneg = ara::core::to_string(neg_no);
    ASSERT_THAT(sneg.size(), Eq(13));
    ASSERT_THAT(sneg, Eq("-12345.000000"));

    {
        ara::core::pmr::safe_memory_resource res{1024};
        ara::core::pmr::polymorphic_allocator<char> alloc{&res};

        const PmrString s = ara::core::to_string(zero, alloc);
        ASSERT_THAT(s.size(), Eq(8));
        ASSERT_THAT(s, Eq("0.000000"));
        const PmrString spos = ara::core::to_string(pos_no, alloc);
        ASSERT_THAT(spos.size(), Eq(12));
        ASSERT_THAT(spos, Eq("12345.000000"));
        const PmrString sneg = ara::core::to_string(neg_no, alloc);
        ASSERT_THAT(sneg.size(), Eq(13));
        ASSERT_THAT(sneg, Eq("-12345.000000"));
    }
}

/// @page StringToStringFloatingPointUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``to_string()`` API uses the right allocator.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, ToString_VeryLongNumber_UsesAllocator)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a double variable x with a very long number  | The double variable is created with a very |
/// |          | representation.                                     | long number representation.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Convert the double variable to a string using the   | The double variable is converted to a      |
/// |          | std::to_string function.                            | string using the std::to_string function.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a polymorphic allocator with a safe memory   | The polymorphic allocator is created with  |
/// |          | resource and a size of 1024.                        | a safe memory resource and a size of 1024. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Convert the double variable to a string using the   | The double variable is converted to a      |
/// |          | ara::core::to_string function with the allocator.   | string using the ara::core::to_string      |
/// |          |                                                     | function and allocated using the allocator.|
/// |          |                                                     | The string is equal to the one created by  |
/// |          |                                                     | calling std::to_string.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, ToString_VeryLongNumber_UsesAllocator) {
    // The string representation of this number has 48 digits, so it will allocate memory
    const double x = 1e40;
    const std::string std_converted = std::to_string(x);

    ara::core::pmr::safe_memory_resource res{1024};
    ara::core::pmr::polymorphic_allocator<char> alloc{&res};

    const std::size_t memory_use_before = res.memory_in_use();
    const PmrString ara_converted = ara::core::to_string(x, alloc);
    const std::size_t memory_use_after = res.memory_in_use();

    const std::size_t memory_used = memory_use_after - memory_use_before;
    // Calculate amount of memory that should be used by the string (+1 for trailing '\0')
    const std::size_t string_memory = ara::core::tlsf::internal::round_up_size(
        ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE + ara_converted.size() + 1);

    EXPECT_EQ(memory_used, string_memory);
    EXPECT_EQ(ara_converted, std_converted.c_str());
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the conversion from ``core::String`` representation of a number to its desired type works.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename Allocator> int ara::core::stoi(BasicString\<Allocator> const&, size_type*, int)`
///
/// :cpp:func:`template\<typename Allocator> long ara::core::stol(BasicString\<Allocator> const&, size_type *pos, int)`
///
/// :cpp:func:`template\<typename Allocator> long long ara::core::stoll(BasicString\<Allocator> const&, size_type*, int)`
///
/// :cpp:func:`template\<typename Allocator> unsigned long ara::core::stoul(BasicString\<Allocator> const&, size_type*, int)`
///
/// :cpp:func:`template\<typename Allocator> unsigned long long ara::core::stoull(BasicString\<Allocator> const&, size_type*, int)`
///
/// :cpp:func:`template\<typename Allocator> float ara::core::stof(BasicString\<Allocator> const&, size_type*)`
///
/// :cpp:func:`template\<typename Allocator> double ara::core::stod(BasicString\<Allocator> const&, size_type*)`
///
/// :cpp:func:`template\<typename Allocator> long double ara::core::stold(BasicString\<Allocator> const&, size_type*)`
///
/// *Test Methods & Equivalence-class partition types:*
///
/// .. doxygennamespace:: core_string_ut::core_string_conversion_ut
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface, Equivalence-class, Fault Injection and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a template method that will convert an       | Template method and template               |
/// |          | ara::core::String representation of a number to a   | specializations are created for all        |
/// |          | specified numeric type. Create template             | numeric conversion functions (int, long,   |
/// |          | specializations for all numeric conversion          | long long, unsigned long, unsigned long    |
/// |          | functions.                                          | long, float, double & long double).        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create text fixtures NumConversionFixture,          | Text fixtures created & NumConversionTypes |
/// |          | NumConversionSignedIntFixture &                     | created.                                   |
/// |          | NumConversionFloatingPointFixture. Create           |                                            |
/// |          | NumConversionTypes that will execute each type      |                                            |
/// |          | specified.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | For test numericConversion_ConvertedEqualToExpected | number and coverted are expected to hold   |
/// |          | _Success, set the pos to 0 & base to 10 for         | the same value.                            |
/// |          | conversion operation. Create a numeric value        |                                            |
/// |          | "number" of type TypeParam and assign 1 to it.      |                                            |
/// |          | Convert number to ara::core::String numberStrRep    |                                            |
/// |          | using to_string() method. Re-convert numberStrRep   |                                            |
/// |          | back to numeric value numConversion() and assign    |                                            |
/// |          | output to converted. Check if number and converted  |                                            |
/// |          | are equal                                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | For test numericConversion_ErrnoIsPreservedOnSuccess| errno and errCode are expected to hold     |
/// |          | _Success, set the pos to 0, base to 10 for          | the same value.                            |
/// |          | conversion operation & set the errCode to 1234.     |                                            |
/// |          | Assign errCode to errno. Create a numeric value     |                                            |
/// |          | "number" of type TypeParam and assign 4532 to it.   |                                            |
/// |          | Convert number to ara::core::String numberStrRep    |                                            |
/// |          | using to_string() method. Re-convert numberStrRep   |                                            |
/// |          | back to numeric value numConversion(). Check if     |                                            |
/// |          | errno and errCode are equal.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | For test NumericConversion_InvalidArg_Aborts, set   |  numConversion() should terminate with a   |
/// |          | the pos to 0 & base to 10 for conversion operation. |  non-zero exit status,                     |
/// |          | Create ara::core::String justWordsAnd2 and assign   |  "endptr is equal to c_str".               |
/// |          | character segment "Just words 2". Register signal   |                                            |
/// |          | SIGABRT to abort_handler. Check if numConversion()  |                                            |
/// |          | terminates with a non-zero exit status,             |                                            |
/// |          | "endptr is equal to c_str" when trying to convert   |                                            |
/// |          | justWordsAnd2.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | For test numericConversion_OutOfRangeUpperBoundary  | numConversion() should terminate with a    |
/// |          | _Aborts, set the pos to 0 & base to 10 for          | non-zero exit status being either          |
/// |          | conversion operation. Create a numeric value        | ": errno = ERANGE" or                      |
/// |          | "upperLimit" of type TypeParam and assign maximum   | ": tmp is out_of_range"                    |
/// |          | possible value for that type. Convert upperLimit to |                                            |
/// |          | ara::core::String using to_string() method. Add "1" |                                            |
/// |          | to the result and store inside                      |                                            |
/// |          | ara::core::String boundaryViolation.Register signal |                                            |
/// |          | SIGABRT to abort_handler. Check if numConversion()  |                                            |
/// |          | with out of range string results in SIGABRT.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | For test NumericConversion_PosIsNullptr             | number and re-coverted numberStrRep are    |
/// |          | _ConvertStringToNumber, set the base to 10 for      | expected to hold the same value.           |
/// |          | conversion operation. Create a numeric value        |                                            |
/// |          | "number" of type TypeParam and assign 1 to it.      |                                            |
/// |          | Convert number to ara::core::String numberStrRep    |                                            |
/// |          | using to_string() method. Check if output of        |                                            |
/// |          | numberStrRep converted back to numeric value using  |                                            |
/// |          | numConversion() is the same as number while         |                                            |
/// |          | pos is a nullptr.                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | For test numericConversion_OutOfRangeLowerBoundary  | numConversion() should terminate with a    |
/// |          | SingedInt_Aborts, set the pos to 0 & base to 10 for | non-zero exit status being either          |
/// |          | conversion operation. Create ara::core::String      | ": errno = ERANGE" or                      |
/// |          | boundaryViolation and assign the string sum of      | ": tmp is out_of_range"                    |
/// |          | lowest possible value for                           |                                            |
/// |          | std::numeric_limits<TypeParam> type using min() &   |                                            |
/// |          | "1". Register signal SIGABRT to abort_handler. Check|                                            |
/// |          | if numConversion() with out of range string results |                                            |
/// |          | in SIGABRT.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | For test numericConversion_OutOfRangeLowerBoundary, |  numConversion() should terminate with a   |
/// |          | FloatingPoint_Aborts, set the pos to 0 & base to 10 |  non-zero exit status,                     |
/// |          | for conversion operation. Create ara::core::String  |  ": errno = ERANGE".                       |
/// |          | boundaryViolation and assign character segment      |                                            |
/// |          | "1e-999999". Register signal SIGABRT to             |                                            |
/// |          | abort_handler. Check if numConversion() terminates  |                                            |
/// |          | with a non-zero exit status, ": errno = ERANGE" when|                                            |
/// |          | trying to convert boundaryViolation.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// @endverbatim
/// @}

template <typename T>
T numConversion(ara::core::String const& str, size_t* pos = 0, int base = 10);

template <>
int numConversion<int>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoi(str, pos, base);
}

template <>
long numConversion<long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stol(str, pos, base);
}

template <>
long long numConversion<long long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoll(str, pos, base);
}

template <>
unsigned long numConversion<unsigned long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoul(str, pos, base);
}

template <>
unsigned long long numConversion<unsigned long long>(ara::core::String const& str, size_t* pos, int base) {
    return ara::core::stoull(str, pos, base);
}

template <>
float numConversion<float>(ara::core::String const& str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stof(str, pos);
}

template <>
double numConversion<double>(ara::core::String const& str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stod(str, pos);
}

template <>
long double numConversion<long double>(ara::core::String const& str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stold(str, pos);
}

template <typename T>
T numCharConversion(const char* str, size_t* pos = 0, int base = 10);

template <>
int numCharConversion<int>(const char* str, size_t* pos, int base) {
    return ara::core::stoi(str, pos, base);
}

template <>
long numCharConversion<long>(const char* str, size_t* pos, int base) {
    return ara::core::stol(str, pos, base);
}

template <>
long long numCharConversion<long long>(const char* str, size_t* pos, int base) {
    return ara::core::stoll(str, pos, base);
}

template <>
unsigned long numCharConversion<unsigned long>(const char* str, size_t* pos, int base) {
    return ara::core::stoul(str, pos, base);
}

template <>
unsigned long long numCharConversion<unsigned long long>(const char* str, size_t* pos, int base) {
    return ara::core::stoull(str, pos, base);
}

template <>
float numCharConversion<float>(const char* str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stof(str, pos);
}

template <>
double numCharConversion<double>(const char* str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stod(str, pos);
}

template <>
long double numCharConversion<long double>(const char* str, size_t* pos, int base) {
    std::ignore = base;
    return ara::core::stold(str, pos);
}

namespace core_string_conversion_ut {

template <typename T>
class NumConversionFixture : public ::testing::Test {};

using NumConversionTypes =
    testing::Types<int, long, long long, unsigned long, unsigned long long, float, double, long double>;

TYPED_TEST_CASE(NumConversionFixture, NumConversionTypes);

TYPED_TEST(NumConversionFixture, numericConversion_ConvertedEqualToExpected_Success) {
    // Arrange
    size_t pos{};
    int base = 10;
    const TypeParam number = static_cast<TypeParam>(1);
    const ara::core::String numberStrRep = ara::core::to_string(number);

    // Act
    TypeParam converted = numConversion<TypeParam>(numberStrRep, &pos, base);
    TypeParam other_converted = numCharConversion<TypeParam>(numberStrRep.c_str(), &pos, base);

    // Assert
    ASSERT_EQ(converted, number);
    ASSERT_EQ(other_converted, number);
}

TYPED_TEST(NumConversionFixture, numericConversion_ErrnoIsPreservedOnSuccess_Success) {
    // Arrange
    size_t pos{};
    int base = 10;
    int errCode = 1234;
    errno = errCode;
    const TypeParam number = static_cast<TypeParam>(4532);
    const ara::core::String numberStrRep = ara::core::to_string(number);

    // Act
    numConversion<TypeParam>(numberStrRep, &pos, base);

    // Assert
    ASSERT_EQ(errno, errCode);

    numCharConversion<TypeParam>(numberStrRep.c_str(), &pos, base);
    ASSERT_EQ(errno, errCode);
}

TYPED_TEST(NumConversionFixture, NumericConversion_InvalidArg_Aborts) {
    // Arrange
    size_t pos{};
    int base = 10;
    ara::core::String justWordsAnd2("Just words 2");

    // Act & Assert
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(numConversion<TypeParam>(justWordsAnd2, &pos, base),
                 HasSubstr(": endptr is equal to c_str"));
    EXPECT_DEATH(numCharConversion<TypeParam>(justWordsAnd2.c_str(), &pos, base),
                 HasSubstr(": endptr is equal to c_str"));
}

TYPED_TEST(NumConversionFixture, numericConversion_OutOfRangeUpperBoundary_Aborts) {
    // Arrange
    size_t pos{};
    int base = 10;
    TypeParam upperLimit = std::numeric_limits<TypeParam>::max();
    ara::core::String boundaryViolation("1" + ara::core::to_string(upperLimit));

    // Act & Assert
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(numConversion<TypeParam>(boundaryViolation, &pos, base),
                 AnyOf(HasSubstr(": errno = ERANGE"), HasSubstr(": tmp is out_of_range")));
    EXPECT_DEATH(numCharConversion<TypeParam>(boundaryViolation.c_str(), &pos, base),
                 AnyOf(HasSubstr(": errno = ERANGE"), HasSubstr(": tmp is out_of_range")));
}

TYPED_TEST(NumConversionFixture, NumericConversion_PosIsNullptr_ConvertStringToNumber) {
    // Arrange
    int base = 10;
    const TypeParam number = static_cast<TypeParam>(1);
    const ara::core::String numberStrRep = ara::core::to_string(number);

    // Act & Assert
    ASSERT_EQ(numConversion<TypeParam>(numberStrRep, nullptr, base), number);
    ASSERT_EQ(numCharConversion<TypeParam>(numberStrRep.c_str(), nullptr, base), number);
}

template <typename T>
class NumConversionSignedIntFixture : public ::testing::Test {};

using NumConversionSingedIntTypes = testing::Types<int, long, long long>;

TYPED_TEST_CASE(NumConversionSignedIntFixture, NumConversionSingedIntTypes);

TYPED_TEST(NumConversionSignedIntFixture, numericConversion_OutOfRangeLowerBoundarySingedInt_Aborts) {
    // Arrange
    size_t pos{};
    int base = 10;
    ara::core::String boundaryViolation(ara::core::to_string(std::numeric_limits<TypeParam>::min()) + "1");

    // Act & Assert
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(numConversion<TypeParam>(boundaryViolation, &pos, base),
                 AnyOf(HasSubstr(": errno = ERANGE"), HasSubstr(": tmp is out_of_range")));
    EXPECT_DEATH(numCharConversion<TypeParam>(boundaryViolation.c_str(), &pos, base),
                 AnyOf(HasSubstr(": errno = ERANGE"), HasSubstr(": tmp is out_of_range")));
}

template <typename T>
class NumConversionFloatingPointFixture : public ::testing::Test {};

using NumConversionFloatingPointTypes = testing::Types<float, double, long double>;

TYPED_TEST_CASE(NumConversionFloatingPointFixture, NumConversionFloatingPointTypes);

TYPED_TEST(NumConversionFloatingPointFixture, numericConversion_OutOfRangeLowerBoundaryFloatingPoint_Aborts) {
    // Arrange
    size_t pos{};
    int base = 10;
    ara::core::String boundaryViolation(ara::core::String("1e-999999"));

    // Act & Assert
    signal(SIGABRT, &abort_handler);
    EXPECT_DEATH(numConversion<TypeParam>(boundaryViolation, &pos, base),
                 HasSubstr(": errno = ERANGE"));
    EXPECT_DEATH(numCharConversion<TypeParam>(boundaryViolation.c_str(), &pos, base), HasSubstr(": errno = ERANGE"));
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the conversion from ``const char*`` representation of a number to its desired type works.
///
/// *Methods under Test:*
///
/// :cpp:func:`int ara::core::stoi(const char*, size_type*, int)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::core_string_conversion_ut::TEST(NumericConversion, stoi_constcharstar)
///    :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222472` and :need:`SWS_CORE_03000`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a const char* variable str and assign it the | The const char* variable is created and    |
/// |          | value "123".                                        | assigned the value "123".                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Convert str to an integer using stoi() method.      | The integer value is 123.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(NumericConversion, stoi_constcharstar) {
    const char* str = "123";
    int converted = ara::core::stoi(str);
    ASSERT_EQ(converted, 123);
}
} // namespace core_string_conversion_ut


} // namespace core_string_ut
