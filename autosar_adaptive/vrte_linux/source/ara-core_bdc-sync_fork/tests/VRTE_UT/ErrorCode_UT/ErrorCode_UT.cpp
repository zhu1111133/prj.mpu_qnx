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
#include <cstdint>
#include <exception>
#include <ostream>
#include <sstream>
#include <type_traits>
#include <utility>

#include "ara/core/error_domain.h"
#include "ara/core/string_view.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/core_error_domain.h"
#include "ara/core/exception.h"
#define constexpr
#include "ara/core/error_code.h"
#undef constexpr

using namespace ara::core;

/// @brief Unit Test of class ErrorCodeTest
///
/// @defgroup ErrorCode_Unit_Test ErrorCode Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ErrorCodeTest
///     :id: TS_UNIT_ERRORCODE
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_ERRORCODE
///     :tests: SWS_CORE_00513, SWS_CORE_10302, SWS_CORE_00514, SWS_CORE_00516, SWS_CORE_00515, SWS_CORE_00518,
///     SWS_CORE_00519, SWS_CORE_00571, SWS_CORE_10301,
///             SWS_CORE_00572, SWS_CORE_00512, SWS_CORE_10300, SWS_CORE_00501, SC_ARA_CORE_ErrorCode
///
///     **Test Scope**
///
///     | Verify the behaviour of ErrorCodeTest. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: ErrorCode_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class ErrorCodeTest : public ::testing::Test {
   public:
    ErrorCode ErrorCode_object1{10, ara::core::GetCoreErrorDomain()};
    ErrorCode ErrorCode_object2{20, ara::core::GetCoreErrorDomain(), 21};
    ErrorCode ErrorCode_object3{20, ara::core::GetCoreErrorDomain(), 31};
    ErrorCode ErrorCode_object4{ara::core::CoreErrc::kInvalidArgument};
};

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode class constructor with null args.
///
/// @endverbatim

TEST_F(ErrorCodeTest, ctor_v0v0) {
    auto ec = ara::core::ErrorCode(0, ara::core::GetCoreErrorDomain(), 0);

    EXPECT_EQ(ec.Value(), 0);
    EXPECT_EQ(ec.SupportData(), 0);
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode class constructor with default args.
///
/// @endverbatim

TEST_F(ErrorCodeTest, Ctor_InitMembers_Success) {
    auto ec = ara::core::ErrorCode(41, ara::core::GetCoreErrorDomain(), 42);

    EXPECT_EQ(ec.Value(), 41);
    EXPECT_EQ(ec.SupportData(), 42);
    EXPECT_EQ(ec.Domain(), ara::core::GetCoreErrorDomain());
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode insertion operator correctly formats and concatenates the error codes as
///      strings.
///
/// @endverbatim

TEST_F(ErrorCodeTest, InsertionOp_ResultString_AsExpected) {
    auto ec1 = ara::core::ErrorCode(0, ara::core::GetCoreErrorDomain(), 0);
    auto ec2 = ara::core::ErrorCode(41, ara::core::GetCoreErrorDomain(), 42);

    // test individual ostream usage
    std::ostream errcStream(nullptr);
    errcStream << ec1;

    // test chaining ostream references
    std::stringbuf errcStr;
    errcStream.rdbuf(&errcStr);
    errcStream << ec1 << ec2;

    std::string testStr = "Core:0:0Core:41:42";
    EXPECT_EQ(testStr, errcStr.str());
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode Value() API.
///
/// @endverbatim

TEST_F(ErrorCodeTest, Value_Returns_AsExpected) {
    EXPECT_EQ(10, ErrorCode_object1.Value());
    EXPECT_EQ(20, ErrorCode_object2.Value());
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode SupportData() API.
///
/// @endverbatim

TEST_F(ErrorCodeTest, SupportData_Returns_AsExpected) {
    EXPECT_EQ(0, ErrorCode_object1.SupportData());
    EXPECT_EQ(21, ErrorCode_object2.SupportData());
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the associated ErrorDoman with the ErrorCode class.
///
/// @endverbatim

TEST_F(ErrorCodeTest, DomainName_Returns_AsExpected) {
    EXPECT_STREQ("Core", ErrorCode_object1.Domain().Name());
    EXPECT_STREQ("Core", ErrorCode_object2.Domain().Name());
    EXPECT_STREQ("Core", ErrorCode_object3.Domain().Name());
    EXPECT_STREQ("Core", ErrorCode_object4.Domain().Name());
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode Message() API.
///
/// @endverbatim

TEST_F(ErrorCodeTest, Message_Returns_AsExpected) {
    // not defined in enum class- SWS_CORE_05200
    EXPECT_EQ("Unknown error", ErrorCode_object1.Message());
    EXPECT_EQ("Unknown error", ErrorCode_object2.Message());

    // defined in enum class
    EXPECT_EQ("Invalid argument", ErrorCode_object4.Message());
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of ErrorCode ThrowAsException() API.
///
/// @endverbatim

TEST_F(ErrorCodeTest, ThrowAsException_Throws_AsExpected) {
    // To determine the appropriate exception type for given ErrorCode
    EXPECT_THROW(
        {
            try {
                ErrorCode_object1.ThrowAsException();
            } catch (const ara::core::Exception& e) {
                // test exception contains appropriate ErrorCode
                EXPECT_EQ(ErrorCode_object1.Value(), e.Error().Value());
                throw;
            }
        },
        ara::core::Exception);
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of equality comaparison operator of ErrorCode class.
///
/// @endverbatim

TEST_F(ErrorCodeTest, EqualityComparison_WithVariousOperands_Succeeds) {
    bool result1 = (ErrorCode_object2 == ErrorCode_object2);
    bool result2 = (ErrorCode_object1 == ErrorCode_object2);
    bool result3 = (ErrorCode_object2 == ErrorCode_object3);

    EXPECT_EQ(true, result1);
    EXPECT_EQ(false, result2);
    EXPECT_EQ(true, result3);
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of inequality comaparison operator of ErrorCode class.
///
/// @endverbatim

TEST_F(ErrorCodeTest, InequalityComparison_WithVariousOperands_Succeeds) {
    bool result1 = (ErrorCode_object2 != ErrorCode_object2);
    bool result2 = (ErrorCode_object1 != ErrorCode_object2);
    bool result3 = (ErrorCode_object2 != ErrorCode_object3);

    EXPECT_EQ(false, result1);
    EXPECT_EQ(true, result2);
    EXPECT_EQ(false, result3);
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the associated parameters of ErrorCode class constructed with default parameters.
///
/// @endverbatim

TEST_F(ErrorCodeTest, Ctor_WithErrorCode_InitilialzesCorrectly) {
    EXPECT_EQ(ErrorCode_object4.Value(), static_cast<int>(ara::core::CoreErrc::kInvalidArgument));
    EXPECT_STREQ(ErrorCode_object4.Domain().Name(), "Core");
    EXPECT_EQ(ErrorCode_object4.SupportData(), 0);
}

/// @addtogroup ErrorCode_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that ErrorCode class is a literal type.
///
/// @endverbatim

TEST_F(ErrorCodeTest, ErrorCodeTypeProperties) {
    EXPECT_TRUE((std::is_literal_type<ara::core::ErrorCode>::value));
}
