//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <tuple>

#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ban_heap.h"
#include "ara/core/initialization.h"

template <typename TestType>
void TestResultClass() {
// Class Result Public APIs
    using ara::core::CoreErrc;
    using ResultType = ara::core::Result<TestType>;
// FromValue
    // static Result FromValue(T const& t)
    {
        TestType const test_val{};
        ResultType out_res = ResultType::FromValue(test_val);
    }
    // static Result FromValue(T&& t)
    {
        ResultType out_res = ResultType::FromValue(TestType{});
    }
    // static Result FromValue(Args&&... args)
    {
        ara::core::Result<std::tuple<std::string, TestType>> out_res = ara::core::Result<std::tuple<std::string, TestType>>::FromValue(std::string{"hi"}, TestType{});
    }

// FromError

    // static Result FromError(E const& e)
    {
        const ara::core::ErrorCode error(CoreErrc::kInvalidArgument);
        ResultType out_res = ResultType::FromError(error);
    }
    // static Result FromError(E&& e)
    {
        ara::core::ErrorCode error(CoreErrc::kInvalidArgument);
        ResultType out_res = ResultType::FromError(std::move(error));
    }
    // static Result FromError(Args&&... args)
    {
        auto out_res = ResultType::FromError(CoreErrc::kInvalidArgument);
    }

// Constructors

    // Result() noexcept
    {
        ResultType result;
    }
    // Result(T const& t)
    {
        TestType const test_val{};
        ResultType result{test_val};
    }
    // Result(T&& t)
    {
        ResultType result{TestType{}};
    }
    // explicit Result(E const& e)
    {
        const ara::core::ErrorCode error_code(CoreErrc::kInvalidArgument);
        ResultType result(error_code);
    }
    // explicit Result(E&& e)
    {
        ResultType const result{CoreErrc::kInvalidArgument};
    }
    // Result(Result const& other)
    {
        const ResultType result_type{TestType{}};
        ResultType out_result_type{result_type};
        const ResultType result_error{CoreErrc::kInvalidArgument};
        ResultType out_result_error{result_error};
    }
    // Result(Result&& other) noexcept
    {
        ResultType result_type{std::move(ResultType())};
        ResultType result_error{std::move(ResultType(CoreErrc::kInvalidArgument))};
    }

// Operator=

    // Result& operator=(Result const& /*other*/)
    {
        // both instances hold values
        ResultType result_type_a{TestType{}};
        ResultType result_type_b{TestType{}};
        // self assign
        result_type_a = result_type_a;
        // copy assign val
        result_type_b = result_type_a;

        // both instances hold errors
        const ResultType result_error_a{CoreErrc::kInvalidArgument};
        ResultType result_error_b{CoreErrc::kInvalidArgument};
        // self assign
        result_error_b = result_error_b;
        // copy assign err
        result_error_b = result_error_a;

        // cross-assign
        ResultType result_type_c{TestType{}};
        ResultType result_error_c{CoreErrc::kInvalidArgument};
        result_type_c = result_error_c;

        ResultType result_type_d{TestType{}};
        ResultType result_error_d{CoreErrc::kInvalidArgument};
        result_error_d = result_type_d;
    }

    // Result& operator=(Result&& /*other*/) noexcept
    {
        // both instances hold values
        ResultType result_type_a{TestType{}};
        ResultType result_type_b{TestType{}};
        // self assign
        result_type_a = std::move(result_type_a);
        // move assign val
        result_type_b = std::move(result_type_a);

        // both instances hold errors
        ResultType result_error_a{CoreErrc::kInvalidArgument};
        ResultType result_error_b{CoreErrc::kInvalidArgument};
        // self assign
        result_error_a = std::move(result_error_a);
        // move assign err
        result_error_b = std::move(result_error_a);

        // cross-assign
        ResultType result_type_c{TestType{}};
        ResultType result_error_c{CoreErrc::kInvalidArgument};
        result_type_c = std::move(result_error_c);

        ResultType result_type_d{TestType{}};
        ResultType result_error_d{CoreErrc::kInvalidArgument};
        result_error_d = std::move(result_type_d);
    }

// EmplaceValue
// EmplaceError

    // void EmplaceValue(Args&&... args)
    // void EmplaceError(Args&&... args)
    {
        ResultType result_type_a{TestType{}};
        result_type_a.EmplaceValue(TestType{});
        result_type_a.EmplaceError(CoreErrc::kInvalidMetaModelShortname);
        result_type_a.EmplaceValue(TestType{});

        ResultType result_type_b{CoreErrc::kInvalidMetaModelShortname};
        result_type_b.EmplaceError(CoreErrc::kInvalidMetaModelPath);
        result_type_b.EmplaceValue(TestType{});
        result_type_b.EmplaceError(CoreErrc::kInvalidArgument);
    }

// Swap

    // void Swap(Result& other) noexcept
    {
        // value <-> value swap
        ResultType result1{TestType{}};
        ResultType result2{TestType{}};
        result1.Swap(result2);

        // error <-> value swap
        ResultType result3{CoreErrc::kInvalidMetaModelShortname};
        result3.Swap(result1);

        // value <-> error swap
        ResultType result4{CoreErrc::kInvalidArgument};
        result2.Swap(result4);

        // error <-> error swap
        ResultType result5{CoreErrc::kInvalidArgument};
        ResultType result6{CoreErrc::kInvalidMetaModelPath};
        result5.Swap(result6);
    }

// Operator bool()

    // explicit operator bool() const noexcept
    {
        const ResultType result{TestType{}};
        bool output = static_cast<bool>(result);
    }

// HasValue

    // bool HasValue() const noexcept
    {
        const ResultType result{TestType{}};
        bool output = result.HasValue();
    }

// Operator*

    // T const& operator*() const&
    {
        const ResultType result{TestType{}};
        const auto out_res = *result;
    }
    // T&& operator*() &&
    {
        ResultType result{TestType{}};
        auto out_res = *std::move(result);
    }

// Operator->

    // T const* operator->() const
    {
        ResultType result{TestType{}};
        const auto out_res = result.operator->();
    }

// Value

    // T const& Value() const&
    {
        const ResultType result{TestType{}};
        const auto& out_res = result.Value();
    }
    // T&& Value() &&
    {
        ResultType result{TestType{}};
        auto&& out_res = std::move(result).Value();
    }

// Error

    // E const& Error() const&
    {
        const ResultType result{CoreErrc::kInvalidArgument};
        const auto& out_res = result.Error();
    }
    // E&& Error() &&
    {
        ResultType result{CoreErrc::kInvalidArgument};
        auto&& out_res = std::move(result).Error();
    }

// Ok

    // Optional<T> Ok() const&
    {
        const ResultType result{TestType{}};
        auto ok = result.Ok();
    }
    // Optional<T> Ok() &&
    {
        auto ok = ResultType(TestType{}).Ok();
    }

// Err

    // Optional<E> Err() const&
    {
        const ResultType result{CoreErrc::kInvalidArgument};
        auto Error = result.Err();
    }
    // Optional<E> Err() &&
    {
        auto Error = ResultType(CoreErrc::kInvalidArgument).Err();
    }

// ValueOr

    // T ValueOr(U&& defaultValue) const&
    {
        const ResultType result{TestType{}};
        result.ValueOr(TestType{});
    }
    // T ValueOr(U&& defaultValue) &&
    {
        auto out_res = ResultType(TestType{}).ValueOr(TestType{});
    }

// ErrorOr

    // E ErrorOr(G&& defaultError) const&
    {
        ResultType const result_type{TestType{}};
        ResultType const result_error{CoreErrc::kInvalidArgument};
        auto out_error_a = result_type.ErrorOr(CoreErrc::kInvalidMetaModelPath);
        auto out_error_b = result_error.ErrorOr(CoreErrc::kInvalidMetaModelPath);
    }
    // E ErrorOr(G&& defaultError) &&
    {
        auto out_error_a = ResultType(TestType{}).ErrorOr(CoreErrc::kInvalidMetaModelPath);
        auto out_error_b = ResultType(CoreErrc::kInvalidArgument).ErrorOr(CoreErrc::kInvalidMetaModelPath);
    }

// CheckError

    // bool CheckError(G&& e) const
    {
        ResultType const result{CoreErrc::kInvalidArgument};
        bool out_res = result.CheckError(CoreErrc::kInvalidArgument);
    }
#if defined(__cpp_exceptions)
// ValueOrThrow

    // T const& ValueOrThrow() const& noexcept(false)
    {
        const ResultType result{TestType{}};
        const auto out_res = result.ValueOrThrow();
    }
    // T&& ValueOrThrow() && noexcept(false)
    {
        auto out_res_type = ResultType(TestType{}).ValueOrThrow();
    }
#endif

// Resolve

    // T Resolve(F&& f) const
    {
        const ResultType result{TestType{}};
        auto value1 = result.Resolve([](ara::core::ErrorCode const&) { return TestType{}; });
    }

// Bind

    // auto Bind(F&& f) const -> decltype(f(Value()))
    {
        auto returns_result = [](TestType const&) -> ResultType { return TestType{}; };
        ResultType result{TestType{}};
        auto out_res = result.Bind(returns_result);
    }
    // auto Bind(F&& f) const -> Result<decltype(f(Value())), E>
    {
        auto returns_TestType = [](TestType const&) -> TestType { return TestType{}; };
        ResultType result{TestType{}};
        auto out_res = result.Bind(returns_TestType);
    }

// Non-member APIs
// swap

    // void swap(Result<T, E>& lhs, Result<T, E>& rhs) noexcept(noexcept(lhs.Swap(rhs)))
    {
        ResultType result_type_a{TestType{}};
        ResultType result_type_b{TestType{}};
        ResultType result_error_a{CoreErrc::kInvalidMetaModelPath};
        ResultType result_error_b{CoreErrc::kInvalidMetaModelPath};
        // swap self value
        ara::core::swap(result_type_a, result_type_a);
        // swap values
        ara::core::swap(result_type_a, result_type_b);
        // swap self error
        ara::core::swap(result_error_a, result_error_a);
        // swap errors
        ara::core::swap(result_error_a, result_error_b);
        // swap lhs = val, rhs = err
        ara::core::swap(result_type_a, result_error_a);
        // swap lhs = err, rhs = val
        ara::core::swap(result_error_b, result_type_b);
    }
}

void TestComparisonOperators() {
    using ResultType = ara::core::Result<int>;
    using ara::core::CoreErrc;
// Non-member APIs
// Operator==

    // bool operator==(Result<T, E> const& lhs, Result<T, E> const& rhs)
    {
        const ResultType lhs_a(42);
        const ResultType rhs_a(lhs_a);
        bool out_res_a = (lhs_a == rhs_a);

        const ResultType lhs_b(42);
        const ResultType rhs_b(1);
        bool out_res_b = (lhs_b == rhs_b);

        const ResultType lhs_c(CoreErrc::kInvalidArgument);
        const ResultType rhs_c(lhs_c);
        bool out_res_c = (lhs_c == rhs_c);

        const ResultType lhs_d(CoreErrc::kInvalidArgument);
        const ResultType rhs_d(CoreErrc::kInvalidMetaModelPath);
        bool out_res_d = (lhs_d == rhs_d);

        const ResultType lhs_e(1);
        const ResultType rhs_e(CoreErrc::kInvalidArgument);
        bool out_res_e = (lhs_e == rhs_e);
    }
    // bool operator==(Result<T, E> const& lhs, T const& value)
    {
        const ResultType lhs{1};
        const int value{1};
        bool out_res = (lhs == value);
    }
    // bool operator==(T const& value, Result<T, E> const& rhs)
    {
        const int value{1};
        const ResultType rhs{1};
        bool out_res = (value == rhs);
    }
    // bool operator==(Result<T, E> const& lhs, E const& error)
    {
        const ResultType lhs{(CoreErrc::kInvalidArgument)};
        const ara::core::ErrorCode error{CoreErrc::kInvalidArgument};
        bool out_res = (lhs == error);
    }
    // bool operator==(E const& error, Result<T, E> const& rhs)
    {
        const ResultType rhs{(CoreErrc::kInvalidArgument)};
        const ara::core::ErrorCode error{CoreErrc::kInvalidArgument};
        bool out_res = (error == rhs);
    }

// Operator!=

    // bool operator!=(Result<T, E> const& lhs, Result<T, E> const& rhs)
    {
        const ResultType lhs{1};
        const ResultType rhs{2};
        bool out_res = (lhs != rhs);
    }
    // bool operator!=(Result<T, E> const& lhs, T const& value)
    {
        const ResultType lhs{1};
        const int value{2};
        bool out_res = (lhs != value);
    }
    // bool operator!=(T const& value, Result<T, E> const& rhs)
    {
        const int value{1};
        const ResultType rhs{2};
        bool out_res = (value != rhs);
    }
    // bool operator!=(Result<T, E> const& lhs, E const& error)
    {
        const ResultType lhs{(CoreErrc::kInvalidArgument)};
        const ara::core::ErrorCode error{CoreErrc::kInvalidMetaModelPath};
        bool out_res = (lhs != error);
    }
    // bool operator!=(E const& error, Result<T, E> const& rhs)
    {
        const ResultType rhs{(CoreErrc::kInvalidArgument)};
        const ara::core::ErrorCode error{CoreErrc::kInvalidMetaModelPath};
        bool out_res = (error != rhs);
    }
}
void TestResultClassVoidSpecialization() {
    using ara::core::CoreErrc;
// Class Result for "void" values
// FromValue

    // static Result FromValue()
    {
        ara::core::Result<void> out_res = ara::core::Result<void>::FromValue();
    }

// FromError

    // static Result FromError(E const& e)
    {
        const ara::core::ErrorCode error{ara::core::CoreErrc::kInvalidArgument};
        ara::core::Result<void> out_res = ara::core::Result<void>::FromError(error);
    }
    // static Result FromError(E&& e)
    {
        ara::core::Result<void> out_res = ara::core::Result<void>::FromError(ara::core::ErrorCode(CoreErrc::kInvalidArgument));
    }
    // static Result FromError(Args&&... args)
    {
        auto out_res = ara::core::Result<void>::FromError(CoreErrc::kInvalidArgument);
    }

// Constructors

    // Result() noexcept = default
    {
        ara::core::Result<void> result;
    }
    // explicit Result(E const& e)
    {
        const CoreErrc error_code = CoreErrc::kInvalidArgument;
        ara::core::Result<void> result(error_code);
    }
    // explicit Result(E&& e)
    {
        ara::core::Result<void> result{CoreErrc::kInvalidArgument};
    }
    // Result(Result const& other)
    {
        ara::core::Result<void> result;
        ara::core::Result<void> out_res{result};
    }
    // Result(Result&& other) noexcept
    {
        ara::core::Result<void> out_res{std::move(ara::core::Result<void>())};
    }

// Operator=

    // Result& operator=(Result const& /*other*/) = default
    {
        const ara::core::Result<void> result1;
        ara::core::Result<void> result2;
        result2 = result1;
    }
    // Result& operator=(Result&& /*other*/) noexcept
    {
        ara::core::Result<void> result1;
        ara::core::Result<void> result2;
        result2 = std::move(result1);
    }

// EmplaceValue

    //    void EmplaceValue(Args&&... args) noexcept
    {
        ara::core::Result<void> result{};
        result.EmplaceValue();
    }

// EmplaceError

    // void EmplaceError(Args&&... args)
    {
        ara::core::Result<void> result{CoreErrc::kInvalidArgument};
        result.EmplaceError(CoreErrc::kInvalidMetaModelPath);
    }

// Swap

    // void Swap(Result& other) noexcept
    {
        ara::core::Result<void> result1{};
        ara::core::Result<void> result2{};
        result1.Swap(result2);
    }

// Operator bool

    // explicit operator bool() const noexcept
    {
        const ara::core::Result<void> result{};
        bool output = static_cast<bool>(result);
    }

// HasValue

    // bool HasValue() const noexcept
    {
        const ara::core::Result<void> result{};
        bool output = result.HasValue();
    }

// Operator*

    // void operator*() const
    {
        ara::core::Result<void> const result;
        *result;
    }

// Value

    // void Value() const
    {
        const ara::core::Result<void> result{};
        result.Value();
    }

// Error

    // E const& Error() const&
    {
        const ara::core::Result<void> result{CoreErrc::kInvalidArgument};
        const auto out_res = result.Error();
    }
    // E&& Error() &&
    {
        ara::core::Result<void> result{CoreErrc::kInvalidArgument};
        auto out_res = std::move(result).Error();
    }

// ValueOr

    // void ValueOr(U&& defaultValue) const
    {
        const ara::core::Result<void> result{};
        result.ValueOr(1);
    }

// ErrorOr

    // E ErrorOr(G&& defaultError) const&
    {
        ara::core::Result<void> const result{CoreErrc::kInvalidArgument};
        auto out_res = result.ErrorOr(CoreErrc::kInvalidMetaModelPath);
    }

// CheckError

    // bool CheckError(G&& e) const
    {
        ara::core::Result<void> const result{CoreErrc::kInvalidArgument};
        bool out_res = result.CheckError(CoreErrc::kInvalidArgument);
    }
#if defined(__cpp_exceptions)
// ValueOrThrow

    // void ValueOrThrow() const noexcept(false)
    {
        const ara::core::Result<void> result;
        result.ValueOrThrow();
    }
#endif

// Resolve

    // void Resolve(F&& f) const
    {
        ara::core::Result<void> const result;
        result.Resolve([](ara::core::ErrorCode const&) { return; });
    }

// Bind

    // auto Bind(F&& f) const -> decltype(f())
    {
        auto returns_result = []() -> ara::core::Result<void> {return ara::core::Result<void>{}; };
        ara::core::Result<void> result;
        auto out_res = result.Bind(returns_result);
    }
    // auto Bind(F&& f) const -> Result<decltype(f()), E>
    {
        auto returns_type = []() -> int { return 17; };
        ara::core::Result<void> result{};
        auto out_res = result.Bind(returns_type);
    }
}


int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    struct NTD
    {
        ~NTD() {}
        int i;
    };

    static_assert(!std::is_trivially_destructible<NTD>::value,"Result_lean_BT - Test Class<NTD> is trivially destructible!");
    static_assert(std::is_trivially_destructible<int>::value, "Result_lean_BT - Test Class<int> is not trivially destructible!");

    TestResultClass<int>();
    TestResultClass<NTD>();
    TestResultClassVoidSpecialization();
    TestComparisonOperators();

    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
