/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <type_traits>

#include "ara/core/abort.h"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/string_view.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/core_error_domain.h"

using ::testing::Eq;
using ::testing::NotNull;
using ::testing::Ref;

/// @brief Unit Test of class CoreErrorDomain
///
/// @defgroup CoreErrorDomain_Unit_Test CoreErrorDomain Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CoreErrorDomainTest
///     :id: TS_UNIT_COREERRORDOMAIN
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_COREERRORDOMAIN
///     :tests: SWS_CORE_05231, SWS_CORE_05232, SWS_CORE_00014, SWS_CORE_00441, SWS_CORE_05242, SWS_CORE_10951, SWS_CORE_05243, SWS_CORE_05244, SWS_CORE_10953,
///             SWS_CORE_05280, SWS_CORE_05290, SWS_CORE_00010, SWS_CORE_00151, SWS_CORE_00011, SWS_CORE_10400, SWS_CORE_05200, SWS_CORE_05211, SWS_CORE_05212,
///             SWS_CORE_05221, SWS_CORE_05241, SWS_CORE_00137, SWS_CORE_00138, SWS_CORE_10932, SWS_CORE_10933, SWS_CORE_10934, SWS_CORE_10910, SWS_CORE_10950,
///             SWS_CORE_00016, SC_ARA_CORE_CoreErrorDomain, SC_ARA_CORE_CoreException
///
///     **Test Scope**
///
///     | Verify the behaviour of CoreErrorDomain. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: CoreErrorDomain_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the static type-traits/properties of the CoreErrorDomain class.
///
/// @endverbatim

TEST(CoreErrorDomainTest, StaticTypeProperties) {
    static_assert(std::is_enum<ara::core::CoreErrorDomain::Errc>::value, "Nested type Errc is not an enum");

    static_assert(std::is_same<ara::core::CoreErrorDomain::Errc, ara::core::CoreErrc>::value,
                  "Nested type Errc is not the expected enum");

    static_assert(std::is_same<ara::core::CoreErrorDomain::Exception, ara::core::CoreException>::value,
                  "ara::core::CoreErrorDomain::Exception should be type alias of ara::core::CoreException");
    static_assert(std::is_class<ara::core::CoreErrorDomain::Exception>::value,
                  "Nested type Exception is not a class type");

    static_assert(std::is_base_of<ara::core::Exception, ara::core::CoreErrorDomain::Exception>::value,
                  "Nested type Exception is not derived from ara::core::Exception");

    static_assert(std::is_final<ara::core::CoreErrorDomain>::value, "ErrorDomain subclass is not final");

    SUCCEED();
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of the CoreErrorDomain class Name() API.
///
/// @endverbatim

TEST(CoreErrorDomainTest, Name) {
    constexpr ara::core::CoreErrorDomain core;

    EXPECT_STREQ(core.Name(), "Core");
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of the CoreErrorDomain class Message() API.
///
/// @endverbatim

TEST(CoreErrorDomainTest, Message) {
    constexpr ara::core::CoreErrorDomain core;

    ara::core::CoreErrc err = ara::core::CoreErrc::kInvalidArgument;
    ara::core::ErrorDomain::CodeType num = static_cast<ara::core::ErrorDomain::CodeType>(err);
    EXPECT_STREQ(core.Message(num), "Invalid argument");

    err = ara::core::CoreErrc::kInvalidMetaModelShortname;
    num = static_cast<ara::core::ErrorDomain::CodeType>(err);
    EXPECT_STREQ(core.Message(num), "Invalid meta model shortname");

    err = ara::core::CoreErrc::kInvalidMetaModelPath;
    num = static_cast<ara::core::ErrorDomain::CodeType>(err);
    EXPECT_STREQ(core.Message(num), "Invalid meta model path");

    ara::core::ErrorDomain::CodeType invalidNum = 0x12345678;
    EXPECT_THAT(core.Message(invalidNum), NotNull());
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of the CoreErrorDomain class ThrowAsException() API.
///
/// @endverbatim

TEST(CoreErrorDomainTest, Throw) {
    constexpr ara::core::CoreErrorDomain core;
    ara::core::ErrorCode const error_code(ara::core::CoreErrc::kInvalidArgument);
    std::string core_exception_msg = "some random message";

    try {
        error_code.ThrowAsException();
    } catch (const ara::core::CoreException& ce) {
        core_exception_msg = ce.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(std::string("Invalid argument"), core_exception_msg);
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of the CoreErrorDomain class GetCoreErrorDomain() API.
///
/// @endverbatim

TEST(CoreErrorDomainTest, CoreErrorDomainAccessor) {
    constexpr ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();

    EXPECT_STREQ(core.Name(), "Core");
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of the CoreErrorDomain class MakeErrorCode overload.
///
/// @endverbatim

TEST(CoreErrorDomainTest, MakeErrorCodeOverload) {
    ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();

    constexpr ara::core::ErrorCode ec = MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0);

    EXPECT_THAT(ec.Domain(), Ref(core));
    EXPECT_THAT(ec.SupportData(), Eq(0));
    EXPECT_THAT(ec.Value(), Eq(static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidArgument)));
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that CoreErrorDomain identifier is of 64-bit unsigned integer size.
///
/// @endverbatim

TEST(CoreErrorDomainTest, ErrorDomainIdentifier) {
    ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();
    EXPECT_TRUE(sizeof(uint64_t) == sizeof(core.Id()));

    EXPECT_EQ(0x8000000000000014, core.Id());
    EXPECT_TRUE(core.Id() != ara::core::GetFutureErrorDomain().Id());
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that CoreErrorDomain identifier's 63rd bit is set to 1 and 62nd bit is set to 0.
///
/// @endverbatim

TEST(CoreErrorDomainTest, AUTOSAR_ErrorDomainRange) {
    ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();
    auto num = core.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    EXPECT_TRUE(bitIsSet(64));   // checks if bit #63 is set
    EXPECT_FALSE(bitIsSet(63));  // cheks if bit #62 is unset
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that CoreErrorDomain class is of literal type
///
/// @endverbatim

TEST(CoreErrorDomainTest, ErrorDomainTypeProperties) {
    EXPECT_TRUE((std::is_literal_type<ara::core::CoreErrorDomain>::value));
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the error values for all errors defined in core-types FC.
///
/// @endverbatim

TEST(CoreErrorDomainTest, CoreErrorCodes) {
    EXPECT_TRUE((std::is_enum<ara::core::CoreErrc>::value));
    EXPECT_EQ(22, static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidArgument));
    EXPECT_EQ(137, static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelShortname));
    EXPECT_EQ(138, static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelPath));
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the construction of CoreException instance.
///
/// @endverbatim

TEST(CoreErrorDomainTest, ConstructCoreException) {
    constexpr ara::core::ErrorCode ec = MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0);
    ara::core::CoreException core_exception(ec);

    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidArgument),  //
              core_exception.Error().Value());

    EXPECT_TRUE((std::is_base_of<ara::core::Exception, ara::core::CoreException>::value));
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the construction of CoreErrorDomain instance.
///
/// @endverbatim

TEST(CoreErrorDomainTest, ConstructCoreErrorDomain) {
    constexpr ara::core::CoreErrorDomain core_error_domain;
    EXPECT_EQ(ara::core::GetCoreErrorDomain().Id(), core_error_domain.Id());

    EXPECT_TRUE((std::is_base_of<ara::core::ErrorDomain, ara::core::CoreErrorDomain>::value));
}

/// @addtogroup CoreErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of the comparison operator in CoreErrorDomain class.
///
/// @endverbatim

TEST(CoreErrorDomainTest, IdentifierComparision) {
    constexpr ara::core::CoreErrorDomain core1;
    constexpr ara::core::CoreErrorDomain core2;
    constexpr ara::core::FutureErrorDomain future;

    EXPECT_TRUE(core1 == core2);
    EXPECT_FALSE(core1 == future);

    EXPECT_TRUE(core1 != future);
    EXPECT_FALSE(core1 != core2);
}
