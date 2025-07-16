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

/// @brief Unit/Component/Binary Tests of class CoreErrorDomain
///
/// @page CoreErrorDomainUnitComponentBinaryTests CoreErrorDomain class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CoreErrorDomainTest
///     :id: TS_UT_TS_CT_TS_BT_COREERRORDOMAIN
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_COREERRORDOMAIN
///     :tests: SWS_CORE_05231, SWS_CORE_05232, SWS_CORE_00014, SWS_CORE_05242, SWS_CORE_10951, SWS_CORE_05243, SWS_CORE_05244,
///             SWS_CORE_10953, SWS_CORE_05280, SWS_CORE_05290, SWS_CORE_00010, SWS_CORE_00151, SWS_CORE_00011, SWS_CORE_10400,
///             SWS_CORE_05200, SWS_CORE_05211, SWS_CORE_05212, SWS_CORE_05221, SWS_CORE_05241, SWS_CORE_00137, SWS_CORE_00138,
///             SWS_CORE_10932, SWS_CORE_10933, SWS_CORE_10934, SWS_CORE_10910, SWS_CORE_10990, SWS_CORE_10991, SWS_CORE_10999,
///             SWS_CORE_00153, SWS_CORE_00154, SB_CORETYPES, SC_ARA_CORE_ERROR_HANDLING, PUB_CORE_CORERRORDOMAIN_INTERFACE
///     :tags: test_req_based, test_interface, test_fault_inj, no_test_equi_class, no_test_boundary
///
///      **Test Goal:**
///
///          - Verify the behaviour of the CoreErrorDomain class implementation. All members and methods of the class are tested.
///
///          - Boundary value and equivalence class tests are not performed since this is a lightweight utility class.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: CoreErrorDomainUnitComponentBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}

namespace core_coreerrordomain_ut {

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify static properties and types of the ``CoreErrorDomain`` class.
///
/// *Types under Test:*
///
/// :cpp:type:`ara::core::CoreErrorDomain::Errc`
///
/// :cpp:type:`ara::core::CoreErrorDomain::Exception`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, TypeProperties_Static_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements test, for :need:`SWS_CORE_05221`, :need:`SWS_CORE_05231`, :need:`SWS_CORE_10932`, :need:`SWS_CORE_10933`, :need:`SWS_CORE_10934`, :need:`SWS_CORE_10910` and :need:`SWS_CORE_05232`.
///
/// ========= ================================================== ================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ================================
///    1      Check if Error type (Errc) of CoreErrorDomain      The condition is TRUE.
///           class is enum by using value type traits and
///           is_enum().
///    2      Check if Error type (Errc) of CoreErrorDomain      The condition is TRUE.
///           class has the same type with CoreErrc object
///           by using value type traits and is_same().
///    3      Check if Exception of CoreErrorDomain              The condition is TRUE.
///           class has the same type with CoreException
///           object by using value type traits
///           and is_same().
///    4      Check if Exception of CoreErrorDomain              The condition is TRUE.
///           is a class by using value type traits and
///           is_class().
///    5      Check if Exception of CoreErrorDomain              The condition is TRUE.
///           has ara::core::Exception as base class
///           by using value type traits and is_base_of().
///    6      Check if CoreErrorDomain is a final class          The condition is TRUE.
///           by using value type traits and
///           is_final().
/// ========= ================================================== ================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, TypeProperties_Static_Success) {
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

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**  Verify the behavior of the CoreErrorDomain class ``Name()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::CoreErrorDomain::Name`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, Name_DefaultConstructed_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_10951`, :need:`SWS_CORE_05242` and :need:`SWS_CORE_00014`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Create an instance "core" of the CoreErrorDomain   CoreErrorDomain is constructed with default
///           class                                              Error Code ID.
///    2      Check the Name of "core" by calling Name() API.    Name of the CoreErrorDomain is equal to "Core".
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, Name_DefaultConstructed_Success) {
    constexpr ara::core::CoreErrorDomain core;

    EXPECT_STREQ(core.Name(), "Core");
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the CoreErrorDomain class ``Message()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::CoreErrorDomain::Message`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, MessageAPI_ValidAndInvalidErrorCodes_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface and Fault injection test, for :need:`SWS_CORE_00153` and :need:`SWS_CORE_05243`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define an Error type.                              Error type (CoreErrc enum) is defined and it is
///                                                              equal to kInvalidArgument.
///    2      Convert Error type to CodeType.                    kInvalidArgument CoreErrc enum (Error type)
///                                                              is converted to std::int32_t (CodeType).
///    3      Check that Message() returns a string value        Message() should return const char pointer
///           that corresponds to the specific Error type enum.  that points to "Invalid argument".
///    4      Define an Error type.                              Error type (CoreErrc enum) is defined and it is
///                                                              equal to kInvalidMetaModelShortname.
///    5      Convert Error type to CodeType.                    kInvalidMetaModelShortname CoreErrc enum (Error
///                                                              type) is converted to std::int32_t (CodeType)
///    6      Check that Message() returns the string value      Message() should return const char pointer
///           that corresponds to the specific Error type enum.  that points to "Invalid meta model shortname".
///    7      Define an Error type.                              Error type (CoreErrc enum) is equal
///                                                              to kInvalidMetaModelPath.
///    8      Convert Error type to CodeType.                    kInvalidMetaModelPath CoreErrc enum (Error
///                                                              type) is converted to std::int32_t (CodeType)
///    9      Check that Message() returns a string value        Message() should return const char pointer
///           that corresponds to the specific Error type enum.  that points to "Invalid meta model path".
///    10     Assign hex value to std::int23_t (CodeType)
///           variable. This value does not correspond
///           to an Error type (CoreErrc enum).
///    11     Check that Message() returns a string value.       Message() should return const char pointer
///                                                              that points to a "Unknown error".
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, MessageAPI_ValidAndInvalidErrorCodes_Success) {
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
    EXPECT_STREQ(core.Message(invalidNum), "Unknown error");
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the CoreErrorDomain class ``ThrowAsException()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::CoreErrorDomain::ThrowAsException`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, ThrowAsException_CoreErrorCode_ThrowsCoreException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_10953`,:need:`SWS_CORE_00154` and :need:`SWS_CORE_05244`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Define ErrorCode with error type (CoreErrc enum)   The ErrorCode is successfully created
///           equal to kInvalidArgument enum value.
///    2      Call ThrowAsException() for the defined            A CoreException is thrown
///           ErrorCode.
///    3      Check that the explanation of the                  what() API must return "Invalid argument"
///           exception (found by what()) returns
///           the correct value.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, ThrowAsException_CoreErrorCode_ThrowsCoreException) {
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

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``GetCoreErrorDomain()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::GetCoreErrorDomain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, GetCoreErrorDomain_ReturnsCoreErrorDomain)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_05280`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1       Define "core" ErrorDomain variable by calling     ErrorDomain is constructed by using
///            GetCoreErrorDomain() function.                    CoreErrorDomain class. CoreErrorDomain object
///                                                              has default Error ID.
///    2       Check that "core" Name is equal to "Core".        Names are equal.
///            The name is returned by Name() function
///            of CoreErrorDomain class.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, GetCoreErrorDomain_ReturnsCoreErrorDomain) {
    constexpr ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();

    EXPECT_STREQ(core.Name(), "Core");
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the CoreErrorDomain class ``MakeErrorCode()`` overload.
///
/// *Methods under Test:*
///
/// :cpp:func:`ErrorCode ara::core::MakeErrorCode(CoreErrc, ErrorDomain::SupportDataType)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, MakeErrorCode_CoreErrorCode_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_05290`, :need:`SWS_CORE_10990`, :need:`SWS_CORE_10991` and :need:`SWS_CORE_10999`.
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///    1      Define "core" ErrorDomain variable by calling      ErrorDomain is constructed by using
///           GetCoreErrorDomain() function.                     CoreErrorDomain class. CoreErrorDomain object
///                                                              has default Error ID and CoreErrorDomain class
///                                                              derives from ErrorDomain class.
///    2      Define "ec" ErrorCode variable by calling          ErrorCode is constructed with default Error
///           MakeErrorCode() function.                          ID (of CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to kInvalidArgument and Vendor data
///                                                              (SupportDataType) equal to 0.
///    3      Check that Error code ID of "ec" ErrorCode         They must be equal upon comparison.
///           is equal to Error code ID of "core"
///           ErrorDomain by calling Domain() function.
///    4      Check that Vendor Data of "ec" ErrorCode           Vendor Data (SupportDataType) is equal to 0.
///           is equal to 0 by calling SupportData() API.
///    5      Check that Error Type of "ec" ErrorCode            Error Type (CoreErrc enum) is equal
///           is equal to kInvalidArgument by calling            to kInvalidArgument.
///           Value() function.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, MakeErrorCode_CoreErrorCode_Success) {
    ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();

    constexpr ara::core::ErrorCode ec = MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0);

    EXPECT_THAT(ec.Domain(), Ref(core));
    EXPECT_THAT(ec.SupportData(), Eq(0));
    EXPECT_THAT(ec.Value(), Eq(static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidArgument)));
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the type and value of the CoreErrorDomain identifier ``kId``.
///
/// *Members under Test:*
///
/// :cpp:func:`ara::core::ErrorDomain::Id`
///
/// :cpp:member:`ara::core::CoreErrorDomain::kId`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, CoreErrorDomain_IdentifierTypeValue_CheckSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00010`, :need:`SWS_CORE_00151`, :need:`SWS_CORE_05221` and :need:`SWS_CORE_00014`
///
/// ========= ================================================== =======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =======================================================
///    1      Define "core" ErrorDomain variable by calling      ErrorDomain is constructed by using
///           GetCoreErrorDomain() function.                     CoreErrorDomain class. CoreErrorDomain object
///                                                              has ``0x8000000000000014`` Error ID and
///                                                              CoreErrorDomain class derives from ErrorDomain class
///    2      Check that Error Code ID of "core"                 Returns TRUE.
///           and uint64_t have the same size.
///           Error Code ID size is found by sizeof(Id()) API.
///    3      Check the value of Error Code ID of "core"         Return the correct value. Error code ID
///           by calling Id() function.                          must be equal to ``0x8000000000000014``.
///    4      Check that Error Code ID of "core"                 Error code ID of "core" CoreErrorDomain is not
///           is not equal to Error Code ID of                   equal to Error code ID of FutureErrorDomain.
///           FutureErrorDomain.                                 FutureErrorDomain represents Error code ID
///                                                              of Future and Promise classes and
///                                                              CoreErrorDomain represents Error code ID of
///                                                              CORE Functional Cluster. Both of them derive
///                                                              from ErrorDomain class.
/// ========= ================================================== =======================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, CoreErrorDomain_IdentifierTypeValue_CheckSuccess) {
    ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();
    EXPECT_TRUE(sizeof(uint64_t) == sizeof(core.Id()));

    EXPECT_EQ(0x8000000000000014, core.Id());
    EXPECT_TRUE(core.Id() != ara::core::GetFutureErrorDomain().Id());
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that CoreErrorDomain identifier's 63rd bit is set to 1 and 62nd bit is set to 0.
///
/// *Members under Test:*
///
/// :cpp:member:`ara::core::CoreErrorDomain::kId`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, CoreErrorDomain_AUTOSARRangeCheck_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00011`.
///
/// ========= ================================================== ====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================================
///    1      Create a "core" ErrorDomain instance by calling    ErrorDomain is constructed by using
///           GetCoreErrorDomain() function.                     CoreErrorDomain class. CoreErrorDomain object
///                                                              has default Error ID and CoreErrorDomain derives
///                                                              from ErrorDomain class.
///    2      Store the Error Code ID of "core" returned by
///           Id() function in a bitset and check the values     63rd bit is equal to 1 and 62nd bit is equal to 0.
///           of 62nd and 63rd bits.
/// ========= ================================================== ====================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, CoreErrorDomain_AUTOSARRangeCheck_Success) {
    ara::core::ErrorDomain const& core = ara::core::GetCoreErrorDomain();
    auto num = core.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    EXPECT_TRUE(bitIsSet(64));   // checks if bit #63 is set
    EXPECT_FALSE(bitIsSet(63));  // checks if bit #62 is unset
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the CoreErrorDomain class is a literal type.
///
/// *Class under Test:*
///
/// :cpp:class:`ara::core::CoreErrorDomain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, CoreErrorDomain_IsLiteralType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_10400`.
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///    1      Check if the CoreErrorDomain class is a literal    Check returns TRUE, test-expectation holds.
///           type by using the std::is_literal_type type-trait.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, CoreErrorDomain_IsLiteralType_Success) {
    EXPECT_TRUE((std::is_literal_type<ara::core::CoreErrorDomain>::value));
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the CoreErrorCode enum class values associated with CoreErrorDomain.
///
/// *Enum Class under Test:*
///
/// :cpp:enum:`ara::core::CoreErrc`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, CoreErrorCodes_CastToCodeType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_05200`.
///
/// ========= ================================================== ====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================================
///    1      Check if CoreErrc variable is an enum type by      Error code type (CoreErrc) is enum.
///           using value type traits.
///    2      Convert CoreErrc enum to                           Convert kInvalidArgument (CoreErrc enum) to
///           CodeType.                                          std::int32_t (CodeType).
///    3      Check the CodeType value.                          std::int32_t (CodeType) is equal to 22
///    4      Convert CoreErrc enum to                           Convert kInvalidMetaModelShortname (CoreErrc enum)
///           CodeType.                                          to std::int32_t (CodeType).
///    5      Check the CodeType value.                          std::int32_t (CodeType) is equal to 137
///    6      Convert CoreErrc enum to                           Convert kInvalidMetaModelPath (CoreErrc enum) to
///           CodeType.                                          std::int32_t (CodeType).
///    7      Check the CodeType value.                          std::int32_t (CodeType) is equal to 138
/// ========= ================================================== ====================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, CoreErrorCodes_CastToCodeType_Success) {
    EXPECT_TRUE((std::is_enum<ara::core::CoreErrc>::value));
    EXPECT_EQ(22, static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidArgument));
    EXPECT_EQ(137, static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelShortname));
    EXPECT_EQ(138, static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelPath));
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify construction of a CoreException instance from an ErrorCode.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::CoreException::CoreException(ErrorCode err)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, ConstructCoreException_FromErrorCode_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_05211` and :need:`SWS_CORE_05212`.
///
/// ========= ================================================== ====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================================
///    1      Define "ec" ErrorCode variable by calling          ErrorCode is constructed with default Error ID
///           MakeErrorCode() function.                          (of CoreErrorDomain), Error Type (CoreErrc enum)
///                                                              equal to kInvalidArgument and Vendor data = 0.
///    2      Create CoreException object taking "ec"
///           ErrorCode as input.
///    3      Check if Exception class is the base class         Returns TRUE.
///           of CoreException class.
/// ========= ================================================== ====================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, ConstructCoreException_FromErrorCode_Success) {
    constexpr ara::core::ErrorCode ec = MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0);
    ara::core::CoreException core_exception(ec);

    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidArgument),  //
              core_exception.Error().Value());

    EXPECT_TRUE((std::is_base_of<ara::core::Exception, ara::core::CoreException>::value));
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the default constructor of CoreErrorDomain.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::CoreErrorDomain::CoreErrorDomain()`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, DefaultConstruct_CoreErrorDomain_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_05241`.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///    1      Define "core_error_domain" CoreErrorDomain         CoreErrorDomain is constructed with default
///           variable.                                          Error ID. CoreErrorDomain derives from ErrorDomain
///    2      Create CoreErrorDomain variable by calling         GetCoreErrorDomain() function defines
///           GetCoreErrorDomain() function.                     CoreErrorDomain with default Error ID.
///    3      Check if "core_error_domain" is equal to           Return TRUE, because CoreErrorDomain creates
///           the object that is returned by                     always Error Domain object with
///           GetCoreErrorDomain().                              default Error ID.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, DefaultConstruct_CoreErrorDomain_Success) {
    constexpr ara::core::CoreErrorDomain core_error_domain;
    EXPECT_EQ(ara::core::GetCoreErrorDomain().Id(), core_error_domain.Id());

    EXPECT_TRUE((std::is_base_of<ara::core::ErrorDomain, ara::core::CoreErrorDomain>::value));
}

/// @page CoreErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of the comparison operators of the CoreErrorDomain class.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator==(ErrorDomain const &) const`
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator!=(ErrorDomain const &) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_coreerrordomain_ut::TEST(CoreErrorDomainTest, ComparisonOperators_CoreErrorDomain_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00137` and :need:`SWS_CORE_00138`.
///
/// ========= ================================================== =======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =======================================================
///    1      Define "core1" CoreErrorDomain                     CoreErrorDomain is constructed with
///           variable.                                          ``0x8000000000000014`` Error ID. CoreErrorDomain
///                                                              derives from ErrorDomain.
///    2      Define "core2" CoreErrorDomain                     CoreErrorDomain is constructed with
///           variable.                                          ``0x8000000000000014`` Error ID. CoreErrorDomain
///                                                              derives from ErrorDomain.
///    3      Define "future" FutureErrorDomain                  FutureErrorDomain is constructed with
///           variable.                                          ``0x8000000000000013`` Error ID. CoreErrorDomain
///                                                              derives from ErrorDomain.
///    4      Check if "core1" is equal to                       Returns TRUE, because CoreErrorDomain creates
///           the "core2" object.                                always ErrorDomain object with
///                                                              ``0x8000000000000014`` Error ID. Equal operator
///                                                              compares the Error ID of two ErrorDomain
///                                                              objects. CoreErrorDomain is derived by ErrorDomain
///                                                              (see Step 1 & 2).
///    5      Check if "core1" is equal to                       Returns FALSE, because CoreErrorDomain creates
///           the "future" object.                               always ErrorDomain object with ``0x8000000000000014``
///                                                              Error ID and FutureErrorDomain always creates
///                                                              ErrorDomain object with ``0x8000000000000013`` Error
///                                                              ID. Equal operator compares the Error ID of two
///                                                              ErrorDomain objects. Core & FutureErrorDomains are
///                                                              both derived from ErrorDomain (see Step 1 & 3).
///    6      Check if "core1" is NOT equal to                   Returns TRUE, because CoreErrorDomain creates
///           the "future" object.                               always ErrorDomain object with
///                                                              ``0x8000000000000014`` Error ID and FutureErrorDomain
///                                                              creates always ErrorDomain object with
///                                                              ``0x8000000000000013`` Error ID. NOT equal operator
///                                                              compares the Error ID of two ErrorDomain objects.
///                                                              CoreErrorDomain and FutureErrorDomain are derived
///                                                              by ErrorDomain (see Step 1 & 3).
///    7      Check if "core1" is NOT equal to                   Returns FALSE, because CoreErrorDomain creates
///           the "core2" object.                                always ErrorDomain object with
///                                                              ``0x8000000000000014`` Error ID. NOT equal operator
///                                                              compares the Error ID of two ErrorDomain
///                                                              objects. CoreErrorDomain is derived by ErrorDomain
///                                                              (see Step 1 & 2).
/// ========= ================================================== =======================================================
///
/// @endverbatim
/// @}
TEST(CoreErrorDomainTest, ComparisonOperators_CoreErrorDomain_Success) {
    constexpr ara::core::CoreErrorDomain core1;
    constexpr ara::core::CoreErrorDomain core2;
    constexpr ara::core::FutureErrorDomain future;

    EXPECT_TRUE(core1 == core2);
    EXPECT_FALSE(core1 == future);

    EXPECT_TRUE(core1 != future);
    EXPECT_FALSE(core1 != core2);
}

}  // namespace core_coreerrordomain_ut
