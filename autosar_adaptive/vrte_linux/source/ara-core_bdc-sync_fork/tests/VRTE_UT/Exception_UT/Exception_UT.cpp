/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock-matchers.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/error_domain.h"
#include "ara/core/string.h"
EXCLUDE_COVERAGE_END

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/future_error_domain.h"

using namespace ara::core;

using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

/// @brief Unit Test of class Exception
///
/// @defgroup Exception_Unit_Test Exception Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ExceptionTest
///     :id: TS_UNIT_EXCEPTION
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_EXCEPTION
///     :tests: SWS_CORE_00601, SWS_CORE_00611, SWS_CORE_00612, SWS_CORE_00613, SWS_CORE_00614, SC_ARA_CORE_Exception
///
///     **Test Scope**
///
///     | Verify the behaviour of ExceptionTest. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Exception_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class ExceptionTest : public ::testing::Test {
   public:
    ErrorCode ErrorCode_expobject{ara::core::CoreErrc::kInvalidMetaModelPath};  // SWS_CORE_00512 , SWS_CORE_05200
    Exception Exception_object{ErrorCode_expobject};
};

/// @addtogroup Exception_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the errorcode associated with the Exception class.
///
/// @endverbatim

TEST_F(ExceptionTest, ErrorCode_test) {
    uint32_t value1 = ErrorCode_expobject.Value();
    uint32_t value2 = Exception_object.Error().Value();

    ASSERT_EQ(value1, value2);
}

/// @addtogroup Exception_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that what() API returns an explanatory string when CoreException is thrown.
///
/// @endverbatim

TEST_F(ExceptionTest, what_ReturnsString_WithCoreException) {
    ErrorCode ec{CoreErrc::kInvalidMetaModelShortname};
    try {
        ec.ThrowAsException();
    } catch (ara::core::CoreException& core_ex) {
        EXPECT_STREQ(core_ex.what(), String(ec.Message()).c_str());
    } catch (...) {
        FAIL();
    }
}

/// @addtogroup Exception_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that what() API returns an explanatory string when FutureException is thrown.
///
/// @endverbatim

TEST_F(ExceptionTest, what_ReturnsString_WithFutureException) {
    ErrorCode ec{future_errc::future_already_retrieved};
    try {
        ec.ThrowAsException();
    } catch (ara::core::FutureException& future_ex) {
        EXPECT_STREQ(future_ex.what(), String(ec.Message()).c_str());
    } catch (...) {
        FAIL();
    }
}

/// @addtogroup Exception_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the Error() API returns the associated ErrorCode.
///
/// @endverbatim

TEST_F(ExceptionTest, Error) {
    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, Exception_object.Error());
}

/// @addtogroup Exception_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Exception class copy assignment operator.
///
/// @endverbatim

TEST_F(ExceptionTest, CopyAssignment) {
    Exception exObj = Exception_object;
    EXPECT_EQ(exObj.Error(), Exception_object.Error());
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
