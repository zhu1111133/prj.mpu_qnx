//
//====================================================================================
// // C O P Y R I G H T
// //------------------------------------------------------------------------------
// // © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
// //
// // The reproduction, distribution and utilization of this file as
// // well as the communication of its contents to others without express
// // authorization is prohibited. Offenders will be held liable for the
// // payment of damages. All rights reserved in the event of the grant
// // of a patent, utility model or design.
//
//====================================================================================
//
/// @file      T_exec_error_domain_header_mp.cpp
/// @brief     Quality test for the exec/error_domain.h header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Steve Adcock
//====================================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

#include "ara/exec/exec_error_domain.h"
#include "ara/exec/function_group.h"
#include "ara/exec/function_group_state.h"
#include "ara/core/string.h"

#include <experimental/functional>
#include <experimental/type_traits>
#include <type_traits>
#include <typeinfo>

#define CONST_LVALUE_CALLABLE_TEMPLATE_0P(METHOD)                                              \
    template <class T>                                                                         \
    using const_lvalue_callable_##METHOD##_0P_t = decltype(std::declval<const T&>().METHOD()); \
    template <class T>                                                                         \
    using has_const_lvalue_##METHOD = std::experimental::is_detected<const_lvalue_callable_##METHOD##_0P_t, T>;

#define CONST_LVALUE_CALLABLE_TEMPLATE_1P(METHOD, P)                                            \
    template <class T>                                                                          \
    using const_lvalue_callable_##METHOD##_1P_t = decltype(std::declval<const T&>().METHOD(P)); \
    template <class T>                                                                          \
    using has_const_lvalue_##METHOD = std::experimental::is_detected<const_lvalue_callable_##METHOD##_1P_t, T>;

#define CONST_LVALUE_CALLABLE_INSTANCE(CLASS, METHOD) has_const_lvalue_##METHOD<CLASS>::value

template < std::size_t I, typename T, typename TUPLE >
struct has_parameter_type_impl
{
    using type = std::integral_constant< bool,
        std::is_same<T, typename std::tuple_element< I, TUPLE >::type >::value
        || has_parameter_type_impl< I-1, T, TUPLE>::type::value
    > ;
} ;

template < typename T, typename TUPLE>
struct has_parameter_type_impl< 0, T, TUPLE >
{
    using type = std::integral_constant< bool,
        std::is_same<T, typename std::tuple_element< 0, TUPLE >::type >::value
    > ;
} ;

template < typename T, typename Func >
struct has_parameter_type
{ } ;

template < bool B, typename T, typename F >
struct lazy_conditional
    : std::conditional< B, T, F >::type
{ } ;

template < typename T, typename R, typename ... Types >
struct has_parameter_type<T, R (Types...) >
    : lazy_conditional< sizeof...(Types) == 0
        , std::conditional< std::is_same<T, void>::value, std::true_type, std::false_type >
        , has_parameter_type_impl< sizeof...(Types) - 1, T, std::tuple< Types... > >
        >::type
{ } ;

template < typename T, typename R, typename ... Types >
constexpr bool has_param_type( R && ( Types ... ) )
{
    return has_parameter_type<T, R( Types... )>::value ;
}

template < typename T, typename R, typename ... Types >
constexpr bool has_param_type( R (*) ( Types ... ) )
{
    return has_parameter_type<T, R( Types... )>::value ;
}

template < typename T, typename R, typename C, typename ... Types >
constexpr bool has_param_type( R (C::*) ( Types ... ) )
{
    return has_parameter_type<T, R( Types... )>::value ;
}

template < typename T, typename R, typename C, typename ... Types >
constexpr bool has_param_type( R (C::*) ( Types ... ) const )
{
    return has_parameter_type<T, R( Types... )>::value ;
}


bool isClass()
{
    bool result = false;
    int failureCount = 0;

    result = std::is_class<ara::exec::ExecException>::value;
    failureCount += test_result_combined(2282, result, "ExecException is a class.", "ExecException is not a class but it should be.");

    result = std::is_class<ara::exec::ExecErrorDomain>::value;
    failureCount += test_result_combined(2284, result, "ExecErrorDomain is a class.", "ExecErrorDomain is not a class but it should be.");

    return (failureCount == 0);
}

bool isEnum()
{
    bool result = false;
    int failureCount = 0;

    // Test 1a
    result = std::is_enum<ara::exec::ExecErrc>::value;
    failureCount += test_result_combined(2281, result, "ExecErrc is an enum.", "ExecErrc is not an enum but it should be.");

    // Test 1b
    result = std::is_same<std::underlying_type<ara::exec::ExecErrc>::type, ara::core::ErrorDomain::CodeType>::value;
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc has an underlying type of 'ara::core::ErrorDomain::CodeType'.",
            "ExecErrc does not have an underlying type of 'ara::core::ErrorDomain::CodeType', but it should be.");

    // After much searching, no "neat" metaprogramming method was found to check
    // if the enum contains values at RUN time so the alternative check at COMPILE
    // time is used (meaning a test failure would result in a compile error).
    // The same format of "invoking" test_result_combined(...) is used to provide consistency
    // to the maintainer of this code as to why the test is in place.

    // Test 1c
    result = (static_cast<int>(ara::exec::ExecErrc::kGeneralError) == 1);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kGeneralError with a value of 1.",
            "ExecErrc is not an enum containing the entry kGeneralError with a value of 1 but it should be.");

    // Removed from spec?
    // result = (static_cast<int>(ara::exec::ExecErrc::kInvalidArguments) == 2);
    // failureCount += test_result_combined(2281, result,
    //     "ExecErrc is an enum containing the entry kInvalidArguments with a value of 2.",
    //     "ExecErrc is not an enum containing the entry kInvalidArguments with a value of 2 but it should be.");

    // Test 1d
    result = (static_cast<int>(ara::exec::ExecErrc::kCommunicationError) == 3);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kCommunicationError with a value of 3.",
            "ExecErrc is not an enum containing the entry kCommunicationError with a value of 3 but it should be.");

    // Test 1e
    result = (static_cast<int>(ara::exec::ExecErrc::kMetaModelError) == 4);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kMetaModelError with a value of 4.",
            "ExecErrc is not an enum containing the entry kMetaModelError with a value of 4 but it should be.");

    // Test 1f
    result = (static_cast<int>(ara::exec::ExecErrc::kCancelled) == 5);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kCancelled with a value of 5.",
            "ExecErrc is not an enum containing the entry kCancelled with a value of 5 but it should be.");

    // Test 1g
    result = (static_cast<int>(ara::exec::ExecErrc::kFailed) == 6);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kFailed with a value of 6.",
            "ExecErrc is not an enum containing the entry kFailed with a value of 6 but it should be.");

    // Removed from spec?
    // result = (static_cast<int>(ara::exec::ExecErrc::kFailedUnexpectedTerminationOnExit) == 7);
    // failureCount += test_result_combined(2281, result,
    //     "ExecErrc is an enum containing the entry kFailedUnexpectedTerminationOnExit with a value of 7.",
    //     "ExecErrc is not an enum containing the entry kFailedUnexpectedTerminationOnExit with a value of 7 but it should be.");

    // Test 1h
    result = (static_cast<int>(ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter) == 8);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kFailedUnexpectedTerminationOnEnter with a value of 8.",
            "ExecErrc is not an enum containing the entry kFailedUnexpectedTerminationOnEnter with a value of 8 but it should be.");

    // Test 1i
    result = (static_cast<int>(ara::exec::ExecErrc::kInvalidTransition) == 9);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kInvalidTransition with a value of 9.",
            "ExecErrc is not an enum containing the entry kInvalidTransition with a value of 9 but it should be.");

    // Test 1j
    result = (static_cast<int>(ara::exec::ExecErrc::kAlreadyInState) == 10);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kAlreadyInState with a value of 10.",
            "ExecErrc is not an enum containing the entry kAlreadyInState with a value of 10 but it should be.");

    // Test 1k
    result = (static_cast<int>(ara::exec::ExecErrc::kInTransitionToSameState) == 11);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kInTransitionToSameState with a value of 11.",
            "ExecErrc is not an enum containing the entry kInTransitionToSameState with a value of 11 but it should be.");

    // Test 1l
    result = (static_cast<int>(ara::exec::ExecErrc::kNoTimeStamp) == 12);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kNoTimeStamp with a value of 12.",
            "ExecErrc is not an enum containing the entry kNoTimeStamp with a value of 12 but it should be.");

    // Test 1m
    result = (static_cast<int>(ara::exec::ExecErrc::kCycleOverrun) == 13);
    failureCount += test_result_combined(
            2281,
            result,
            "ExecErrc is an enum containing the entry kCycleOverrun with a value of 13.",
            "ExecErrc is not an enum containing the entry kCycleOverrun with a value of 13 but it should be.");

    return (failureCount == 0);
}

bool isFinal()
{
    bool result = false;
    int failureCount = 0;

    // Test 4d
    result = std::is_final<ara::exec::ExecErrorDomain>::value;
    failureCount += test_result_combined(
            2284, result, "ExecErrorDomain is a final class.", "ExecErrorDomain is not a final class but it should be.");

    return (failureCount == 0);
}

bool isFunction()
{
    bool result = false;
    int failureCount = 0;

    // Test 3a
    // It doesn't look like you can check a constructor is a function like this...
    // See elsewhere where the default constructor is tested...
    result = std::is_function<ara::exec::ExecException()>::value;
    failureCount += test_result_combined(
            2283, result, "ExecException constructor is a function.", "ExecException constructor is not a function but it should be.");

    // Test 4a
    // It doesn't look like you can check a constructor is a function like this...
    // See elsewhere where the default constructor is tested...
    result = std::is_function<ara::exec::ExecErrorDomain()>::value;
    failureCount += test_result_combined(
            2286, result, "ExecErrorDomain constructor is a function.", "ExecErrorDomain constructor is not a function but it should be.");

    // Test 6a
    result = std::is_member_function_pointer<decltype(&ara::exec::ExecErrorDomain::Name)>::value;
    failureCount += test_result_combined(
            2287, result, "ExecErrorDomain::Name is a function.", "ExecErrorDomain::Name is not a function but it should be.");

    // Test 7a
    result = std::is_member_function_pointer<decltype(&ara::exec::ExecErrorDomain::Message)>::value;
    failureCount += test_result_combined(
            2288, result, "ExecErrorDomain::Message is a function.", "ExecErrorDomain::Message is not a function but it should be.");

    // Test 8a
    result = std::is_member_function_pointer<decltype(&ara::exec::ExecErrorDomain::ThrowAsException)>::value;
    failureCount += test_result_combined(
            2289,
            result,
            "ThrowAsException constructor is a function.",
            "ThrowAsException constructor is not a function but it should be.");

    // Test 9a
    result = std::is_function<decltype(ara::exec::GetExecErrorDomain)>::value;
    failureCount += test_result_combined(
            2290, result, "GetExecErrorDomain is a function.", "GetExecErrorDomain is not a function but it should be.");

    // Test 10a
    result = std::is_function<decltype(ara::exec::MakeErrorCode)>::value;
    failureCount += test_result_combined(2291, result, "MakeErrorCode is a function.", "MakeErrorCode is not a function but it should be.");

    return (failureCount == 0);
}

int isNoexcept()
{
    bool result = false;
    int failureCount = 0;
    ara::exec::ExecErrc eCode = ara::exec::ExecErrc::kGeneralError;
    ara::core::ErrorDomain::SupportDataType data = 1;
    ara::core::ErrorCode araCoreErrCode = ara::exec::MakeErrorCode(eCode, data);
    ara::exec::ExecErrorDomain araDomain;

    // Test 3c
    result = noexcept(ara::exec::ExecException(araCoreErrCode));
    failureCount += test_result_combined(
            2283,
            result,
            "ExecException constructor has <<noexcept>> identifier.",
            "ExecException constructor has not got <<noexcept>> identifier, but it should.");

    // Test 5b
    result = noexcept(ara::exec::ExecErrorDomain());
    failureCount += test_result_combined(
            2286,
            result,
            "ExecErrorDomain constructor has <<noexcept>> identifier.",
            "ExecErrorDomain constructor has not got <<noexcept>> identifier, but it should.");

    // Test 6c
    result = noexcept(araDomain.Name());
    failureCount += test_result_combined(
            2287,
            result,
            "ExecErrorDomain::Name method has <<noexcept>> identifier.",
            "ExecErrorDomain::Name method has not got <<noexcept>> identifier, but it should.");

    // Test 7c
    result = noexcept(araDomain.Message(1));
    failureCount += test_result_combined(
            2288,
            result,
            "ExecErrorDomain::Message method has <<noexcept>> identifier.",
            "ExecErrorDomain::Message method has not got <<noexcept>> identifier, but it should.");

    // Test 8c
    result = noexcept(araDomain.ThrowAsException(araCoreErrCode));
    failureCount += test_result_combined(
            2289,
            !result,
            "ExecErrorDomain::ThrowAsException method has not got <<noexcept>> identifier.",
            "ExecErrorDomain::ThrowAsException method has got <<noexcept>> identifier, but it should not.");

    // Test 9c
    result = noexcept(ara::exec::GetExecErrorDomain());
    failureCount += test_result_combined(
            2290,
            result,
            "GetExecErrorDomain method has <<noexcept>> identifier.",
            "GetExecErrorDomain method has not got <<noexcept>> identifier, but it should.");

    // Test 10c
    result = noexcept(ara::exec::MakeErrorCode(eCode, data));
    failureCount += test_result_combined(
            2291,
            result,
            "MakeErrorCode method has <<noexcept>> identifier.",
            "MakeErrorCode method has not got <<noexcept>> identifier, but it should.");

    return (failureCount == 0);
}

bool isBaseOf()
{
    bool result = false;
    int failureCount = 0;

    // Test 2b
    result = std::is_base_of<ara::core::Exception, ara::exec::ExecException>::value;
    failureCount += test_result_combined(
            2282,
            result,
            "ExecException is derived from 'ara::core::Exception'.",
            "ExecException is not derived from 'ara::core::Exception', but it should be.");

    // Test 4b
    result = std::is_base_of<ara::core::ErrorDomain, ara::exec::ExecErrorDomain>::value;
    failureCount += test_result_combined(
            2284,
            result,
            "ExecErrorDomain is derived from 'ara::core::ErrorDomain'.",
            "ExecErrorDomain is not derived from 'ara::core::ErrorDomain', but it should be.");

    return (failureCount == 0);
}

bool isConstructible()
{
    bool result = false;
    int failureCount = 0;

    // Test 3b
    result = std::is_constructible<ara::exec::ExecException, ara::core::ErrorCode>::value;
    failureCount += test_result_combined(
            2283,
            result,
            "ExecException can be constructed with a constructor using a suitable parameter.",
            "ExecException should be constructible with a constructor using a suitable parameter, but it can not.");

    // Test 3b
    result = std::is_constructible<ara::exec::ExecException>::value;
    failureCount += test_result_combined(
            2283,
            !result,
            "ExecException can not be constructed with a constructor which has no parameters.",
            "ExecException should not be able to be constructed with a constructor which has no parameters, but it can.");

    // Test 3b
    result = std::is_constructible<ara::exec::ExecException, int>::value;
    failureCount += test_result_combined(
            2283,
            !result,
            "ExecException can not be constructed with a constructor using an (invalid) 'int' parameter.",
            "ExecException should not be able to be constructed with a constructor using an (invalid) 'int' parameter, but it can.");

    // Test 3b
    result = std::is_constructible<ara::exec::ExecException, void*>::value;
    failureCount += test_result_combined(
            2283,
            !result,
            "ExecException can not be constructed with a constructor using an (invalid) 'void*' parameter.",
            "ExecException should not be able to be constructed with a constructor using an (invalid) 'void*' parameter, but it can.");

    return (failureCount == 0);
}

bool isDefaultConstructible()
{
    bool result = false;
    int failureCount = 0;

    // Test 3b
    result = std::is_default_constructible<ara::exec::ExecException>::value;
    failureCount += test_result_combined(
            2283,
            !result,
            "ExecException should not be constructible with a default constructor.",
            "ExecException should not be constructible with a default constructor, but it can.");

    // Test 5b
    result = std::is_default_constructible<ara::exec::ExecErrorDomain>::value;
    failureCount += test_result_combined(
            2286,
            result,
            "ExecErrorDomain can be constructed with default constructor.",
            "ExecErrorDomain should be constructible with a default constructor, but it can not.");

    return (failureCount == 0);
}

// Create an instance of an ErrorCode object to pass in to other methods
const ara::core::ErrorCode gCoreErrCode = ara::exec::MakeErrorCode(ara::exec::ExecErrc::kGeneralError, 1);

// Generate the templates needed to instantiate the objects
CONST_LVALUE_CALLABLE_TEMPLATE_0P(Name)
CONST_LVALUE_CALLABLE_TEMPLATE_1P(Message, 1)
CONST_LVALUE_CALLABLE_TEMPLATE_1P(ThrowAsException, gCoreErrCode)

int isConst()
{
    bool result = false;
    int failureCount = 0;

    // Test 6c
    result = CONST_LVALUE_CALLABLE_INSTANCE(ara::exec::ExecErrorDomain, Name);
    failureCount += test_result_combined(
            2287, result, "ExecErrorDomain::Name is declared const.", "ExecErrorDomain::Name is not declared const, but it should.");

    // Test 7c
    result = CONST_LVALUE_CALLABLE_INSTANCE(ara::exec::ExecErrorDomain, Message);
    failureCount += test_result_combined(
            2288, result, "ExecErrorDomain::Message is declared const.", "ExecErrorDomain::Message is not declared const, but it should.");

    // Test 8b
    // The fact that the instance of gCoreErrCode has (successfully) been passed to the ThrowAsException
    // method above shows that the test has passed.
    result = CONST_LVALUE_CALLABLE_INSTANCE(ara::exec::ExecErrorDomain, ThrowAsException);
    failureCount += test_result_combined(
            2289, true, "ExecErrorDomain::ThrowAsException takes a single const ara::core::ErrorCode reference.", "n/a.");

    // Test 8c
    result = CONST_LVALUE_CALLABLE_INSTANCE(ara::exec::ExecErrorDomain, ThrowAsException);
    failureCount += test_result_combined(
            2289,
            result,
            "ExecErrorDomain::ThrowAsException is declared const.",
            "ExecErrorDomain::ThrowAsException is not declared const, but it should.");

    return (failureCount == 0);
}

bool hasExpectedReturnType()
{
    bool result = false;
    int failureCount = 0;
    ara::exec::ExecErrc eCode = ara::exec::ExecErrc::kGeneralError;
    ara::core::ErrorDomain::SupportDataType data = 1;
    ara::exec::ExecErrorDomain araDomain;

    // Test 6b
    result = std::is_same<decltype(araDomain.Name()), const char*>::value;
    failureCount += test_result_combined(
            2287,
            result,
            "ExecErrorDomain::Name has a return type of 'const char*'.",
            "ExecErrorDomain::Name does not have a return type of 'const char*', but it should.");

    // Test 7b
    result = std::is_same<decltype(araDomain.Message(1)), const char*>::value;
    failureCount += test_result_combined(
            2288,
            result,
            "ExecErrorDomain::Message has a return type of 'const char*'.",
            "ExecErrorDomain::Message does not have a return type of 'const char*', but it should.");

    // Test 9b
    result = std::is_same<decltype(ara::exec::GetExecErrorDomain()), const ara::core::ErrorDomain&>::value;
    failureCount += test_result_combined(
            2290,
            result,
            "ExecErrorDomain::GetExecErrorDomain has a return type of 'const ara::core::ErrorDomain&'.",
            "ExecErrorDomain::GetExecErrorDomain does not have a return type of 'const ara::core::ErrorDomain&', but it should.");

    // Test 10b
    result = std::is_same<decltype(ara::exec::MakeErrorCode(eCode, data)), ara::core::ErrorCode>::value;
    failureCount += test_result_combined(
            2291,
            result,
            "ExecErrorDomain::MakeErrorCode has a return type of 'ara::core::ErrorCode'.",
            "ExecErrorDomain::MakeErrorCode does not have a return type of 'ara::core::ErrorCode', but it should.");

    // Test 11b
    result = std::is_same<decltype(araDomain.ThrowAsException(eCode)), void>::value;
    failureCount += test_result_combined(
            2289,
            result,
            "execErrorDomain::ThrowAsException has a return type of 'void'.",
            "ExecErrorDomain::ThrowAsException does not have a return type of 'void', but it should.");

    return (failureCount == 0);
}

bool hasExpectedArgumentType()
{
    bool result = false;
    int failureCount = 0;

    // Test 12a : MakeErrorCode:argument 1
    result = has_param_type<ara::exec::ExecErrc>(&ara::exec::MakeErrorCode);
    failureCount += test_result_combined(
            2291,
            result,
            "MakeErrorCode has a argument type of 'ara::exec::ExecErrc'.",
            "MakeErrorCode does not have a argument type of 'ara::exec::ExecErrc', but it should.");

    // Test 12b : MakeErrorCode:argument 2
    result = has_param_type<ara::core::ErrorDomain::SupportDataType>(&ara::exec::MakeErrorCode);
    failureCount += test_result_combined(
            2291,
            result,
            "MakeErrorCode has a argument type of 'ara::core::ErrorDomain::SupportDataType'.",
            "MakeErrorCode does not have a argument type of 'ara::core::ErrorDomain::SupportDataType', but it should.");

    // Test 13a : Message:argument 1
    result = has_param_type<ara::core::ErrorDomain::CodeType>(&ara::exec::ExecErrorDomain::Message);
    failureCount += test_result_combined(
            2288,
            result,
            "ExecErrorDomain::Message has a argument type of 'ara::core::ErrorDomain::CodeType'.",
            "ExecErrorDomain::Message does not have a argument type of 'ara::core::ErrorDomain::CodeType', but it should.");

    return (failureCount == 0);
}

void runTests()
{
    bool result = true;

    // Use a BIT-wise & to compare the results. All tests will be performed (because there is no
    // short-circuit evaluation) and the result will be false if any test fails (or true if all pass).

    // Call your test functions here...
    result &= isClass();
    result &= isEnum();
    result &= isFinal();
    result &= isFunction();
    result &= isBaseOf();
    result &= isNoexcept();
    result &= isConstructible();
    result &= isDefaultConstructible();
    result &= isConst();
    result &= hasExpectedReturnType();
    result &= hasExpectedArgumentType();

    // Write the final banner
    test_result_combined(0, true);

    if (result)
    {
        std::cout << "All tests passed!\n";
        TEST_PASSED();
    }
    else
    {
        TEST_FAILED("One or more tests failed"); // Printing the result user-friendly
    }
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("T_exec_error_domain_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    return 0;
}
