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
#include <sstream>
#include <cstdint>
#include <exception>
#include <ostream>
#include <type_traits>
#include <utility>

#include "ara/core/string_view.h"
#include "ara/core/error_domain.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/exception.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"


using namespace ara::core;

/// @brief Unit/Component/Binary Tests of class ErrorCode
///
/// @page ErrorCodeUnitComponentBinaryTests ErrorCode class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ErrorCodeTest
///     :id: TS_UT_TS_CT_TS_BT_ERRORCODE
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_ERRORCODE
///     :tests: SWS_CORE_00513, SWS_CORE_10302, SWS_CORE_00514, SWS_CORE_00516, SWS_CORE_00515, SWS_CORE_00518, SWS_CORE_00519,
///             SWS_CORE_00571, SWS_CORE_10301, SWS_CORE_00572, SWS_CORE_00512, SWS_CORE_10300, SWS_CORE_00501, SWS_CORE_05243,
///             SWS_AUTOSAR_CORETYPES_EXT_222463, SC_ARA_CORE_ERROR_HANDLING, SB_CORETYPES, PUB_CORE_ERRORCODE_INTERFACE
///     :tags: test_req_based, test_interface, test_fault_inj, no_test_equi_class, no_test_boundary
///
///      **Test Goal:**
///
///          - Verify the behaviour of the ErrorCode type implementation. All members and methods of the class are tested.
///
///          - Boundary value and equivalence class tests are not performed since this is a simple base class from which implemented classes are derived.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: ErrorCodeUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

class ErrorCodeTest : public ::testing::Test {
   public:
    ErrorCode ErrorCode_object1{10, ara::core::GetCoreErrorDomain()};
    ErrorCode ErrorCode_object2{20, ara::core::GetCoreErrorDomain(), 21};
    ErrorCode ErrorCode_object3{20, ara::core::GetCoreErrorDomain(), 31};
    ErrorCode ErrorCode_object4{ara::core::CoreErrc::kInvalidArgument};
};

namespace core_errorcode_ut {

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorCode constructor taking a CodeType with default arguments.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::ErrorCode::ErrorCode(CodeType, ErrorDomain const &, SupportDataType)`
///
/// :cpp:func:`ara::core::ErrorCode::Value`
///
/// :cpp:func:`ara::core::ErrorCode::SupportData`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, ErrorCode_CtorPassNullArgs_DefaultSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_00501`, :need:`SWS_CORE_00513`, :need:`SWS_CORE_00514` and :need:`SWS_CORE_00516`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Create an ErrorCode instance passing 0 and the     ErrorCode is constructed with default Error
///           default constructed Core Error Domain              ID (of CoreErrorDomain), Error Type (CoreErrc enum)
///           as input.                                          equal to 0 and Vendor data (SupportDataType)
///                                                              equal to 0.
///
///    2      Check the Error Type of ErrorCode                  Error Type (CoreErrc enum) is equal
///           by calling Value() function.                       to 0.
///
///    3      Check the Vendor Data of ErrorCode                 Vendor Data (SupportDataType) is equal
///           by calling SupportData() function.                 to 0.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, ErrorCode_CtorPassNullArgs_DefaultSuccess) {
    auto ec = ara::core::ErrorCode(0, ara::core::GetCoreErrorDomain());

    EXPECT_EQ(ec.Value(), 0);
    EXPECT_EQ(ec.SupportData(), 0);
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ErrorCode constructor taking a CodeType when passing all arguments.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::ErrorCode::ErrorCode(CodeType, ErrorDomain const &, SupportDataType)`
///
/// :cpp:func:`ara::core::ErrorCode::Value`
///
/// :cpp:func:`ara::core::ErrorCode::SupportData`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, Ctor_InitMembers_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_00501`, :need:`SWS_CORE_00513`, :need:`SWS_CORE_00514` and :need:`SWS_CORE_00516`.
///
/// ========= ================================================== ====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================================
///    1      Create an ErrorCode instance passing 41, the       ErrorCode is constructed with default Error
///           default constructed Core Error Domain and 42       ID (of CoreErrorDomain), Error Type (CoreErrc enum)
///           as input.                                          equal to 41 and Vendor data (SupportDataType)
///                                                              equal to 42.
///
///    2      Check the Error Type of ErrorCode                  Error Type (CoreErrc enum) is equal
///           by calling Value() function.                       to 41.
///
///    3      Check the Vendor Data of ErrorCode                 Vendor Data (SupportDataType) is equal
///           by calling SupportData() function.                 to 42.
///
///    4      Check that ErrorDomain of ErrorCode                These are equal. (see Step 1 & 2)
///           is equal to CoreErrorDomain by calling
///           Domain() and  GetCoreErrorDomain().
/// ========= ================================================== ====================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, Ctor_InitMembers_Success) {
    auto ec = ara::core::ErrorCode(41, ara::core::GetCoreErrorDomain(), 42);

    EXPECT_EQ(ec.Value(), 41);
    EXPECT_EQ(ec.SupportData(), 42);
    EXPECT_EQ(ec.Domain(), ara::core::GetCoreErrorDomain());
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ErrorCode stream operator-overload correctly formats and concatenates an error-code value as a string.
///
/// *Methods under Test:*
///
/// ``std::ostream& operator<<(std::ostream&, ErrorCode const&)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, StreamOpOverload_ErrorCodeString_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222463`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define ErrorCode ec1 using the default Core        ErrorCode is constructed with default Error ID
///           ErrorDomain as input.                              (of CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to 0 and Vendor data (SupportDataType) equal
///                                                              to 0.
///
///    2      Define ErrorCode ec2 using the default Core        ErrorCode is constructed with default Error ID
///           ErrorDomain as input.                              (ErrorDomain), Error Type (CoreErrc enum) equal
///                                                              to 41 and Vendor data (SupportDataType) equal
///                                                              to 42.
///
///    3      Add the first ErrorCode to an error                Add the first ErrorCode to an std::ostream buffer.
///           stream buffer.
///
///    4      Create a string buffer and add it to               Data written to the errorstream are written to the
///           the error stream buffer.                           string buffer.
///
///    5      Send both errorcodes to the error stream by        The string buffer contains both errorcodes.
///           chaining operator calls
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, StreamOpOverload_ErrorCodeString_Success) {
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

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ErrorCode Value() API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorCode::Value`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, Value_Returns_AsExpected)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00514`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Check the Error Type of ErrorCode_object1          Error Type (CoreErrc enum) is equal
///           ErrorCode by calling Value() function.             to 10. ErrorCode_object1 is defined in
///                                                              ErrorCodeTest with default Error
///                                                              ID (CoreErrorDomain) and Error Type
///                                                              (CoreErrc enum) equal to 10.
///
///    2      Check the Error Type of ErrorCode_object2          Error Type (CoreErrc enum) is equal
///           ErrorCode by calling Value() function.             to 20. ErrorCode_object2 is defined in
///                                                              ErrorCodeTest with default Error
///                                                              ID (CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to 20 and Vendor data (SupportDataType)
///                                                              equal to 21.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, Value_Returns_AsExpected) {
    EXPECT_EQ(10, ErrorCode_object1.Value());
    EXPECT_EQ(20, ErrorCode_object2.Value());
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``SupportData()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorCode::SupportData`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, SupportDataAPI_GetSupportData_ReturnsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00516`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Check the Vendor data of ErrorCode_object1         Vendor data (SupportDataType) is equal
///           ErrorCode by calling SupportData().                to 0. ErrorCode_object1 is defined in
///                                                              ErrorCodeTest with default Error
///                                                              ID (CoreErrorDomain) and  Error Type
///                                                              (CoreErrc enum) equal to 10.
///
///    2      Check the Vendor data of ErrorCode_object2         Vendor data (SupportDataType) is equal
///           ErrorCode by calling SupportData().                to 21. ErrorCode_object2 is defined in
///                                                              ErrorCodeTest with default Error
///                                                              ID (CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to 20 and Vendor data (SupportDataType)
///                                                              equal to 21.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, SupportDataAPI_GetSupportData_ReturnsSuccess) {
    EXPECT_EQ(0, ErrorCode_object1.SupportData());
    EXPECT_EQ(21, ErrorCode_object2.SupportData());
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ErrorCode Domain() API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorCode::Domain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, DomainAPI_GetDomainName_ReturnsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_00515`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Check the Name of the ErrorDomain                  Name of the ErrorDomain is equal
///           for ErrorCode_object1 ErrorCode                    to "core". ErrorCode_object1 is defined in
///           by calling Domain().Name() function.               ErrorCodeTest with  default Error
///                                                              ID (CoreErrorDomain) and  Error Type
///                                                              (CoreErrc enum) equal to 10.
///
///    2      Check the Name of the ErrorDomain                  Name of the ErrorDomain is equal
///           for ErrorCode_object2 ErrorCode                    to "core". ErrorCode_object2 is defined in
///           by calling Domain().Name() function.               ErrorCodeTest with  default Error
///                                                              ID (CoreErrorDomain), Error Type
///                                                              (CoreErrc enum) equal to 20 and Vendor data
///                                                              (SupportDataType) equal to 21.
///
///    3      Check the Name of the ErrorDomain                  Name of the ErrorDomain is equal
///           for ErrorCode_object3 ErrorCode                    to "core". ErrorCode_object3 is defined in
///           by calling Domain().Name() function.               ErrorCodeTest with  default Error
///                                                              ID (CoreErrorDomain), Error Type
///                                                              (CoreErrc enum) equal to 20 and Vendor data
///                                                              (SupportDataType) equal to 31.
///
///    4      Check the Name of the ErrorDomain                  Name of the ErrorDomain is equal
///           for ErrorCode_object4 ErrorCode                    to "core". ErrorCode_object4 is defined in
///           by calling Domain().Name() function.               ErrorCodeTest with Error Type (CoreErrc enum)
///                                                              equal to ``kInvalidArgument``.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, DomainAPI_GetDomainName_ReturnsSuccess) {
    EXPECT_STREQ("Core", ErrorCode_object1.Domain().Name());
    EXPECT_STREQ("Core", ErrorCode_object2.Domain().Name());
    EXPECT_STREQ("Core", ErrorCode_object3.Domain().Name());
    EXPECT_STREQ("Core", ErrorCode_object4.Domain().Name());
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``Message()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorCode::Message`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, MessageAPI_GetMessageString_ReturnsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test, for :need:`SWS_CORE_00518`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Check the Error Message of the ErrorDomain         ErrorCode_object1 is defined in
///           for ErrorCode_object1 ErrorCode                    ErrorCodeTest with default Error
///           by calling Message() function.                     ID (ErrorDomain) and  Error Type (CoreErrc enum)
///                                                              equal to 10. 10 does not represent an error code
///                                                              and the error message is equal to "Unknown error".
///
///    2      Check the Error Message of the ErrorDomain         ErrorCode_object2 is defined in
///           for ErrorCode_object2 ErrorCode                    ErrorCodeTest with default Error
///           by calling Message() function.                     ID (ErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to 20 and Vendor data (SupportDataType)
///                                                              equal to 21. 20 does not represent an error code
///                                                              and the error message is equal to "Unknown error".
///
///    3      Check the Error Message of the ErrorDomain         ErrorCode_object4 is defined in
///           for ErrorCode_object4 ErrorCode                    ErrorCodeTest with Error Type (CoreErrc enum)
///           by calling Message() function.                     equal to kInvalidArgument. Error message is equal
///                                                              to "Invalid Argument".
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, MessageAPI_GetMessageString_ReturnsSuccess) {
    // not defined in enum class- SWS_CORE_05200
    EXPECT_EQ("Unknown error", ErrorCode_object1.Message());
    EXPECT_EQ("Unknown error", ErrorCode_object2.Message());

    // defined in enum class
    EXPECT_EQ("Invalid argument", ErrorCode_object4.Message());
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**  Verify the behavior of ``ThrowAsException()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::ErrorCode::ThrowAsException`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, ThrowAsExceptionAPI_ThrowsException_CaughtSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Fault injection based test, for :need:`SWS_CORE_00519`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Call ``ThrowAsException()`` for the defined        An ``ara::core::Exception`` is thrown. The error
///           ErrorCode_object1 ErrorCode.                       message of the exception is equal to the error
///                                                              message of the ErrorCode_object1.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, ThrowAsExceptionAPI_ThrowsException_CaughtSuccess) {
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

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of equality comparison operator of ErrorCode class.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::operator==(ErrorCode const&, ErrorCode const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, EqualityComparison_WithVariousOperands_Succeeds)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00571` and :need:`SWS_CORE_10301`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Compare ErrorCode_object2 with itself              ErrorCode_object2 is defined in
///           and store the result into result1 variable.        ErrorCodeTest with ``0x8000000000000014`` Error
///                                                              ID (CoreErrorDomain), Error Type
///                                                              (CoreErrc enum) equal to 20 and Vendor data
///                                                              (SupportDataType) equal to 21.
///
///    2      Compare ErrorCode_object1 with                     ErrorCode_object1 is defined in
///           ErrorCode_object2 and store the result into        ErrorCodeTest with ``0x8000000000000014`` Error
///           result2 variable.                                  ID (CoreErrorDomain) and Error Type
///                                                              (CoreErrc enum) equal to 10. ErrorCode_object2
///                                                              is defined as mentioned in Step 1.
///
///    3      Compare ErrorCode_object2 with                     ErrorCode_object3 is defined in
///           ErrorCode_object3 and store the result into        ErrorCodeTest with ``0x8000000000000014`` Error
///           result3 variable.                                  ID (CoreErrorDomain), Error Type
///                                                              (CoreErrc enum) equal to 20 and Vendor data
///                                                              (SupportDataType) equal to 31. ErrorCode_object2
///                                                              is defined as mentioned in Step 1.
///
///    4      Check the first result.                            Returns TRUE, because ErrorDomain Value of
///                                                              objects and the Error Type of objects are equal.
///                                                              Result is TRUE, if both ErrorDomain Value and
///                                                              Error Type are equal.
///
///    5      Check the second result.                           Returns FALSE, because ErrorDomain Value of
///                                                              objects are different and Error Type of objects
///                                                              are equal. (see Step 4)
///
///    6      Check the third result.                            Returns TRUE, because ErrorDomain Value of
///                                                              objects and Error Type of objects
///                                                              are equal. (see Step 4)
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, EqualityComparison_WithVariousOperands_Succeeds) {
    bool result1 = (ErrorCode_object2 == ErrorCode_object2);
    bool result2 = (ErrorCode_object1 == ErrorCode_object2);
    bool result3 = (ErrorCode_object2 == ErrorCode_object3);

    EXPECT_EQ(true, result1);
    EXPECT_EQ(false, result2);
    EXPECT_EQ(true, result3);
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of inequality comparison operator of ErrorCode class.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::operator!=(ErrorCode const&, ErrorCode const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, InequalityComparison_WithVariousOperands_Succeeds)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00572` and :need:`SWS_CORE_10301`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Compare ErrorCode_object2 with itself              ErrorCode_object2 is defined in
///           and store the result into result1 variable.        ErrorCodeTest with ``0x8000000000000014`` Error
///                                                              ID (CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to 20 and Vendor data (SupportDataType)
///                                                              equal to 21.
///
///    2      Compare ErrorCode_object1 with                     ErrorCode_object1 is defined in
///           ErrorCode_object2 and store the result             ErrorCodeTest with ``0x8000000000000014`` Error
///           into result2 variable.                             ID (CoreErrorDomain) and  Error Type
///                                                              (CoreErrc enum)  equal to 10. ErrorCode_object2
///                                                              is defined as mentioned in Step 1.
///
///    3      Compare ErrorCode_object2 with                     ErrorCode_object3 is defined in
///           ErrorCode_object3 and store the result             ErrorCodeTest with ``0x8000000000000014`` Error
///           into result3 variable.                             ID (CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to 20 and Vendor data (SupportDataType)
///                                                              equal to 31. ErrorCode_object2 is defined as
///                                                              mentioned in Step 1.
///
///    4       Check the first result.                           Returns FALSE, because ErrorDomain Value of
///                                                              objects and the Error Type of objects are equal.
///                                                              Result is FALSE, if either ErrorDomain Value or
///                                                              Error Type are different.
///
///    5       Check the second result.                          Returns TRUE, because ErrorDomain Value of
///                                                              objects are different and Error Type of objects
///                                                              are equal. (see Step 4)
///
///    6       Check the third result.                           Returns FALSE, because ErrorDomain Value of
///                                                              objects and Error Type of objects
///                                                              are equal. (see Step 4)
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, InequalityComparison_WithVariousOperands_Succeeds) {
    bool result1 = (ErrorCode_object2 != ErrorCode_object2);
    bool result2 = (ErrorCode_object1 != ErrorCode_object2);
    bool result3 = (ErrorCode_object2 != ErrorCode_object3);

    EXPECT_EQ(false, result1);
    EXPECT_EQ(true, result2);
    EXPECT_EQ(false, result3);
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify construction of an ErrorCode from an Enum value.
///
/// *Methods under Test:*
///
/// ``template<typename EnumT> void ara::core::ErrorCode(EnumT e, SupportDataType data = 0)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, Ctor_WithErrorCode_InitializesCorrectly)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00512`, :need:`SWS_CORE_00514`, :need:`SWS_CORE_00515` and :need:`SWS_CORE_00516`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Check the Error Type of ErrorCode_object4          Error Type (CoreErrc enum) is equal
///           ErrorCode by calling Value() function.             to kInvalidArgument. ErrorCode_object4 is
///                                                              constructed from the Enum value kInvalidArgument.
///
///    2      Check the ErrorDomain Name of ErrorCode_object4    ErrorDomain Name is equal to "Core".
///           by calling Domain().Name() function.
///
///    3      Check the Vendor Data of ErrorCode_object4         Vendor Data (SupportDataType) is equal to 0.
///           by calling SupportData() function.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, Ctor_WithErrorCode_InitializesCorrectly) {
    EXPECT_EQ(ErrorCode_object4.Value(), static_cast<int>(ara::core::CoreErrc::kInvalidArgument));
    EXPECT_STREQ(ErrorCode_object4.Domain().Name(), "Core");
    EXPECT_EQ(ErrorCode_object4.SupportData(), 0);
}

/// @page ErrorCodeUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ErrorCode class is a literal type.
///
/// *Class under Test:*
///
/// :cpp:class:`ara::core::ErrorCode`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_errorcode_ut::TEST_F(ErrorCodeTest, ErrorCode_IsLiteralType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_10300`.
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///    1      Check if the ErrorCode class is a literal type     Check returns TRUE, test-expectation holds.
///           by using the std::is_literal_type type-trait.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST_F(ErrorCodeTest, ErrorCode_IsLiteralType_Success) {
    EXPECT_TRUE((std::is_literal_type<ara::core::ErrorCode>::value));
}

}  // namespace core_errorcode_ut
