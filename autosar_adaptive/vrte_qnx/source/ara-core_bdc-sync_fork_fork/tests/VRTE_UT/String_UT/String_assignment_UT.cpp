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
/// **Test Case:** Verify that a ``core::String`` & ``std::string`` created by move-assignment of rvalue ``std::basic_string<char>`` instances with the same content are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(internal_type&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_MoveAssignRvalBasicStringChar_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Assign an rvalue std::string instance to            | A String variable is created & initialized.|
/// |          | another std::string                                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign an rvalue std::string instance to            | The ara core String variable is created and|
/// |          | an ara::core::String                                | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_MoveAssignRvalBasicStringChar_CompareStdStr) {
    empty_std_str = std::basic_string<char>{testStr};
    empty_core_str = std::basic_string<char>{testStr};

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an ``ara::core::String`` & ``std::string`` created by copy-assignment of a lvalue ``const char*`` instance are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(CharT const*)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyAssignLvalConstChar_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary)        | A String variable is created & initialized.|
/// |          | initialized with the testStr using assignment       |                                            |
/// |          | operator(=).                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest)      | The ara core String variable is created &  |
/// |          | initialized with the testStr using assignment       | initialized.                               |
/// |          | operator(=).                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyAssignLvalConstChar_CompareStdStr) {
    empty_std_str = testStr;
    empty_core_str = testStr;

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an ``ara::core::String`` & ``std::string`` created by copy-assignment of a lvalue ``char`` variable are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyAssignLvalChar_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std::string variable (strExemplary)        | A String variable is created & initialized.|
/// |          | initialized with the testChar using assignment      |                                            |
/// |          | operator(=).                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::String variable (strDest)      | The ara core String variable is created &  |
/// |          | initialized with the testChar using assignment      | initialized.                               |
/// |          | operator(=).                                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyAssignLvalChar_CompareStdStr) {
    empty_std_str = testChar;
    empty_core_str = testChar;

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``core::String`` & ``std::string`` created by copy-assignment of a lvalue ``std::initializer_list<char>`` are equal.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(std::initializer_list<CharT>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyAssignLvalInitializerList_CompareStdStr)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03000` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an initializer list for char type (input)    | An initializer list is created, which is   |
/// |          | initialized with a sigle character (testChar).      | initialized with a single character.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a std::string variable (strExemplary)        | A String variable is created & initialized.|
/// |          | initialized with the list created (input) using     |                                            |
/// |          | assignment operator(=).                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara::core::String variable (strDest)      | The ara core String variable is created &  |
/// |          | initialized with the list created (input) using     | initialized.                               |
/// |          | assignment operator(=).                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if both the String variables (strDest &       | The String variables are initialized & are |
/// |          | strExemplary ) are equal or not.                    | equal.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyAssignLvalInitializerList_CompareStdStr) {
    const std::initializer_list<char> input{testChar};

    empty_std_str = input;
    empty_core_str = input;

    IsStringEqual(empty_core_str, empty_std_str);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the assignment of a ``core::StringView`` to a ``core::String`` using the copy assignment operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(basic_string const&)`
///
/// :cpp:func:`void ara::core::internal::basic_string::basic_string(basic_string const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignOpString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(str).Initialize  | An ara core variable (str) is created &    |
/// |          | this String with String(testStr).                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core variable(strDest) & assign the   | A core String(strDest) is created &        |
/// |          | String created to the destination String (strDest). | assigned with 'str' .                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the String(strDest) is copied correctly.   | ara core String is copied correctly.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignOpString_Success) {
    TestStringCopiedOnce(funAssignOperatorString);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the assignment of a ``core::basic_string_view`` variable to a ``core::String`` using the copy assignment operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignOPBasicView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03304` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core String variable(str).Initialize  | An ara core variable (str) is created &    |
/// |          | this String with String(testStr).                   | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core basic String view of char type   | A core basic String view (strView) is      |
/// |          | 'strView' & assign the 'testStr' to the variable.   | created & assigned with 'testStr' .        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the basic String view(strView) to core String| The String view variable is assigned to    |
/// |          | (str). Check if the String(strDest) is copied       | core String variable and copied correctly. |
/// |          | correctly.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignOPBasicView_Success) {
    TestStringCopiedOnce(funAssignOperatorBasicView);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the assignment of a ``core::StringView`` variable to a ``core::String`` using the assignment operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(basic_string_view\<CharT, Traits>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_AssignOPView_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_03304` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222467`.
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
/// |  3       | Assign the String view(strView) to core String(str).| The String view variable is assigned to    |
/// |          | Check if the String(strDest) is copied correctly.   | core String variable and copied correctly. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_AssignOPView_Success) {
    TestStringCopiedOnce(funAssignOperatorStringView);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify assigning a ``std::string`` to a ``core::String`` using the copy assignment operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`basic_string& ara::core::internal::basic_string::operator=(internal_type const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_CopyAssignStdString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String(std). Assign "my String" to it. | A String value(std) is created & assigned. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core String variable(s). Assign std   | ara core String is assigned by std String  |
/// |          | String(std) to the above variable(s).               | variable(std).                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the value of String(s) is assigned by the  | The new String value is equal to "my       |
/// |          | std String(std) & now equals to "my String".        | String".                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_CopyAssignStdString_Success) {
    std::string const std = "my string";

    ara::core::String s;
    s = std;

    ASSERT_THAT(s, Eq("my string"));
}
}  // namespace core_string_ut
