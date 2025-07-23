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

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gtest/gtest.h>

#include <type_traits>
EXCLUDE_COVERAGE_END

#include "ara/core/optional.h"
#include "ara/core/utility.h"

// Forward declare bad_optional_access and Optional (latter to have a ground truth to check whether SFINAE works as expected)
namespace ara {
namespace core {
class bad_optional_access;

template <typename T>
class Optional;
}  // namespace core
}  // namespace ara

namespace core_optional_notimplemented_ut {
/// @brief Unit/Component/Binary Tests for Optional class functionality that must not be part of the implementation
///
/// @page OptionalNotImplementedUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalNotImplementedTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALNOTIMPLEMENTED
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALNOTIMPLEMENTED
///     :tests: SWS_CORE_01030, SWS_CORE_01031, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based
///
///     **Test Goal:**
///
///         Verify that the Optional class implementation does not contain the members and supporting constructs that are
///         explicitly specified to not be a part of the type in the AUTOSAR AdaptivePlatformCore standard.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalNotImplementedUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

// SFINAE struct that tests whether Optional has a value function
struct CheckValueFct {
    template <typename T>
    static constexpr auto test(int) -> decltype(std::declval<T>().value(), std::true_type{});

    template <typename T>
    static constexpr std::false_type test(...);

    static constexpr bool value() {
        return decltype(test<ara::core::Optional<int>>(0))::value;
    }
};
// SFINAE struct that tests whether Optional has a value_or function
struct CheckValueOrFct {
    template <typename T>
    static constexpr auto test(int) -> decltype(std::declval<T>().value_or(0), std::true_type{});

    template <typename T>
    static constexpr std::false_type test(...);

    static constexpr bool value() {
        return decltype(test<ara::core::Optional<int>>(0))::value;
    }
};

/// @page OptionalNotImplementedUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that Optional does not provide a ``value`` function.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_notimplemented_ut::TEST(OptionalNotImplementedTest, ValueAPI_IsNotDefined_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements-based test for :need:`SWS_CORE_01030`.
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///     1     Check whether Optional provides a value_or function The function exists.
///     2     Check whether Optional provides a value function    The function does not exist.
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalNotImplementedTest, ValueAPI_IsNotDefined_Success) {
    ASSERT_TRUE(CheckValueOrFct::value());
    ASSERT_FALSE(CheckValueFct::value());
}

// SFINAE struct to check whether a type is complete
template <typename U>
struct CheckTypeComplete {
    template <typename T>
    static constexpr auto test(int) -> decltype(sizeof(T), std::true_type{});

    template <typename T>
    static constexpr std::false_type test(...);

    static constexpr bool value() {
        return decltype(test<U>(0))::value;
    }
};

/// @page OptionalNotImplementedUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that the ``bad_optional_access`` class is not implemented.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_notimplemented_ut::TEST(OptionalNotImplementedTest, bad_optional_access_doesnotexist)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements-based test for :need:`SWS_CORE_01031`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Forward declare the Optional class and the
///           bad_optional_access class
///     2     Check whether the Optional class definition  The class is complete since the
///           is complete                                  optional header is included
///     3     Check whether the bad_optional_access class  The class is not complete, which
///           definition is complete                       proves it is not implemented
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST(OptionalNotImplementedTest, bad_optional_access_doesnotexist) {
    ASSERT_TRUE(CheckTypeComplete<ara::core::Optional<int>>::value());
    ASSERT_FALSE(CheckTypeComplete<ara::core::bad_optional_access>::value());
}
}  // namespace core_optional_notimplemented_ut
