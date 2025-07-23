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
#include <memory>
#include <string>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/exception.h"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/optional.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"

// All the below includes are required for the AZB63508 test-case
#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"

#include "common/gmock_matchers.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test_domain.h"
EXCLUDE_COVERAGE_END

#include "ara/core/internal/result_storage.h"
#include "ara/core/result.h"

using ara::core::ErrorCode;
using ara::core::Result;
using ::testing::Eq;

using namespace ara::core::testing;

namespace core_result_ut {

/// @brief Unit/Component/Binary Tests of Result class
///
/// @page ResultUnitComponentBinaryTests Result class Unit/Component/Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ResultTest
///      :id: TS_UT_TS_CT_TS_BT_RESULT
///      :status: accepted
///      :satisfied_by: UT_CT_BT_TESTFILE_RESULT
///      :tests: SWS_CORE_00711, SWS_CORE_00712, SWS_CORE_00721, SWS_CORE_00722, SWS_CORE_00723, SWS_CORE_00724, SWS_CORE_00741, SWS_CORE_00742, SWS_CORE_00841, SWS_CORE_00842,
///              SWS_CORE_00751, SWS_CORE_00752, SWS_CORE_00851, SWS_CORE_00852, SWS_CORE_00753, SWS_CORE_00759, SWS_CORE_00754, SWS_CORE_00853, SWS_CORE_00755, SWS_CORE_00855,
///              SWS_CORE_00756, SWS_CORE_00757, SWS_CORE_00857, SWS_CORE_00758, SWS_CORE_00858, SWS_CORE_00770, SWS_CORE_00771, SWS_CORE_00772, SWS_CORE_00868, SWS_CORE_00773,
///              SWS_CORE_00869, SWS_CORE_00761, SWS_CORE_00762, SWS_CORE_00861, SWS_CORE_00764, SWS_CORE_00864, SWS_CORE_00763, SWS_CORE_00863, SWS_CORE_00867, SWS_CORE_00767,
///              SWS_CORE_00766, SWS_CORE_00866, SWS_CORE_00769, SWS_CORE_00765, SWS_CORE_00865, SWS_CORE_00744, SWS_CORE_00844, SWS_CORE_00744, SWS_CORE_00844, SWS_CORE_00745,
///              SWS_CORE_00796, SWS_CORE_00845, SWS_CORE_00768, SWS_CORE_00870, SWS_CORE_00731, SWS_CORE_00732, SWS_CORE_00733, SWS_CORE_00831, SWS_CORE_00734, SWS_CORE_00834,
///              SWS_CORE_00735, SWS_CORE_00835, SWS_CORE_00736, SWS_CORE_00836, SWS_CORE_00701, SWS_CORE_00721, SWS_CORE_00801, SWS_CORE_00821, SWS_CORE_00823, SWS_CORE_00824,
///              SWS_CORE_00784, SWS_CORE_00785, SWS_CORE_00843, SWS_CORE_00725, SWS_CORE_00825, SWS_CORE_00726, SWS_CORE_00826, SWS_CORE_00727, SWS_CORE_00827, SWS_CORE_00811,
///              SWS_CORE_00812, SWS_CORE_00743, SWS_CORE_00789, SWS_CORE_00780, SWS_CORE_00781, SWS_CORE_00782, SWS_CORE_00783, SWS_CORE_00786, SWS_CORE_00787, SWS_CORE_00788,
///              SWS_CORE_10600, SWS_AUTOSAR_CORETYPES_EXT_222468, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_RESULT_INTERFACE
///      :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///      **Test Goal:**
///
///          Verify the behaviour of the Result data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: ResultUnitComponentBinaryTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the types of the Result class data members using type-trait checks.
///
/// *Members under Test:*
///
/// .. doxygenclass:: ara::core::Result
///   :project: ara-core
///   :members: value_type, error_type
///   :members-only:
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_VerifyDataMemberType_TraitChecks)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_10600`, :need:`SWS_CORE_00711` and :need:`SWS_CORE_00712`
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///     1     Use a type-trait check with static_assert   The type-trait check shows the two
///           to validate the type of value_type member   operands are equal.
///           against the created Result instance.
///     2     Use a type-trait check with static_assert   The type-trait check shows the two
///           to validate the type of error_type member   operands are equal.
///           against the created Result instance.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_VerifyDataMemberType_TraitChecks) {
    static_assert(std::is_same<Result<int>::value_type, int>::value, "wrong value_type definition");
    static_assert(std::is_same<Result<int>::error_type, ErrorCode>::value, "wrong error_type definition");

    static_assert(std::is_same<Result<int, long>::value_type, int>::value,
                  "wrong value_type definition");  // NOLINT (runtime/int)
    static_assert(std::is_same<Result<int, long>::error_type, long>::value,
                  "wrong error_type definition");  // NOLINT (runtime/int)

    ASSERT_EQ(false, (std::is_same<ara::core::Result<int>::value_type, std::string::value_type>::value));

    ASSERT_EQ(true, (std::is_same<ara::core::Result<int>::error_type, ara::core::Result<char>::error_type>::value));
    ASSERT_EQ(false, (std::is_same<ara::core::Result<int>::error_type, int>::value));

    SUCCEED();
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the types of the void-specialized Result class data members using type-trait checks.
///
/// *Members under Test:*
///
/// .. doxygenclass:: ara::core::Result< void, E >
///   :project: ara-core
///   :members: value_type, error_type
///   :members-only:
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_VerifyDataMemberType_TraitChecks)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_10600`, :need:`SWS_CORE_00811` and :need:`SWS_CORE_00812`
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///     1     Use a type-trait check with static_assert   The type-trait check shows the two
///           to validate the type of value_type member   operands are equal.
///           against the created void Result instance.
///     2     Use a type-trait check with static_assert   The type-trait check shows the two
///           to validate the type of error_type member   operands are equal.
///           against the created void Result instance.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_VerifyDataMemberType_TraitChecks) {
    ASSERT_EQ(true, (std::is_same<ara::core::Result<void>::value_type, void>::value));
    ASSERT_EQ(false, (std::is_same<ara::core::Result<void>::value_type, std::string::value_type>::value));

    ASSERT_EQ(true, (std::is_same<ara::core::Result<void>::error_type, ara::core::Result<int>::error_type>::value));
    ASSERT_EQ(false, (std::is_same<ara::core::Result<void>::error_type, void>::value));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of T and void-specialized Result class destructors.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::~Result()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::~Result()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTAndVoid_VerifyDestructor_TraitChecks)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00727` and :need:`SWS_CORE_00827`
///
/// ========= ================================================ =================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================
///     1     For both value and void type Result instances,   The type-trait check must return
///           use the std::is_trivially_destructible type-     TRUE.
///           trait check to validate their trivial nature.
/// ========= ================================================ =================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTAndVoid_VerifyDestructor_TraitChecks) {
    ASSERT_TRUE(std::is_trivially_destructible<ara::core::Result<int>>::value);
    ASSERT_TRUE(std::is_trivially_destructible<ara::core::Result<void>>::value);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of both T and void specializations Result class default constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Result()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Result()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTAndVoid_VerifyDefaultConstructor_ValueInitialized)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222468` and :need:`SWS_CORE_00821`
///
/// ========= ================================================ ====================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ====================================
///     1     Create a Result instance of type integer, and    The check for containing a value
///           verify that it is value-initialized.             using HasValue() API must be TRUE.
///     2     Create a Result instance of type string, and     The check for containing a value
///           verify that it is value-initialized.             using HasValue() API must be TRUE.
///     3     Create a Result of a custom struct type that is  The check for containing a value
///           not void, and verify it is value-initialized.    using HasValue() API must be TRUE.
///     4     Create a non default constructible struct type   std::is_default_constructible
///           and verify that Result's default constructor is  results in false
///           not participating in overload resolution.
///     5     Verify with a type-trait check and creation of   The type-trait check retruns TRUE
///           a default Result<void> instance that the void    and the default instance can be
///           Result class is default-constructible.           created without compilation errors.
/// ========= ================================================ ====================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTAndVoid_VerifyDefaultConstructor_ValueInitialized) {
    // Test Step 1
    ASSERT_TRUE(std::is_nothrow_default_constructible<int>::value);
    ara::core::Result<int> res1 {};
    ASSERT_EQ(true, res1.HasValue());

    // Test Step 2
    ASSERT_TRUE(std::is_nothrow_default_constructible<std::string>::value);
    ara::core::Result<std::string> res2;
    ASSERT_EQ(true, res2.HasValue());

    // Test Step 3
    struct WithDefaultCtor {
        WithDefaultCtor() noexcept = default;
        int i{42};
    };
    ASSERT_TRUE(std::is_nothrow_default_constructible<WithDefaultCtor>::value);
    ara::core::Result<WithDefaultCtor> res3;
    ASSERT_EQ(true, res3.HasValue());
    ASSERT_EQ(res3.Value().i, 42);

    // Test Step 4
    struct NoDefaultCtor {
        NoDefaultCtor() = delete;
    };
    ASSERT_FALSE(std::is_default_constructible<NoDefaultCtor>::value);

    // Test Step 5
    ara::core::Result<void> res4;
    ASSERT_TRUE(std::is_nothrow_default_constructible<ara::core::Result<void>>::value);
    static_cast<void>(res4);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of converting constructors.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Result(T const& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(T&& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(E const& e)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(E&& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_VerifyConvertingConstructors_TraitandValueChecks)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00721`, :need:`SWS_CORE_00722`, :need:`SWS_CORE_00723` and :need:`SWS_CORE_00724`
///
/// ========= ================================================ ==================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ==================================
///     1     Use a type-trait check with static_assert        The type-trait check between the
///           and std::is_constructible to validate any        operands returns TRUE or FALSE,
///           Result instance created with (value, error)      based on the check type supplied
///           types is constructible using value or error.
///     2     Use a type-trait check with static_assert        The type-trait check between the
///           and std::is_convertible to validate any          operands returns TRUE or FALSE,
///           Result instance created with (value, error)      based on the check type supplied
///           types is convertible from value or error.
///     3     Create multiple Result instances using const     Set expectations of the internal
///           and non-const (value, error) permutations,       value or error value passes when
///           and validate that each instance contains the     compared to the used values.
///           respective value or error used to create it.
/// ========= ================================================ ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_VerifyConvertingConstructors_TraitandValueChecks) {
    static_assert(std::is_constructible<Result<int>, int>::value, "Result<T> constructible from T");
    static_assert(std::is_constructible<Result<int>, ErrorCode>::value, "Result<T> constructible from E");
    static_assert(std::is_constructible<Result<int, long>, long>::value,
                  "Result<T,E> constructible from T");                          // NOLINT (runtime/int)
    static_assert(!std::is_constructible<Result<int, long>, ErrorCode>::value,  // NOLINT (runtime/int)
                  "Result<T,E> not constructible from ErrorCode");

    static_assert(std::is_convertible<int, Result<int>>::value, "Result<T> implicitly convertible from T");
    static_assert(!std::is_convertible<ErrorCode, Result<int>>::value, "Result<T> not implicitly convertible from E");

    // Result(T const& t)
    int const value = 42;
    Result<int> r1(value);
    EXPECT_THAT(r1, ArHasValueWhichIs(42));
    Result<int> r1a = value;
    EXPECT_THAT(r1a, ArHasValueWhichIs(42));

    // Result(T&& t)
    Result<int> r2{42};
    EXPECT_THAT(r2, ArHasValueWhichIs(42));
    Result<int> r2a = 42;
    EXPECT_THAT(r2a, ArHasValueWhichIs(42));

    // explicit Result(E const& e)
    ErrorCode const ec{TestErrc::some_error};
    Result<int> r3{ec};
    EXPECT_THAT(r3, ArNoValue());

    // explicit Result(E&& e)
    Result<int> r4{ErrorCode(TestErrc::some_error)};
    EXPECT_THAT(r4, ArNoValue());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of Copy/Move constructors & assignment operators.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Result(Result const& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(Result&& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::operator=(Result const&)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::operator=(Result&&)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_VerifyCopyMove_ConstructorsAndAssignmentOperators)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00725`, :need:`SWS_CORE_00726`, :need:`SWS_CORE_00741` and :need:`SWS_CORE_00742`
///
/// ========= ================================================ ========================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ========================================
///     1     Create a non-const Result instance and use it    The copy constructor is invoked and
///           to instantiate a Result object by passing it     the new Result instance contains the
///           as an lvalue.                                    same value from which it was created.
///     2     Create a non-const Result instance and use it    The move constructor is invoked and
///           to instantiate a Result object by passing it     the new Result instance contains the
///           as an rvalue.                                    same value from which it was created.
///     3     Create a const Result instance and use it to     The copy assignment operator is called
///           be assigned i.e on the RHS of the assignment     the new Result instance contains the
///           operator to a non-const Result object.           same value from which it was assigned.
///     4     Assign an rvalue i.e temporary Result instance   The move assignment operator is called
///           to a non-const Result object.                    the new Result instance contains the
///                                                            same value from which it was assigned.
/// ========= ================================================ ========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_VerifyCopyMove_ConstructorsAndAssignmentOperators) {
    Result<int> s1{42};
    Result<int> const s3{44};

    // Result(Result const& other)
    Result<int> r1{s1};
    EXPECT_THAT(r1, ArHasValueWhichIs(42));

    // Result(Result&& other)
    // Must make sure to prevent copy elision from taking place,
    // otherwise this will not actually call the move ctor.
    Result<int> r1tmp{s1};
    Result<int> r2(std::move(r1tmp));
    EXPECT_THAT(r2, ArHasValueWhichIs(42));

    // Result& operator=(Result const& other) = default;
    r1 = s3;
    EXPECT_THAT(r1, ArHasValueWhichIs(44));

    // Result& operator=(Result&& other) = default;
    r1 = Result<int>(45);
    EXPECT_THAT(r1, ArHasValueWhichIs(45));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``HasValue()`` API and the parenthesis ``operator()`` overload.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::HasValue() const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::operator bool() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_HasValueAPI_ParenthesisOpOverload_ReturnValuesSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00751` and :need:`SWS_CORE_00752`
///
/// ========= ================================================= ========================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ========================================
///   Setup   Create 2 Result instances - one with a value and
///           another with an error code.
///     1     Use the HasValue() API to check if both Result    The check must be TRUE for the Result
///           instances contain a value.                        containing a value and FALSE for the
///                                                             instance containing an error code.
///     2     Use a static_cast to boolean type on both Result  The check must be TRUE for the Result
///           instances and check their return value.           containing a value and FALSE for the
///                                                             instance containing an error code.
/// ========= ================================================= ========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_HasValueAPI_ParenthesisOpOverload_ReturnValuesSuccess) {
    // static_assert(std::is_constructible<bool, Result<int>>::value, "Result<T> convertible to bool");
    // NOTE: automatically using operator bool() doesn't work with clang std::is_constructible
    static_assert(!std::is_convertible<Result<int>, bool>::value, "Result<T> not implicitly convertible to bool");

    Result<int> const r1{42};
    Result<int> const r2{ErrorCode(TestErrc::some_error)};

    // bool HasValue() const noexcept
    EXPECT_TRUE(r1.HasValue());
    EXPECT_FALSE(r2.HasValue());

    // explicit operator bool() const noexcept
    EXPECT_TRUE(static_cast<bool>(r1));
    EXPECT_FALSE(static_cast<bool>(r2));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``HasValue()`` API and the parenthesis operator overload.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::HasValue() const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::operator bool() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_HasValueAPI_ParenthesisOpOverload_ReturnErrorsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00851` and :need:`SWS_CORE_00852`
///
/// ========= ================================================== ========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ========================================
///   Setup   Create 2 void template-specialized Result objects
///           - one that is default initialized and another
///           with an error code.
///     1     Use the HasValue() API to check if both Result     The check must be TRUE for the default
///           instances contain a value.                         initialized Result and FALSE for the
///                                                              instance containing an error code.
///     2     Use a static_cast to boolean type on both Result   The check must be TRUE for the default
///           instances and check their return value.            initialized Result and FALSE for the
///                                                              instance containing an error code.
/// ========= ================================================== ========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_HasValueAPI_ParenthesisOpOverload_ReturnErrorsSuccess) {
    Result<void> const r1;
    Result<void> const r2{ErrorCode(TestErrc::some_error)};

    // bool HasValue() const noexcept
    EXPECT_TRUE(r1.HasValue());
    EXPECT_FALSE(r2.HasValue());

    // explicit operator bool() const noexcept
    EXPECT_TRUE(static_cast<bool>(r1));
    EXPECT_FALSE(static_cast<bool>(r2));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of de-reference operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::operator*() const &
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::operator*() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_DereferenceOperator_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00753` and :need:`SWS_CORE_00759`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///   Setup   Create 2 Result instances - one const lvalue and
///           another that is an rvalue type.
///     1     Use the dereference operator on the const lvalue   The value returned by the dereference 
///           Result instance to check its contained value.      operator must be the same as the contained
///                                                              value inside the lvalue Result instance.
///     2     Use the dereference operator on the rvalue Result  The value returned by the dereference 
///           instance to check its contained value.             operator must be the same as the contained
///                                                              value inside the rvalue Result instance.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_DereferenceOperator_ReturnsValueSuccess) {
    Result<int> const r1(42);

    // T const& operator*() const&
    EXPECT_THAT(*r1, Eq(42));

    // T&& operator*() &&
    auto f = []() -> Result<std::string> { return std::string("foobar"); };
    EXPECT_THAT(*(f()), Eq("foobar"));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of Arrow ``->`` operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::operator->() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ArrowOperator_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00754`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a const Result instance containing a value  The returned value of the arrow operator
///           and use the arrow operator to read its contained   must match the value contained in the
///           value.                                             Result instance.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ArrowOperator_ReturnsValueSuccess) {
    Result<int> const r1(42);
    const int val = *(r1.operator->());

    EXPECT_THAT(val, Eq(42));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class de-reference operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::operator*() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_DereferenceOperator_SucceedsByDefault)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00853`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a void template-specialized Result instance The test is simply expected to succeed as
///           and use the dereference operator.                  a void specialized Result instance would
///                                                              hold no value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_DereferenceOperator_SucceedsByDefault) {
    Result<void> const r1;
    *r1;
    SUCCEED();
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Value()`` API that returns const value& type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Value() const &
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ValueAPI_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00755`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a const Result instance containing a value  The returned value of the Value() API must
///           and call the Value() method to capture its return  match the value contained in the Result
///           value in a const object of type value.             instance.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ValueAPI_ReturnsValueSuccess) {
    Result<int> const r1{2};
    int const v1 = r1.Value();

    EXPECT_THAT(v1, Eq(2));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Value()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Value() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ValueAPIReturns_ResultIsDefaultInitialized)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00855`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a void-specialized const Result instance    The test is simply expected to succeed as
///           that is default initialized and call the Value()   a void specialized Result instance would
///           method on it.                                      hold no value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ValueAPIReturns_ResultIsDefaultInitialized) {
    Result<void> const result;
    result.Value();
    SUCCEED();
}

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Value()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Value() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ValueAPIAborts_ResultContainsErrorCode)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00855`
///
/// ========= =================================================== ==============================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ==============================================
///   Setup   Create a signal handler function that simply traps
///           SIGABRT and register it using the signal() API.
///     1     Create a void-specialized const Result instance     SIGABRT is raised due to the invocation of
///           containing an error code and call the Value()       ara::core::Abort() API and the expected error
///           method on it.                                       message is verified from the console print.
/// ========= =================================================== ==============================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ValueAPIAborts_ResultContainsErrorCode) {
    Result<void> const result{ErrorCode{TestErrc::another_error}};
    signal(SIGABRT, &abort_handler);
    // Act & Assert
    ASSERT_EXIT(result.Value(), testing::KilledBySignal(SIGABRT),
                ".*\\[core-types\\]\\[Result<void>\\]\\[FATAL\\] Value\\(\\) called on a Result instance holding an error*");
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Value()`` API that returns value&& type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Value() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ValueAPIUniversalRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00756`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Call the Value() method on an rvalue instance of   The returned value of the Value() API must
///           the Result class having a value and capture its    match the value contained in the Result
///           return value in a non-const object of type value.  instance.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ValueAPIUniversalRef_ReturnsValueSuccess) {
    int v1 = Result<int>(2).Value();
    EXPECT_THAT(v1, Eq(2));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of T and void-specialized Result class ``Error()`` method by copying values.
///
/// *Methods under Test:*
///
/// :cpp:func:`const E& ara::core::Result::Error() const&`
///
/// :cpp:func:`const E& ara::core::Result\<void, E>::Error() const&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTAndVoid_VerifyErrorAPI_CopyErrorValuesSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00757` and :need:`SWS_CORE_00857`
///
/// ========= =================================================== ===========================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ===========================================
///     1     Create a const Result instance containing an error  The returned error code from the Error()
///           code and call the Error() method to capture its     API must match the error code contained in
///           return value in a const object of type error code.  the T-specialized Result instance.
///     2     Create a const void specialized Result instance     The returned error code from the Error()
///           containing an error code and call the Error()       API must match the error code contained in
///           method to capture its return value in a const       the void-specialized Result instance.
///           object of type error code.
/// ========= =================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTAndVoid_VerifyErrorAPI_CopyErrorValuesSuccess) {
    ara::core::Result<int> const r1{TestErrc::some_error};
    ara::core::ErrorCode const Errc1 = r1.Error();

    EXPECT_EQ(TestErrc::some_error, Errc1);

    ara::core::Result<void> const rVoid1{TestErrc::some_error};
    ara::core::ErrorCode const Errc2 = rVoid1.Error();

    EXPECT_EQ(TestErrc::some_error, Errc2);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of T and void-specialized Result class ``Error()`` method by moving values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Error() &&
///   :project: ara-core
///   :outline:
///
/// :cpp:func:`E&& ara::core::Result\<void, E>::Error() &&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTAndVoid_VerifyErrorAPI_MoveErrorValuesSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00758` and :need:`SWS_CORE_00858`
///
/// ========= =================================================== ===========================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ===========================================
///     1     Create a Result instance containing an error code   The returned error code from the Error()
///           and move it into another Result object. Call the    API must match the error code contained in
///           Error() method to capture its return value.         the Result instance.
///     2     Call the Error() method on 2 rvalue Result objects  The returned error codes from the Error()
///           that are T and void specialized, both containing    API calls must match the error codes in
///           error codes and capture their return values.        their respective Result instances.
/// ========= =================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTAndVoid_VerifyErrorAPI_MoveErrorValuesSuccess) {
    Result<int> r1{ErrorCode(TestErrc::some_error)};
    Result<int> r2(std::move(r1));

    ErrorCode Errc1 = r2.Error();
    EXPECT_EQ(TestErrc::some_error, Errc1);

    ErrorCode Errc11 = Result<int>(ErrorCode(TestErrc::some_error)).Error();
    EXPECT_THAT(Errc11, Eq(TestErrc::some_error));

    ErrorCode Errc2 = Result<void>(ErrorCode(TestErrc::some_error)).Error();
    EXPECT_EQ(TestErrc::some_error, Errc2);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Ok()`` API for lvalue types that holds a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Ok() const &
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_OkAPIConstRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00770`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a Result instance containing a value and    The returned value of the Ok() API must
///           call the Ok() method to capture its return value.  match the value contained in the Result.
///     2     Check the returned Optional type value object if   Check must return TRUE.
///           it holds a value.           
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_OkAPIConstRef_ReturnsValueSuccess) {
    // arrange
    Result<int> res(1);

    // act
    ara::core::Optional<int> ok = res.Ok();

    // assert
    ASSERT_THAT(ok, 1);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Ok()`` API for lvalue type that returns nullopt i.e has no value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Ok() const &
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_OkAPIConstRef_ReturnsNulloptSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00770`
///
/// ========= ================================================== ==========================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==========================
///   Setup   Create a Result instance containing an error code  
///           and call the Ok() API to capture its return value. 
///     1     Check the returned Optional type value object if   Check must return FALSE.
///           it holds a value.           
/// ========= ================================================== ==========================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_OkAPIConstRef_ReturnsNulloptSuccess) {
    // arrange
    Result<int> res(ErrorCode(TestErrc::some_error));

    // act
    ara::core::Optional<int> ok = res.Ok();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Ok()`` API for rvalue types that holds a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Ok() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_OkAPIUniversalRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00771`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///   Setup   Call the Ok() method on an rvalue Result object  
///           containing a value. 
///     1     Check the returned Optional type value object if   Check must return TRUE.
///           it holds a value.           
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_OkAPIUniversalRef_ReturnsValueSuccess) {
    // arrange & act
    ara::core::Optional<int> ok = Result<int>(1).Ok();

    // assert
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Ok()`` API for rvalue types that holds a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Ok() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_OkAPIUniversalRef_ReturnsNulloptSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00771`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///   Setup   Call the Ok() method on an rvalue Result object  
///           containing an error code. 
///     1     Check the returned Optional type value object if   Check must return FALSE.
///           it holds a value.           
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_OkAPIUniversalRef_ReturnsNulloptSuccess) {
    // arrange & act
    ara::core::Optional<int> ok = Result<int>(ErrorCode(TestErrc::some_error)).Ok();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Err()`` API for lvalue types that hold an error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Err() const &
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrAPIConstRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00772`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a Result instance containing an error code  The returned value of the Err() API must
///           & call the Err() API to capture its return value.  match the error code in the Result object.
///     2     Check the returned Optional type object if it      Check must return TRUE.
///           holds an error code.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrAPIConstRef_ReturnsValueSuccess) {
    // arrange
    auto res = Result<int>(ErrorCode(TestErrc::some_error));

    // act
    auto ok = res.Err();

    // assert
    ASSERT_EQ((*ok).Value(), TestErrc::some_error);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Err()`` API for lvalue type that returns ``nullopt`` i.e has no error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Err() const &
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrAPIConstRef_ReturnsNulloptSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00772`
///
/// ========= ================================================== ==========================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==========================
///   Setup   Create a Result instance containing a value and
///           call the Err() API to capture its return value.
///     1     Check the returned Optional type object if it      Check must return FALSE.
///           holds an error code.
/// ========= ================================================== ==========================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrAPIConstRef_ReturnsNulloptSuccess) {
    // arrange
    auto res = Result<int>(1);

    // act
    auto ok = res.Err();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Err()`` API for lvalue types that hold an error code.
///
/// *Methods under Test:*
///
/// :cpp:func:`const E& ara::core::Result\<void, E>::Error() const&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrAPIConstRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00868`
///
/// ========= ===================================================== ===========================================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== ===========================================
///     1     Create a void-specialized Result instance containing  The returned value of the Err() API must
///           an error code & call the Err() API to capture         match the error code in the Result object.
///           its return value.
///     2     Check the returned Optional type object if it         Check must return TRUE.
///           holds an error code.
/// ========= ===================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrAPIConstRef_ReturnsValueSuccess) {
    // arrange
    auto res = Result<void>(ErrorCode(TestErrc::some_error));

    // act
    auto ok = res.Err();

    // assert
    ASSERT_EQ((*ok).Value(), TestErrc::some_error);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Err()`` API for lvalue type that returns ``nullopt`` i.e has no error code.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional\<E> ara::core::Result\<void, E>::Err() const&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrAPIConstRef_ReturnsNulloptSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test, for :need:`SWS_CORE_00868`
///
/// ========= ======================================================= ==========================
/// Test Step Description                                             Expected Result
/// ========= ======================================================= ==========================
///   Setup   Create a void-specialized Result instance containing a
///           value and call the Err() API to capture its
///           return value.
///     1     Check the returned Optional type object if it           Check must return FALSE.
///           holds an error code.
/// ========= ======================================================= ==========================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrAPIConstRef_ReturnsNulloptSuccess) {
    // arrange
    auto res = Result<void>();

    // act
    auto ok = res.Err();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
    ASSERT_EQ(ok, ara::core::nullopt);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Err()`` API for rvalue types that hold an error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Err() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrAPIUniversalRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00773`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Call the Err() method on an rvalue Result object   The returned value of the Err() API must
///           containing an error code & capture its return.     match the error code in the Result object.
///     2     Check the returned Optional type object if it      Check must return TRUE.
///           holds an error code.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrAPIUniversalRef_ReturnsValueSuccess) {
    // arrange & act
    auto ok = Result<int>(ErrorCode(TestErrc::some_error)).Err();

    // assert
    ASSERT_EQ((*ok).Value(), TestErrc::some_error);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Err()`` API for rvalue types that returns ``nullopt`` i.e has no error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Err() &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrAPIUniversalRef_ReturnsNulloptSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00773`
///
/// ========= ================================================== ==========================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==========================
///   Setup   Call the Err() method on an rvalue Result object  
///           containing a value (not an error code)
///     1     Check the returned Optional type object if it      Check must return FALSE.
///           holds a value.
/// ========= ================================================== ==========================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrAPIUniversalRef_ReturnsNulloptSuccess) {
    // arrange & act
    auto ok = Result<int>(1).Err();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Err()`` API for rvalue types that hold an error code.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional\<E> ara::core::Result\<void, E>::Err() &&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrAPIUniversalRef_ReturnsValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00869`
///
/// ========= ==================================================== ===========================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ===========================================
///     1     Call the Err() method on an rvalue void-specialized  The returned value of the Err() API must
///           Result object containing an error code & capture     match the error code in the Result object.
///           its return.
///     2     Check the returned Optional type object if it        Check must return TRUE.
///           holds an error code.
/// ========= ==================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrAPIUniversalRef_ReturnsValueSuccess) {
    // arrange & act
    auto ok = Result<void>(ErrorCode(TestErrc::some_error)).Err();

    // assert
    ASSERT_EQ((*ok).Value(), TestErrc::some_error);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Err()`` API for rvalue types that returns ``nullopt`` i.e has no error code.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional\<E> ara::core::Result\<void, E>::Err() &&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrAPIUniversalRef_ReturnsNulloptSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test, for :need:`SWS_CORE_00869`
///
/// ========= ===================================================== ==========================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== ==========================
///   Setup   Call the Err() method on an rvalue void-specialized
///           Result object containing a value (not an error code)
///     1     Check the returned Optional type object if it         Check must return FALSE.
///           holds a value.
/// ========= ===================================================== ==========================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrAPIUniversalRef_ReturnsNulloptSuccess) {
    // arrange & act
    auto ok = Result<void>().Err();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
    ASSERT_EQ(ok, ara::core::nullopt);
}

// ======== An enum type used as T for Result tests below ========
enum class ValueEnum {
    first_value = 10,
    second_value = 11,
};

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ValueOr()`` API for lvalue types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ValueOr(U &&defaultValue) const&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ValueOrAPIConstRef_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00761`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a const Result instance containing a value  The returned value of the ValueOr() API 
///           and call the ValueOr() API to capture its return   must match the value contained in the
///           value in a const object of type value.             Result instance.
///     2     Create a const Result instance containing an error The returned value of the ValueOr() API 
///           and call the ValueOr() API by passing a default    must match the user-provided default
///           value and capture the return value.                value and not the Result instance value.
///     3     Repeat Test Steps 1 & 2 for a Result instance of   The ValueOr() API returns either the user
///           type T = User Enum.                                default value passed (or) the contained
///                                                              Result value, as the case may be.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ValueOrAPIConstRef_Success) {
    Result<int> const r1(42);
    int const v1 = r1.ValueOr(17);
    EXPECT_THAT(v1, Eq(42));

    Result<int> const r2{ErrorCode(TestErrc::some_error)};
    int const v2 = r2.ValueOr(17);
    EXPECT_THAT(v2, Eq(17));

    // The default value is static_cast to the Result's value type, and this is a test
    // where that makes a difference: Using a plain int as default value for a Result
    // that holds an enum.
    Result<ValueEnum> const r3{ErrorCode(TestErrc::some_error)};
    ValueEnum v3 = r3.ValueOr(11);
    EXPECT_THAT(v3, Eq(ValueEnum::second_value));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ValueOr()`` API for rvalue types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ValueOr(U &&defaultValue) &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ValueOrAPIUniversalRef_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00762`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create an rvalue Result object containing a value  The returned value of the ValueOr() API 
///           and call the ValueOr() API passing a different     must match the value contained in the
///           value to capture its return value.                 Result instance.
///     2     Create an rvalue Result object containing an error The returned value of the ValueOr() API 
///           and call the ValueOr() API by passing a default    must match the user-provided default
///           value for validation.                              value and not the Result instance value.
///     3     Repeat Test Steps 1 & 2 for a Result instance of   The ValueOr() API returns either the user
///           type T = User Enum.                                default value passed (or) the contained
///                                                              Result value, as the case may be.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ValueOrAPIUniversalRef_Success) {
    // arrange & act
    auto v1 = Result<int>(42).ValueOr(17);
    EXPECT_THAT(v1, Eq(42));

    auto v2 = Result<int>(ErrorCode(TestErrc::some_error)).ValueOr(17);
    EXPECT_THAT(v2, Eq(17));

    ValueEnum const v3 = Result<ValueEnum>(ErrorCode(TestErrc::some_error)).ValueOr(11);
    EXPECT_THAT(v3, Eq(ValueEnum::second_value));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``ValueOr()`` API when default-initialized.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::ValueOr(U&& defaultValue) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ValueOrAPI_SucceedsByDefault)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00861`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a void-specialized const Result instance    The test is simply expected to succeed as
///           and call the ValueOr() API.                        a void specialized Result instance would
///                                                              hold no value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ValueOrAPI_SucceedsByDefault) {
    Result<void> const r1;
    r1.ValueOr(42);
    SUCCEED();
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``ValueOr()`` API when holding an error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::ValueOr(U&& defaultValue) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoidContainsError_ValueOrAPI_SucceedsByDefault)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00861`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a void-specialized const Result instance    The test is simply expected to succeed as
///           holding an error code and call the ValueOr() API.  a void specialized Result instance would
///                                                              hold no value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoidContainsError_ValueOrAPI_SucceedsByDefault) {
    Result<void> const r1(ErrorCode{TestErrc::some_error});
    r1.ValueOr(42);
    SUCCEED();
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ErrorOr()`` API for rvalue types that hold a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ErrorOr(G &&defaultError) &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrorOrAPIUniversalRef_ReturnsDefaultErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00764`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Call the ErrorOr() method on an rvalue Result      The returned value of the ErrorOr() API 
///           object containing a value, pass a default error    must match the user-passed error code, as
///           code via the API and capture its return value.     the Result holds a value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrorOrAPIUniversalRef_ReturnsDefaultErrorSuccess) {
    // arrange & act
    auto er = Result<int>(1).ErrorOr(TestErrc::some_error);

    // assert
    ASSERT_EQ(er.Value(), TestErrc::some_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ErrorOr()`` API for rvalue types that hold an error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ErrorOr(G &&defaultError) &&
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrorOrAPIUniversalRef_ReturnsContainedErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00764`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Call the ErrorOr() method on an rvalue Result      The returned value of the ErrorOr() API 
///           object containing an error code, pass a default    must match the error code inside the Result
///           error code via the API and capture its return.     and NOT the user-passed error code.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrorOrAPIUniversalRef_ReturnsContainedErrorSuccess) {
    // arrange & act
    auto er = Result<int>(TestErrc::some_error).ErrorOr(TestErrc::another_error);

    // assert
    ASSERT_EQ(er.Value(), TestErrc::some_error);
    ASSERT_NE(er.Value(), TestErrc::another_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``ErrorOr()`` API for rvalue types that hold a value.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename E> template\<typename G> E ara::core::Result\<void, E>::ErrorOr(G&& defaultError) &&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrorOrAPIUniversalRef_ReturnsDefaultErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00864`
///
/// ========= ======================================================== ===========================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===========================================
///     1     Call the ErrorOr() method on an rvalue void-specialized  The returned value of the ErrorOr() API 
///           Result object containing a value, pass a default         must match the user-passed error code, as
///           error code via the API and capture its return value.     the Result holds a value.
/// ========= ======================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrorOrAPIUniversalRef_ReturnsDefaultErrorSuccess) {
    // arrange & act
    auto er = Result<void>().ErrorOr(TestErrc::some_error);

    // assert
    ASSERT_EQ(er.Value(), TestErrc::some_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``ErrorOr()`` API for rvalue types that hold an error code.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename E> template\<typename G> E ara::core::Result\<void, E>::ErrorOr(G&& defaultError) &&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrorOrAPIUniversalRef_ReturnsContainedErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00864`
///
/// ========= ======================================================== ===========================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===========================================
///     1     Call the ErrorOr() method on an rvalue void-specialized  The returned value of the ErrorOr() API 
///           Result object containing an error code, pass a default   must match the error code inside the Result
///           error code via the API and capture its return value.     and NOT the user-passed error code.
/// ========= ======================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrorOrAPIUniversalRef_ReturnsContainedErrorSuccess) {
    // arrange & act
    auto er = Result<void>(ErrorCode(TestErrc::some_error)).ErrorOr(TestErrc::another_error);

    // assert
    ASSERT_EQ(er.Value(), TestErrc::some_error);
    ASSERT_NE(er.Value(), TestErrc::another_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ErrorOr()`` API for lvalue types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ErrorOr(G &&defaultError) const &
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ErrorOrAPIConstRef_ReturnsContainedErrOrDefaultErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00763`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create an lvalue const Result instance containing  The returned value of the ErrorOr() API 
///           an error code, call the ErrorOr() API and pass a   must match the error code inside the Result
///           default error code to capture its return value.    and NOT the user-passed error code.
///     2     Create an lvalue const Result instance containing  The returned value of the ErrorOr() API 
///           a value, call the ErrorOr() API & pass a default   must match the user-passed error code, as
///           error code to capture its return value.            the Result holds a value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ErrorOrAPIConstRef_ReturnsContainedErrOrDefaultErrorSuccess) {
    // Arrange
    Result<int> const r1{ErrorCode(TestErrc::some_error)};
    // Act
    ErrorCode Errc3 = r1.ErrorOr(TestErrc::another_error);
    // Assert
    EXPECT_EQ(TestErrc::some_error, Errc3);

    // Arrange
    Result<int> const r2(2);
    ErrorCode Errc4 = ErrorCode(TestErrc::another_error);
    // Act
    ErrorCode const Errc5 = r2.ErrorOr(Errc4);
    // Assert
    EXPECT_EQ(TestErrc::another_error, Errc5);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``ErrorOr()`` API.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename E> template\<typename G> E ara::core::Result\<void, E>::ErrorOr(G&& defaultError) const&`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ErrorOrAPI_ReturnsContainedErrOrDefaultErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00863`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create an lvalue const void-specialized Result     The returned value of the ErrorOr() API 
///           instance containing an error, call the ErrorOr()   must match the error code inside the Result
///           API and pass a default error code.                 and NOT the user-passed error code.
///     2     Create an lvalue const void-specialized default    The returned value of the ErrorOr() API 
///           initialized Result instance, call the ErrorOr()    must match the user-passed error code, as
///           API and pass a default error code.                 the Result holds a value.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ErrorOrAPI_ReturnsContainedErrOrDefaultErrorSuccess) {
    Result<void> const r1{ErrorCode(TestErrc::some_error)};
    ErrorCode Errc1 = r1.ErrorOr(TestErrc::another_error);
    EXPECT_EQ(TestErrc::some_error, Errc1);

    Result<void> const r2;
    ErrorCode const Errc2 = r2.ErrorOr(TestErrc::some_error);
    EXPECT_EQ(TestErrc::some_error, Errc2);

    Result<void> const r3;
    ErrorCode Errc4 = ErrorCode(TestErrc::another_error);
    ErrorCode const Errc5 = r3.ErrorOr(Errc4);
    EXPECT_EQ(TestErrc::another_error, Errc5);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Resolve()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Resolve(F&& f) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ResolveAPI_SucceedsByDefault)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00867`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create an lvalue const void-specialized default    The test is simply expected to succeed as
///           initialized Result instance, call the Resolve()    a void specialized Result instance would
///           API with a lambda that simply returns.             hold no value i.e HasValue() = false.
///     1     Create an lvalue const void-specialized Result     The test is simply expected to succeed as 
///           instance containing an error, call the Resolve()   a void specialized Result instance would
///           API with a lambda that simply returns.             hold no value i.e HasValue() = false.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ResolveAPI_SucceedsByDefault) {
    Result<void> const r1;
    r1.Resolve([](ErrorCode const&) { return; });
    EXPECT_EQ(true, r1.HasValue());
    SUCCEED();

    ara::core::Result<void> r2{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ(false, r2.HasValue());
    r2.Resolve([](ErrorCode const&) { return; });
    SUCCEED();
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Resolve()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Resolve(F&& f) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ResolveAPI_ReturnsContainedValueOrErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00767`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create an lvalue const Result instance containing  The returned value of the Resolve() API 
///           a value, call the Resolve() API with a lambda      must match the value contained inside the
///           function that returns an error code.               Result instance.
///     2     Create an lvalue const Result instance containing  The returned value of the Resolve() API 
///           an error, call the Resolve() API with a lambda     must match the user-passed lambda error
///           function that returns an error code.               code value and NOT the Result error code.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ResolveAPI_ReturnsContainedValueOrErrorSuccess) {
    Result<int> const r1{10};
    EXPECT_EQ(true, r1.HasValue());
    auto value1 = r1.Resolve([](ErrorCode const&) { return 123; });

    EXPECT_EQ(10, value1);

    ara::core::Result<int> r2{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ(false, r2.HasValue());
    auto value2 = r2.Resolve([](ErrorCode const&) { return 123; });

    EXPECT_EQ(123, value2);
}


// ======== Enable exceptions for the next set of tests using ValueOrThrow() APIs ========
#if defined(__cpp_exceptions)

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ValueOrThrow()`` API using a const reference.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ValueOrThrow() const & noexcept(false)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ValueOrThrowAPIConstRef_ReturnsValueOrThrows)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00766`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create an lvalue const Result instance containing  The returned value of the ValueOrThrow() 
///           a value, call the ValueOrThrow() and capture its   API must match the value contained inside
///           return value.                                      the Result instance.
///     2     Create an lvalue Result of type value BUT having   The test-case throws an exception. 
///           an error code and call the ValueOrThrow() API.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ValueOrThrowAPIConstRef_ReturnsValueOrThrows) {
    Result<int> const r1(1);
    int const v1 = r1.ValueOrThrow();
    EXPECT_THAT(v1, Eq(1));

    Result<int> const r2{ErrorCode(TestErrc::some_error)};
    EXPECT_THROW(r2.ValueOrThrow(), TestException);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``ValueOrThrow()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::ValueOrThrow() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ValueOrThrowAPI_DoesNothingOrThrows)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00866`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Create a void default initialized Result instance  The test is simply expected to succeed as 
///           and call the ValueOrThrow() method.                a void specialized Result instance would
///                                                              hold no value.
///     2     Create a const void Result instance containing     The test-case throws an exception. 
///           an error code and call the ValueOrThrow() method.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ValueOrThrowAPI_DoesNothingOrThrows) {
    Result<void> const r1;
    r1.ValueOrThrow();
    SUCCEED();

    Result<void> const r2{ErrorCode(TestErrc::some_error)};
    EXPECT_THROW(r2.ValueOrThrow(), TestException);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``ValueOrThrow()`` API for rvalue types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::ValueOrThrow() && noexcept(false)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_ValueOrThrowAPIUniversalRef_ReturnsValueOrThrows)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00769`
///
/// ========= ================================================== ===========================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===========================================
///     1     Call the ValueOrThrow() API on an rvalue Result    The returned value of the ValueOrThrow() 
///           instance containing a value, and capture its       API must match the value contained inside
///           return value.                                      the rvalue Result instance.
///     2     Call the ValueOrThrow() API on an rvalue Result    The test-case throws an exception. 
///           instance of type value BUT having an error code.
/// ========= ================================================== ===========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_ValueOrThrowAPIUniversalRef_ReturnsValueOrThrows) {
    int const val = Result<int>(1).ValueOrThrow();
    ASSERT_TRUE(val == 1);

    EXPECT_THROW(Result<int>(TestErrc::another_error).ValueOrThrow(), TestException);
}

#endif  // __cpp_exceptions


/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``CheckError()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::CheckError(G &&e) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_CheckErrorAPI_ReturnsBooleanSuccessAndFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00765`
///
/// ========= ================================================== ==============================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==============================================
///   Setup   Create 3 const Result instances - all of type
///           value, one containing a value and 2 containing
///           2 different test error codes.
///     1     Call the CheckError() API on the Result with a     Check must return FALSE in both cases.
///           value, and pass the 2 test error codes as args.
///     2     Call the CheckError() API on the Result with an    Check must return TRUE when Result error code
///           error code, with both test error codes as args.    is the same as passed API arg, else FALSE.
///     3     Call CheckError() on the third Result with an      Check must return TRUE when Result error code
///           error code, with both test error codes as args.    is the same as passed API arg, else FALSE.
/// ========= ================================================== ==============================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_CheckErrorAPI_ReturnsBooleanSuccessAndFailure) {
    Result<int> const r1(1);
    Result<int> const r2{ErrorCode(TestErrc::some_error)};
    Result<int> const r3{ErrorCode(TestErrc::another_error)};

    bool v1a = r1.CheckError(TestErrc::some_error);
    bool v1b = r1.CheckError(TestErrc::another_error);
    EXPECT_FALSE(v1a);
    EXPECT_FALSE(v1b);

    bool v2a = r2.CheckError(TestErrc::some_error);
    bool v2b = r2.CheckError(TestErrc::another_error);
    EXPECT_TRUE(v2a);
    EXPECT_FALSE(v2b);

    bool v3a = r3.CheckError(TestErrc::some_error);
    bool v3b = r3.CheckError(TestErrc::another_error);
    EXPECT_FALSE(v3a);
    EXPECT_TRUE(v3b);

    // The argument is static_cast'd to the Result's error type, and this is a test
    // where that makes a difference: Using a plain int as check argument for a Result
    // that holds an enum as 'E' type.
    Result<int, ValueEnum> const r11(ValueEnum::first_value);
    bool v11a = r11.CheckError(10);
    bool v11b = r11.CheckError(11);
    EXPECT_TRUE(v11a);
    EXPECT_FALSE(v11b);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``CheckError()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::CheckError(G &&e) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_CheckErrorAPI_ReturnsBooleanSuccessAndFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00865`
///
/// ========= ================================================== ==============================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==============================================
///   Setup   Create 3 const Result instances - all of type
///           void, 1 is default initialized and 2 containing
///           2 different test error codes.
///     1     Call the CheckError() API on the default Result    Check must return FALSE in both cases.
///           instance and pass the 2 test error codes as args.
///     2     Call the CheckError() API on the Result with an    Check must return TRUE when Result error code
///           error code, with both test error codes as args.    is the same as passed API arg, else FALSE.
///     3     Call CheckError() on the third Result with an      Check must return TRUE when Result error code
///           error code, with both test error codes as args.    is the same as passed API arg, else FALSE.
/// ========= ================================================== ==============================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_CheckErrorAPI_ReturnsBooleanSuccessAndFailure) {
    Result<void> const r1;
    Result<void> const r2{ErrorCode(TestErrc::some_error)};
    Result<void> const r3{ErrorCode(TestErrc::another_error)};

    bool v1a = r1.CheckError(TestErrc::some_error);
    bool v1b = r1.CheckError(TestErrc::another_error);
    EXPECT_FALSE(v1a);
    EXPECT_FALSE(v1b);

    bool v2a = r2.CheckError(TestErrc::some_error);
    bool v2b = r2.CheckError(TestErrc::another_error);
    EXPECT_TRUE(v2a);
    EXPECT_FALSE(v2b);

    bool v3a = r3.CheckError(TestErrc::some_error);
    bool v3b = r3.CheckError(TestErrc::another_error);
    EXPECT_FALSE(v3a);
    EXPECT_TRUE(v3b);

    // The argument is static_cast'd to the Result's error type, and this is a test
    // where that makes a difference: Using a plain int as check argument for a Result
    // that holds an enum as 'E' type.
    Result<void, ValueEnum> const r11(ValueEnum::first_value);
    bool v11a = r11.CheckError(10);
    bool v11b = r11.CheckError(11);
    EXPECT_TRUE(v11a);
    EXPECT_FALSE(v11b);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``EmplaceError()`` API when the Result contains a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::EmplaceError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::EmplaceError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTandVoidContainValue_EmplaceErrorAPI_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00744` and :need:`SWS_CORE_00844`
///
/// ========= ================================================== ===============================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===============================================
///   Setup   Create a test error code instance.
///     1     Create a void Result instance that is default      The check for the Result instance containing a
///           initialized, pass the test error code via the      value using HasValue() API must be FALSE.
///           EmplaceError() API and check if it has a value.
///     2     Create a Result instance containing a value, and   The check for the Result instance containing a
///           check if it has a value & the value content.       value using HasValue() API must be TRUE.
///     3     Pass the test error code via the EmplaceError()    The check for the Result instance containing a
///           API and check if it has a value.                   value using HasValue() API must now be FALSE.
/// ========= ================================================== ===============================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTandVoidContainValue_EmplaceErrorAPI_Success) {
    ara::core::Result<void> result_void;
    ara::core::CoreErrc Errc(ara::core::CoreErrc::kInvalidArgument);
    result_void.EmplaceError(Errc);
    EXPECT_EQ(result_void.HasValue(), false);

    ara::core::Result<int> result(3);
    EXPECT_EQ(result.HasValue(), true);
    int tmp = result.Value();
    EXPECT_THAT(tmp, Eq(3));

    result.EmplaceError(Errc);
    EXPECT_EQ(result.HasValue(), false);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``EmplaceError()`` API when the Result contains an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::EmplaceError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultContainsError_EmplaceErrorAPI_PutNewErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00744`
///
/// ========= ================================================== ===============================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===============================================
///   Setup   Create a test error code instance, and 2 integer
///           values representing error codes that are used to
///           initialize a Result instance containing an error.
///     1     Check if the Result has a value.                   The check must return FALSE.
///     2     Check if the error code value inside the Result    The comparison check must be successful.
///           matches the integer used to initialize it.
///     3     Pass the test error code via the EmplaceError()    The check for the Result instance containing a
///           API and check if it has a value.                   value using HasValue() API must now be FALSE.
///     4     Check if the error code value inside the Result    The comparison check must be successful.
///           matches the test error code passed to it.
/// ========= ================================================== ===============================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultContainsError_EmplaceErrorAPI_PutNewErrorSuccess) {
    // Arrange
    int ec_value = 12, support_data = 76;
    ara::core::CoreErrc errc(ara::core::CoreErrc::kInvalidArgument);

    ara::core::Result<int> result{ErrorCode(ec_value, ara::core::GetCoreErrorDomain(), support_data)};
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), ec_value);

    // Act
    result.EmplaceError(errc);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::CoreErrc::kInvalidArgument);
    EXPECT_EQ(result.Error().Value(), static_cast<int>(ara::core::CoreErrc::kInvalidArgument));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialization Result class ``EmplaceError()`` API when the Result contains an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::EmplaceError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoidContainsError_EmplaceErrorAPI_PutNewErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00844`
///
/// ========= ================================================== ===============================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===============================================
///   Setup   Create a test error code instance, and 2 integer
///           values representing error codes used to default
///           initialize a void Result instance with an error.
///     1     Check if the Result has a value.                   The check must return FALSE.
///     2     Check if the error code value inside the Result    The comparison check must be successful.
///           matches the integer used to initialize it.
///     3     Pass the test error code via the EmplaceError()    The check using HasValue() API must be FALSE
///           API and check if it has a value.                   since the Result is of type void.
///     4     Check if the error code value inside the Result    The comparison check must be successful.
///           matches the test error code passed to it.
/// ========= ================================================== ===============================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoidContainsError_EmplaceErrorAPI_PutNewErrorSuccess) {
    // Arrange
    int ec_value = 12, support_data = 76;
    ara::core::CoreErrc errc(ara::core::CoreErrc::kInvalidMetaModelShortname);

    ara::core::Result<void> result{ErrorCode(ec_value, ara::core::GetCoreErrorDomain(), support_data)};
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), ec_value);

    // Act
    result.EmplaceError(errc);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::CoreErrc::kInvalidMetaModelShortname);
    EXPECT_EQ(result.Error().Value(), static_cast<int>(ara::core::CoreErrc::kInvalidMetaModelShortname));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of T and void-specialized Result class ``Swap()`` and ``ara::core::swap()`` APIs.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Swap(Result& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::swap(Result<T, E>& lhs, Result<T, E>& rhs)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Swap(Result& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTAndVoid_SwapAPIs_SwapValueAndErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00745`, :need:`SWS_CORE_00796` and :need:`SWS_CORE_00845`
///
/// ========= ==================================================== ================================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ================================================
///     1     Create 2 Result instances containing values, and     The value contents of the Result instances must
///           call Swap() on the first Result object passing the   be exchanged when checked with Value() API.
///           second Result as argument.
///     2     Call the swap() API by passing both Result objects   The Result instances must once again contain
///           as arguments.                                        their original values after the exchange.
///     3     Create 2 void Result instances containing different  The error code contents of the Result instances
///           error codes and call Swap() on the first Result      must be exchanged when checked with Error() API.
///           object passing the second Result as argument.
/// ========= ==================================================== ================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTAndVoid_SwapAPIs_SwapValueAndErrorSuccess) {
    ara::core::Result<int> r1(6);
    ara::core::Result<int> r2(8);

    r1.Swap(r2);
    EXPECT_EQ(8, r1.Value());
    EXPECT_EQ(6, r2.Value());

    swap(r1, r2);
    EXPECT_EQ(6, r1.Value());
    EXPECT_EQ(8, r2.Value());

    ara::core::Result<void> rVoid1{ErrorCode(ara::core::CoreErrc::kInvalidArgument)};
    ara::core::Result<void> rVoid2{ErrorCode(ara::core::CoreErrc::kInvalidMetaModelPath)};

    rVoid1.Swap(rVoid2);
    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, rVoid1.Error());
    EXPECT_EQ(ara::core::CoreErrc::kInvalidArgument, rVoid2.Error());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``Bind()`` API.
///
/// *Methods under Test:*
///
///     ``ara::core::Result::Bind(F &&f) const -> Result<decltype(f()), E>``
///
///     ``ara::core::Result::Bind(F &&f) const -> decltype(f())``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultValueError_BindAPI_ReturnValueAndResultSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00768`
///
/// ========= ==================================================== ===================================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ===================================================
///   Setup   Create 2 lambda functions that accept an integer
///           and increments by 2 or 3 respectively, and returns
///           the value & a Result wrapping the value.
///     1     Create a Result instance containing a value, and     The returned value from the Bind() API must be
///           call Bind() passing one lambda function. Capture     incremented by 2, and its type must be integer.
///           the return value.
///     2     Create a Result instance containing an error, and    The Bind() API must have no effect since the
///           call Bind() passing both the lambda functions.       Result contains an error, and the final values
///           Capture the return value.                            after the check must still contain the error code.
/// ========= ==================================================== ===================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultValueError_BindAPI_ReturnValueAndResultSuccess) {
    auto returns_int = [](int const& value) -> int { return value + 2; };
    auto returns_result = [](int const& value) -> ara::core::Result<int> { return value + 3; };

    ara::core::Result<int> r1{12};

    auto p1 = r1.Bind(returns_int);
    EXPECT_EQ(14, p1.Value());

    auto q1 = r1.Bind(returns_result);
    EXPECT_EQ(15, q1.Value());

    ara::core::Result<int> r2{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};

    auto p2 = r2.Bind(returns_int);
    EXPECT_EQ(0, p2.Error().Value());
    EXPECT_EQ(76, p2.Error().SupportData());

    auto q2 = r2.Bind(returns_result);
    EXPECT_EQ(0, q2.Error().Value());
    EXPECT_EQ(76, q2.Error().SupportData());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``Bind()`` API.
///
/// *Methods under Test:*
///
///     ``ara::core::Result<void, E>::Bind(F &&f) const -> Result<decltype(f()), E>``
///
///     ``ara::core::Result<void, E>::Bind(F &&f) const -> decltype(f())``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_BindAPI_ReturnValueAndResultSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00870`
///
/// ========= ==================================================== ===================================================
/// Test Step Description                                          Expected Result
/// ========= ==================================================== ===================================================
///   Setup   Create 2 lambda functions that accept no arguments
///           and return a value & a Result wrapping the value.
///     1     Create a void default-initialized Result instance,   The returned value from the Bind() API must be
///           and call Bind() by passing both lambda functions.    equal to the lambda return values, and their types
///           Capture the return values from both calls.           must be integer and Result respectively.
///     2     Create a void Result instance containing an error,   The Bind() API must have no effect since the
///           and call Bind() passing both the lambda functions.   Result contains an error, and the final values
///           Capture their return values.                         after the check must still contain the error code.
/// ========= ==================================================== ===================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_BindAPI_ReturnValueAndResultSuccess) {
    auto returns_int = []() -> int { return 17; };
    auto returns_result = []() -> ara::core::Result<int> { return 3; };

    ara::core::Result<void> r1;

    auto p1 = r1.Bind(returns_int);
    EXPECT_EQ(17, p1.Value());

    auto q1 = r1.Bind(returns_result);
    EXPECT_EQ(3, q1.Value());

    ara::core::Result<void> r2{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};

    auto p2 = r2.Bind(returns_int);
    EXPECT_EQ(0, p2.Error().Value());
    EXPECT_EQ(76, p2.Error().SupportData());

    auto q2 = r2.Bind(returns_result);
    EXPECT_EQ(0, q2.Error().Value());
    EXPECT_EQ(76, q2.Error().SupportData());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``FromValue()`` API using lvalue parameters.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromValue(T const& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultConstRef_FromValueAPI_ReturnValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00731`
///
/// ========= ================================================ ========================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ========================================
///     1     Create an lvalue Result instance by passing an   Check the value contents of both Result 
///           integer value, and another Result from the same  instances using the Value() API - they
///           value passed via the FromValue() API.            must be equal.
///     2     Create an lvalue Result instance containing a    Check the value contents of both Result 
///           value by using the return value from another     instances using the Value() API - they
///           Result, passed via the FromValue() API.          must be equal.
/// ========= ================================================ ========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultConstRef_FromValueAPI_ReturnValueSuccess) {
    int const value = 2;
    ara::core::Result<int> r1(value);
    ara::core::Result<int> r2 = ara::core::Result<int>::FromValue(value);

    EXPECT_EQ(r1.Value(), 2);
    EXPECT_TRUE(r2.HasValue());
    EXPECT_EQ(r2.Value(), 2);

    ara::core::Result<int> r3(4);
    int const value2 = r3.Value();
    ara::core::Result<int> r4 = ara::core::Result<int>::FromValue(value2);

    EXPECT_EQ(4, r3.Value());
    EXPECT_EQ(4, r4.Value());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``FromValue()`` API using rvalue parameters.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromValue(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultUniversalRef_FromValueAPI_ReturnValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00732`
///
/// ========= =================================================== =========================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== =========================================
///     1     Create an rvalue Result instance containing a       Check the value contents of both Result 
///           value by using the return value from another        instances using the Value() API - they
///           Result, passed via the FromValue() API.             must be equal.
///     2     Create an rvalue Result instance by passing an      Check the value contents of both Result 
///           integer value via the FromValue() API, and another  instances using the Value() API - they
///           Result from the same value.                         must be equal.
///     3     Create a const Result instance by passing an        Check the value contents of both Result 
///           integer value, and another Result containing a via  instances using the Value() API - they
///           value by using the return value from the first      must be equal.
///           Result passed via the FromValue() API.
/// ========= =================================================== =========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultUniversalRef_FromValueAPI_ReturnValueSuccess) {
    ara::core::Result<int> r1{2};
    ara::core::Result<int> r2 = ara::core::Result<int>::FromValue(r1.Value());

    EXPECT_EQ(r1.Value(), 2);
    EXPECT_TRUE(r2.HasValue());
    EXPECT_EQ(r2.Value(), 2);

    ara::core::Result<int> r3(4);
    ara::core::Result<int> r4 = ara::core::Result<int>::FromValue(4);

    EXPECT_EQ(4, r3.Value());
    EXPECT_EQ(4, r4.Value());

    Result<int> const r5{2};
    Result<int> r6 = ara::core::Result<int>::FromValue(r5.Value());
    EXPECT_EQ(2, r6.Value());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``FromValue()`` API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::FromValue()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_FromValueAPI_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00831`
///
/// ========= =============================================== ==========================================
/// Test Step Description                                     Expected Result
/// ========= =============================================== ==========================================
///     1     Create a void Result instance by calling the    The check must return TRUE, since a void
///           FromValue() API and check the return value of   Result cannot hold a value by default.
///           the HasValue() API.
/// ========= =============================================== ==========================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_FromValueAPI_Success) {
    ara::core::Result<void> result_void = ara::core::Result<void>::FromValue();
    EXPECT_TRUE(result_void.HasValue());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of T and void specialized Result class ``FromError()`` API using lvalue parameters.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromError(E const& e)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::FromError(E const& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultConstRef_FromErrorAPI_ReturnErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00734` and :need:`SWS_CORE_00834`
///
/// ========= ================================================== =================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =================================================
///     1     Create an error code instance, an lvalue Result    The second Result should contain no value. Check
///           by passing the error code and another Result from  the contained error of the second Result against
///           the first Result's contained error code passed     the error code - they must be equal.
///           via the FromError() API.
///     2     Create an error code instance, a void Result by    The second Result should contain no value. Check
///           passing the error code and another void lvalue     the contained error of the second Result against
///           Result from the first void Result's contained      the error code - they must be equal.
///           error code passed via the FromError() API.
///     3     Create an error code instance from a void Result   The second Result should contain no value. Check
///           having an error, and another lvalue void Result    the contained error of the second Result against
///           from the error code via the FromError() API.       the error code - they must be equal.
/// ========= ================================================== =================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultConstRef_FromErrorAPI_ReturnErrorSuccess) {
    // Test Step 1
    ara::core::ErrorCode const Errc1{TestErrc::some_error};
    ara::core::Result<int> r1{Errc1};
    ara::core::Result<int> r2 = ara::core::Result<int>::FromError(r1.Error());

    EXPECT_EQ(false, r2.HasValue());
    EXPECT_EQ(TestErrc::some_error, r2.Error());

    // Test Step 2
    ara::core::ErrorCode const Errc2{TestErrc::some_error};
    ara::core::Result<void> rVoid1{Errc2};
    ara::core::Result<void> rVoid2 = ara::core::Result<void>::FromError(rVoid1.Error());

    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());

    // Test Step 3
    ara::core::ErrorCode const Errc3{TestErrc::another_error};
    ara::core::Result<void> rVoid3{Errc3};
    ara::core::ErrorCode const Errc4 = rVoid3.Error();
    ara::core::Result<void> rVoid4 = ara::core::Result<void>::FromError(Errc4);

    EXPECT_EQ(false, rVoid4.HasValue());
    EXPECT_EQ(TestErrc::another_error, rVoid4.Error());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of T and void specialized Result class ``FromError()`` API using rvalue parameters.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromError(E const& e)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::FromError(E const& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultUniversalRef_FromErrorAPI_ReturnErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00734` and :need:`SWS_CORE_00834`
///
/// ========= ================================================ =================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ =================================================
///     1     Create an rvalue const Result instance from an   Check the contained error of the second Result 
///           error code and another Result from the first's   against the error code - they must be equal.
///           contained error code via the FromError() API.
///     2     Create an rvalue void Result instance from an    The second Result should contain no value. Check
///           error code and another void Result from the      the contained error of the second Result against
///           first Result error code via the FromError() API. the error code - they must be equal.
/// ========= ================================================ =================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultUniversalRef_FromErrorAPI_ReturnErrorSuccess) {
    Result<int> const r1{(TestErrc::some_error)};
    Result<int> r2 = ara::core::Result<int>::FromError(r1.Error());

    EXPECT_EQ(TestErrc::some_error, r2.Error());

    ara::core::Result<void> rVoid1{TestErrc::some_error};
    ara::core::Result<void> rVoid2 = ara::core::Result<void>::FromError(rVoid1.Error());

    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void specialized Result class being constructed from lvalue and rvalue error codes.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Result(E const& e)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Result(E&& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_ConstructWithError_RvalueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00823` and :need:`SWS_CORE_00824`
///
/// ========= ============================================== =================================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =================================================
///     1     Create a void Result instance from an lvalue   Check for value must be FALSE and check for error 
///           error code and check for a value or error.     must return the used error code.
///     2     Create a void Result instance from an rvalue   Check for value must be FALSE and check for error 
///           error code and check for a value or error.     must return the used error code.
/// ========= ============================================== =================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_ConstructWithError_RvalueSuccess) {
    // Test Step 1
    ara::core::ErrorCode const Errc1{TestErrc::some_error};
    ara::core::Result<void> rVoid1{Errc1};

    EXPECT_EQ(false, rVoid1.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid1.Error());

    // Test Step 2
    ara::core::Result<void> rVoid2{TestErrc::some_error};

    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void specialized Result class copy and move constructors.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Result(Result const& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::Result(Result&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_CopyAndMoveConstruction_Successful)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00825` and :need:`SWS_CORE_00826`
///
/// ========= ============================================== =================================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =================================================
///     1     Create a void Result instance from an rvalue   Check for value must be FALSE and check for error 
///           error code, and a second void Result from the  must return the used error code.
///           first Result. Check for a value or error.
///     2     Create a third void Result instance by moving  Check for value must be FALSE and check for error 
///           the second Result into it. Check for a value   must return the used error code.
///           or error.
/// ========= ============================================== =================================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_CopyAndMoveConstruction_Successful) {
    ara::core::Result<void> rVoid1{TestErrc::some_error};
    ara::core::Result<void> rVoid2{rVoid1};

    EXPECT_EQ(false, rVoid1.HasValue());
    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid1.Error());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());

    ara::core::Result<void> rVoid3(std::move(rVoid2));

    EXPECT_EQ(false, rVoid3.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid3.Error());
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator for equal values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_EqualValuesReturnsTrue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00780`
///
/// ========= ============================================== =================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =================================
///     1     Create a Result instance containing a value    Check for equality must be TRUE.
///           and a second Result from the first. Use the    
///           logical operator== to compare both instances.
/// ========= ============================================== =================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_EqualValuesReturnsTrue) {
    // Arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(lhs);

    // Act + Assert
    ASSERT_TRUE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator for unequal values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_UnequalValuesReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00780`
///
/// ========= ============================================== =================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =================================
///     1     Create a Result instance containing a value    Check for equality must be FALSE.
///           and a second Result with a different value.
///           Use the logical operator== to compare both.
/// ========= ============================================== =================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_UnequalValuesReturnsFalse) {
    // Arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(1);

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator for equal error codes.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_EqualErrorsReturnsTrue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00780`
///
/// ========= ============================================== =================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =================================
///     1     Create a Result instance containing an error   Check for equality must be TRUE.
///           code and a second Result from the first one.
///           Use the logical operator== to compare both.
/// ========= ============================================== =================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_EqualErrorsReturnsTrue) {
    // Arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(lhs);

    // Act + Assert
    ASSERT_TRUE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator for unequal error codes.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_UnequalErrorsReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00780`
///
/// ========= ============================================== ==================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ==================================
///     1     Create a Result instance containing an error   Check for equality must be FALSE.
///           code and a second Result from another error.
///           Use the logical operator== to compare both.
/// ========= ============================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_UnequalErrorsReturnsFalse) {
    // Arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between 2 instances with a value and an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSValueRHSErrorReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00780`
///
/// ========= ============================================== ==================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ==================================
///     1     Create a Result instance containing an error   Check for equality must be FALSE.
///           code, and a second Result holding a value.
///           Use the logical operator== to compare both.
/// ========= ============================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSValueRHSErrorReturnsFalse) {
    // Arrange
    const ara::core::Result<int> lhs(1);
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between 2 instances with an error and a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSValueReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00780`
///
/// ========= ============================================== ==================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ==================================
///     1     Create a Result instance containing a value,   Check for equality must be FALSE.
///           and a second Result containing an error code.
///           Use the logical operator== to compare both.
/// ========= ============================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSValueReturnsFalse) {
    // Arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::some_error});
    const ara::core::Result<int> rhs(1);

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between 2 equal values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_EqualValuesReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00781`
///
/// ========= ============================================= ===================================
/// Test Step Description                                   Expected Result
/// ========= ============================================= ===================================
///     1     Create a Result instance containing a value,  Check for inequality must be FALSE.
///           and a second Result object from the first.
///           Use the logical operator!= to compare both.
/// ========= ============================================= ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_EqualValuesReturnsFalse) {
    // Arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(lhs);

    // Act + Assert
    ASSERT_FALSE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between 2 unequal values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_UnequalValuesReturnsTrue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00781`
///
/// ========= ============================================= ==================================
/// Test Step Description                                   Expected Result
/// ========= ============================================= ==================================
///     1     Create a Result instance containing a value,  Check for inequality must be TRUE.
///           and a second Result with a different value.
///           Use the logical operator!= to compare both.
/// ========= ============================================= ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_UnequalValuesReturnsTrue) {
    // Arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(1);

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between 2 equal error codes.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_EqualErrorsReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00781`
///
/// ========= ============================================ ===================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===================================
///     1     Create a Result object from an error code,   Check for inequality must be FALSE.
///           and a second Result from the first instance.
///           Use the logical operator!= to compare both.
/// ========= ============================================ ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_EqualErrorsReturnsFalse) {
    // Arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(lhs);

    // Act + Assert
    ASSERT_FALSE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between 2 unequal error codes.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_UnequalErrorsReturnsTrue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00781`
///
/// ========= ============================================ ==================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==================================
///     1     Create a Result object from an error code,   Check for inequality must be TRUE.
///           and a second Result from a different error.
///           Use the logical operator!= to compare both.
/// ========= ============================================ ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_UnequalErrorsReturnsTrue) {
    // Arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a value and an error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSErrorReturnsTrue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00781`
///
/// ========= ============================================ ==================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==================================
///     1     Create a Result instance from a value, and   Check for inequality must be TRUE.
///           a second Result from an error code. Use the
///           logical operator!= to compare both.
/// ========= ============================================ ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSErrorReturnsTrue) {
    // Arrange
    const ara::core::Result<int> lhs(1);
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between an error code and a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSValueReturnsTrue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00781`
///
/// ========= ============================================ ==================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==================================
///     1     Create a Result instance from an error code, Check for inequality must be TRUE.
///           and a second Result from a value. Use the
///           logical operator!= to compare both.
/// ========= ============================================ ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSValueReturnsTrue) {
    // Arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::some_error});
    const ara::core::Result<int> rhs(1);

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between a Result instance of type T and T itself.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, T const& value)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultRHSValueSuccessAndFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00782`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create 2 Result instance using different    Check for equality must be TRUE
///           values and 2 integers of the same value.    between the Result instance and
///           Use the logical operator== to compare both, its respective value, else FALSE.
///           Result as RHS and value as LHS operand.
///     2     Create a third Result instance using an     Check for equality must be FALSE.
///           error code, and use the logical operator==
///           to compare it against the integer values.
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultRHSValueSuccessAndFailure) {    
    // Test Step 1 - Arrange
    int val1 = 11;
    int val2 = 1;
    ara::core::Result<int> res1(val1);
    ara::core::Result<int> res2(val2);

    // Act and Assert
    ASSERT_EQ((res1 == val1), true);
    ASSERT_EQ((res1 == val2), false);
    ASSERT_EQ((res2 == val2), true);
    ASSERT_EQ((res2 == val1), false);

    // Test Step 2
    ara::core::Result<int> const res3{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    ASSERT_EQ((res3 == val1), false);
    ASSERT_EQ((res3 == val2), false);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between a type T and a Result instance of T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(T const& value, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSValueRHSResultSuccessAndFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00783`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create 2 Result instance using different    Check for equality must be TRUE
///           values and 2 integers of the same value.    between the Result instance and
///           Use the logical operator== to compare both, its respective value, else FALSE.
///           value as RHS and Result as LHS operand.
///     2     Create a third Result instance using an     Check for equality must be FALSE.
///           error code, and use the logical operator==
///           to compare it against the integer values.
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSValueRHSResultSuccessAndFailure) {
    // Test Step 1 - Arrange
    int val1 = 100;
    int val2 = 25;
    ara::core::Result<int> res1(25);
    ara::core::Result<int> res2(100);

    // Act and Assert
    EXPECT_EQ((val1 == res2), true);
    EXPECT_EQ((val1 == res1), false);
    EXPECT_EQ((val2 == res1), true);
    EXPECT_EQ((val2 == res2), false);

    // Test Step 2
    ara::core::Result<int> const res3{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ((val1 == res3), false);
    EXPECT_EQ((val2 == res3), false);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a Result of type T and different value of T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, T const& value)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSDifferentValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00784`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an integer value and a Result object Check for inequality must be TRUE.
///           using a different value. Use the logical
///           operator!= to compare both, Result as LHS
///           and value as RHS operands respectively.
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSDifferentValueSuccess) {
    // Arrange
    const int rhs = 42;
    const ara::core::Result<int> lhs(rhs + 1);

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a Result instance of T and T itself.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, T const& value)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSSameValueFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00784`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an integer value and a Result object Check for inequality must be FALSE.
///           using the same value. Use the logical
///           operator!= to compare both, Result as LHS
///           and value as RHS operands respectively.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSSameValueFailure) {
    // Arrange
    const int rhs = 42;
    const ara::core::Result<int> lhs(rhs);

    // Act + Assert
    ASSERT_FALSE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a Result instance of E and value T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, T const& value)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultErrorRHSValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00784`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an integer value and a Result object Check for inequality must be TRUE.
///           using an error code. Employ the logical
///           operator!= to compare both, Result as LHS
///           and value as RHS operands respectively.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultErrorRHSValueSuccess) {
    // Arrange
    const int rhs = 42;
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between value T and a Result with different value of T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(T const& value, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSResultDifferentValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00785`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an integer value and a Result object Check for inequality must be TRUE.
///           using a different value. Use the logical
///           operator!= to compare both, value as LHS
///           and Result as RHS operands respectively.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSResultDifferentValueSuccess) {
    // Arrange
    const ara::core::Result<int> rhs(1);
    const int lhs = 2;

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between value T and a Result of same value T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(T const& value, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSResultSameValueFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00785`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an integer value and a Result object Check for inequality must be FALSE.
///           using the same value. Use the logical
///           operator!= to compare both, value as LHS
///           and Result as RHS operands respectively.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSResultSameValueFailure) {
    // Arrange
    const int lhs = 1;
    const ara::core::Result<int> rhs(lhs);

    // Act + Assert
    ASSERT_FALSE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between value T and a Result of error E.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(T const& value, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSResultErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00785`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an integer value and a Result object Check for inequality must be TRUE.
///           using an error code value. Use the logical
///           operator!= to compare both, value as LHS
///           and Result as RHS operands respectively.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSValueRHSResultErrorSuccess) {
    // Arrange
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::another_error});
    const int lhs = 1;

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between a Result of error E and E itself.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultRHSErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00786`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an error code and a Result object    Check for equality must be TRUE.
///           from the same error code value. Use logical
///           operator== to compare both, Result as LHS
///           and error code as RHS operands respectively
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultRHSErrorSuccess) {
    // Arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::another_error};

    // Act + Assert
    ASSERT_TRUE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between a Result of error E and a different error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultRHSDifferentErrorFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00786`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an error code and a Result object    Check for equality must be FALSE.
///           from a different error code. Use logical
///           operator== to compare both, Result as LHS
///           and error code as RHS operands respectively
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultRHSDifferentErrorFailure) {
    // arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::some_error};

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between a Result of Value T and an error E.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(Result<T, E> const& lhs, E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultValueRHSErrorFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00786`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an error code and a Result object    Check for equality must be FALSE.
///           from an integer value. Use the logical
///           operator== to compare both, Result as LHS
///           and error code as RHS operands respectively
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSResultValueRHSErrorFailure) {
    // Arrange
    Result<int> lhs(2);
    ErrorCode rhs{TestErrc::some_error};

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between an error E and a Result of E.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(E const& error, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSResultSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00787`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an error code and a Result object    Check for equality must be TRUE.
///           from the same error code. Use the logical
///           operator== to compare both, error code as
///           LHS and Result as RHS operands respectively
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSResultSuccess) {
    // Arrange
    ErrorCode lhs{TestErrc::another_error};
    Result<int> rhs(ErrorCode{TestErrc::another_error});

    // Act + Assert
    ASSERT_TRUE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between an error E and a Result of different error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(E const& error, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSResultDifferentErrorFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00787`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an error code and a Result object    Check for equality must be FALSE.
///           from a different error code. Use logical
///           operator== to compare both, error code as
///           LHS and Result as RHS operands respectively
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSResultDifferentErrorFailure) {
    // arrange
    ErrorCode lhs{TestErrc::some_error};
    Result<int> rhs(ErrorCode{TestErrc::another_error});

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of equivalence operator between an error E and a Result of value T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(E const& error, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSResultValueFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00787`
///
/// ========= =========================================== ==================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ==================================
///     1     Create an error code and a Result object    Check for equality must be FALSE.
///           from an integer value. Use the logical
///           operator== to compare both, error code as
///           LHS and Result as RHS operands respectively
/// ========= =========================================== ==================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EquivalenceOperator_LHSErrorRHSResultValueFailure) {
    // Arrange
    ErrorCode lhs{TestErrc::some_error};
    Result<int> rhs(2);

    // Act + Assert
    ASSERT_FALSE(lhs == rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a Result of error E and a different error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSDifferentErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00788`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an error code and a Result object    Check for inequality must be TRUE.
///           from a different error code. Use logical
///           operator!= to compare both, Result as LHS
///           and error code as RHS operands respectively
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSDifferentErrorSuccess) {
    // Arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::some_error};

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a Result of error E and the same error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSErrorFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00788`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an error code and a Result object    Check for inequality must be FALSE.
///           from the same error code. Use the logical
///           operator!= to compare both, Result as LHS
///           and error code as RHS operands respectively
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultRHSErrorFailure) {
    // Arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::another_error};

    // Act + Assert
    ASSERT_FALSE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between a Result of value T and an error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(Result<T, E> const& lhs, E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultValueRHSErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00788`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an error code and a Result object    Check for inequality must be TRUE.
///           from an integer value. Use the logical
///           operator!= to compare both, Result as LHS
///           and error code as RHS operands respectively
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSResultValueRHSErrorSuccess) {
    // Arrange
    Result<int> lhs(2);
    ErrorCode rhs{TestErrc::some_error};

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between an error E and a Result with different error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(E const& error, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSResultDifferentErrorSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00789`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an error code and a Result object    Check for inequality must be TRUE.
///           from a different error code. Use logical
///           operator!= to compare both, error code as
///           LHS and Result as RHS operands respectively
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSResultDifferentErrorSuccess) {
    // Arrange
    Result<int> rhs(ErrorCode{TestErrc::another_error});
    ErrorCode lhs{TestErrc::some_error};

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between an error E and a Result with same error code.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(E const& error, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSResultSameErrorFailure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00789`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an error code and a Result object    Check for inequality must be FALSE.
///           from the same error code. Use the logical
///           operator!= to compare both, error code as
///           LHS and Result as RHS operands respectively
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSResultSameErrorFailure) {
    // Arrange
    Result<int> rhs(ErrorCode{TestErrc::another_error});
    ErrorCode lhs{TestErrc::another_error};

    // Act + Assert
    ASSERT_FALSE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of non-equivalence operator between an error code E and a Result with value T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(E const& error, Result<T, E> const& rhs)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSResultValueSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00789`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create an error code and a Result object    Check for inequality must be TRUE.
///           containing an integer value. Use logical
///           operator!= to compare both, error code as
///           LHS and Result as RHS operands respectively
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_NonEquivalenceOperator_LHSErrorRHSResultValueSuccess) {
    // Arrange
    Result<int> rhs(2);
    ErrorCode lhs{TestErrc::some_error};

    // Act + Assert
    ASSERT_TRUE(lhs != rhs);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``EmplaceValue()`` method.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::EmplaceValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_EmplaceValue_ReturnsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00743`
///
/// ========= =========================================== ======================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ======================================
///     1     Create a Result object containing a value,  Check for the value content via
///           and check whether the same value is held.   the Value() API must be equal.
///     2     Store a different integer value inside the  Check for the new value contained
///           Result passed via the EmplaceValue() API.   inside the Result must be equal to
///           Check the contained value.                  the value set via EmplaceValue() API.
/// ========= =========================================== ======================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_EmplaceValue_ReturnsSuccess) {
    ara::core::Result<int> result(3);
    EXPECT_EQ(result.HasValue(), true);
    int tmp = result.Value();
    EXPECT_THAT(tmp, Eq(3));

    result.EmplaceValue(1111);
    EXPECT_EQ(result.HasValue(), true);
    tmp = result.Value();
    EXPECT_THAT(tmp, Eq(1111));
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``EmplaceValue()`` method when Result contains an Error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::EmplaceValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTContainsError_EmplaceValue_ReturnsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00743`
///
/// ========= =========================================== ======================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ======================================
///     1     Create a Result object containing an error, Check for the error content via
///           code and check the contained error value.   the Error() API must be equal.
///     2     Store a different integer value inside the  Check for the new value contained
///           Result passed via the EmplaceValue() API.   inside the Result must be equal to
///           Check the contained value.                  the value set via EmplaceValue() API.
/// ========= =========================================== ======================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTContainsError_EmplaceValue_ReturnsSuccess) {
    // Arrange
    int ec_value = 12, value = 1111, support_data = 76;
    ara::core::Result<int> result{ErrorCode(ec_value, ara::core::GetCoreErrorDomain(), support_data)};

    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), ec_value);

    // Act
    result.EmplaceValue(value);

    // Assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value(), value);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``EmplaceValue()`` method.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::EmplaceValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoidContainsError_EmplaceValue_ReturnsSuccess)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00843`
///
/// ========= =========================================== =====================
/// Test Step Description                                 Expected Result
/// ========= =========================================== =====================
///     1     Create a void Result object containing an   Check must be FALSE.
///           error code and check whether it has a value
///           using the HasValue() method.
///     2     Call the EmplaceValue() API and check if    Check must be TRUE.
///           the Result using the HasValue() method.
/// ========= =========================================== =====================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoidContainsError_EmplaceValue_ReturnsSuccess) {
    // Arrange
    ara::core::Result<void> r{ErrorCode(TestErrc::some_error)};
    ASSERT_FALSE(r.HasValue());

    // Act
    r.EmplaceValue();
    // Assert
    ASSERT_TRUE(r.HasValue());
}

// for SWS_CORE_00733
struct TestTypeFromValue {
    TestTypeFromValue(std::string s, int i) : s_{s}, i_{i} {
    }
    std::string s_;
    int i_;
};

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``FromValue()`` method for value T = user-defined struct when it holds an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTContainsError_FromValue_NewResultKeepsValue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00733`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create a Result with T = custom struct that Check for value must be FALSE and
///           holds an error code and check if it has a   the Result must contain the error
///           value and the contained error.              code used to create it.
///     2     Create a new Result by passing an rvalue    Check for value must be TRUE and
///           instance of the struct via the FromValue()  the Result must contain new values
///           call on the old Result and check its value. passed via the FromValue() call.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTContainsError_FromValue_NewResultKeepsValue) {
    // Arrange
    ara::core::Result<TestTypeFromValue> res{ErrorCode(TestErrc::some_error)};

    // Act
    auto new_res = res.FromValue(std::string{"hi"}, int(42));

    // Assert on res
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);

    // Assert on new_res
    ASSERT_TRUE(new_res.HasValue());
    ASSERT_TRUE(new_res.Value().s_ == std::string{"hi"});
    ASSERT_TRUE(new_res.Value().i_ == 42);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``FromValue()`` method for value T = user-defined struct when it holds a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromValue(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTContainsValue_FromValue_NewResultKeepsValue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00733`
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///     1     Create a Result with T = custom struct that Check for value must be TRUE and
///           holds struct values and check if it has a   the Result must contain the initial
///           value and the contained values.             struct values used to create it.
///     2     Create a new Result by passing an rvalue    Check for value must be TRUE and
///           instance of the struct via the FromValue()  the Result must contain new values
///           call on the old Result and check its value. passed via the FromValue() call.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTContainsValue_FromValue_NewResultKeepsValue) {
    // Arrange
    ara::core::Result<TestTypeFromValue> res{TestTypeFromValue{std::string{"hi"}, int(1)}};

    // Act
    auto new_res = res.FromValue(std::string{"hi again"}, int(42));

    // Assert on res
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value().s_ == std::string{"hi"});
    ASSERT_TRUE(res.Value().i_ == 1);

    // Assert on new_res
    ASSERT_TRUE(new_res.HasValue());
    ASSERT_TRUE(new_res.Value().s_ == std::string{"hi again"});
    ASSERT_TRUE(new_res.Value().i_ == 42);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of **static** ``FromValue()`` method for value T = user-defined struct.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromValue(T const& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::FromValue(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_FromValueStaticAPI_ResultKeepsPassedValue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00731` and :need:`SWS_CORE_00732`
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///     1     Create a Result with T = custom struct from Check for value must be TRUE and
///           calling the static version of FromValue()   the Result must contain the struct
///           API with struct rvalues and check if it has values passed to it via the call to
///           a value and the contained values.           FromValue() method.
///     2     Create a Result with T = custom struct from Check for value must be TRUE and
///           calling the static version of FromValue()   the Result must contain the struct
///           API with struct lvalues and check if it has values passed to it via the call to
///           a value and the contained values.           FromValue() method.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_FromValueStaticAPI_ResultKeepsPassedValue) {
    // Test Step 1 - Arrange + Act
    ara::core::Result<TestTypeFromValue> res1 = ara::core::Result<TestTypeFromValue>::FromValue(std::string{"hi"}, int(42));

    // Assert
    ASSERT_TRUE(res1.HasValue());
    ASSERT_TRUE(res1.Value().s_ == std::string{"hi"});
    ASSERT_TRUE(res1.Value().i_ == 42);

    // Test Step 2 - Arrange + Act
    TestTypeFromValue testObj{std::string{"hello"}, int(100)};
    ara::core::Result<TestTypeFromValue> res2 = ara::core::Result<TestTypeFromValue>::FromValue(testObj);

    // Assert
    ASSERT_TRUE(res2.HasValue());
    ASSERT_TRUE(res2.Value().s_ == std::string{"hello"});
    ASSERT_TRUE(res2.Value().i_ == 100);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``FromError()`` method when a Result instance holds a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTContainsValue_FromError_NewResultKeepsError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00736`
///
/// ========= =========================================== ======================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ======================================
///     1     Create a Result containing an integer value Check for value must be TRUE and
///           and check if it has a value and the value   the Result must contain the value
///           contents.                                   used to create it.
///     2     Create a new Result by calling FromError()  Check for value must be FALSE and
///           on the previous instance and passing an     the new Result must contain the error
///           rvalue error code argument. Check it the    code passed via the FromError() call.
///           new Result has an error and its content.
/// ========= =========================================== ======================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTContainsValue_FromError_NewResultKeepsError) {
    // Arrange
    ara::core::Result<int> res{1};

    // Act
    auto new_res = res.FromError(TestErrc::some_error);

    // Assert on res
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value() == 1);

    // Assert on new_res
    ASSERT_FALSE(new_res.HasValue());
    ASSERT_TRUE(new_res.Error() == TestErrc::some_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``FromError()`` method when a Result instance holds an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultTContainsError_FromError_NewResultKeepsError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00736`
///
/// ========= =========================================== ======================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ======================================
///     1     Create a Result containing an error code    Check for value must be FALSE and
///           and check if it has a value and the error   the Result must contain the error
///           code nts.                                   code used to create it.
///     2     Create a new Result by calling FromError()  Check for value must be FALSE and
///           on the previous instance and passing an     the new Result must contain the error
///           rvalue error code argument. Check it the    code passed via the FromError() call.
///           new Result has a value and its content.
/// ========= =========================================== ======================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultTContainsError_FromError_NewResultKeepsError) {
    // Arrange
    ara::core::Result<int> res{TestErrc::some_error};
    // act
    auto new_res = res.FromError(TestErrc::some_error);

    // Assert on res
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);

    // Assert on new_res
    ASSERT_FALSE(new_res.HasValue());
    ASSERT_TRUE(new_res.Error() == TestErrc::some_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of **static** ``FromError()`` method.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::FromError(E const& e)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::FromError(E&& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_FromErrorStaticAPI_ResultKeepsPassedError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00734` and :need:`SWS_CORE_00735`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create a Result containing an error from    Check for value must be FALSE and
///           calling the static version of FromError()   the Result must contain the error
///           API with an error code rvalue and check if  code value passed to it via the
///           it has a value and its contents.            FromError() API call.
///     2     Create a Result containing an error from    Check for value must be FALSE and
///           calling the static version of FromError()   the Result must contain the error
///           API with an error code lvalue and check if  code value passed to it via the
///           it has a value and its contents.            FromError() API call. 
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_FromErrorStaticAPI_ResultKeepsPassedError) {
    // Test Step 1 - Arrange + Assert
    ara::core::Result<int> res1 = ara::core::Result<int>::FromError(ErrorCode{TestErrc::some_error});

    // Assert
    ASSERT_FALSE(res1.HasValue());
    ASSERT_TRUE(res1.Error() == TestErrc::some_error);

    // Test Step 2 - Arrange + Assert
    ErrorCode testObj{TestErrc::another_error};
    ara::core::Result<int> res2 = ara::core::Result<int>::FromError(testObj);

    // Assert
    ASSERT_FALSE(res2.HasValue());
    ASSERT_TRUE(res2.Error() == TestErrc::another_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class **static** ``FromError()`` method.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::FromError(E const& e)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result< void, E >::FromError(E&& e)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_FromErrorStaticAPI_ResultKeepsPassedError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00834` and :need:`SWS_CORE_00835`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///     1     Create a void Result containing an error by Check for value must be FALSE and
///           calling the static version of FromError()   the Result must contain the error
///           API with an error code rvalue and check if  code value passed to it via the
///           it has a value and its contents.            FromError() API call.
///     2     Create a void Result containing an error by Check for value must be FALSE and
///           calling the static version of FromError()   the Result must contain the error
///           API with an error code lvalue and check if  code value passed to it via the
///           it has a value and its contents.            FromError() API call. 
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_FromErrorStaticAPI_ResultKeepsPassedError) {
    // Test Step 1 - Arrange + Assert
    ara::core::Result<void> res1 = ara::core::Result<void>::FromError(ErrorCode{TestErrc::some_error});

    // Assert
    ASSERT_FALSE(res1.HasValue());
    ASSERT_TRUE(res1.Error() == TestErrc::some_error);

    // Test Step 2 - Arrange + Assert
    ErrorCode testObj{TestErrc::another_error};
    ara::core::Result<void> res2 = ara::core::Result<void>::FromError(testObj);

    // Assert
    ASSERT_FALSE(res2.HasValue());
    ASSERT_TRUE(res2.Error() == TestErrc::another_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of void-specialized Result class ``FromError()`` method when a Result instance holds an error.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result< void, E >::FromError(Args&&... args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultVoid_FromErrorStaticAPI_ResultKeepsError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test, for :need:`SWS_CORE_00836`
///
/// ========= =========================================== ======================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ======================================
///     1     Create a void Result containing             Check for value must be FALSE and
///           an error code and check if it has a value   the void Result must contain
///           and the error code nts.                     the error code used to create it.
///     2     Create a new Result by calling FromError()  Check for value must be FALSE and
///           on the previous instance and passing an     the new void Result must contain
///           rvalue error code argument. Check it the    the error code passed via
///           new void Result has a value and             the FromError() call.
///           its content.
/// ========= =========================================== ======================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultVoid_FromErrorStaticAPI_ResultKeepsError) {
    // Arrange
    ara::core::Result<void> res{TestErrc::some_error};
    // act
    auto new_res = res.FromError(TestErrc::some_error);

    // Assert on res
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);

    // Assert on new_res
    ASSERT_FALSE(new_res.HasValue());
    ASSERT_TRUE(new_res.Error() == TestErrc::some_error);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of on the Copy & Move construction of a non-trivially destructible const type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Result(T const& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_CopyMoveConstructionOfAConstNonTriviallyDestructibleType_ValueIsPreserved)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00725` and :need:`SWS_CORE_00726`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///   Setup   Create 3 Result instances - the first must
///           contain a non-trivial value, the second is
///           created from the first and the third is
///           move constructed from the second.
///     1     Check the value contained inside the first  Check must show equality between
///           Result instance against the passed value.   both operands.
///     2     Check if the second Result instance holds   Check must return TRUE.
///           a value.
///     1     Check the value contained inside the third  Check must show equality between
///           Result instance against the original value. both operands.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_CopyMoveConstructionOfAConstNonTriviallyDestructibleType_ValueIsPreserved) {
    // Arrange + Act
    const ara::core::Result<const std::string> a("Hi");
    ara::core::Result<const std::string> b(a);
    ara::core::Result<const std::string> c(std::move(b));

    // Assert
    // Test Step 1
    ASSERT_TRUE(a.Value() == std::string{"Hi"});
    // Test Step 2
    ASSERT_TRUE(b.HasValue());
    // Test Step 3
    ASSERT_TRUE(c.Value() == std::string{"Hi"});
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of on the Copy & Move construction of a trivially destructible const type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Result(T const& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_CopyMoveConstructionOfATriviallyDestructibleConstType_ValueIsPreserved)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test, for :need:`SWS_CORE_00725` and :need:`SWS_CORE_00726`
///
/// ========= =========================================== ===================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===================================
///   Setup   Create 3 Result instances - the first must
///           contain a trivial value, the second created
///           from the first and the third is created
///           from move construction of the second.
///     1     Check the value contained inside the first  Check must show equality between
///           Result instance against the passed value.   both operands.
///     2     Check if the second Result instance holds   Check must return TRUE.
///           a value.
///     1     Check the value contained inside the third  Check must show equality between
///           Result instance against the original value. both operands.
/// ========= =========================================== ===================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_CopyMoveConstructionOfATriviallyDestructibleConstType_ValueIsPreserved) {
    // Arrange + Act
    const ara::core::Result<const int> a(42);
    ara::core::Result<const int> b(a);
    ara::core::Result<const int> c(std::move(b));

    // Assert
    // Test Step 1
    ASSERT_TRUE(a.Value() == 42);
    // Test Step 2
    ASSERT_TRUE(b.HasValue());
    // Test Step 3
    ASSERT_TRUE(c.Value() == 42);
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of destructor for a non-trivially destructible type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::~Result()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_TrivialityOfDestructorBasedOnT_AZB48577)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_00727` as well as a regression test for AZB #48577.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///   Setup   Create a non-trivially destructible type
///           structure, and create 2 Result instances
///           of this struct type.
///     1     Check if the type is trivially destructible Check must return FALSE, indicating
///           using std::is_trivially_destructible trait. the destructor of the Result objects
///                                                       are also non-trivial.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST(ResultTest, ResultT_TrivialityOfDestructorBasedOnT_AZB48577) {
    // Arrange
    struct NontrivialDestructible {
        int i_;
        NontrivialDestructible() : i_(42) {
        }
        ~NontrivialDestructible() {
        }
    };

    // Act
    // E = std::string is used because it is a non trivial destructible type
    // For non-trivial destructible types, the default destructor becomes non-trivial
    Result<NontrivialDestructible, std::string> a(NontrivialDestructible{});
    Result<NontrivialDestructible, std::string> b(std::move(a));

    // Assert
    static_assert(!std::is_trivially_destructible<NontrivialDestructible>::value, "test type is trivially destructible!");
}

/// @page ResultUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of copy/move assignment of default & un-initialized Result<T> instances.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Result::Result()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(T const& t)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Result::Result(T&& t)
///   :project: ara-core
///   :outline:
///
/// *Test Methods:*
///
///    Test-Case Step 1 - Type-Trait checks:
///
///    .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_TypeTraitChecksForDefaultConstructibleTypeFlavors_AZB63508)
///       :project: ara-core
///
///    Test-Case Steps 2 & 3 - Verification of copy/move assignment with default & un-initialized Result<T> instances:
///
///    .. doxygenfunction:: core_result_ut::TEST(ResultTest, ResultT_SegfaultOnCopyAndMoveAssignment_AZB63508)
///       :project: ara-core
///
///    GoogleTest TYPED_TEST - TYPED_TEST(ResultDefaultConstructibleTest, ResultT_DefaultConstruction)
///
/// *Test Strategy:* This is an equivalence class, requirements-based (:need:`SWS_AUTOSAR_CORETYPES_EXT_222468`) & regression test for Defect AZB #63508.
///
/// **Equivalence Class Partitioning:**
///
///      We partition the range of input-types that a ``Result<T>`` can be instantiated with, for T = default-constructible,
///      into the following equivalence classes/types (for which the test is repeated on) -
///
///      .. doxygenstruct:: NotDefaultConstructible
///        :project: ara-core
///
///      .. doxygenstruct:: TriviallyDefaultConstructible
///        :project: ara-core
///
///      .. doxygenstruct:: NotTriviallyDefaultConstructible
///        :project: ara-core
///
///      .. doxygenstruct:: ThrowingDefaultConstructible
///        :project: ara-core
///
///      .. doxygenstruct:: NonThrowingDefaultConstructible
///        :project: ara-core
///
/// ========= ====================================================== =========================================================
/// Test Step Description                                            Expected Result
/// ========= ====================================================== =========================================================
///   Setup   Create 3 variants of Result instances for each flavor
///           of the default-constructible "T" types - the first
///           variant must have T value-initialized (T{<val>}), the
///           second variant must have T default-initialized (T{}),
///           and the third variant must be uninitialized.
///     1     Verify with the respective type-trait checks that the  The type-trait checks wrapped in static_asserts return
///           equivalence-test types cover all permutations of any   TRUE, else the test would fail in the compilation stage.
///           default-constructible type "T".
///     2     Attempt to copy assign each variant of the created     The copy assignment must be successful for all variants,
///           Result instances into a corresponding test instance.   with no segfault/program abort occuring.
///     3     Attempt to move assign each variant of the created     The move assignment must be successful for all variants,
///           Result instances into a corresponding test instance.   with no segfault/program abort occuring.
/// ========= ====================================================== =========================================================
///
/// @endverbatim
/// @}

// We specifically adopt the verbose approach of writing this test-case instead of using the
// TYPED_TEST approach, since this allows us to link against the TEST() function in sphinx HTML
// docs. The TYPED_TEST approach auto-generates the TEST() cases for each type T, which makes it
// unsuitable to achieve the doc linking since the test-case names are not known beforehand.
TEST(ResultTest, ResultT_SegfaultOnCopyAndMoveAssignment_AZB63508) {
    // All variants of this test for POD-types succeed
    ara::core::Result<int> res_int1{1};
    ara::core::Result<int> res_int2{int()};
    ara::core::Result<int> res_int3{};

    ara::core::Result<int> res_int4 = std::move(res_int1);
    ara::core::Result<int> res_int5 = res_int2;
    ara::core::Result<int> res_int6 = std::move(res_int3);
    static_cast<void>(res_int4);
    static_cast<void>(res_int5);
    static_cast<void>(res_int6);

    // 2 out of 3 variants of this test for non-POD types can be move/copy constructed without issues
    // The 2 variants which succeed are - 
    // ara::core::Result<nonPOD_T> res{nonPOD_T{default_val}}
    // ara::core::Result<nonPOD_T> res{nonPOD_T{}}
    //
    // The third variant which used to segfaults/aborts on copy/move construction is -
    // ara::core::Result<nonPOD_T> res{}
    // This is now fixed with the addition of a ResultStorage<T> constructor that default-initializes T

    // T = ara::core::String
    ara::core::Result<ara::core::String> res_str1{ara::core::String{"Hello World"}};
    ara::core::Result<ara::core::String> res_str2{ara::core::String{}};
    ara::core::Result<ara::core::String> res_str3{};

    ara::core::Result<ara::core::String> res_str4 = std::move(res_str1);
    ara::core::Result<ara::core::String> res_str5 = res_str2;
    ara::core::Result<ara::core::String> res_str6 = res_str3;
    ara::core::Result<ara::core::String> res_str7 = std::move(res_str3);
    static_cast<void>(res_str4);
    static_cast<void>(res_str5);
    static_cast<void>(res_str6);
    static_cast<void>(res_str7);

    // T = ara::core::Vector<ara::core::String>
    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec1{ara::core::Vector<ara::core::String>{"Hello World!"}};
    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec2{ara::core::Vector<ara::core::String>{}};
    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec3{};

    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec4 = res_vec1;
    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec5 = std::move(res_vec2);
    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec6 = res_vec3;
    ara::core::Result<ara::core::Vector<ara::core::String>> res_vec7 = std::move(res_vec3);
    static_cast<void>(res_vec4);
    static_cast<void>(res_vec5);
    static_cast<void>(res_vec6);
    static_cast<void>(res_vec7);

    // T = ara::core::Map<ara::core::String, int>
    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map1{ara::core::Map<ara::core::String, int>{{"Hi", 1}}};
    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map2{ara::core::Map<ara::core::String, int>{}};
    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map3{};

    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map4 = std::move(res_map2);
    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map5 = res_map1;
    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map6 = std::move(res_map3);
    ara::core::Result<ara::core::Map<ara::core::String, int>> res_map7 = res_map3;
    static_cast<void>(res_map4);
    static_cast<void>(res_map5);
    static_cast<void>(res_map6);
    static_cast<void>(res_map7);

    // T = ara::core::Variant<int, char>
    ara::core::Result<ara::core::Variant<int, char>> res_var1{ara::core::Variant<int, char>{1}};
    ara::core::Result<ara::core::Variant<int, char>> res_var2{ara::core::Variant<int, char>{}};
    ara::core::Result<ara::core::Variant<int, char>> res_var3{};

    ara::core::Result<ara::core::Variant<int, char>> res_var4 = std::move(res_var1);
    ara::core::Result<ara::core::Variant<int, char>> res_var5 = res_var2;
    ara::core::Result<ara::core::Variant<int, char>> res_var6 = std::move(res_var3);
    ara::core::Result<ara::core::Variant<int, char>> res_var7 = res_var3;
    static_cast<void>(res_var4);
    static_cast<void>(res_var5);
    static_cast<void>(res_var6);
    static_cast<void>(res_var7);

    // T = std::reference_wrapper<T>, which is a non-default constructible AND trivially-destructible type
    ara::core::Result<std::reference_wrapper<int>> res_refwrap1{};
    ara::core::Result<std::reference_wrapper<int>> res_refwrap2 = res_refwrap1;
    ara::core::Result<std::reference_wrapper<int>> res_refwrap3 = std::move(res_refwrap1);
    static_cast<void>(res_refwrap2);
    static_cast<void>(res_refwrap3);

    // Using the following struct in a default constructed Result instance will lead to a runtime error
    // due to the memory not being allocated for the pointer member in the struct
    // TODO: enable this test once defect in Result is completely fixed
    // struct Breaking {
    //     Breaking() = delete;
    //     Breaking(int j) : m_{new int(j)} {
    //     }
    //     ~Breaking() {
    //         delete m_;
    //     }

    //     int* m_;
    // };

    // ara::core::Result<Breaking> res_break1{};
    // ara::core::Result<Breaking> res_break2 = res_break1;
    // ara::core::Result<Breaking> res_break3 = std::move(res_break1);
    // static_cast<void>(res_break2);
    // static_cast<void>(res_break3);
}

} // namespace core_result_ut

struct NotDefaultConstructible {
    NotDefaultConstructible() = delete;
};

struct TriviallyDefaultConstructible {
    TriviallyDefaultConstructible() = default;
    int i;
};

struct NotTriviallyDefaultConstructible {
    NotTriviallyDefaultConstructible() = default;
    std::string s;
};

struct ThrowingDefaultConstructible {
    ThrowingDefaultConstructible() noexcept(false) {
    }
};

struct NonThrowingDefaultConstructible {
    NonThrowingDefaultConstructible() noexcept {
    }
};

namespace core_result_ut {

TEST(ResultTest, ResultT_TypeTraitChecksForDefaultConstructibleTypeFlavors_AZB63508) {
static_assert(!std::is_default_constructible<NotDefaultConstructible>::value, "NotDefaultConstructible is default constructible!");

static_assert(std::is_default_constructible<TriviallyDefaultConstructible>::value,
              "TriviallyDefaultConstructible is not default constructible!");

static_assert(std::is_trivially_default_constructible<TriviallyDefaultConstructible>::value,
              "TriviallyDefaultConstructible is not trivially default constructible!");

static_assert(!std::is_nothrow_default_constructible<ThrowingDefaultConstructible>::value,
              "ThrowingDefaultConstructible is nothrow default constructible!");

static_assert(std::is_nothrow_default_constructible<NonThrowingDefaultConstructible>::value,
              "NonThrowingDefaultConstructible is not nothrow default constructible!");
}

template <typename T>
class ResultDefaultConstructibleTest : public ::testing::Test {};

using DefaultConstructibleTypeVariants = ::testing::Types<NotDefaultConstructible, TriviallyDefaultConstructible, NotTriviallyDefaultConstructible,
                                                          ThrowingDefaultConstructible, NonThrowingDefaultConstructible>;

TYPED_TEST_SUITE(ResultDefaultConstructibleTest, DefaultConstructibleTypeVariants);

TYPED_TEST(ResultDefaultConstructibleTest, ResultT_DefaultConstruction) {
    // Arrange
    using T = TypeParam;
    ara::core::Result<T> res{};

    // Assert
    ara::core::Result<T> res2 = res;
    ara::core::Result<T> res3 = std::move(res);
    static_cast<void>(res2);
    static_cast<void>(res3);
}

} // namespace core_result_ut

class LifetimeCounterType {
   public:
    LifetimeCounterType() : value_{0} {
        construction_count_ += 1;
    }

    explicit LifetimeCounterType(const int& v) : value_(v) {
        construction_count_ += 1;
    }

    LifetimeCounterType(const LifetimeCounterType& other) : value_(other.value_) {
        construction_count_ += 1;
    }

    LifetimeCounterType(LifetimeCounterType&& other) noexcept : value_(std::move(other.value_)) {
        construction_count_ += 1;
    }

    ~LifetimeCounterType() {
        destruction_count_ += 1;
    }

    void swap(LifetimeCounterType other) {
        std::swap(value_, other.value_);
    }

    static int construction_count_;
    static int destruction_count_;
    int value_;
};

namespace std {
void swap(LifetimeCounterType a, LifetimeCounterType b) {
    a.swap(b);
}
}  // namespace std

int LifetimeCounterType::construction_count_ = 0;
int LifetimeCounterType::destruction_count_ = 0;

class LifetimeCounterError {
   public:
    LifetimeCounterError() : error_{0} {
        construction_count_ += 1;
    }

    explicit LifetimeCounterError(const int& e) : error_(e) {
        construction_count_ += 1;
    }

    LifetimeCounterError(const LifetimeCounterError& other) : error_(other.error_) {
        construction_count_ += 1;
    }

    LifetimeCounterError(LifetimeCounterError&& other) noexcept : error_(std::move(other.error_)) {
        construction_count_ += 1;
    }

    ~LifetimeCounterError() {
        destruction_count_ += 1;
    }

    void swap(LifetimeCounterError other) {
        std::swap(error_, other.error_);
    }

    static int construction_count_;
    static int destruction_count_;
    int error_;
};

namespace std {
void swap(LifetimeCounterError a, LifetimeCounterError b) {
    a.swap(b);
}
}  // namespace std

int LifetimeCounterError::construction_count_ = 0;
int LifetimeCounterError::destruction_count_ = 0;

namespace core_result_ut {

TEST(ResultTest, Result_Construct_CheckLifetime) {
    LifetimeCounterType::construction_count_ = 0;
    LifetimeCounterType::destruction_count_ = 0;

    LifetimeCounterError::construction_count_ = 0;
    LifetimeCounterError::destruction_count_ = 0;

    using Res = Result<LifetimeCounterType, LifetimeCounterError>;

    {
        Res res = Res::FromValue();
        res.EmplaceError();
        res.EmplaceValue();
    }

    ASSERT_TRUE(LifetimeCounterType::construction_count_ == LifetimeCounterType::destruction_count_);
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    {
        Res res = Res::FromError();
        res.EmplaceValue();
        res.EmplaceError();
    }

    ASSERT_TRUE(LifetimeCounterType::construction_count_ == LifetimeCounterType::destruction_count_);
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    LifetimeCounterType::construction_count_ = 0;
    LifetimeCounterType::destruction_count_ = 0;

    LifetimeCounterError::construction_count_ = 0;
    LifetimeCounterError::destruction_count_ = 0;
}

TEST(ResultTest, Result_Swap_CheckLifetime) {
    // arrange
    LifetimeCounterType::construction_count_ = 0;
    LifetimeCounterType::destruction_count_ = 0;

    LifetimeCounterError::construction_count_ = 0;
    LifetimeCounterError::destruction_count_ = 0;

    using Res = Result<LifetimeCounterType, LifetimeCounterError>;

    // act swap result of a value with result of a value
    {
        Res a = Res::FromValue();
        Res b = Res::FromValue();
        a.Swap(b);
    }

    // assert
    ASSERT_TRUE(LifetimeCounterType::construction_count_ == LifetimeCounterType::destruction_count_);
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    // act swap result of a value with result of an error
    {
        Res a = Res::FromValue();
        Res b = Res::FromError();
        a.Swap(b);
    }

    // assert
    ASSERT_TRUE(LifetimeCounterType::construction_count_ == LifetimeCounterType::destruction_count_);
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    // act swap result of an error with result of a value
    {
        Res a = Res::FromError();
        Res b = Res::FromValue();
        a.Swap(b);
    }

    ASSERT_TRUE(LifetimeCounterType::construction_count_ == LifetimeCounterType::destruction_count_);
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    // act swap result of an error with result of an error
    {
        Res a = Res::FromError();
        Res b = Res::FromError();
        a.Swap(b);
    }

    ASSERT_TRUE(LifetimeCounterType::construction_count_ == LifetimeCounterType::destruction_count_);
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);
}

TEST(ResultTest, ResultVoid_Construct_CheckLifetime) {
    LifetimeCounterError::construction_count_ = 0;
    LifetimeCounterError::destruction_count_ = 0;

    using Res = Result<void, LifetimeCounterError>;

    {
        Res res = Res::FromValue();
        res.EmplaceError();
        res.EmplaceValue();
    }

    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    {
        Res res = Res::FromError();
        res.EmplaceValue();
        res.EmplaceError();
    }

    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);
}

TEST(ResultTest, ResultVoid_Swap_CheckLifetime) {
    LifetimeCounterError::construction_count_ = 0;
    LifetimeCounterError::destruction_count_ = 0;

    using Res = Result<void, LifetimeCounterError>;

    // act swap result of a value with result of a value
    {
        Res a = Res::FromValue();
        Res b = Res::FromValue();
        a.Swap(b);
    }

    // assert
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    // act swap result of a value with result of an error
    {
        Res a = Res::FromValue();
        Res b = Res::FromError();
        a.Swap(b);
    }

    // assert
    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    // act swap result of an error with result of a value
    {
        Res a = Res::FromError();
        Res b = Res::FromValue();
        a.Swap(b);
    }

    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);

    // act swap result of an error with result of an error
    {
        Res a = Res::FromError();
        Res b = Res::FromError();
        a.Swap(b);
    }

    ASSERT_TRUE(LifetimeCounterError::construction_count_ == LifetimeCounterError::destruction_count_);
}

} // namespace core_result_ut
