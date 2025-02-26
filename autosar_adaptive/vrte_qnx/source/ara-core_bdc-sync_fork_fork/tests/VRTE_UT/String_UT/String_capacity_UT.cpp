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
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the existing memory capacity using capacity method and verify the reservation of memory using reserve method for the ``std::string`` & ``core::String`` variables.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::capacity`
///
/// :cpp:func:`ara::core::internal::basic_string::reserve`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ReserveMemoryCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (std_str).             | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Reserve| Memory has been reserved for strExemplary. |
/// |          | the memory for strExemplary upto count (testStrLen).|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (core_str). | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Reserve| & initialized. Memory has been reserved for|
/// |          | the memory for strDest upto count (testStrLen).     | strDest.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (std_str & core_str),  | The check for capacity is successful & both|
/// |          | check for the capacity, it should be equal to       | the strings have the same capacity as      |
/// |          | count.                                              | reserved.                                  |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ReserveMemoryCount_Success) {
    const size_t count = testStrLen;

    std_str.reserve(count);
    core_str.reserve(count);

    IsStringEqual(core_str, std_str);
    auto found1 = std_str.capacity();
    auto found2 = core_str.capacity();

    EXPECT_GT(found2, 0);
    EXPECT_GE(found2, count);  // (ens3hi) could be equal, using the most conservative allocators.
    EXPECT_EQ(found1, found2);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if resizing ``std::string`` & ``core::String`` variables is successful using resize method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::resize(size_type)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ResizeStringUsingCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (std_str).             | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Resize | Length has been changed for strExemplary.  |
/// |          | the memory for strExemplary upto count (testStrLen).|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (core_str). | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Resize | & initialized. Length has been changed for |
/// |          | the memory for strDest upto count (testStrLen).     | strDest.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (std_str & core_str    | The check for capacity is successful & both|
/// |          | ), check for the size it should be equal to count.  | the strings have the same capacity as      |
/// |          |                                                     | resized.                                   |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ResizeStringUsingCount_Success) {
    const size_t count = 0;

    std_str.resize(count);
    core_str.resize(count);

    IsStringEqual(core_str, std_str);
    auto found1 = std_str.size();
    auto found2 = core_str.size();

    EXPECT_EQ(found1, found2);
    EXPECT_EQ(found2, count);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if resizing ``std::string`` & ``core::String`` variables till a specified length is successful using resize method.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::basic_string::resize(size_type, CharT)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ResizeStringUsingCharCount_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (std_str).             | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'. Resize | Length has been changed for strExemplary.  |
/// |          | the memory for strExemplary upto count (testStrLen) |                                            |
/// |          | appending the testChar.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (core_str). | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'. Resize | & initialized. Length has been changed for |
/// |          | the memory for strDest upto count (testStrLen)      | strDest appending the testChar.            |
/// |          | appending the testChar.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | In both the String variables (std_str & core_str    | The check for capacity is successful & both|
/// |          | ), check for the size it should be equal to count.  | the strings have the same capacity as      |
/// |          |                                                     | resized.                                   |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ResizeStringUsingCharCount_Success) {
    const size_t count = 0;

    std_str.resize(count, testChar);
    core_str.resize(count, testChar);

    IsStringEqual(core_str, std_str);
    auto found1 = std_str.size();
    auto found2 = core_str.size();

    EXPECT_EQ(found1, found2);
    EXPECT_EQ(found2, count);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if releasing excess memory that may have been allocated to a ``std::string`` or ``core::String`` using shrink_to_fit method is successful.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::shrink_to_fit`
///
/// :cpp:func:`ara::core::internal::basic_string::capacity`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ShrinkToFitStringMemory_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a std String variable (std_str).             | A String variable is created & initialized.|
/// |          | Initialize it with another String 'testStr'.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another ara core String variable (core_str). | The ara core String variable is created    |
/// |          | Initialize it with another String 'testStr'.        | & initialized.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the capacity of both the String variables | The capacities of both strings are equal   |
/// |          | (core_str & std_str).                               |  & greater than count                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | In both the String variables (core_str & std_str    | Excess memory is released,this is verified |
/// |          | ), use the method shrink_to_fit to release excess   | by checking the sizes of the strings       |
/// |          | memory.                                             | which are equal to count.                  |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ShrinkToFitStringMemory_Success) {
    const size_t count = testStrLen;

    {
        auto found1 = std_str.capacity();
        auto found2 = core_str.capacity();

        EXPECT_EQ(found1, found2);
        EXPECT_GT(found2, count);
    }

    std_str.shrink_to_fit();
    core_str.shrink_to_fit();

    IsStringEqual(core_str, std_str);
    auto found1 = std_str.size();
    auto found2 = core_str.size();

    EXPECT_EQ(found1, found2);
    EXPECT_EQ(found2, count);
}

/// @page StringUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the removal of all the characters from a ``std::string`` & ``core::String`` using clear method is successful.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::basic_string::clear`
///
/// :cpp:func:`ara::core::internal::basic_string::size`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_string_ut::TEST_F(String_Test, String_ClearString_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222467` and :need:`SWS_CORE_03000`.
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
/// |  3       | In both the String variables (strDest & strExemplary| Both the strings are now empty i.e. all the|
/// |          | ),remove all the characters by calling clear method.| characters from the strings has been       |
/// |          |                                                     | removed.                                   |
/// |          | Check if both the strings are equal or not.         | Both the strings are equal.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(String_Test, String_ClearString_Success) {
    std_str.clear();
    core_str.clear();

    EXPECT_EQ(core_str.size(), 0);
    EXPECT_EQ(std_str.size(), 0);

    IsStringEqual(core_str, std_str);
}
}  // namespace core_string_ut
