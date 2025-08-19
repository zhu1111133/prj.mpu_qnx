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
// /// @file      T_Execution_error_event_header.cpp
// /// @brief     Quality test for the execution_error_event.h header
// /// @copyright DENSO Corporation 2022
// /// @author    Faten Sonni
// //=============================================================================


#include "gtest/gtest.h"
#include "test_support.hpp"
#include "ara/exec/execution_error_event.h"

#include <iostream>
#include <type_traits>


bool isBasedOf ()
{
    bool result = std::is_same<ara::exec::ExecutionError,std::uint32_t>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02541: TEST_RESULT = FAILED -- > ExecutionError should be a derived from uint32_t, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02541: TEST_RESULT = PASS -- > ExecutionError is derived from uint32_t \n");
    }();

    return !result;
}


bool isClass ()
{
    bool result = std::is_class<ara::exec::ExecutionErrorEvent>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02544: TEST_RESULT = FAILED -- > ExecutionErrorEvent should be a class, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02544: TEST_RESULT = PASS -- > ExecutionErrorEvent is a class \n");
    }();

    return !result;
}


bool isFinal ()
{
    bool result = std::is_final<ara::exec::ExecutionErrorEvent>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02544: TEST_RESULT = FAILED -- > ExecutionErrorEvent should be a final class, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02544: TEST_RESULT = PASS -- > ExecutionErrorEvent is a final class \n");
    }();    

    return !result;
}

bool hasExpectedReturnType()
{

    bool result = std::is_same<decltype(ara::exec::ExecutionErrorEvent::executionError), ara::exec::ExecutionError>();

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02545: TEST_RESULT = FAILED -- > The return type of the ReportExecutionState() is NOT as expected \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02545: TEST_RESULT = PASS -- > The return type of the ReportExecutionState() is as expected \n");
    }();

    return !result;
}

bool hasExpectedReturn_Type()
{

    bool result = std::is_same<decltype(ara::exec::ExecutionErrorEvent::functionGroup), ara::exec::FunctionGroup>();

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02546: TEST_RESULT = FAILED -- > The return type of the ReportExecutionState() is NOT as expected \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02546: TEST_RESULT = PASS -- > The return type of the ReportExecutionState() is as expected \n");
    }();

    return !result;
}


void runTests()
{
    bool result = 0;

    //call your test function here
    result |= isBasedOf();
    result |= isClass();
    result |= isFinal();
    result |= hasExpectedReturnType();
    result |= hasExpectedReturn_Type();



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

    TEST_START("T_Execution_Error_Event_header");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void) argc;
    return 0;
}