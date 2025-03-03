// //=============================================================================
// // C O P Y R I G H T
// //-----------------------------------------------------------------------------
// // Copyright (c) 2022 by DENSO Corporation. All rights reserved.
// //
// // This file is property of DENSO Corporation. Any unauthorized copy, use or
// // distribution is an offensive act against international law and may be
// // prosecuted under federal law. Its content is company confidential.
// //=============================================================================
// //
// /// @file      T_State_client_header_mp.cpp
// /// @brief     Quality test for the state client class and members
// /// @copyright DENSO Corporation 2022
// /// @author    Adrian Pass
// //=============================================================================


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


std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback;
ara::exec::StateClient stateClient(undefinedStateCallback);

auto fgroup_result = ara::exec::FunctionGroup::Create("DummyFG");
ara::exec::FunctionGroup fgroup{fgroup_result.Value().short_name};

auto fgState_result = ara::exec::FunctionGroupState::Create(fgroup, "DummyFGS");
ara::exec::FunctionGroupState fgState{fgState_result.Value().short_name_fg, fgState_result.Value().short_name_state};

template<class T>
using const_lvalue_callable_SetState_t = decltype(std::declval<const T&>().SetState(fgState));
template<class T>
using has_const_lvalue_callable_SetState = std::experimental::is_detected<const_lvalue_callable_SetState_t, T>;

template<class T>
using const_lvalue_callable_GetInitialMachineStateTransitionResult_t = decltype(std::declval<const T&>().GetInitialMachineStateTransitionResult());
template<class T>
using has_const_lvalue_callable_GetInitialMachineStateTransitionResult = std::experimental::is_detected<const_lvalue_callable_GetInitialMachineStateTransitionResult_t, T>;


bool isClass()
{
    bool result = std::is_class<ara::exec::StateClient>::value;

    result == false 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02275: TEST_RESULT = FAILED -- > StateClient should be a class, but it is NOT \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02275: TEST_RESULT = PASS -- > StateClient is a class \n");

    return !result;
}


bool isFinal()
{
    bool result = std::is_final<ara::exec::StateClient>::value;
    
    result == false 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02275: TEST_RESULT = FAILED -- > StateClient class should be a final class but it is NOT \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02275: TEST_RESULT = PASS -- > StateClient is a final class\n");

    return !result;
}


bool isNoexcept ()
{   
    bool result = false;
    std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback2;
    ara::exec::StateClient stateClient2(undefinedStateCallback2);

    if(noexcept(stateClient2))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02276: TEST_RESULT = PASS -- > StateClient constructor has noexcept exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02276: TEST_RESULT = FAILED -- > StateClient constructor does NOT have noexcept exception safety specifier \n");
        result = true;
    }

    if(noexcept(stateClient2.~StateClient()))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02277: TEST_RESULT = PASS -- > StateClient destructor has noexcept exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02277: TEST_RESULT = FAILED -- > StateClient destructor does NOT have noexcept exception safety specifier \n");
        result = true;
    }

    if (noexcept(stateClient.SetState(fgState)))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = PASS -- > StateClient::SetState method has noexcept exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = FAILED -- > StateClient::SetState method does NOT have noexcept exception safety specifier \n"); 
        result = true;
    }

    if (noexcept(stateClient.GetInitialMachineStateTransitionResult()))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02279: TEST_RESULT = PASS -- > StateClient::GetInitialMachineStateTransitionResult method has noexcept exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02279: TEST_RESULT = FAILED -- > StateClient::GetInitialMachineStateTransitionResult method does NOT have noexcept exception safety specifier \n"); 
        result = true;
    }

    if (noexcept(stateClient.GetExecutionError(fgroup)))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS -- > StateClient::GetExecutionError method has noexcept exception safety specifier \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED -- > StateClient::GetExecutionError method does NOT have noexcept exception safety specifier \n"); 
        result = true;
    }

    return result;
}


bool isConst()
{
    bool result = false;

    if(has_const_lvalue_callable_SetState<ara::exec::StateClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = PASS -- > Method StateClient::SetState is declared const \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = FAILED -- > Method StateClient::SetState is NOT declared const \n");
        result = true;
    }
    if(has_const_lvalue_callable_GetInitialMachineStateTransitionResult<ara::exec::StateClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02279: TEST_RESULT = PASS -- > Method StateClient::GetInitialMachineStateTransitionResult is declared const \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02279: TEST_RESULT = FAILED -- > Method StateClient::GetInitialMachineStateTransitionResult is NOT declared const \n");
        result = true;
    }

    return result;
}


bool isExplicit()
{
    bool result = std::is_convertible<std::function< void(const ara::exec::ExecutionErrorEvent &)>, ara::exec::StateClient>::value;

    result == false
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02276: TEST_RESULT = PASS -- > StateClient constructor has explicit specifier \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02276: TEST_RESULT = FAILED -- > StateClient constructor does NOT have explicit specifier \n");

    return result;
}


bool hasExpectedReturnType()
{
    int result = false;

    if(std::is_same<decltype(stateClient.SetState(fgState)), ara::core::Future<void> >())
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = PASS -- > Return type of method StateClient::SetState is as expected \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02278: TEST_RESULT = FAILED -- > Return type of method StateClient::SetState is NOT as expected \n");
        result = true;
    }

    if(std::is_same<decltype(stateClient.GetInitialMachineStateTransitionResult()), ara::core::Future<void> >())
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02279: TEST_RESULT = PASS -- > Return type of method StateClient::GetInitialMachineStateTransitionResult is as expected \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02279: TEST_RESULT = FAILED -- > Return type of method StateClient::GetInitialMachineStateTransitionResult is NOT as expected \n");
        result = true;
    }

    if(std::is_same<decltype(stateClient.GetExecutionError(fgroup)), ara::core::Result<ara::exec::ExecutionErrorEvent> >())
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS -- > Return type of method StateClient::GetExecutionError is as expected \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED -- > Return type of method StateClient::GetExecutionError is NOT as expected \n");
        result = true;
    }

    return result;
}

void runTests()
{
    bool result = false;

    //This part of SWS_EM_02276 is effectively verified by successful compilation of this test
    TEST_PRINTF("----------------\nTesting SWS_EM_02276: TEST_RESULT = PASS -- > StateClient can be constructed using a single callback parameter that requires a single const ara::exec::ExecutionErrorEvent as an input parameter \n");
    result |= isClass();
    result |= isFinal();
    result |= isNoexcept();
    result |= isConst();
    result |= isExplicit();
    result |= hasExpectedReturnType();

    //verifying the result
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
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("T_State_client_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void) argc;
    return 0;
}
