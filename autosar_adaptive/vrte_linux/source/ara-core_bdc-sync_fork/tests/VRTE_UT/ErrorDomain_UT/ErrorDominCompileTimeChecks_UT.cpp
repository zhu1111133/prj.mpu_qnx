/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <ctime>
#include <typeinfo>

#include "ara/core/error_domain.h"

using namespace ::testing;
using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

/// @brief Unit Test of class ErrorDomain
///
/// @defgroup ErrorDomain_Unit_Test ErrorDomain Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ErrorDomain_UT
///     :id: TS_UNIT_ERRORDOMAIN
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_ERRORDOMAIN, UT_TESTFILE_ERRORDOMINCOMPILETIMECHECKS
///     :tests: SWS_CORE_00151, SWS_CORE_00137, SWS_CORE_00138, SWS_CORE_00110, SWS_CORE_00121, SWS_CORE_00122, SWS_CORE_00123, SWS_CORE_00131, SWS_CORE_00132,
///             SWS_CORE_00133, SWS_CORE_00134, SWS_CORE_00136, SWS_CORE_10400, SWS_CORE_00135, SC_ARA_CORE_ErrorDomain
///
///     **Test Scope**
///
///     | Verify the behaviour of ErrorDomain. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Test Result Overview**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: ErrorDomain_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the static type-traits/properties of the ErrorDomain class.
///
/// @endverbatim

TEST(ErrorDomain_UT, StaticTypeProperties) {
    // Arrange & Act & Assert
    static_assert(std::is_class<ara::core::ErrorDomain>::value);
    static_assert(std::is_same<ara::core::ErrorDomain::IdType, std::uint64_t>::value);
    static_assert(std::is_same<ara::core::ErrorDomain::CodeType, std::int32_t>::value);
    static_assert(std::is_same<ara::core::ErrorDomain::SupportDataType, std::int32_t>::value);

    SUCCEED();
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that Copy and Move Constructors of ErrorDomain class are disabled.
///
/// @endverbatim

TEST(ErrorDomain_UT, CopyAndMoveConstructionIsDisabled) {
    // Arrange & Act & Assert
    static_assert(!std::is_copy_constructible<ara::core::ErrorDomain>::value);
    static_assert(!std::is_move_constructible<ara::core::ErrorDomain>::value);
    SUCCEED();
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if Copy and Move Assignment operators of ErrorDomain class are disabled.
///
/// @endverbatim

TEST(ErrorDomain_UT, CopyAndMoveAssignmentIsDisabled) {
    // Arrange & Act & Assert
    static_assert(!std::is_copy_assignable<ara::core::ErrorDomain>::value);
    static_assert(!std::is_move_assignable<ara::core::ErrorDomain>::value);
    SUCCEED();
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorDomain Destructor.
///
/// @endverbatim

TEST(ErrorDomain_Test, Destructor_IsNotDestructible_DefaultedProtectedDestructorIsNotDestructible) {
    // Arrange
    using T1 = ara::core::ErrorDomain;

    // Act & Assert
    static_assert(!std::is_destructible<T1>::value);
    SUCCEED();
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that ErrorDomain class is of literal type
///
/// @endverbatim

TEST(ErrorDomain_UT, ErrorDomainTypeProperties) {
    // Arrange & Act & Assert
    static_assert(std::is_literal_type<ara::core::ErrorDomain>::value);
    SUCCEED();
}
