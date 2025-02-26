/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <type_traits>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/utility.h"

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of in_place_t struct type.
///
/// @endverbatim

TEST(Utility_Test, InPlaceT_InPlaceTIsStructType_TypeAliasOfInPlaceTPassedAsTemplateParameterOfIsClass) {
    // Arrange & Act
    using T = ara::core::in_place_t;

    // Assert
    static_assert(std::is_class<T>::value, "in_place_t is not a struct type");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of in_place_t default constructor.
///
/// @endverbatim

TEST(Utility_Test,
     InPlaceT_InPlaceTIsDefaultConstructible_TypeAliasOfInPlaceTPassedAsTemplateParameterOfIsConstructible) {
    // Arrange & Act
    using T = ara::core::in_place_t;

    // Assert
    static_assert(std::is_constructible<T>::value, "in_place_t is not default constructible");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of in_place_type_t struct type.
///
/// @endverbatim

TEST(Utility_Test, InPlaceTypeT_InPlaceTypeTIsStructType_TypeAliasOfInPlaceTypeTPassedAsTemplateParameterOfIsClass) {
    // Arrange & Act
    using T1 = ara::core::in_place_type_t<void>;
    using T2 = ara::core::in_place_type_t<int>;
    using T3 = ara::core::in_place_type_t<const int>;

    // Assert
    static_assert(std::is_class<T1>::value, "in_place_type_t is not a struct type");
    static_assert(std::is_class<T2>::value, "in_place_type_t is not a struct type");
    static_assert(std::is_class<T3>::value, "in_place_type_t is not a struct type");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of in_place_type_t default constructor.
///
/// @endverbatim

TEST(
    Utility_Test,
    InPlaceTypeT_InPlaceTypeTIsDefaultConstructible_TypeAliasOfInPlaceTypeTPassedAsTemplateParameterOfIsConstructible) {
    // Arrange & Act
    using T1 = ara::core::in_place_type_t<void>;
    using T2 = ara::core::in_place_type_t<int>;
    using T3 = ara::core::in_place_type_t<const int>;

    // Assert
    static_assert(std::is_constructible<T1>::value, "in_place_type_t is not default constructible");
    static_assert(std::is_constructible<T2>::value, "in_place_type_t is not default constructible");
    static_assert(std::is_constructible<T3>::value, "in_place_type_t is not default constructible");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of in_place_index_t struct type.
///
/// @endverbatim

TEST(Utility_Test, InPlaceIndexT_InPlaceIndexTIsStructType_TypeAliasOfInPlaceIndexTPassedAsTemplateParameterOfIsClass) {
    // Arrange & Act
    using T1 = ara::core::in_place_index_t<0>;
    using T2 = ara::core::in_place_index_t<1>;
    using T3 = ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    // Assert
    static_assert(std::is_class<T1>::value, "in_place_index_t is not a struct type");
    static_assert(std::is_class<T2>::value, "in_place_index_t is not a struct type");
    static_assert(std::is_class<T3>::value, "in_place_index_t is not a struct type");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of in_place_index_t default constructor.
///
/// @endverbatim

TEST(
    Utility_Test,
    InPlaceIndexT_InPlaceIndexTIsDefaultConstructible_TypeAliasOfInPlaceIndexTPassedAsTemplateParameterOfIsConstructible) {
    // Arrange & Act
    using T1 = ara::core::in_place_index_t<0>;
    using T2 = ara::core::in_place_index_t<1>;
    using T3 = ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    // Assert
    static_assert(std::is_constructible<T1>::value, "in_place_index_t is not default constructible");
    static_assert(std::is_constructible<T2>::value, "in_place_index_t is not default constructible");
    static_assert(std::is_constructible<T3>::value, "in_place_index_t is not default constructible");
}

namespace IsInstanceTest {
template <class Tp, class Ip>
constexpr bool is_instance(Ip) {
    return std::is_same<Tp, std::decay_t<Tp>>::value && std::is_same<Tp, Ip>::value;
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of singleton instance of in_place_t type.
///
/// @endverbatim

TEST(Utility_Test, InPlaceT_InPlaceIsAnInstanceOfInPlaceT_TypeComparisonBetweenInPlaceAndTypeAliasOfInPlaceT) {
    // Arrange & Act
    using T = ara::core::in_place_t;

    // Assert
    static_assert(is_instance<T>(ara::core::in_place), "in_place is not an instance of in_place_t");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of singleton instance of in_place_type_t type.
///
/// @endverbatim

TEST(Utility_Test,
     InPlaceTypeT_InPlaceTypeIsAnInstanceOfInPlaceTypeT_TypeComparisonBetweenInPlaceTypeAndTypeAliasOfInPlaceTypeT) {
    // Arrange & Act
    using T1 = ara::core::in_place_type_t<void>;
    using T2 = ara::core::in_place_type_t<int>;
    using T3 = ara::core::in_place_type_t<const int>;

    // Assert
    static_assert(is_instance<T1>(ara::core::in_place_type<void>),
                  "in_place_type is not an instance of in_place_type_t");
    static_assert(is_instance<T2>(ara::core::in_place_type<int>),
                  "in_place_type is not an instance of in_place_type_t");
    static_assert(is_instance<T3>(ara::core::in_place_type<const int>),
                  "in_place_type is not an instance of in_place_type_t");
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the the behavior of singleton instance of in_place_index_t type.
///
/// @endverbatim

TEST(
    Utility_Test,
    InPlaceIndexT_InPlaceIndexIsAnInstanceOfInPlaceIndexT_TypeComparisonBetweenInPlaceIndexAndTypeAliasOfInPlaceIndexT) {
    // Arrange & Act
    using T1 = ara::core::in_place_index_t<0>;
    using T2 = ara::core::in_place_index_t<1>;
    using T3 = ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    // Assert
    static_assert(is_instance<T1>(ara::core::in_place_index<0>),
                  "in_place_index is not an instance of in_place_index_t");
    static_assert(is_instance<T2>(ara::core::in_place_index<1>),
                  "in_place_index is not an instance of in_place_index_t");
    static_assert(is_instance<T3>(ara::core::in_place_index<static_cast<size_t>(-1)>),
                  "in_place_index is not an instance of in_place_index_t");
}

}  // namespace IsInstanceTest
