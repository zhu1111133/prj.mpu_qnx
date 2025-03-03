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
// /// @file      T_Function_group_header_mp.cpp
// /// @brief     Quality test for the function_group.h header
// /// @copyright DENSO Corporation 2022
// /// @author    Hiroki Seki
// //=============================================================================


#include "gtest/gtest.h"
#include "test_support.hpp"

#include "ara/exec/function_group.h"

#include <type_traits>
#include <typeinfo>
#include <experimental/type_traits>
#include <experimental/functional>

auto fgroup_result = ara::exec::FunctionGroup::Create("MachineState");
ara::exec::FunctionGroup fgroup{fgroup_result.Value().short_name};
template<class T>
using const_lvalue_callable_eq_operator_t = decltype(std::declval<const T&>().operator==(&fgroup));
template<class T>
using has_const_lvalue_callable_eq_operator = std::experimental::is_detected<const_lvalue_callable_eq_operator_t, T>;
template<class T>
using const_lvalue_callable_uneq_operator_t = decltype(std::declval<const T&>().operator!=(&fgroup));
template<class T>
using has_const_lvalue_callable_uneq_operator = std::experimental::is_detected<const_lvalue_callable_uneq_operator_t, T>;

bool isClass()
{
    bool result = std::is_class<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02263: TEST_RESULT = FAILED -- > FunctionGroup should be a class, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02263: TEST_RESULT = PASS -- > FunctionGroup is a class \n");
    }();

    return !result;
}

bool isFinal()
{
    bool result = std::is_final<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02263: TEST_RESULT = FAILED -- > FunctionGroup should be a final class, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02263: TEST_RESULT = PASS -- > FunctionGroup is a final class \n");
    }();
    
    return !result;
}

int isNoexcept()
{
    int result = 0;
    ara::core::StringView str = "CruiseControl";
    auto fgroup_result1 = ara::exec::FunctionGroup::Create("CruiseControl");
    ara::exec::FunctionGroup fgroup1{fgroup_result1.Value().short_name};

    if(noexcept(fgroup1.Create(std::move(str))))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02323: TEST_RESULT = PASS -- > Create method has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02323: TEST_RESULT = FAILED -- > Create method doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(std::is_nothrow_move_constructible<ara::exec::FunctionGroup>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02328: TEST_RESULT = PASS -- > FunctionGroup move constructor has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02328: TEST_RESULT = FAILED -- > FunctionGroup move constructor method doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(noexcept(fgroup1.~FunctionGroup()))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02266: TEST_RESULT = PASS -- > FunctionGroup destructor has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02266: TEST_RESULT = FAILED -- > FunctionGroup destructor method doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(std::is_nothrow_move_assignable<ara::exec::FunctionGroup>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02329: TEST_RESULT = PASS -- > FunctionGroup move assignment operator has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02329: TEST_RESULT = FAILED -- >  FunctionGroup move assignment operator doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(noexcept(fgroup1.operator==(fgroup)))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02267: TEST_RESULT = PASS -- > FunctionGroup eq operator has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02267: TEST_RESULT = FAILED -- >  FunctionGroup eq operator doesn't have <<noexcept>> identifier, but it should have \n");
    }

    if(noexcept(fgroup1.operator!=(fgroup)))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02268: TEST_RESULT = PASS -- > FunctionGroup uneq operator has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02268: TEST_RESULT = FAILED -- >  FunctionGroup uneq operator doesn't have <<noexcept>> identifier, but it should have \n");
    }

    return result;
}

bool isNotDefaultConstructible ()
{
    bool result = std::is_default_constructible<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 1
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02321: TEST_RESULT = FAILED -- > FunctionGroup should be non-constructible with a default constructor, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02321: TEST_RESULT = PASS -- > FunctionGroup cannot be constructed with default constuctor \n");
    }();

    return result;
}

bool isNotCopyConstructible ()
{
    bool result = std::is_copy_constructible<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 1 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02322: TEST_RESULT = FAILED -- > FunctionGroup should be non-constructible with a copy constructor, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02322: TEST_RESULT = PASS -- > FunctionGroup cannot be constructed with copy constuctor \n");
    }();

    return result;
}

bool isMoveConstructible ()
{
    bool result = std::is_move_constructible<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02328: TEST_RESULT = FAILED -- > FunctionGroup should be able to be constructed with a move constructor, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02328: TEST_RESULT = PASS -- > FunctionGroup can be constructed with move constuctor \n");
    }();

    return !result;
}

bool isDestructible ()
{
    bool result = std::is_destructible<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02266: TEST_RESULT = FAILED -- > FunctionGroup should be destructible, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02266: TEST_RESULT = PASS -- > FunctionGroup can be destructible \n");
    }();

    return !result;
}

bool isNotCopyAssignable ()
{
    bool result = std::is_copy_assignable<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 1 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02327: TEST_RESULT = FAILED -- > FunctionGroup shouldn't be able to use the copy assignment operator, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02327: TEST_RESULT = PASS -- > FunctionGroup cannot use copy assignment operator \n");
    }();

    return result;
}

bool isMoveAssignable ()
{
    bool result = std::is_move_assignable<ara::exec::FunctionGroup>::value;

    [result] 
    {
        return result == 0 
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02329: TEST_RESULT = FAILED -- > FunctionGroup should be able to use the move assignment operator, but it isn't \n") 
        : TEST_PRINTF("----------------\nTesting SWS_EM_02329: TEST_RESULT = PASS -- > FunctionGroup can use move assignment operator \n");
    }();

    return !result;
}

int isConst()
{
    int result = 0;

    if(has_const_lvalue_callable_eq_operator<ara::exec::FunctionGroup>::value)
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02267: TEST_RESULT = FAILED -- > Eq operator should be const method, but it isn't \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02267: TEST_RESULT = PASS -- > Eq operator is a const method \n");
    }

    if(has_const_lvalue_callable_uneq_operator<ara::exec::FunctionGroup>::value)
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02268: TEST_RESULT = FAILED -- > Uneq operator should be const method, but it isn't \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02268: TEST_RESULT = PASS -- > Uneq operator is a const method \n");
    }

    return result;
}

bool hasExpectedReturnType()
{
    using namespace ara::exec;
    bool result = std::is_same<decltype(FunctionGroup::Create("MachineState")), ara::core::Result<FunctionGroup> >();

    [result]
    {
        return result == 0
        ? TEST_PRINTF("----------------\nTesting SWS_EM_02323: TEST_RESULT = FAILED -- > The return type of the Create() is NOT as expected \n")
        : TEST_PRINTF("----------------\nTesting SWS_EM_02323: TEST_RESULT = PASS -- > The return type of the Create() is as expected \n");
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
    result |= isNotDefaultConstructible();
    result |= isNotCopyConstructible();
    result |= isMoveConstructible();
    result |= isDestructible();
    result |= isNotCopyAssignable();
    result |= isMoveAssignable();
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

    TEST_START("T_Function_group_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void) argc;
    return 0;
}
