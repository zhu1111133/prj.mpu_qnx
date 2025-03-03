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
/// @file      T_State_client_header_mp.cpp
/// @brief     Quality test for the state client class and members
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Adrian Pass
//====================================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"

#include "ara/exec/state_client.h"
#include "ara/exec/IExecutionClient.hpp"
#include "ara/exec/execution_error_event.h"
#include "../src/ara_exec_state_client/inc/ara_exec_state_client/StateClientNotificator.hpp"

#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/StateClient.hpp"
#include <utility>

#include <type_traits>
#include <typeinfo>
#include <experimental/type_traits>
#include <experimental/functional>

std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
ara::exec::StateClient stateClient(undefinedStateCallback);

auto fgroup_result = ara::exec::FunctionGroup::Create("DummyFG");
ara::exec::FunctionGroup fgroup = std::move(fgroup_result).Value();

auto fgState_result = ara::exec::FunctionGroupState::Create(fgroup, "DummyFGS");
ara::exec::FunctionGroupState fgState = std::move(fgState_result).Value();

template <class T>
using const_lvalue_callable_SetState_t = decltype(std::declval<const T&>().SetState(fgState));
template <class T>
using has_const_lvalue_callable_SetState = std::experimental::is_detected<const_lvalue_callable_SetState_t, T>;

template <class T>
using const_lvalue_callable_GetInitialMachineStateTransitionResult_t =
        decltype(std::declval<const T&>().GetInitialMachineStateTransitionResult());
template <class T>
using has_const_lvalue_callable_GetInitialMachineStateTransitionResult =
        std::experimental::is_detected<const_lvalue_callable_GetInitialMachineStateTransitionResult_t, T>;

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
    bool result = std::is_class<ara::exec::StateClient>::value;

    result == false ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02275: TEST_RESULT = FAILED --> StateClient should be a class, but it is NOT \n")
                    : TEST_PRINTF("----------------\nTesting SWS_EM_02275: TEST_RESULT = PASS --> StateClient is a class \n");

    return !result;
}

bool isFinal()
{
    bool result = std::is_final<ara::exec::StateClient>::value;

    result == false ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02275: TEST_RESULT = FAILED --> StateClient class should be a final class but it is NOT \n")
                    : TEST_PRINTF("----------------\nTesting SWS_EM_02275: TEST_RESULT = PASS --> StateClient is a final class\n");

    return !result;
}

bool isNoexcept()
{
    bool result = false;
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback2;
    ara::exec::StateClient stateClient2(undefinedStateCallback2);

    if (noexcept(stateClient2))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02276: TEST_RESULT = PASS --> StateClient constructor has noexcept exception safety "
                "specifier \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02276: TEST_RESULT = FAILED --> StateClient constructor does NOT have noexcept exception "
                "safety specifier \n");
        result = true;
    }

    if (noexcept(stateClient2.~StateClient()))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02277: TEST_RESULT = PASS --> StateClient destructor has noexcept exception safety "
                "specifier \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02277: TEST_RESULT = FAILED --> StateClient destructor does NOT have noexcept exception "
                "safety specifier \n");
        result = true;
    }

    if (noexcept(stateClient.SetState(fgState)))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02278: TEST_RESULT = PASS --> StateClient::SetState method has noexcept exception safety "
                "specifier \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02278: TEST_RESULT = FAILED --> StateClient::SetState method does NOT have noexcept "
                "exception safety specifier \n");
        result = true;
    }

    if (noexcept(stateClient.GetInitialMachineStateTransitionResult()))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02279: TEST_RESULT = PASS --> StateClient::GetInitialMachineStateTransitionResult method "
                "has noexcept exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02279: TEST_RESULT = FAILED --> StateClient::GetInitialMachineStateTransitionResult "
                "method does NOT have noexcept exception safety specifier \n");
        result = true;
    }

    if (noexcept(stateClient.GetExecutionError(fgroup)))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS --> StateClient::GetExecutionError method has noexcept "
                "exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED --> StateClient::GetExecutionError method does NOT have "
                "noexcept exception safety specifier \n");
        result = true;
    }

    return result;
}

bool isConst()
{
    bool result = false;

    if (has_const_lvalue_callable_SetState<ara::exec::StateClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = PASS --> Method StateClient::SetState is declared const \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02278: TEST_RESULT = FAILED --> Method StateClient::SetState is NOT declared const \n");
        result = true;
    }
    if (has_const_lvalue_callable_GetInitialMachineStateTransitionResult<ara::exec::StateClient>::value)
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02279: TEST_RESULT = PASS --> Method StateClient::GetInitialMachineStateTransitionResult "
                "is declared const \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02279: TEST_RESULT = FAILED --> Method "
                "StateClient::GetInitialMachineStateTransitionResult is NOT declared const \n");
        result = true;
    }

    return result;
}

bool isExplicit()
{
    bool result = std::is_convertible<std::function<void(const ara::exec::ExecutionErrorEvent&)>, ara::exec::StateClient>::value;

    result == false ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02276: TEST_RESULT = PASS --> StateClient constructor has explicit specifier \n")
                    : TEST_PRINTF(
                            "----------------\nTesting SWS_EM_02276: TEST_RESULT = FAILED --> StateClient constructor does NOT have "
                            "explicit specifier \n");

    return result;
}

bool hasExpectedReturnType()
{
    int result = false;

    if (std::is_same<decltype(stateClient.SetState(fgState)), ara::core::Future<void>>())
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02278: TEST_RESULT = PASS --> Return type of method StateClient::SetState is as expected "
                "\n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02278: TEST_RESULT = FAILED --> Return type of method StateClient::SetState is NOT as "
                "expected \n");
        result = true;
    }

    if (std::is_same<decltype(stateClient.GetInitialMachineStateTransitionResult()), ara::core::Future<void>>())
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02279: TEST_RESULT = PASS --> Return type of method "
                "StateClient::GetInitialMachineStateTransitionResult is as expected \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02279: TEST_RESULT = FAILED --> Return type of method "
                "StateClient::GetInitialMachineStateTransitionResult is NOT as expected \n");
        result = true;
    }

    if (std::is_same<decltype(stateClient.GetExecutionError(fgroup)), ara::core::Result<ara::exec::ExecutionErrorEvent>>())
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS --> Return type of method StateClient::GetExecutionError is as "
                "expected \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED --> Return type of method StateClient::GetExecutionError is "
                "NOT as expected \n");
        result = true;
    }

    return result;
}

bool hasExpectedArgumentType()
{
    using namespace ara::exec;

    // GetExecutionError
    bool result = has_param_type<const ara::exec::FunctionGroup&>(&StateClient::GetExecutionError);
    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED --> GetExecutionError() does not have a argument type of 'const ara::exec::FunctionGroup&', but it should. \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS --> GetExecutionError() has a argument type of 'const ara::exec::FunctionGroup&'. \n");

    return !result;
}

void runTests()
{
    bool result = false;

    // This part of SWS_EM_02276 is effectively verified by successful compilation of this test
    TEST_PRINTF(
            "----------------\nTesting SWS_EM_02276: TEST_RESULT = PASS --> StateClient can be constructed using a single callback "
            "parameter that requires a single const ara::exec::ExecutionErrorEvent as an input parameter \n");
    result |= isClass();
    result |= isFinal();
    result |= isNoexcept();
    result |= isConst();
    result |= isExplicit();
    result |= hasExpectedReturnType();
    result |= hasExpectedArgumentType();

    // verifying the result
    TEST_PRINTF("----------------\n");

    if (result)
    {
        TEST_FAILED("One or more tests failed");
    }
    else
    {
        TEST_PRINTF("All tests passed!\n");
        TEST_PASSED();
    }
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("T_State_client_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    return 0;
}
