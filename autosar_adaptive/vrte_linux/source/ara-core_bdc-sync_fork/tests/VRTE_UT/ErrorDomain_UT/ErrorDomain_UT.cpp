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

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <cstdlib>
#include <ctime>
#include <typeinfo>
EXCLUDE_COVERAGE_END

#define constexpr
#define static
#include "ara/core/error_domain.h"
#undef constexpr
#undef static

using namespace ::testing;
using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

class TestErrorDomain final : public ErrorDomain {
   public:
    TestErrorDomain(ErrorDomain::IdType kId) noexcept : ErrorDomain(kId) {
    }

    char const* Name() const noexcept override {
        return "TestErrorDomain";
    }

    /// @traceid{SWS_CORE_00443}
    char const* Message(ErrorDomain::CodeType) const noexcept override {
        return "error";
    }

    void ThrowAsException(ErrorCode const&) const noexcept(false) override {
    }
};

// Don't remove RandomErrorDomainId
// The compiler will optimize the call to Id and TestErrorDomain(ErrorDomain::IdType kId)
// out, depending on set optimization.
// The compiler can't do it, because the number id will be known at runtime.
ErrorDomain::IdType RandomErrorDomainId() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    return static_cast<ErrorDomain::IdType>(std::rand());
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | id used by construction is returned by Id method
///
/// @endverbatim

TEST(ErrorDomain_UT, ID_RetrunsId) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();
    TestErrorDomain ted(random_variable);

    // act
    ErrorDomain::IdType id = ted.Id();

    // assert
    ASSERT_EQ(id, random_variable);
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | lhs and rhs are equal
///
/// @endverbatim

TEST(ErrorDomain_UT, EqualityOperator_LhsAndRhsAreEqual) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    // act
    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable);

    // assert
    ASSERT_TRUE(ted1 == ted2);
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | lhs and rhs are inequal
///
/// @endverbatim

TEST(ErrorDomain_UT, EqualityOperator_LhsAndRhsAreNotEqual) {
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable + 1);

    ASSERT_FALSE(ted1 == ted2);
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | lhs and rhs are inequal
///
/// @endverbatim

TEST(ErrorDomain_UT, InequalityOperator_LhsAndRhsAreNotEqual) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    // act
    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable + 1);

    // assert
    ASSERT_TRUE(ted1 != ted2);
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the constructor and Id method of ErrorDomain
///
/// @endverbatim

TEST(ErrorDomain_UT, Constructor_WithId) {
    // arrange
    TestErrorDomain ted(RandomErrorDomainId());

    // act
    ErrorDomain::IdType id = ted.Id();

    // assert
    ASSERT_TRUE(id != 0); // Verify that the ID is not zero
}

/// @addtogroup ErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | lhs and rhs are equal
///
/// @endverbatim

TEST(ErrorDomain_UT, InequalityOperator_LhsAndRhsAreEqual) {
    // arrange
    ErrorDomain::IdType random_variable = RandomErrorDomainId();

    // act
    TestErrorDomain ted1(random_variable);
    TestErrorDomain ted2(random_variable);

    // assert
    ASSERT_FALSE(ted1 != ted2);
}
