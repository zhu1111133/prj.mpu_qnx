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
/// @file      T_Function_group_state_header_mp.cpp
/// @brief     Quality test for the function_group_state.h header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Katsuya Ishii
//====================================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"

#include "ara/exec/function_group.h"
#include "ara/exec/function_group_state.h"
#include "ara/core/string.h"

#include <type_traits>
#include <typeinfo>
#include <experimental/type_traits>
#include <experimental/functional>

auto fgroup_result = ara::exec::FunctionGroup::Create("MachineState");
ara::exec::FunctionGroup fgroup = std::move(fgroup_result).Value();
auto fgState_res = ara::exec::FunctionGroupState::Create(fgroup, "Startup");
ara::exec::FunctionGroupState fgState = std::move(fgState_res).Value();

template <class T>
using const_lvalue_callable_eq_operator_t = decltype(std::declval<const T&>().operator==(&fgState));
template <class T>
using has_const_lvalue_callable_eq_operator = std::experimental::is_detected<const_lvalue_callable_eq_operator_t, T>;
template <class T>
using const_lvalue_callable_uneq_operator_t = decltype(std::declval<const T&>().operator!=(&fgState));
template <class T>
using has_const_lvalue_callable_uneq_operator = std::experimental::is_detected<const_lvalue_callable_uneq_operator_t, T>;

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
    bool result = std::is_class<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 0 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02269: TEST_RESULT = FAILED --> FunctionGroupState should be a class, but it "
                       "isn't \n")
                           : TEST_PRINTF("----------------\nTesting SWS_EM_02269: TEST_RESULT = PASS --> FunctionGroupState is a class \n");
    }();

    return !result;
}

bool isFinal()
{
    bool result = std::is_final<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 0 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02269: TEST_RESULT = FAILED --> FunctionGroupState should be a final class, but "
                       "it isn't \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02269: TEST_RESULT = PASS --> FunctionGroupState is a final class \n");
    }();

    return !result;
}

int isNoexcept()
{
    int result = 0;
    ara::core::StringView str = "HighWay";
    auto fgroup_result1 = ara::exec::FunctionGroup::Create("CruiseControl");
    ara::exec::FunctionGroup fgroup1 = std::move(fgroup_result1).Value();
    auto fgStat_res1 = ara::exec::FunctionGroupState::Create(fgroup1, "HighWay");
    ara::exec::FunctionGroupState fgState1 = std::move(fgStat_res1).Value();

    if (noexcept(fgState1.Create(fgroup1, std::move(str))))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02326: TEST_RESULT = PASS --> Create method has <<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02326: TEST_RESULT = FAILED --> Create method doesn't have <<noexcept>> identifier, but "
                "it should have \n");
    }

    if (std::is_nothrow_move_constructible<ara::exec::FunctionGroupState>::value)
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02331: TEST_RESULT = PASS --> FunctionGroupState move constructor has <<noexcept>> "
                "identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02331: TEST_RESULT = FAILED --> FunctionGroupState move constructor method doesn't have "
                "<<noexcept>> identifier, but it should have \n");
    }

    if (noexcept(fgState1.~FunctionGroupState()))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02272: TEST_RESULT = PASS --> FunctionGroupState destructor has <<noexcept>> identifier "
                "\n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02272: TEST_RESULT = FAILED --> FunctionGroupState destructor method doesn't have "
                "<<noexcept>> identifier, but it should have \n");
    }

    if (std::is_nothrow_move_assignable<ara::exec::FunctionGroupState>::value)
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02332: TEST_RESULT = PASS --> FunctionGroupState move assignment operator has "
                "<<noexcept>> identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02332: TEST_RESULT = FAILED -->  FunctionGroupState move assignment operator doesn't "
                "have <<noexcept>> identifier, but it should have \n");
    }

    if (noexcept(fgState1.operator==(fgState)))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02273: TEST_RESULT = PASS --> FunctionGroupState eq operator has <<noexcept>> identifier "
                "\n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02273: TEST_RESULT = FAILED -->  FunctionGroupState eq operator doesn't have "
                "<<noexcept>> identifier, but it should have \n");
    }

    if (noexcept(fgState1.operator!=(fgState)))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02274: TEST_RESULT = PASS --> FunctionGroupState uneq operator has <<noexcept>> "
                "identifier \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02274: TEST_RESULT = FAILED -->  FunctionGroupState uneq operator doesn't have "
                "<<noexcept>> identifier, but it should have \n");
    }

    return result;
}

bool isNotDefaultConstructible()
{
    bool result = std::is_default_constructible<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 1 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02324: TEST_RESULT = FAILED --> FunctionGroupState should be non-constructible "
                       "with a default constructor, but it isn't \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02324: TEST_RESULT = PASS --> FunctionGroupState cannot be "
                                   "constructed with default constuctor \n");
    }();

    return result;
}

bool isNotCopyConstructible()
{
    bool result = std::is_copy_constructible<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 1 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02325: TEST_RESULT = FAILED --> FunctionGroupState should be non-constructible "
                       "with a copy constructor, but it isn't \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02325: TEST_RESULT = PASS --> FunctionGroupState cannot be "
                                   "constructed with copy constuctor \n");
    }();

    return result;
}

bool isMoveConstructible()
{
    bool result = std::is_move_constructible<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 0 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02331: TEST_RESULT = FAILED --> FunctionGroupState should be able to be "
                       "constructed with a move constructor, but it isn't \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02331: TEST_RESULT = PASS --> FunctionGroupState can be constructed "
                                   "with move constuctor \n");
    }();

    return !result;
}

bool isDestructible()
{
    bool result = std::is_destructible<ara::exec::FunctionGroupState>::value;
    [result] {
        return result == 0
                       ? TEST_PRINTF(
                               "----------------\nTesting SWS_EM_02272: TEST_RESULT = FAILED --> FunctionGroupState should be "
                               "destructible, but it isn't \n")
                       : TEST_PRINTF(
                               "----------------\nTesting SWS_EM_02272: TEST_RESULT = PASS --> FunctionGroupState can be destructible \n");
    }();

    return !result;
}

bool isNotCopyAssignable()
{
    bool result = std::is_copy_assignable<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 1 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02330: TEST_RESULT = FAILED --> FunctionGroupState shouldn't be able to use the "
                       "copy assignment operator, but it isn't \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02330: TEST_RESULT = PASS --> FunctionGroupState cannot use copy "
                                   "assignment operator \n");
    }();

    return result;
}

bool isMoveAssignable()
{
    bool result = std::is_move_assignable<ara::exec::FunctionGroupState>::value;

    [result] {
        return result == 0 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02332: TEST_RESULT = FAILED --> FunctionGroupState should be able to use the move "
                       "assignment operator, but it isn't \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02332: TEST_RESULT = PASS --> FunctionGroupState can use move "
                                   "assignment operator \n");
    }();

    return !result;
}

int isConst()
{
    int result = 0;

    if (has_const_lvalue_callable_eq_operator<ara::exec::FunctionGroupState>::value)
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02273: TEST_RESULT = FAILED --> Eq operator should be const method, but it isn't \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02273: TEST_RESULT = PASS --> Eq operator is a const method \n");
    }

    if (has_const_lvalue_callable_uneq_operator<ara::exec::FunctionGroupState>::value)
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02274: TEST_RESULT = FAILED --> Uneq operator should be const method, but it isn't \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02274: TEST_RESULT = PASS --> Uneq operator is a const method \n");
    }

    return result;
}

bool hasExpectedReturnType()
{
    using namespace ara::exec;
    bool result = std::is_same<decltype(FunctionGroupState::Create(fgroup, "Startup")), ara::core::Result<FunctionGroupState>>();

    [result] {
        return result == 0 ? TEST_PRINTF(
                       "----------------\nTesting SWS_EM_02326: TEST_RESULT = FAILED --> The return type of the Create() is NOT as "
                       "expected \n")
                           : TEST_PRINTF(
                                   "----------------\nTesting SWS_EM_02326: TEST_RESULT = PASS --> The return type of the Create() is as "
                                   "expected \n");
    }();

    return !result;
}

bool hasExpectedArgumentType()
{
    using namespace ara::exec;
    int result = 0;

    // Create: argument 1
    if(!has_param_type<const FunctionGroup&>(&FunctionGroupState::Create))
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02326: TEST_RESULT = FAILED --> Create() does not have a argument type of 'const FunctionGroup&', but it should. \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02326: TEST_RESULT = PASS --> Create() has a argument type of 'const FunctionGroup&'. \n");

    }

    // Create: argument 2
    if(!has_param_type<ara::core::StringView>(&FunctionGroupState::Create))
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02326: TEST_RESULT = FAILED --> Create() does not have a argument type of 'ara::core::StringView', but it should. \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02326: TEST_RESULT = PASS --> Create() has a argument type of 'ara::core::StringView'. \n");

    }

    return result;
}

bool isStatic()
{
    using namespace ara::exec;

    bool result = &FunctionGroupState::Create;

    result == false ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02326: TEST_RESULT = FAILED --> Create() is not static. \n")
                    : TEST_PRINTF(
                            "----------------\nTesting SWS_EM_02326: TEST_RESULT = PASS --> Create() is static. \n");

    return !result;
}

bool checkOperator()
{
    auto fgState_res_test = ara::exec::FunctionGroupState::Create(fgroup, "Test");
    ara::exec::FunctionGroupState fgState_test = std::move(fgState_res_test).Value();

    int result = 0;

    // operator == (const FunctionGroupState)
    if(fgState_test.operator == (fgState))
    {
        result += 1;
        TEST_PRINTF("----------------\nTesting SWS_EM_02273: TEST_RESULT = FAILED --> The comparison 'operator == (const FunctionGroupState)' between different 'FunctionGroupState' instances is true. \n");
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02273: TEST_RESULT = PASS --> The comparison 'operator == (const FunctionGroupState)' between different 'FunctionGroupState' instances is false. \n");
    }

    // operator != (const FunctionGroupState)
    if(fgState_test.operator != (fgState))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_02274: TEST_RESULT = PASS --> The comparison 'operator != (const FunctionGroupState)' between different 'FunctionGroupState' instances is true. \n");
    }
    else
    {
        result += 1;
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_02274: TEST_RESULT = FAILED --> The comparison 'operator != (const FunctionGroupState)' between different 'FunctionGroupState' instances is false. \n");
    }

    return result;
}

void runTests()
{
    bool result = 0;

    // call your test function here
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
    result |= hasExpectedArgumentType();
    result |= isStatic();
    result |= checkOperator();

    // verifying the result
    TEST_PRINTF("----------------\n");

    if (result)
    {
        TEST_FAILED("One or more tests failed"); // printing the result user-friendly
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

    TEST_START("T_Function_group_state_header_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    return 0;
}
