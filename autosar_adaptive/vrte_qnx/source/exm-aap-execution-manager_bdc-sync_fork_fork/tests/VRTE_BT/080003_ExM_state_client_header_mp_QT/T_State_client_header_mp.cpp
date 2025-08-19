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
/// @brief     Quality test for the Execution Management Error Codes
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita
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

auto fgroup_resultCC = ara::exec::FunctionGroup::Create("CruiseControl");
ara::exec::FunctionGroup fgroupCC = std::move(fgroup_resultCC).Value();

template <class T>
using const_lvalue_callable_GetExecutionError_t = decltype(std::declval<const T&>().GetExecutionError(fgroupCC));
template <class T>
using has_const_lvalue_callable_GetExecutionError = std::experimental::is_detected<const_lvalue_callable_GetExecutionError_t, T>;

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


bool isNoexcept()
{
    bool result = 0;

    if (noexcept(stateClient.GetExecutionError(fgroupCC)))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS --> GetExecutionError method has the <<noexcept>> "
                "identifier\n");
    }
    else
    {
        result = 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED --> GetExecutionError method doesn't have the <<noexcept>> "
                "identifier, but it should\n");
    }

    return result;
}

bool hasExpectedReturnType()
{
    bool result = std::is_same<decltype(stateClient.GetExecutionError(fgroupCC)), ara::core::Result<ara::exec::ExecutionErrorEvent>>();

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED --> The return type of the GetExecutionError() is NOT as "
            "expected \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS --> The return type of the GetExecutionError() is as "
                        "expected \n");

    return !result;
}

bool returnskCommunicationError()
{
    auto execError = stateClient.GetExecutionError(fgroupCC);
    bool result = 0;

    if (execError.CheckError(ara::exec::ExecErrc::kCommunicationError))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS --> kCommunicationError successfully returned (The Given "
                "Function Group is not in an Undefined Function Group State)\n");
    }
    else
    {
        result = 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED --> kCommunicationError was not returned (The Given Function "
                "Group is in an Undefined Function Group State)\n");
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
    bool result = 0;

    // call your test function here
    result |= isNoexcept();
    result |= hasExpectedReturnType();
    result |= returnskCommunicationError();
    result |= hasExpectedArgumentType();

    // verifying the result
    TEST_PRINTF("----------------\n");

    if (result)
    {
        TEST_FAILED("One or more tests failed");
    }
    else
    {
        std::cout << "All tests passed!\n";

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
