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
// /// @file      T_Execution_Client_header.cpp
// /// @brief     Quality test for the execution_client.h header
// /// @copyright DENSO Corporation 2022
// /// @author    Andreea Matis
// //=============================================================================


#include "gtest/gtest.h"
#include "test_support.hpp"

#include "ara/exec/execution_client.h"
#include "ara/exec/IExecutionClient.hpp"

#include <type_traits>
#include <typeinfo>
#include <experimental/type_traits>
#include <experimental/functional>

ara::exec::ExecutionState state;
template<class T>
using const_lvalue_callable_ReportExecutionState_t = decltype(std::declval<const T&>().ReportExecutionState(state));
template<class T>
using has_const_lvalue_callable_ReportExecutionState = std::experimental::is_detected<const_lvalue_callable_ReportExecutionState_t, T>;

bool isConst()
{
    bool result = has_const_lvalue_callable_ReportExecutionState<ara::exec::ExecutionClient>::value;

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02003: TEST_RESULT = FAILED -- > ReportExecutionState method should be const, but it isn't \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02003: TEST_RESULT = PASS -- > ReportExecutionState method is const \n");
    }();

    return !result;
}


bool isClass ()
{
    bool result = std::is_class<ara::exec::ExecutionClient>::value;

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02001: TEST_RESULT = FAILED -- > ExecutionClient should be a class, but it isn't \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02001: TEST_RESULT = PASS -- > ExecutionClient is a class \n");
    }();

    return !result;
}

bool isFinal ()
{
    bool result = std::is_final<ara::exec::ExecutionClient>::value;

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02001: TEST_RESULT = FAILED -- > ExecutionClient should be a final class, but it isn't \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02001: TEST_RESULT = PASS -- > ExecutionClient is a final class \n");
    }();

    return !result;
}

int isNoexcept ()
{
    int result = 0;
    ara::exec::ExecutionClient execClient;

    if(noexcept(execClient.~ExecutionClient()))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02002: TEST_RESULT = PASS -- > ExecutionClient destructor has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02002: TEST_RESULT = FAILED -- > ExecutionClient destructor doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(noexcept(execClient))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02030: TEST_RESULT = PASS -- > ExecutionClient default constructor has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02030: TEST_RESULT = FAILED -- > ExecutionClient default constructor doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(noexcept(execClient.ReportExecutionState(state)))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02003: TEST_RESULT = PASS -- > ReportExecutionState method has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02003: TEST_RESULT = FAILED -- > ReportExecutionState method doesn't have <<noexcept>> identifier, but it should have \n");
    }

    return result;
}

bool isEnumClass()
{
    bool resultEnum = std::is_enum<ara::exec::ExecutionState>::value;
    bool resultScoped = std::is_same<decltype(ara::exec::ExecutionState::kRunning), ara::exec::ExecutionState>();

     [resultScoped, resultEnum]
     {
         return resultScoped == 1 && resultEnum == 1
         ? TEST_PRINTF("----------------\nTesting SWS_EM_02000: TEST_RESULT = PASS -- > ExecutionState is a enum class \n")
         : TEST_PRINTF("----------------\nTesting SWS_EM_02000: TEST_RESULT = FAILED -- > ExecutionState should be a enum class, but it isn't \n");
     }();

    return (!resultScoped + !resultEnum);
}

bool iskRunning0()
{
    bool result = static_cast<bool>(ara::exec::ExecutionState::kRunning);

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02000: TEST_RESULT = PASS -- > kRunning is 0 \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02000: TEST_RESULT = FAILED -- > kRunning should be 0, but it isn't \n");
    }();

    return result;
}

bool hasExpectedReturnType()
{
    ara::exec::ExecutionClient executionClient;
    ara::exec::ExecutionState state;
    bool result = std::is_same<decltype(executionClient.ReportExecutionState(state)), ara::core::Result<void> >();

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02001: TEST_RESULT = FAILED -- > The return type of the ReportExecutionState() is NOT as expected \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02001: TEST_RESULT = PASS -- > The return type of the ReportExecutionState() is as expected \n");
    }();

    return !result;
}


void runTests()
{
    bool result = 0;

    //call your test function here
    result |= isClass();
    result |= isFinal();
    result |= isNoexcept();
    result |= isEnumClass();
    result |= iskRunning0();
    result |= isConst();
    result |= hasExpectedReturnType();

    //verifying the result
    TEST_PRINTF("----------------\n");

    if(result)
    {
        TEST_FAILED("One or more tests failed");//printing the result user-friendly
    }
    else
    {
        std::cout<<"All tests passed!\n";

        TEST_PASSED();
    }
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("T_Execution_Client_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void) argc;
    return 0;
}
