//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "gtest/gtest.h"

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#if USE_ARA_CORE

#include "ara/core/optional.h"
#include "ara/core/string.h"
using namespace ara::core;
#define opt_t Optional
#else

#include <optional>
using namespace std;
#define opt_t std::optional

#endif

namespace core_optional_hash_ut {
/// @brief Unit/Component/Binary Tests for Optional class hashing functionality
///
/// @page OptionalHashUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalHashTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALHASH
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALHASH
///     :tests: SWS_CORE_01033, SWS_AUTOSAR_CORETYPES_EXT_222470, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the hashing behavior of the Optional class for different scenarios.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///        :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalHashUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page OptionalHashUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify hashing behavior of ``Optional<int>``.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(const ara::core::Optional<T>& o) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_hash_ut::TEST(OptionalHashTest, Hash_OptionalInt_EqualToHashOfInt)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= =========================================================== ===============================
/// Test Step Description                                                 Expected Result
/// ========= =========================================================== ===============================
///     1     Compare hash of an int with value 1 to the hash             Both hashes are identical
///           of an Optional<int> containing the value 1
///     2     Compare hash of an int with value 1 to the hash             Both hashes are identical
///           of an Optional<const int> containing the value 1
/// ========= =========================================================== ===============================
///
/// @endverbatim
/// @}
TEST(OptionalHashTest, Hash_OptionalInt_EqualToHashOfInt) {
    {
        opt_t<int> o = 1;
        ASSERT_EQ(std::hash<int>()(1), std::hash<opt_t<int>>()(o));
    }
    {
        opt_t<const int> o = 1;
        ASSERT_EQ(std::hash<int>()(1), std::hash<opt_t<const int>>()(o));
    }
}

/// @page OptionalHashUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify hashing behavior of ``Optional<String>``.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(const ara::core::Optional<T>& o) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_hash_ut::TEST(OptionalHashTest, Hash_OptionalString_EqualToHashOfString)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= =========================================================== ===============================
/// Test Step Description                                                 Expected Result
/// ========= =========================================================== ===============================
///     1     Compare hash of a String with value "test" to               Both hashes are identical
///           the hash of an Optional<String> containing the value "test"
/// ========= =========================================================== ===============================
///
/// @endverbatim
/// @}
TEST(OptionalHashTest, Hash_OptionalString_EqualToHashOfString) {
    opt_t<ara::core::String> o = "test";
    ASSERT_EQ(std::hash<ara::core::String>()("test"), std::hash<opt_t<ara::core::String>>()(o));
}

/// @page OptionalHashUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify hashing behavior of empty Optional.
///
/// *Methods under Test:*
///
///     ``std::hash::operator()(const ara::core::Optional<T>& o) const noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_hash_ut::TEST(OptionalHashTest, Hash_EmptyOptional_ReturnZero)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= =========================================================== ===============================
/// Test Step Description                                                 Expected Result
/// ========= =========================================================== ===============================
///     1     Calculate the hash of an empty Optional<int>                The hash must be equal to 0
/// ========= =========================================================== ===============================
///
/// @endverbatim
/// @}
TEST(OptionalHashTest, Hash_EmptyOptional_ReturnZero) {
    {
        opt_t<int> o;
        ASSERT_EQ(0, std::hash<opt_t<int>>()(o));
    }
}

} // namespace core_optional_hash_ut
