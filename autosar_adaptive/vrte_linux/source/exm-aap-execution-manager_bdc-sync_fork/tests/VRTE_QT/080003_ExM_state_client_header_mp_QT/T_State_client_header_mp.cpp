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
// /// @brief     Quality test for the Execution Management Error Codes
// /// @copyright DENSO Corporation 2022
// /// @author    Denis Gurita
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

auto fgroup_resultCC = ara::exec::FunctionGroup::Create("CruiseControl");
ara::exec::FunctionGroup fgroupCC{fgroup_resultCC.Value().short_name};

template<class T>
using const_lvalue_callable_GetExecutionError_t = decltype(std::declval<const T&>().GetExecutionError(fgroupCC));
template<class T>
using has_const_lvalue_callable_GetExecutionError = std::experimental::is_detected<const_lvalue_callable_GetExecutionError_t, T>;


bool isNoexcept ()
{   
    bool result = 0;

    if (noexcept(stateClient.GetExecutionError(fgroupCC)))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS -- > GetExecutionError method has the <<noexcept>> identifier\n");
    }
    else
    {
        result = 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED -- > GetExecutionError method doesn't have the <<noexcept>> identifier, but it should\n");
    }

    return result;
}


bool hasExpectedReturnType()
{
    bool result = std::is_same<decltype(stateClient.GetExecutionError(fgroupCC)), ara::core::Result<ara::exec::ExecutionErrorEvent> >();

    result == 0
    ? TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED -- > The return type of the GetExecutionError() is NOT as expected \n")
    : TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS -- > The return type of the GetExecutionError() is as expected \n");

    return !result;
}


bool returnskFailed()
{
    auto execError = stateClient.GetExecutionError(fgroupCC);
    bool result = 0;

    if (execError.CheckError(ara::exec::ExecErrc::kFailed))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = PASS -- > kFailed successfully returned (The Given Function Group is not in an Undefined Function Group State)\n");
    }
    else
    {
        result = 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02542: TEST_RESULT = FAILED -- > kFailed was not returned (The Given Function Group is in an Undefined Function Group State)\n");
    }

    return result;
}


void runTests()
{
    bool result = 0;

    //call your test function here
    result |= isNoexcept();
    result |= hasExpectedReturnType();
    result |= returnskFailed();

    //verifying the result
    TEST_PRINTF("----------------\n");

    if (result)
    {
        TEST_FAILED("One or more tests failed");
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

    TEST_START("T_State_client_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void) argc;
    return 0;
}
