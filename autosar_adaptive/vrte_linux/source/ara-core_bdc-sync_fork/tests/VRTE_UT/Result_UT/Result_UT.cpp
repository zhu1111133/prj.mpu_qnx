//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <type_traits>
#include <memory>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/exception.h"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/utility.h"
#include "ara/core/optional.h"

#include "ara/core/string_view.h"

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

/// @brief Unit Test of class Result
///
/// @defgroup Result_Unit_Test Result Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ResultTest
///     :id: TS_UNIT_RESULT
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_RESULT
///     :tests: SWS_CORE_00711, SWS_CORE_00712, SWS_CORE_00721, SWS_CORE_00722, SWS_CORE_00723, SWS_CORE_00724, SWS_CORE_00741, SWS_CORE_00742, SWS_CORE_00841, SWS_CORE_00842,
///             SWS_CORE_00751, SWS_CORE_00752, SWS_CORE_00851, SWS_CORE_00852, SWS_CORE_00753, SWS_CORE_00759, SWS_CORE_00754, SWS_CORE_00853, SWS_CORE_00755, SWS_CORE_00855,
///             SWS_CORE_00756, SWS_CORE_00757, SWS_CORE_00857, SWS_CORE_00758, SWS_CORE_00858, SWS_CORE_00770, SWS_CORE_00771, SWS_CORE_00772, SWS_CORE_00773, SWS_CORE_00761,
///             SWS_CORE_00762, SWS_CORE_00861, SWS_CORE_00764, SWS_CORE_00763, SWS_CORE_00863, SWS_CORE_00867, SWS_CORE_00767, SWS_CORE_00766, SWS_CORE_00866, SWS_CORE_00769,
///             SWS_CORE_00765, SWS_CORE_00865, SWS_CORE_00744, SWS_CORE_00844, SWS_CORE_00744, SWS_CORE_00844, SWS_CORE_00745, SWS_CORE_00796, SWS_CORE_00845, SWS_CORE_00768,
///             SWS_CORE_00870, SWS_CORE_00731, SWS_CORE_00732, SWS_CORE_00733, SWS_CORE_00831, SWS_CORE_00734, SWS_CORE_00834, SWS_CORE_00735, SWS_CORE_00835, SWS_CORE_00736,
///             SWS_CORE_00836, SWS_CORE_00701, SWS_CORE_00721, SWS_CORE_00801, SWS_CORE_00821, SWS_CORE_00722, SWS_CORE_00723, SWS_CORE_00823, SWS_CORE_00724, SWS_CORE_00824,
///             SWS_CORE_00725, SWS_CORE_00825, SWS_CORE_00726, SWS_CORE_00826, SWS_CORE_00727, SWS_CORE_00827, SWS_CORE_00711, SWS_CORE_00712, SWS_CORE_00811, SWS_CORE_00812,
///             SWS_CORE_00780, SWS_CORE_00781, SWS_CORE_00782, SWS_CORE_00783, SWS_CORE_00784, SWS_CORE_00785, SWS_CORE_00786, SWS_CORE_00787, SWS_CORE_00788, SWS_CORE_00789,
///             SWS_CORE_00743, SWS_CORE_00843, SWS_CORE_00733, SWS_CORE_00732, SWS_CORE_00736, SWS_CORE_00735, SWS_CORE_00835, SWS_CORE_00836, SC_ARA_CORE_Result
///
///     **Test Scope**
///
///     | Verify the behaviour of Result class. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Test Result Overview**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Result_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Result class Static/type-trait properties.
///
/// @endverbatim

TEST(ResultTest, StaticTypeProperties) {
    static_assert(std::is_same<Result<int>::value_type, int>::value, "wrong value_type definition");
    static_assert(std::is_same<Result<int>::error_type, ErrorCode>::value, "wrong error_type definition");

    static_assert(std::is_same<Result<int, long>::value_type, int>::value,
                  "wrong value_type definition");  // NOLINT (runtime/int)
    static_assert(std::is_same<Result<int, long>::error_type, long>::value,
                  "wrong error_type definition");  // NOLINT (runtime/int)

    SUCCEED();
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Converting Constructors.
///
/// @endverbatim

TEST(ResultTest, ConvertingConstructors) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Copy And Move constructors & assignment operators.
///
/// @endverbatim

TEST(ResultTest, CopyAndMove) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class HasValue() API.
///
/// @endverbatim

TEST(ResultTest, HasValue) {
    // static_assert(std::is_constructible<bool, Result<int>>::value, "Result<T> convertible to bool");   // NOTE:
    // automatic using operator bool() doesn't work with clang std::is_constructible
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class HasValue() API.
///
/// @endverbatim

TEST(ResultTest, HasValue_Void) {
    Result<void> const r1;
    Result<void> const r2{ErrorCode(TestErrc::some_error)};

    // bool HasValue() const noexcept
    EXPECT_TRUE(r1.HasValue());
    EXPECT_FALSE(r2.HasValue());

    // explicit operator bool() const noexcept
    EXPECT_TRUE(static_cast<bool>(r1));
    EXPECT_FALSE(static_cast<bool>(r2));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Dereference Operator.
///
/// @endverbatim

TEST(ResultTest, DereferenceOperator) {
    Result<int> const r1(42);

    // T const& operator*() const&
    EXPECT_THAT(*r1, Eq(42));

    // T&& operator*() &&
    auto f = []() -> Result<std::string> { return std::string("foobar"); };
    EXPECT_THAT(*(f()), Eq("foobar"));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Arrow Operator.
///
/// @endverbatim

TEST(ResultTest, ArrowOperator) {
    Result<int> const r1(42);
    const int val = *(r1.operator->());

    EXPECT_THAT(val, Eq(42));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class Dereference Operator.
///
/// @endverbatim

TEST(ResultTest, Dereference_Void) {
    Result<void> const r1;
    *r1;
    SUCCEED();
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Value() method.
///
/// @endverbatim

TEST(ResultTest, Value_test1) {
    Result<int> const r1{2};
    int const v1 = r1.Value();

    EXPECT_THAT(v1, Eq(2));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class Value() method.
///
/// @endverbatim

TEST(ResultTest, Value_ResultHoldsValue_DoseNothing) {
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

TEST(ResultTest, Value_ResultsHoldsError_AbortsProgram) {
    Result<void> const result{ErrorCode{TestErrc::another_error}};
    signal(SIGABRT, &abort_handler);
    // Act & Assert
    ASSERT_EXIT(result.Value(), testing::KilledBySignal(SIGABRT),
                ".*__ value\\(\\) called but NOT a \\(void\\) value.*");
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Value() method.
///
/// @endverbatim

TEST(ResultTest, Value_test2) {
    int v1 = Result<int>(2).Value();
    EXPECT_THAT(v1, Eq(2));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Error() method by copying values.
///
/// @endverbatim

TEST(ResultTest, Error_test1) {
    ara::core::Result<int> const r1{TestErrc::some_error};
    ara::core::ErrorCode const Errc1 = r1.Error();

    EXPECT_EQ(TestErrc::some_error, Errc1);

    ara::core::Result<void> const rVoid1{TestErrc::some_error};
    ara::core::ErrorCode const Errc2 = rVoid1.Error();

    EXPECT_EQ(TestErrc::some_error, Errc2);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Error() method by moving values.
///
/// @endverbatim

TEST(ResultTest, Error_test2) {
    Result<int> r1{ErrorCode(TestErrc::some_error)};
    Result<int> r2(std::move(r1));

    ErrorCode Errc1 = r2.Error();
    EXPECT_EQ(TestErrc::some_error, Errc1);

    ErrorCode Errc11 = Result<int>(ErrorCode(TestErrc::some_error)).Error();
    EXPECT_THAT(Errc11, Eq(TestErrc::some_error));

    ErrorCode Errc2 = Result<void>(ErrorCode(TestErrc::some_error)).Error();
    EXPECT_EQ(TestErrc::some_error, Errc2);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<T> Ok() const& method
///
/// @endverbatim

TEST(ResultTest, OkConstRef_ReturnsValue_Success) {
    // arrange
    Result<int> res(1);

    // act
    ara::core::Optional<int> ok = res.Ok();

    // assert
    ASSERT_THAT(ok, 1);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<T> Ok() const& method
///
/// @endverbatim

TEST(ResultTest, OkConstRef_ReturnsNullopt_Success) {
    // arrange
    Result<int> res(ErrorCode(TestErrc::some_error));

    // act
    ara::core::Optional<int> ok = res.Ok();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<T> Ok() && method
///
/// @endverbatim

TEST(ResultTest, OkRefRef_ReturnsValue_Success) {
    // arrange & act
    ara::core::Optional<int> ok = Result<int>(1).Ok();

    // assert
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<T> Ok() && method
///
/// @endverbatim

TEST(ResultTest, OkRefRef_ReturnsNullopt_Success) {
    // arrange & act
    ara::core::Optional<int> ok = Result<int>(ErrorCode(TestErrc::some_error)).Ok();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<E> Err() const& method
///
/// @endverbatim

TEST(ResultTest, ErrConstRef_ReturnsValue_Success) {
    // arrange
    auto res = Result<int>(ErrorCode(TestErrc::some_error));

    // act
    auto ok = res.Err();

    // assert
    ASSERT_EQ((*ok).Value(), TestErrc::some_error);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<E> Err() const& method
///
/// @endverbatim

TEST(ResultTest, ErrConstRef_ReturnsNullopt_Success) {
    // arrange & act
    auto ok = Result<int>(ErrorCode(TestErrc::some_error)).Err();

    // assert
    ASSERT_EQ((*ok).Value(), TestErrc::some_error);
    ASSERT_TRUE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<E> Err() const& method
///
/// @endverbatim

TEST(ResultTest, ErrRefRef_ReturnsNullopt_Success) {
    // arrange
    auto res = Result<int>(1);

    // act
    auto ok = res.Err();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Optional<E> Err() && method
///
/// @endverbatim

TEST(ResultTest, ErrRefRef_ReturnsValue_Success) {
    // arrange & act
    auto ok = Result<int>(1).Err();

    // assert
    ASSERT_FALSE(static_cast<bool>(ok));
}

// An enum type used as T for Result tests below
enum class ValueEnum {
    first_value = 10,
    second_value = 11,
};

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class ValueOr() method.
///
/// @endverbatim

TEST(ResultTest, ValueOr) {
    Result<int> const r1(42);
    int const v1 = r1.ValueOr(17);
    EXPECT_THAT(v1, Eq(42));

    Result<int> const r2{ErrorCode(TestErrc::some_error)};
    int const v2 = r2.ValueOr(17);
    EXPECT_THAT(v2, Eq(17));

    // The default value is static_cast'd to the Result's value type, and this is a test
    // where that makes a difference: Using a plain int as default value for a Result
    // that holds an enum.
    Result<ValueEnum> const r3{ErrorCode(TestErrc::some_error)};
    ValueEnum v3 = r3.ValueOr(11);
    EXPECT_THAT(v3, Eq(ValueEnum::second_value));

    int const v11 = Result<int>(42).ValueOr(17);
    EXPECT_THAT(v11, Eq(42));

    int const v12 = Result<int>(ErrorCode(TestErrc::some_error)).ValueOr(17);
    EXPECT_THAT(v12, Eq(17));

    ValueEnum const v13 = Result<ValueEnum>(ErrorCode(TestErrc::some_error)).ValueOr(11);
    EXPECT_THAT(v13, Eq(ValueEnum::second_value));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class ValueOr() method.
///
/// @endverbatim

TEST(ResultTest, ValueOr_ResultHoldsValue_NothingHappens) {
    Result<void> const r1;
    r1.ValueOr(42);
    SUCCEED();
}

TEST(ResultTest, ValueOr_ResultHoldsError_NothingHappens) {
    Result<void> const r1(ErrorCode{TestErrc::some_error});
    r1.ValueOr(42);
    SUCCEED();
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class ErrorOr() && method.
///
/// @endverbatim

TEST(ResultTest, ErrorOrRefRef_ReturnsDefaultError_Success) {
    // arrange & act
    auto er = Result<int>(1).ErrorOr(TestErrc::some_error);

    // assert
    ASSERT_EQ(er.Value(), TestErrc::some_error);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class ErrorOr() && method.
///
/// @endverbatim

TEST(ResultTest, ErrorOrRefRef_ReturnsContainedError_Success) {
    // arrange & act
    auto er = Result<int>(TestErrc::some_error).ErrorOr(TestErrc::another_error);

    // assert
    ASSERT_EQ(er.Value(), TestErrc::some_error);
    ASSERT_NE(er.Value(), TestErrc::another_error);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class ErrorOr() method.
///
/// @endverbatim

TEST(ResultTest, ErrorOr_test) {
    ErrorCode const Errc1 = Result<int>(42).ErrorOr(TestErrc::some_error);
    EXPECT_EQ(TestErrc::some_error, Errc1);

    ErrorCode const Errc2 = Result<int>(ErrorCode(TestErrc::some_error)).ErrorOr(TestErrc::another_error);
    EXPECT_EQ(TestErrc::some_error, Errc2);

    Result<int> const r1{ErrorCode(TestErrc::some_error)};
    ErrorCode Errc3 = r1.ErrorOr(TestErrc::another_error);
    EXPECT_EQ(TestErrc::some_error, Errc3);

    Result<int> const r2(2);
    ErrorCode Errc4 = ErrorCode(TestErrc::another_error);
    ErrorCode const Errc5 = r2.ErrorOr(Errc4);
    EXPECT_EQ(TestErrc::another_error, Errc5);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class ErrorOr() method.
///
/// @endverbatim

TEST(ResultTest, ErrorOr_void) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class Resolve() method.
///
/// @endverbatim

TEST(ResultTest, Resolve_Void) {
    Result<void> const r1;
    r1.Resolve([](ErrorCode const&) { return; });
    EXPECT_EQ(true, r1.HasValue());
    SUCCEED();

    ara::core::Result<void> r2{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ(false, r2.HasValue());
    r2.Resolve([](ErrorCode const&) { return; });
    SUCCEED();
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Resolve() method.
///
/// @endverbatim

TEST(ResultTest, Resolve) {
    Result<int> const r1{10};
    EXPECT_EQ(true, r1.HasValue());
    auto value1 = r1.Resolve([](ErrorCode const&) { return 123; });

    EXPECT_EQ(10, value1);

    ara::core::Result<int> r2{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ(false, r2.HasValue());
    auto value2 = r2.Resolve([](ErrorCode const&) { return 123; });

    EXPECT_EQ(123, value2);
}

#if defined(__cpp_exceptions)

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class ValueOrThrow() method using a const reference.
///
/// @endverbatim

TEST(ResultTest, ValueOrThrow_constRef) {
    Result<int> const r1(1);
    int const v1 = r1.ValueOrThrow();
    EXPECT_THAT(v1, Eq(1));

    Result<int> const r2{ErrorCode(TestErrc::some_error)};
    EXPECT_THROW(r2.ValueOrThrow(), TestException);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class ValueOrThrow() method.
///
/// @endverbatim

TEST(ResultTest, ValueOrThrow_Void) {
    Result<void> const r1;
    r1.ValueOrThrow();
    SUCCEED();

    Result<void> const r2{ErrorCode(TestErrc::some_error)};
    EXPECT_THROW(r2.ValueOrThrow(), TestException);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class ValueOrThrow() method by passing rvalue reference.
///
/// @endverbatim

TEST(ResultTest, ValueOrThrow_RvlaueReference_Value) {
    int const val = Result<int>(1).ValueOrThrow();
    ASSERT_TRUE(val == 1);
}

TEST(ResultTest, ValueOrThrow_RvlaueReference_Throw) {
    EXPECT_THROW(Result<int>(TestErrc::another_error).ValueOrThrow(), TestException);
}
#endif  // __cpp_exceptions

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class CheckError() method.
///
/// @endverbatim

TEST(ResultTest, CheckError) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class CheckError() method.
///
/// @endverbatim

TEST(ResultTest, CheckError_Void) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class EmplaceError() method.
///
/// @endverbatim

TEST(ResultTest, Emplace_Error) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class EmplaceError() method with Result class contains an error.
///
/// @endverbatim

TEST(ResultTest, EmplaceError_PutErrorIntoResultSuccessfully_WithResultHasError) {
    // Arrange
    int ec_value = 12, support_data = 76;
    ara::core::Result<int> result{ErrorCode(ec_value, ara::core::GetCoreErrorDomain(), support_data)};
    ara::core::CoreErrc errc(ara::core::CoreErrc::kInvalidArgument);

    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), ec_value);

    // Act
    result.EmplaceError(errc);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::CoreErrc::kInvalidArgument);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialization of Result class EmplaceError() method with Result class contains
///      an error.
///
/// @endverbatim

TEST(ResultTest, EmplaceError_PutErrorIntoResultVoidSuccessfully_WithResultVoidHasError) {
    // Arrange
    int ec_value = 12, support_data = 76;
    ara::core::Result<void> result{ErrorCode(ec_value, ara::core::GetCoreErrorDomain(), support_data)};
    ara::core::CoreErrc errc(ara::core::CoreErrc::kInvalidArgument);

    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error().Value(), ec_value);

    // Act
    result.EmplaceError(errc);

    // Assert
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::CoreErrc::kInvalidArgument);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Swap() method.
///
/// @endverbatim

TEST(ResultTest, Swap) {
    ara::core::Result<int> r1(6);
    ara::core::Result<int> r2(8);

    r1.Swap(r2);
    EXPECT_EQ(8, r1.Value());
    EXPECT_EQ(6, r2.Value());

    swap(r1, r2);
    EXPECT_EQ(6, r1.Value());
    EXPECT_EQ(8, r2.Value());

    ara::core::Result<void> rVoid1;
    ara::core::CoreErrc Errc1(ara::core::CoreErrc::kInvalidArgument);
    rVoid1.EmplaceError(Errc1);
    ara::core::Result<void> rVoid2;
    ara::core::CoreErrc Errc2(ara::core::CoreErrc::kInvalidMetaModelPath);
    rVoid2.EmplaceError(Errc2);

    rVoid1.Swap(rVoid2);
    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, rVoid1.Error());
    EXPECT_EQ(ara::core::CoreErrc::kInvalidArgument, rVoid2.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class Bind() method.
///
/// @endverbatim

TEST(ResultTest, Bind) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class Bind() method.
///
/// @endverbatim

TEST(ResultTest, Bind_void) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class FromValue() method using an lvalue parameter.
///
/// @endverbatim

TEST(ResultTest, FromValue_lval) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class FromValue() method using an rvalue parameter.
///
/// @endverbatim

TEST(ResultTest, FromValue_rval) {
    ara::core::Result<int> r1{2};
    ara::core::Result<int> r2 = ara::core::Result<int>::FromValue(r1.Value());

    EXPECT_EQ(r1.Value(), 2);
    EXPECT_TRUE(r2.HasValue());
    EXPECT_EQ(r2.Value(), 2);

    ara::core::Result<int> r3(4);
    ara::core::Result<int> r4 = ara::core::Result<int>::FromValue(4);

    EXPECT_EQ(4, r3.Value());
    EXPECT_EQ(4, r4.Value());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class FromValue() method.
///
/// @endverbatim

TEST(ResultTest, FromValue_p1) {
    Result<int> const r1{2};
    Result<int> r2 = ara::core::Result<int>::FromValue(r1.Value());
    EXPECT_EQ(2, r2.Value());

    ara::core::Result<int> r_instance = ara::core::Result<int>::FromValue(222);
    EXPECT_EQ(222, *r_instance);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Result class FromValue() method.
///
/// @endverbatim

TEST(ResultTest, FromValue_void) {
    ara::core::Result<void> result_void = ara::core::Result<void>::FromValue();
    EXPECT_TRUE(result_void.HasValue());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class FromError() method using an lvalue parameter.
///
/// @endverbatim

TEST(ResultTest, FromError_lval) {
    ara::core::ErrorCode const Errc1{TestErrc::some_error};
    ara::core::Result<int> r1{Errc1};
    ara::core::Result<int> r2 = ara::core::Result<int>::FromError(r1.Error());

    EXPECT_EQ(false, r2.HasValue());
    EXPECT_EQ(TestErrc::some_error, r2.Error());

    ara::core::ErrorCode const Errc2{TestErrc::some_error};
    ara::core::Result<void> rVoid1{Errc2};
    ara::core::Result<void> rVoid2 = ara::core::Result<void>::FromError(rVoid1.Error());

    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());

    ara::core::ErrorCode const Errc3{TestErrc::another_error};
    ara::core::Result<void> rVoid3{Errc3};
    ara::core::ErrorCode const Errc4 = rVoid3.Error();
    ara::core::Result<void> rVoid4 = ara::core::Result<void>::FromError(Errc4);

    EXPECT_EQ(false, rVoid4.HasValue());
    EXPECT_EQ(TestErrc::another_error, rVoid4.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class FromError() method using an rvalue parameter.
///
/// @endverbatim

TEST(ResultTest, FromError_rval) {
    Result<int> const r1{(TestErrc::some_error)};
    Result<int> r2 = ara::core::Result<int>::FromError(r1.Error());

    EXPECT_EQ(TestErrc::some_error, r2.Error());

    ara::core::Result<void> rVoid1{TestErrc::some_error};
    ara::core::Result<void> rVoid2 = ara::core::Result<void>::FromError(rVoid1.Error());

    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class FromError() method.
///
/// @endverbatim

TEST(ResultTest, FromError_p1) {
    Result<int> const r1{(TestErrc::some_error)};
    Result<int> r2 = ara::core::Result<int>::FromError(r1.Error());

    EXPECT_EQ(TestErrc::some_error, r2.Error());

    ara::core::ErrorCode const Errc1{TestErrc::some_error};
    ara::core::Result<void> rVoid1{Errc1};
    ara::core::Result<void> rVoid2 = ara::core::Result<void>::FromError(rVoid1.Error());

    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of constructing a Result class instance using a lvalue.
///
/// @endverbatim

TEST(ResultTest, Construct_with_lvalue) {
    ara::core::Result<int> r1(1);
    ara::core::Result<int> r2(r1);

    EXPECT_EQ(1, r1.Value());
    EXPECT_EQ(1, r2.Value());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of constructing a void specialized Result class instance.
///
/// @endverbatim

TEST(ResultTest, Construct_with_void_value) {
    ara::core::Result<void> rVoid;
    EXPECT_EQ(true, rVoid.HasValue());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of constructing a Result class instance using a rvalue.
///
/// @endverbatim

TEST(ResultTest, Construct_with_rvalue) {
    ara::core::Result<int> r1(1);
    ara::core::Result<int> r2(2);

    EXPECT_EQ(1, r1.Value());
    EXPECT_EQ(2, r2.Value());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of constructing a Result class instance using an error lvalue.
///
/// @endverbatim

TEST(ResultTest, Construct_with_specfd_error_lvalue) {
    ara::core::ErrorCode const Errc1{TestErrc::some_error};
    ara::core::Result<int> r1{Errc1};

    EXPECT_EQ(false, r1.HasValue());
    EXPECT_EQ(TestErrc::some_error, r1.Error());

    ara::core::ErrorCode const Errc2{TestErrc::some_error};
    ara::core::Result<void> rVoid1{Errc2};

    EXPECT_EQ(false, rVoid1.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid1.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of constructing a Result class instance using an error rvalue.
///
/// @endverbatim

TEST(ResultTest, Construct_with_specfd_error_rvalue) {
    ara::core::Result<int> r1{TestErrc::some_error};

    EXPECT_EQ(false, r1.HasValue());
    EXPECT_EQ(TestErrc::some_error, r1.Error());

    ara::core::Result<void> rVoid1{TestErrc::some_error};

    EXPECT_EQ(false, rVoid1.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid1.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of copy constructor for both T and void specialized Result classes.
///
/// @endverbatim

TEST(ResultTest, Copy_construct) {
    ara::core::Result<int> r1{1};
    ara::core::Result<int> r2{r1};

    EXPECT_EQ(true, r1.HasValue());
    EXPECT_EQ(true, r2.HasValue());
    EXPECT_EQ(1, r1.Value());
    EXPECT_EQ(1, r2.Value());

    ara::core::Result<void> rVoid1{TestErrc::some_error};
    ara::core::Result<void> rVoid2{rVoid1};

    EXPECT_EQ(false, rVoid1.HasValue());
    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid1.Error());
    EXPECT_EQ(TestErrc::some_error, rVoid2.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of move constructor for both T and void specialized Result classes.
///
/// @endverbatim

TEST(ResultTest, Move_construct) {
    ara::core::Result<int> r1{1};
    ara::core::Result<int> r2{r1};
    ara::core::Result<int> r3(std::move(r2));

    EXPECT_EQ(true, r1.HasValue());
    EXPECT_EQ(false, r2.HasValue());  // r2 is moved to r3, hence r2 will not have value
    EXPECT_EQ(true, r3.HasValue());
    EXPECT_EQ(1, r1.Value());
    EXPECT_EQ(1, r3.Value());

    ara::core::Result<void> rVoid1{TestErrc::some_error};
    ara::core::Result<void> rVoid2{rVoid1};
    ara::core::Result<void> rVoid3(std::move(rVoid2));

    EXPECT_EQ(false, rVoid1.HasValue());
    EXPECT_EQ(false, rVoid2.HasValue());
    EXPECT_EQ(false, rVoid3.HasValue());
    EXPECT_EQ(TestErrc::some_error, rVoid1.Error());
    EXPECT_EQ(TestErrc::some_error, rVoid3.Error());
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of destructor for both T and void specialized Result classes.
///
/// @endverbatim

TEST(ResultTest, Dtor) {
    EXPECT_FALSE(std::is_trivially_destructible<ara::core::Result<int>>::value);   // should be ASSERT_TRUE. See 44350
    EXPECT_FALSE(std::is_trivially_destructible<ara::core::Result<void>>::value);  // should be ASSERT_TRUE. See 44350
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the defined type-traits for both T and void specialized Result classes.
///
/// @endverbatim

TEST(ResultTest, Type_Aliases) {
    EXPECT_EQ(true, (std::is_same<ara::core::Result<int>::value_type, int>::value));

    EXPECT_EQ(false, (std::is_same<ara::core::Result<int>::value_type, std::string::value_type>::value));

    EXPECT_EQ(true, (std::is_same<ara::core::Result<void>::value_type, void>::value));

    EXPECT_EQ(false, (std::is_same<ara::core::Result<void>::value_type, std::string::value_type>::value));

    EXPECT_EQ(true, (std::is_same<ara::core::Result<int>::error_type, ara::core::Result<char>::error_type>::value));

    EXPECT_EQ(true, (std::is_same<ara::core::Result<void>::error_type, ara::core::Result<int>::error_type>::value));

    EXPECT_EQ(false, (std::is_same<ara::core::Result<int>::error_type, int>::value));

    EXPECT_EQ(false, (std::is_same<ara::core::Result<void>::error_type, void>::value));
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of equivalence operator of the Result class.
///
/// @endverbatim

TEST(ResultTest, EquivalenceOperator_ReturnsTrue_EqualValues) {
    // arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(lhs);
    // act + assert
    ASSERT_TRUE(lhs == rhs);
}

TEST(ResultTest, EquivalenceOperator_ReturnsFalse_NonEqualValues) {
    // arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(1);
    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

TEST(ResultTest, EquivalenceOperator_ReturnsTrue_EqualErrors) {
    // arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(lhs);
    // act + assert
    ASSERT_TRUE(lhs == rhs);
}

TEST(ResultTest, EquivalenceOperator_ReturnsFalse_NonEqualErrors) {
    // arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});
    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

TEST(ResultTest, EquivalenceOperator_ReturnsFalse_CompValueError) {
    // arrange
    const ara::core::Result<int> lhs(1);
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});
    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

TEST(ResultTest, EquivalenceOperator_ReturnsFalse_CompErrorValue) {
    // arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::some_error});
    const ara::core::Result<int> rhs(1);

    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of non-equivalence operator of the Result class.
///
/// @endverbatim

TEST(ResultTest, NonEquivalenceOperator_ReturnsFalse_EqualValues) {
    // arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(lhs);
    // act + assert
    ASSERT_FALSE(lhs != rhs);
}

TEST(ResultTest, NonEquivalenceOperator_ReturnsTrue_NonEqualValues) {
    // arrange
    const ara::core::Result<int> lhs(42);
    const ara::core::Result<int> rhs(1);
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, NonEquivalenceOperator_ReturnsFalse_EqualErrors) {
    // arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(lhs);
    // act + assert
    ASSERT_FALSE(lhs != rhs);
}

TEST(ResultTest, NonEquivalenceOperator_ReturnsTrue_NonEqualErrors) {
    // arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, NonEquivalenceOperator_ReturnsTrue_CompValueError) {
    // arrange
    const ara::core::Result<int> lhs(1);
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::some_error});
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, EquivalenceOperator_ReturnsTrue_CompErrorValue) {
    // arrange
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::some_error});
    const ara::core::Result<int> rhs(1);

    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Equivalence operator between a Result instance of type T and T itself.
///
/// @endverbatim

TEST(ResultTest, TEquivalenceOperator) {
    ara::core::Result<int> res1(11);
    ara::core::Result<int> res2(1);
    int val1 = 11;
    int val2 = 1;

    EXPECT_EQ((res1 == val1), true);
    EXPECT_EQ((res1 == val2), false);
    EXPECT_EQ((res2 == val2), true);
    EXPECT_EQ((res2 == val1), false);

    ara::core::Result<int> const reserr{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ((reserr == val1), false);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Equivalence operator between a type T and a Result instance of T.
///
/// @endverbatim

TEST(ResultTest, TEquivalenceOperatorInverse) {
    ara::core::Result<int> res1(100);
    ara::core::Result<int> res2(25);
    int val1 = 25;
    int val2 = 100;

    EXPECT_EQ((val1 == res2), true);
    EXPECT_EQ((val1 == res1), false);
    EXPECT_EQ((val2 == res1), true);
    EXPECT_EQ((val2 == res2), false);

    ara::core::Result<int> const reserr{ErrorCode(0, ara::core::GetCoreErrorDomain(), 76)};
    EXPECT_EQ((val1 == reserr), false);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Non-Equivalence operator between a Result instance of type T and T itself.
///
/// @endverbatim

TEST(ResultTest, ResultTNonEquivalenceOperator_ReturnsTrue_ValueInLhsNotEqualTRhs) {
    // arrange
    const int rhs = 42;
    const ara::core::Result<int> lhs(rhs + 1);
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, ResultTNonEquivalenceOperator_ReturnsFalse_ValueInLhsIsEqualTRhs) {
    // arrange
    const int rhs = 42;
    const ara::core::Result<int> lhs(rhs);
    // act + assert
    ASSERT_FALSE(lhs != rhs);
}

TEST(ResultTest, ResultTNonEquivalenceOperator_ReturnsTrue_ErrorInLhsNotEqualTRhs) {
    // arrange
    const int rhs = 42;
    const ara::core::Result<int> lhs(ErrorCode{TestErrc::another_error});
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Non-Equivalence operator between a type T and a Result instance of T.
///
/// @endverbatim

TEST(ResultTest, TResultNonEquivalenceOperator_ReturnsTrue_TInLhsNotEqualValueInRhs) {
    // arrange
    const ara::core::Result<int> rhs(1);
    const int lhs = 2;
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, TResultNonEquivalenceOperator_ReturnsFalse_TInLhsIsEqaulValueInRhs) {
    // arrange
    const ara::core::Result<int> rhs(1);
    const int lhs = 1;
    // act + assert
    ASSERT_FALSE(lhs != rhs);
}

TEST(ResultTest, TResultNonEquivalenceOperator_ReturnsTrue_TInLhsIsNotEqualErrorInRhs) {
    // arrange
    const ara::core::Result<int> rhs(ErrorCode{TestErrc::another_error});
    const int lhs = 1;
    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Equivalence operator between a Result instance and associated ErrorCode.
///
/// @endverbatim

TEST(ResultTest, ErrorEEquivalenceOperator_ReturnsTrue_ErrorInLhsIsEqualErrorRhs) {
    // arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::another_error};

    // act + assert
    ASSERT_TRUE(lhs == rhs);
}

TEST(ResultTest, ErrorEEquivalenceOperator_ReturnsFalse_ErrorInLhsNotEqualErrorRhs) {
    // arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::some_error};

    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

TEST(ResultTest, ErrorEEquivalenceOperator_ReturnsFalse_ValueInLhsNotEqualErrorRhs) {
    // arrange
    Result<int> lhs(2);
    ErrorCode rhs{TestErrc::some_error};

    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Equivalence operator between an ErrorCode and Result instance constructed using the
///      same.
///
/// @endverbatim

TEST(ResultTest, EErrorEquivalenceOperator_ReturnsTrue_LhsErrorEqualsErrorInRhs) {
    // arrange
    ErrorCode lhs{TestErrc::another_error};
    Result<int> rhs(ErrorCode{TestErrc::another_error});

    // act + assert
    ASSERT_TRUE(lhs == rhs);
}

TEST(ResultTest, EErrorEquivalenceOperator_ReturnsFalse_LhsErrorNotEqualsErrorInRhs) {
    // arrange
    ErrorCode lhs{TestErrc::some_error};
    Result<int> rhs(ErrorCode{TestErrc::another_error});

    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

TEST(ResultTest, EErrorEquivalenceOperator_ReturnsFalse_LhsErrorNotEqualsValueInRhs) {
    // arrange
    ErrorCode lhs{TestErrc::some_error};
    Result<int> rhs(2);

    // act + assert
    ASSERT_FALSE(lhs == rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Non-Equivalence operator between a Result instance and associated ErrorCode.
///
/// @endverbatim

TEST(ResultTest, EErrorNonEquivalenceOperator_ReturnsTrue_ErrorInLhsNotEqualsRhsError) {
    // arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::some_error};

    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, EErrorNonEquivalenceOperator_ReturnsFalse_ErrorInLhsIsEqualErrorInRhs) {
    // arrange
    Result<int> lhs(ErrorCode{TestErrc::another_error});
    ErrorCode rhs{TestErrc::another_error};

    // act + assert
    ASSERT_FALSE(lhs != rhs);
}

TEST(ResultTest, EErrorNonEquivalenceOperator_ReturnsTrue_ValueInLhIsNotEqualsErrorInRhs) {
    // arrange
    Result<int> lhs(2);
    ErrorCode rhs{TestErrc::some_error};

    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Non-Equivalence operator between an ErrorCode and Result instance constructed using
///      the same.
///
/// @endverbatim

TEST(ResultTest, ErrorENonEquivalenceOperator_ReturnsTrue_ErrorInLhsNotEqualsRhsError) {
    // arrange
    Result<int> rhs(ErrorCode{TestErrc::another_error});
    ErrorCode lhs{TestErrc::some_error};

    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

TEST(ResultTest, ErrorENonEquivalenceOperator_ReturnsFalse_ErrorInLhsIsEqualErrorInRhs) {
    // arrange
    Result<int> rhs(ErrorCode{TestErrc::another_error});
    ErrorCode lhs{TestErrc::another_error};

    // act + assert
    ASSERT_FALSE(lhs != rhs);
}

TEST(ResultTest, ErrorENonEquivalenceOperator_ReturnsTrue_ValueInLhIsNotEqualsErrorInRhs) {
    // arrange
    Result<int> rhs(2);
    ErrorCode lhs{TestErrc::some_error};

    // act + assert
    ASSERT_TRUE(lhs != rhs);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class EmplaceValue() method.
///
/// @endverbatim

TEST(ResultTest, EmplaceValue) {
    ara::core::Result<int> result(3);
    EXPECT_EQ(result.HasValue(), true);
    int tmp = result.Value();
    EXPECT_THAT(tmp, Eq(3));

    result.EmplaceValue(1111);
    EXPECT_EQ(result.HasValue(), true);
    tmp = result.Value();
    EXPECT_THAT(tmp, Eq(1111));

    ara::core::Result<void> result_void{ErrorCode(TestErrc::some_error)};
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Result class EmplaceValue() method when Result contains an Error.
///
/// @endverbatim

TEST(ResultTest, EmplaceValue_PutValueIntoResult_WithResultHasError) {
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

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | EmplaceValue method changes the value of ara::core::Result
///
/// @endverbatim

TEST(ResultTest, Emplacevalue_ResultHasValue) {
    ara::core::Result<void> r{ErrorCode(TestErrc::some_error)};
    ASSERT_FALSE(r.HasValue());
    r.EmplaceValue();
    ASSERT_TRUE(r.HasValue());
}

// for SWS_CORE_00733
struct TestTypeFromValue {
    TestTypeFromValue(std::string s, int i) : s_{s}, i_{i} {
    }
    std::string s_;
    int i_;
};

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | FromValue creates a new Result instance containing a value
///
/// @endverbatim

TEST(ResultTest, SWS_CORE_00733_FromValue_FromRValueReference_ResultKeepsError) {
    // arrange
    ara::core::Result<TestTypeFromValue> res{ErrorCode(TestErrc::some_error)};

    // act
    auto new_res = res.FromValue(std::string{"hi"}, int(42));

    // assert on res
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);

    // assert on new_res
    ASSERT_TRUE(new_res.HasValue());
    ASSERT_TRUE(new_res.Value().s_ == std::string{"hi"});
    ASSERT_TRUE(new_res.Value().i_ == 42);
}

TEST(ResultTest, SWS_CORE_00733_FromValue_FromRValueReference_ResultKeepsValue) {
    // arrange
    ara::core::Result<TestTypeFromValue> res{TestTypeFromValue{std::string{"hi"}, int(1)}};

    // act
    auto new_res = res.FromValue(std::string{"hi again"}, int(42));

    // assert on res
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value().s_ == std::string{"hi"});
    ASSERT_TRUE(res.Value().i_ == 1);

    // assert on new_res
    ASSERT_TRUE(new_res.HasValue());
    ASSERT_TRUE(new_res.Value().s_ == std::string{"hi again"});
    ASSERT_TRUE(new_res.Value().i_ == 42);
}

TEST(ResultTest, SWS_CORE_00733_FromValue_FromRValueReference_ResultIsTemporary) {  // arrange + act
    ara::core::Result<TestTypeFromValue> res =
        ara::core::Result<TestTypeFromValue>::FromValue(std::string{"hi"}, int(42));

    // assert
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value().s_ == std::string{"hi"});
    ASSERT_TRUE(res.Value().i_ == 42);
}

/// @addtogroup Result_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | FormError creates a new Result instance containing a error
///
/// @endverbatim

TEST(ResultTest, SWS_CORE_00736_FromError_FromRValueReference_ResultKeepsValue) {
    // arrange
    ara::core::Result<int> res{1};

    // act
    auto new_res = res.FromError(TestErrc::some_error);

    // assert on res
    ASSERT_TRUE(res.HasValue());
    ASSERT_TRUE(res.Value() == 1);

    // assert on new_res
    ASSERT_FALSE(new_res.HasValue());
    ASSERT_TRUE(new_res.Error() == TestErrc::some_error);
}

TEST(ResultTest, SWS_CORE_00736_FromError_FromRValueReference_ResultKeepsError) {
    // arrange
    ara::core::Result<int> res{TestErrc::some_error};
    // act
    auto new_res = res.FromError(TestErrc::some_error);

    // assert on res
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);

    // assert on new_res
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);
}

TEST(ResultTest, SWS_CORE_00736_FromError_FromRValueReference_ResultIsTemporary) {
    // arrange + assert
    ara::core::Result<int> res = ara::core::Result<int>::FromError(TestErrc::some_error);

    // assert
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);
}

TEST(ResultTest, SWS_CORE_00836_FromError_FromRValueReference_ResultIsTemporary) {
    // arrange + assert
    ara::core::Result<void> res = ara::core::Result<void>::FromError(TestErrc::some_error);

    // assert
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);
}

TEST(ResultTest, SWS_CORE_00735_FromError_FromRValueReference_ResultIsTemporary) {
    // arrange + assert
    ara::core::Result<int> res = ara::core::Result<int>::FromError(ErrorCode{TestErrc::some_error});

    // assert
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);
}

TEST(ResultTest, SWS_CORE_00835_FromError_FromRValueReference_ResultIsTemporary) {
    // arrange + assert
    ara::core::Result<void> res = ara::core::Result<void>::FromError(ErrorCode{TestErrc::some_error});

    // assert
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.Error() == TestErrc::some_error);
}

TEST(ResultTest, Result_ValueIsPreserved_CopyMoveConstructionOfAConstNonTriviallyDestructibleType) {
    const ara::core::Result<const std::string> a("Hi");
    ara::core::Result<const std::string> b(a);
    ara::core::Result<const std::string> c(std::move(b));
    ASSERT_TRUE(a.Value() == std::string{"Hi"});
    ASSERT_TRUE(b.HasValue());  // should be ASSERT_FALSE. WI 44350
    ASSERT_TRUE(c.Value() == std::string{"Hi"});
}


TEST(ResultTest, Result_ValueIsPreserved_CopyMoveConstructionOfATriviallyDestructibleConstType) {
    const ara::core::Result<const int> a(42);
    ara::core::Result<const int> b(a);
    ara::core::Result<const int> c(std::move(b));
    ASSERT_TRUE(a.Value() == 42);
    ASSERT_FALSE(b.HasValue());
    ASSERT_TRUE(c.Value() == 42);
}
