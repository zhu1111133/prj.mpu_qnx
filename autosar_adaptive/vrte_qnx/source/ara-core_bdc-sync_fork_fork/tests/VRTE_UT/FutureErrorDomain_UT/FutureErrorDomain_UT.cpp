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
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <typeinfo>

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/result.h"
EXCLUDE_COVERAGE_END

#include "ara/core/future_error_domain.h"

using namespace ::testing;
using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

/// @brief Unit/Component/Binary Tests of FutureErrorDomain class
///
/// @page FutureErrorDomainUnitComponentBinaryTests FutureErrorDomain class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AFutureErrorDomain
///     :id: TS_UT_TS_CT_TS_BT_FUTUREERRORDOMAIN
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_FUTUREERRORDOMAIN
///     :tests: SWS_CORE_00400, SWS_CORE_00152, SWS_CORE_00442, SWS_CORE_00153, SWS_CORE_00443, SWS_CORE_00154, SWS_CORE_00444,
///             SWS_CORE_00480, SWS_CORE_00490, SWS_CORE_00010, SWS_CORE_00011, SWS_CORE_10400, SWS_CORE_00431, SWS_CORE_00432,
///             SWS_CORE_00421, SWS_CORE_00441, SWS_CORE_00412, SWS_CORE_00411, SWS_CORE_00013, SWS_CORE_00137, SWS_CORE_00138,
///             SWS_CORE_00519, SWS_CORE_00412, SC_ARA_CORE_ERROR_HANDLING, SB_CORETYPES, PUB_CORE_FUTURERRORDOMAIN_INTERFACE
///     :tags: test_req_based, test_interface, test_fault_inj, no_test_equi_class, no_test_boundary
///
///      **Test Goal:**
///
///          - Verify the behaviour of the FutureErrorDomain class implementation. All members and methods of the class are tested.
///
///          - Boundary value and equivalence class tests are not performed since this is a lightweight utility class.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: FutureErrorDomainUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

class AFutureErrorDomain : public Test {
   public:
    FutureErrorDomain FutureErrorDomain_instance;
    static const char* future_name;
    static const char* broken_promise_message;
    static const char* no_state_message;
    static const char* future_already_retrieved_message;
    static const char* promise_already_satisfied_message;
    static const char* unknown_error_message;
};

const char* AFutureErrorDomain::future_name = "Future";
const char* AFutureErrorDomain::broken_promise_message = "broken promise";
const char* AFutureErrorDomain::no_state_message = "no state associated with this future";
const char* AFutureErrorDomain::future_already_retrieved_message = "future already retrieved";
const char* AFutureErrorDomain::promise_already_satisfied_message = "promise already satisfied";
const char* AFutureErrorDomain::unknown_error_message = "unknown future error";

namespace core_futureerrordomain_ut {

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the FutureErrorCode enum class values associated with FutureErrorDomain.
///
/// *Enum under Test:*
///
/// :cpp:enum:`ara::core::future_errc`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, FutureErrorCode_EnumValuesCheck_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00400`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   1       Assert that future_errc is an enum.         Returns TRUE
///   2       Call static_cast<int> for broken_promise    Enum is converted to integer and
///           enum and compare it with 101.               it is equal to 101.
///   3       Call static_cast<int> for                   Enum is converted to integer and
///           future_already_retrieved enum and           it is equal to 102.
///           compare it with 102.
///   4       Call static_cast<int> for                   Enum is converted to integer and
///           promise_already_satisfied enum              it is equal to 103.
///           and compare it with 103.
///   5       Call static_cast<int> for no_state enum     Enum is converted to integer and
///           and compare it with 104.                    it is equal to 104.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, FutureErrorCode_EnumValuesCheck_Success) {
    static_assert(std::is_enum<future_errc>::value, "future_errc is not an enum");
    ASSERT_EQ(static_cast<int>(future_errc::broken_promise), 101);
    ASSERT_EQ(static_cast<int>(future_errc::future_already_retrieved), 102);
    ASSERT_EQ(static_cast<int>(future_errc::promise_already_satisfied), 103);
    ASSERT_EQ(static_cast<int>(future_errc::no_state), 104);
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that Name() API retrieves the associated shortname of FutureErrorDomain.
///
/// *Method under Test:*
///
/// :cpp:func:`ara::core::FutureErrorDomain::Name`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, FutureErrorDomain_NameStringCheck_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test, for :need:`SWS_CORE_00152`, :need:`SWS_CORE_00442` and :need:`SWS_CORE_00013`
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///      1    Retrieve FutureErrorDomain Name string via  Comparison check returns TRUE.
///           Name() API and compare it with "Future".
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, FutureErrorDomain_NameStringCheck_Success) {
    ASSERT_STREQ(future_name, FutureErrorDomain_instance.Name());
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``Message()`` API for ``future_errc`` values.
///
/// *Enum under Test:*
///
/// :cpp:enum:`ara::core::future_errc`
///
/// :cpp:func:`ara::core::FutureErrorDomain::Message`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, Message_FutureErrcValuesCheck_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault injection & Interface based test, for :need:`SWS_CORE_00153`, :need:`SWS_CORE_00400` and :need:`SWS_CORE_00443`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   1       Call Message() with broken_promise enum     Enum is converted to integer.
///           as input and compare its result with        Message() takes the integer as input
///           broken_promise_message.                     and returns broken_promise_message.
///   2       Call Message() with                         Enum is converted to integer.
///           future_already_retrieved enum as input      Message() takes the integer as input
///           and compare its result with                 and returns
///           future_already_retrieved_message.           future_already_retrieved_message.
///   3       Call Message() with                         Enum is converted to integer.
///           future_already_satisfied enum as input      Message() takes the integer as input
///           and compare its result with                 and returns
///           future_already_satisfied_message.           future_already_satisfied_message.
///   4       Call Message() with                         Enum is converted to integer.
///           no_state enum as input                      Message() takes the integer as input
///           and compare its result with                 and returns no_state_message.
///           no_state_message.
///   5       Call Message() with random integer          Message() takes a random integer as
///           (does not represent enum) as input          input and returns
///           and compare it with                         unknown_error_message.
///           unknown_error_message.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, Message_FutureErrcValuesCheck_Success) {
    ASSERT_STREQ(broken_promise_message,
                 FutureErrorDomain_instance.Message(static_cast<int>(future_errc::broken_promise)));
    ASSERT_STREQ(future_already_retrieved_message,
                 FutureErrorDomain_instance.Message(static_cast<int>(future_errc::future_already_retrieved)));
    ASSERT_STREQ(promise_already_satisfied_message,
                 FutureErrorDomain_instance.Message(static_cast<int>(future_errc::promise_already_satisfied)));
    ASSERT_STREQ(no_state_message, FutureErrorDomain_instance.Message(static_cast<int>(future_errc::no_state)));
    ASSERT_STREQ(unknown_error_message,
                 FutureErrorDomain_instance.Message(10054));  // just random data to trigger unknown future error
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the relevant Future exception is thrown when ``ThrowAsException()`` API is invoked.
///
/// *Method under Test:*
///
/// :cpp:func:`ara::core::FutureErrorDomain::ThrowAsException`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, ThrowAsException_FutureError_ThrowsFutureException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Fault injection based test, for :need:`SWS_CORE_00154`, :need:`SWS_CORE_00444` and :need:`SWS_CORE_00519`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   1       Create an ErrorCode that takes
///           'future_already_retrieved' enum as input.
///   2       Throw an exception for Errorcode by         ThrowAsException() throws a
///           calling ThrowAsException() inside           FutureException exception.
///           a try-catch block.
///   3       Store the explanation of exception          The explanation of exception is
///           that is returned by fe.what().              stored when try-catch handles
///                                                       FutureException.
///   4       Call FAIL() for any exception except for    Generate fatal failure, which
///           FutureException.                            returns from the function.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, ThrowAsException_FutureError_ThrowsFutureException) {
    ErrorCode const error_code(ara::core::future_errc::future_already_retrieved);
    std::string fut_exception_msg = "some random message";

    try {
        error_code.ThrowAsException();
    } catch (const FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the behavior of the ``GetFutureErrorDomain()`` API
///
/// *Method under Test:*
///
/// :cpp:func:`ara::core::FutureErrorDomain::Name`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, Name_ReturnsFutureErrDomainStr_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00480`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   1       Retrieve FutureErrorDomain Name             GetFutureErrorDomain() function
///           by calling GetFutureErrorDomain().Name().   returns a FutureErrorDomain object
///           Check if this name is equal to "Future".    and the Name() function returns its
///                                                       name that is equal to "Future".
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, Name_ReturnsFutureErrDomainStr_Success) {
    ASSERT_STREQ(future_name, GetFutureErrorDomain().Name());
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``MakeErrorCode()`` overload for ``future_errc`` values.
///
/// *Method under Test:*
///
/// :cpp:func:`ErrorCode ara::core::MakeErrorCode(future_errc, ErrorDomain::SupportDataType)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, MakeErrorCode_FutureErrc_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Fault injection based test, for :need:`SWS_CORE_00490`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///    1      Define ErrorCode by calling                 Condition returns TRUE, because
///           MakeErrorCode() function. Check that it     MakeErrorCode() is defined with
///           does not throw exception.                   noexcept. ErrorCode is constructed
///                                                       with default Error ID
///                                                       (of FutureErrorDomain), Error Type
///                                                       (future_errc enum) equal to
///                                                       broken_promise and Vendor data
///                                                       (SupportDataType) equal to 245.
///    2      Define "m_err" ErrorCode by calling         ErrorCode is constructed with
///           MakeErrorCode() function. Check that it     default Error ID (of FutureErrorDomain),
///           does not throw exception.                   Error Type (future_errc enum)
///                                                       equal to broken_promise and Vendor
///                                                       data (SupportDataType) equal
///                                                       to 452.
///    3      Check that Error Type of "m_err" is         Returns TRUE, because broken_promise
///           equal to 101.                               corresponds to 101.
///    4      Check that Name of "m_err" is equal to      Returns TRUE.
///           Future.
///    5      Check that the Vendor ID of "m_err" is      Returns TRUE.
///           equal to 452.
///    6      Check that the Error Message of "m_err" is  Returns TRUE.
///           equal to broken promise.
///    7      Define "m_err2" ErrorCode by calling        ErrorCode is constructed with
///           MakeErrorCode() function. Check that it     default Error ID (of FutureErrorDomain)
///           does not throw exception.                   , Error Type (future_errc enum)
///                                                       equal to no_state and Vendor
///                                                       data (SupportDataType) equal
///                                                       to 854.
///    8      Check that Error Type of "m_err2" is        Returns TRUE, because no_state
///           equal to 104.                               corresponds to 104.
///    9      Check that the Error Message of "m_err2"    Returns TRUE.
///           is equal to no_state.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, MakeErrorCode_FutureErrc_Success) {
    const std::int32_t random_data_test = 452;
    EXPECT_NO_THROW(MakeErrorCode(future_errc::broken_promise, 245));  // random data for testing

    ErrorCode constexpr m_err =
        MakeErrorCode(future_errc::broken_promise, random_data_test);  // random data for testing
    ASSERT_EQ(m_err.Value(), 101);
    ASSERT_STREQ(m_err.Domain().Name(), future_name);
    ASSERT_EQ(m_err.SupportData(), random_data_test);
    ASSERT_EQ(m_err.Message(), broken_promise_message);

    ErrorCode constexpr m_err2 = MakeErrorCode(future_errc::no_state, 854);  // random data to test
    ASSERT_EQ(m_err2.Value(), 104);
    ASSERT_EQ(m_err2.Message(), no_state_message);
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the type and value of the FutureErrorDomain identifier ``kId``.
///
/// *Members under Test:*
///
/// :cpp:func:`ara::core::ErrorDomain::Id`
///
/// :cpp:member:`ara::core::FutureErrorDomain::kId`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, Id_ValueAndType_CheckSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00010`, :need:`SWS_CORE_00421` and :need:`SWS_CORE_00013`
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   1       Create "future" ErrorDomain object          ErrorDomain is constructed by
///           by calling GetFutureErrorDomain().          FutureErrorDomain class.
///                                                       FutureErrorDomain object has
///                                                       ``0x8000000000000013`` Error ID and
///                                                       FutureErrorDomain class derives
///                                                       from ErrorDomain class.
///   2       Check that the size of "future" identifier  Returns TRUE.
///           and the size of 64-bit integer are
///           the same.
///   3       Check that "future" identifier is equal     Returns TRUE.
///           to ``0x8000000000000013``.
///   4       Check that "future" identifier is equal     Returns TRUE.
///           to CoreErrorDomain identifier.
///           CoreErrorDomain is constructed by
///           GetCoreErrorDomain() function.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, Id_ValueAndType_CheckSuccess) {
    ara::core::ErrorDomain const& future = ara::core::GetFutureErrorDomain();
    EXPECT_TRUE(sizeof(uint64_t) == sizeof(future.Id()));

    EXPECT_EQ(0x8000000000000013, future.Id());
    EXPECT_TRUE(future.Id() != ara::core::GetCoreErrorDomain().Id());
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that FutureErrorDomain identifier's 63rd bit is set to 1 and 62nd bit is set to 0.
///
/// *Members under Test:*
///
///  :cpp:member:`ara::core::FutureErrorDomain::kId`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, Id_BitValues_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00011`.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
///    1      Create a "future" ErrorDomain instance by calling  ErrorDomain is constructed by using
///           GetFutureErrorDomain() function.                   FutureErrorDomain class. FutureErrorDomain object
///                                                              has default Error ID and FutureErrorDomain derives
///                                                              from ErrorDomain class.
///    2      Store the Error Code ID of "future" returned by
///           Id() function in a bitset and check the values     63rd bit is equal to 1 and 62nd bit is equal to 0.
///           of 62nd and 63rd bits.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, Id_BitValues_Success) {
    ara::core::ErrorDomain const& future = ara::core::GetFutureErrorDomain();
    auto num = future.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    EXPECT_TRUE(bitIsSet(64));   // checks if bit #63 is set
    EXPECT_FALSE(bitIsSet(63));  // checks if bit #62 is unset
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the FutureErrorDomain class is a literal type.
///
/// *Class under Test:*
///
/// :cpp:class:`ara::core::FutureErrorDomain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, FutureErrorDomain_IsLiteralType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_10400`.
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///    1      Check if the FutureErrorDomain class is a literal  Check returns TRUE, test-expectation holds.
///           type by using the std::is_literal_type type-trait.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, FutureErrorDomain_IsLiteralType_Success) {
    EXPECT_TRUE((std::is_literal_type<ara::core::FutureErrorDomain>::value));
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify static properties and types of the FutureErrorDomain class.
///
/// *Types under Test:*
///
/// :cpp:type:`ara::core::FutureErrorDomain::Errc`
///
/// :cpp:type:`ara::core::FutureErrorDomain::Exception`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, FutureErrorDomain_MemberTypeTraits_CheckSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00431` and :need:`SWS_CORE_00432`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///    1      Check if Error type (Errc) of               is_same() returns TRUE.
///           FutureErrorDomain class has the same
///           type with future_errc enum by using value
///           type traits and is_same().
///    2      Check if Exception of FutureErrorDomain     is_same() returns TRUE.
///           class has the same type with
///           FutureException object by using
///           value type traits and is_same().
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, FutureErrorDomain_MemberTypeTraits_CheckSuccess) {
    EXPECT_TRUE((std::is_same<ara::core::FutureErrorDomain::Errc, ara::core::future_errc>::value));

    EXPECT_TRUE((std::is_same<ara::core::FutureErrorDomain::Exception, ara::core::FutureException>::value));
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the default constructor of the FutureErrorDomain class.
///
/// *Method under Test:*
///
/// :cpp:func:`void ara::core::FutureErrorDomain::FutureErrorDomain`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, DefaultConstruct_FutureErrorDomain_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00441`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   1       Check if GetFutureErrorDomain().Id() and    Returns TRUE. FutureErrorDomain
///           a FutureErrorDomain unique identifier       object is constructed on both cases.
///           are the same.                               GetFutureErrorDomain() constructs a
///                                                       FutureErrorDomain object and it
///                                                       returns this object as ErrorDomain.
///                                                       FutureErrorDomain derives from
///                                                       ErrorDomain.
///                                                       Every FutureErrorDomain object has
///                                                       default unique identifier.
///   2       Check if FutureErrorDomain                  Returns TRUE.
///           has ErrorDomain as base class
///           by using value type traits
///           and is_base_of().
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, DefaultConstruct_FutureErrorDomain_Success) {
    constexpr ara::core::FutureErrorDomain future_error_domain;
    EXPECT_EQ(ara::core::GetFutureErrorDomain().Id(), future_error_domain.Id());

    EXPECT_TRUE((std::is_base_of<ara::core::ErrorDomain, ara::core::FutureErrorDomain>::value));
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify construction of FutureException instance from an ErrorCode.
///
/// *Method under Test:*
///
/// :cpp:func:`void ara::core::FutureException::FutureException(ErrorCode)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, Construct_FromFutureErrorCode_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Fault injection based test, for :need:`SWS_CORE_00411` and :need:`SWS_CORE_00412`.
///
/// ========= =========================================== ========================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ========================================
///   1       Check if FutureException has Exception      Returns TRUE.
///           as base class by using value type traits
///           and is_base_of().
///   2       Define "ec" ErrorCode variable              ErrorCode is constructed with
///           by calling MakeErrorCode() function.        default Error ID (of FutureErrorDomain)
///                                                       , Error Type (future_errc enum) equal
///                                                       to broken_promise and Vendor data
///                                                       (SupportDataType) equal to 0.
///   3       Define FutureException, that takes
///           as input the "ec" error code.
///   4       Check if the error code value of            Returns TRUE.
///           FutureException is equal to
///           broken_promise enum.
/// ========= =========================================== ========================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, Construct_FromFutureErrorCode_Success) {
    EXPECT_TRUE((std::is_base_of<ara::core::Exception, ara::core::FutureException>::value));

    constexpr ara::core::ErrorCode ec = MakeErrorCode(ara::core::future_errc::broken_promise, 0);
    ara::core::FutureException future_exception(ec);

    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(ara::core::future_errc::broken_promise),  //
              future_exception.Error().Value());
}

/// @page FutureErrorDomainUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of equality and inequality comparison operators of FutureErrorDomain class.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator==(ErrorDomain const &) const`
///
/// :cpp:func:`bool ara::core::ErrorDomain::operator!=(ErrorDomain const &) const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_futureerrordomain_ut::TEST_F(AFutureErrorDomain, ComparisonOperators_FutureErrorDomain_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00137` and :need:`SWS_CORE_00138`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///    1       Check if future1 and future2 are equal.    Returns TRUE, because they have
///                                                       the same id. When FutureErrorDomain
///                                                       is created, its id is initialized
///                                                       with ``0x8000000000000013``.
///    2       Check if future1 and core are equal.       Returns FALSE, because they
///                                                       do not have the same id. When a
///                                                       FutureErrorDomain object is created,
///                                                       its id is initialized with
///                                                       ``0x8000000000000013``.
///                                                       When a CoreErrorDomain object
///                                                       is created, its id is initialized
///                                                       with ``0x8000000000000014``.
///    3       Check if future1 and core are different.   Returns TRUE, because they do not
///                                                       have the same id (See step 2).
///    4       Check if future1 and future2 are           Returns FALSE, because they have
///            different.                                 the same id (See Step 1).
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AFutureErrorDomain, ComparisonOperators_FutureErrorDomain_Success) {
    constexpr ara::core::CoreErrorDomain core;
    constexpr ara::core::FutureErrorDomain future1;
    constexpr ara::core::FutureErrorDomain future2;

    EXPECT_TRUE(future1 == future2);
    EXPECT_FALSE(future1 == core);

    EXPECT_TRUE(future1 != core);
    EXPECT_FALSE(future1 != future2);
}

} // namespace core_futureerrordomain_ut
