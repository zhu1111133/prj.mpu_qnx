//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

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

/// @brief Unit/Component/Binary Tests of class Exception
///
/// @page ExceptionUnitComponentBinaryTests Exception class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ExceptionTest
///     :id: TS_UT_TS_CT_TS_BT_EXCEPTION
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_EXCEPTION
///     :tests: SWS_CORE_00601, SWS_CORE_00611, SWS_CORE_00612, SWS_CORE_00613, SWS_CORE_00614, SC_ARA_CORE_ERROR_HANDLING,
///             SB_CORETYPES, PUB_CORE_EXCEPTION_INTERFACE
///     :tags: test_req_based, test_interface, no_test_fault_inj, no_test_equi_class, no_test_boundary
///
///      **Test Goal:**
///
///          - Verify the behaviour of the Exception class implementation. All members and methods of the class are tested.
///
///          - Boundary value, equivalence class and Fault injection tests are not performed since this is a simple wrapper class
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: ExceptionUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

class ExceptionTest : public ::testing::Test {
   public:
    ErrorCode ErrorCode_expobject{ara::core::CoreErrc::kInvalidMetaModelPath};  // SWS_CORE_05200
    Exception Exception_object{ErrorCode_expobject};
};

namespace core_exception_ut {

/// @page ExceptionUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the existence of the ``Exception`` class and its associated error-code value.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::Exception::Exception(ErrorCode)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_exception_ut::TEST_F(ExceptionTest, ErrorCode_CheckExistenceAndErrorCode_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_00601` and :need:`SWS_CORE_00611`.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///     1     Create an ErrorCode instance using an enum, and an Existence of the Exception class type is confirmed.
///           Exception object using the ErrorCode.
///
///     2     Compare the ErrorCode value against the underlying The comparison shows equality between both values.
///           error_code value of the Exception instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(ExceptionTest, ErrorCode_CheckExistenceAndErrorCode_Success) {
    uint32_t value1 = ErrorCode_expobject.Value();
    uint32_t value2 = Exception_object.Error().Value();

    ASSERT_EQ(value1, value2);
}

/// @page ExceptionUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``what()`` API returns an explanatory string when a ``CoreException`` is thrown.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Exception::what`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_exception_ut::TEST_F(ExceptionTest, WhatAPI_ReturnsMsgString_WithCoreException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_00612`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///   Setup   Create an ErrorCode instance using a CoreException
///           enum value, and throw its associated exception.
///
///    1      Catch the exception object and invoke the what()   The comparison shows equality between both the
///           API, to compare the returned value against the     Exception string and the ErrorCode message values.
///           associated error message of the ErrorCode.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ExceptionTest, WhatAPI_ReturnsMsgString_WithCoreException) {
    ErrorCode ec{CoreErrc::kInvalidMetaModelShortname};
    try {
        ec.ThrowAsException();
    } catch (ara::core::CoreException& core_ex) {
        EXPECT_STREQ(core_ex.what(), String(ec.Message()).c_str());
    } catch (...) {
        FAIL();
    }
}

/// @page ExceptionUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``what()`` API returns an explanatory string when a ``FutureException`` is thrown.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Exception::what`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_exception_ut::TEST_F(ExceptionTest, WhatAPI_ReturnsMsgString_WithFutureException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_00612`.
///
/// ========= ==================================================== ==================================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ==================================================
///   Setup   Create an ErrorCode instance using a FutureException
///           enum value, and throw its associated exception.
///
///    1      Catch the exception object and invoke the what()     The comparison shows equality between both the
///           API, to compare the returned value against the       Exception string and the ErrorCode message values.
///           associated error message of the ErrorCode.
/// ========= ==================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ExceptionTest, WhatAPI_ReturnsMsgString_WithFutureException) {
    ErrorCode ec{future_errc::future_already_retrieved};
    try {
        ec.ThrowAsException();
    } catch (ara::core::FutureException& future_ex) {
        EXPECT_STREQ(future_ex.what(), String(ec.Message()).c_str());
    } catch (...) {
        FAIL();
    }
}

/// @page ExceptionUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``Error()`` API returns the associated ErrorCode.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Exception::Error`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_exception_ut::TEST_F(ExceptionTest, ErrorAPI_ReturnsAssociatedErrorCode_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_00613`.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///     1     Create an Exception instance using an error-code   The comparison shows equality between both values.
///           enum value, and invoke the Error() API. Compare
///           the returned value against the enum value.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(ExceptionTest, ErrorAPI_ReturnsAssociatedErrorCode_Success) {
    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, Exception_object.Error());
}

/// @page ExceptionUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Exception class copy assignment operator is protected.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Exception& ara::core::Exception::operator=(Exception const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_exception_ut::TEST_F(ExceptionTest, ExceptionClass_VerifyCopyAssignableTrait_Disabled)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_00614`.
///
/// ========= ==================================================== ==========================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ==========================================
///     1     Check whether the Exception class is copy-assignable Exception is not copy-assignable
///           using a type-trait check.
/// ========= ==================================================== ==========================================
///
/// @endverbatim
/// @}
TEST_F(ExceptionTest, ExceptionClass_VerifyCopyAssignableTrait_Disabled) {
    EXPECT_FALSE(std::is_copy_assignable<Exception>::value);
}

} // core_exception_ut
