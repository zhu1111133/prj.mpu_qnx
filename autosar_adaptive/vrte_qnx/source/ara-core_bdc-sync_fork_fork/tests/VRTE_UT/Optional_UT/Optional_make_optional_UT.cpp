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

#include <vector>

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#if USE_ARA_CORE

#include "ara/core/optional.h"
using namespace ara::core;

#else

#include <optional>
using namespace std;

#endif

namespace core_optional_make_optional_ut {
/// @brief Unit/Component/Binary Tests for make_optional functionality
///
/// @page OptionalMakeOptionalUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalMakeOptionalTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALMAKEOPTIONAL
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALMAKEOPTIONAL
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222470, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the behavior of the ``make_optional()`` function for different scenarios.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///        :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalMakeOptionalUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page OptionalMakeOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of make_optional when used with initializer list arguments.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::make_optional(std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_make_optional_ut::TEST(OptionalMakeOptionalTest, MakeOptional_FromInitializerListArgs_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= ============================================ =============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =============================================
///     1     Create Optional from initializer list args   Optional is created with specified elements.
/// ========= ============================================ =============================================
///
/// @endverbatim
/// @}
TEST(OptionalMakeOptionalTest, MakeOptional_FromInitializerListArgs_Success) {
    auto op1 = make_optional<std::vector<char>>({'a', 'b', 'c'});
    ASSERT_TRUE((*op1)[0] == 'a');
    ASSERT_TRUE((*op1)[1] == 'b');
    ASSERT_TRUE((*op1)[2] == 'c');
}

/// @page OptionalMakeOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of make_optional when used with arguments.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::make_optional(Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_make_optional_ut::TEST(OptionalMakeOptionalTest, MakeOptional_FromArgs_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= ============================================ ==============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==============================================
///     1     Create Optional from arguments               Optional is created with specified elements.
/// ========= ============================================ ==============================================
///
/// @endverbatim
/// @}
TEST(OptionalMakeOptionalTest, MakeOptional_FromArgs_Success) {
    auto op1 = make_optional<std::vector<int>>(5, 2);
    ASSERT_EQ(5, op1->size());
    ASSERT_EQ(2, op1->at(4));
}

/// @page OptionalMakeOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of make_optional when used with a single argument.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::make_optional(T&& v)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_make_optional_ut::TEST(OptionalMakeOptionalTest, MakeOptional_FromInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= ============================================ ==========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==========================================
///     1     Create Optional from a single argument       Optional is created with specified value.
/// ========= ============================================ ==========================================
///
/// @endverbatim
/// @}
TEST(OptionalMakeOptionalTest, MakeOptional_FromInt_Success) {
    int i = 1;
    auto op1 = make_optional<int>(std::move(i));
    ASSERT_EQ(1, *op1);
}

}  // namespace core_optional_make_optional_ut
