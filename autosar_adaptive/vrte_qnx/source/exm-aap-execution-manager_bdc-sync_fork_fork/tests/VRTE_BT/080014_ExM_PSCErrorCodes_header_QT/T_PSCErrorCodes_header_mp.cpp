//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      T_PSCErrorCodes_header_mp.cpp
/// @brief     Quality test for the Process State Client ErrorCode header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//====================================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"

#include "exm/psc/ProcessStateClientErrorCodes.hpp"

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

/**
 * Helper function to standardise the reporting of pass/fail result.
 * @note This declaration and definition could be moved elsewhere to be used more widely.
 * @param[in] requirementNumber The software requirement number (from the AUTOSAR specification).
 * If set to zero, just print the standard banner (between tests for cosmetic reasons).
 * @param[in] passed true if the test passed, false if the test failed.
 * @param[in] extraTextPass A string literal to be shown if the test passed.
 * @param[in] extraTextFail A string literal to be shown if the test failed.
 */
int printResult(int requirementNumber, bool passed, char const* extraTextPass = nullptr, char const* extraTextFail = nullptr);

int printResult(int requirementNumber, bool passed, char const* extraTextPass, char const* extraTextFail)
{
    TEST_PRINTF("----------------\n");
    if (requirementNumber > 0)
    {
        auto extraText = (passed ? extraTextPass : extraTextFail);

        TEST_PRINTF(
                "Testing SWS_EM_EXT_%05d: TEST_RESULT = %s%s%s \n",
                requirementNumber,
                (passed ? "PASS" : "FAILED"),
                (extraText == nullptr ? "" : " --> "),
                (extraText == nullptr ? "" : extraText));
    }

    int returnValue = 0;
    if (passed == false)
    {
        returnValue = 1;
    }
    return returnValue;
}

bool isClass()
{
    bool result = false;
    int failureCount = 0;

    result = std::is_class<exm::psc::ExecException>::value;
    failureCount += printResult(239952, result, "ExecException is a class.", "ExecException is not a class but it should be.");

    result = std::is_class<exm::psc::ProcessStateClientErrDomain>::value;
    failureCount += printResult(
            239954, result, "ProcessStateClientErrDomain is a class.", "ProcessStateClientErrDomain is not a class but it should be.");

    return (failureCount == 0);
}

bool isFinal()
{
    bool result = false;
    int failureCount = 0;

    // Test 4d
    result = std::is_final<exm::psc::ProcessStateClientErrDomain>::value;
    failureCount += printResult(
            239954,
            result,
            "ProcessStateClientErrDomain is a final class.",
            "ProcessStateClientErrDomain is not a final class but it should be.");

    return (failureCount == 0);
}

bool isFunction()
{
    bool result = false;
    int failureCount = 0;

    // It doesn't look like you can check a constructor is a function like this...
    // See elsewhere where the default constructor is tested...
    result = std::is_function<exm::psc::ExecException()>::value;
    failureCount += printResult(
            239953, result, "ExecException constructor is a function.", "ExecException constructor is not a function but it should be.");

    result = std::is_function<exm::psc::ProcessStateClientErrDomain()>::value;
    failureCount += printResult(
            239955,
            result,
            "ProcessStateClientErrDomain constructor is a function.",
            "ProcessStateClientErrDomain constructor is not a function but it should be.");

    result = std::is_member_function_pointer<decltype(&exm::psc::ProcessStateClientErrDomain::Name)>::value;
    failureCount += printResult(
            239956,
            result,
            "ProcessStateClientErrDomain::Name is a function.",
            "ProcessStateClientErrDomain::Name is not a function but it should be.");

    result = std::is_member_function_pointer<decltype(&exm::psc::ProcessStateClientErrDomain::Message)>::value;
    failureCount += printResult(
            239957,
            result,
            "ProcessStateClientErrDomain::Message is a function.",
            "ProcessStateClientErrDomain::Message is not a function but it should be.");

    result = std::is_member_function_pointer<decltype(&exm::psc::ProcessStateClientErrDomain::ThrowAsException)>::value;
    failureCount += printResult(
            239958,
            result,
            "ProcessStateClientErrDomain::ThrowAsException is a function.",
            "ProcessStateClientErrDomain::ThrowAsException is not a function but it should be.");

    result = std::is_function<decltype(exm::psc::GetProcessStateClientErrDomain)>::value;
    failureCount += printResult(
            239959,
            result,
            "GetProcessStateClientErrDomain is a function.",
            "GetProcessStateClientErrDomain is not a function but it should be.");

    result = std::is_function<decltype(exm::psc::MakeErrorCode)>::value;
    failureCount += printResult(239960, result, "MakeErrorCode is a function.", "MakeErrorCode is not a function but it should be.");

    return (failureCount == 0);
}

int isNoexcept()
{
    bool result = false;
    int failureCount = 0;
    exm::psc::ProcessStateClientErrc eCode = exm::psc::ProcessStateClientErrc::kGeneralError;
    ara::core::ErrorDomain::SupportDataType data = 1;
    ara::core::ErrorCode araCoreErrCode = exm::psc::MakeErrorCode(eCode, data);
    exm::psc::ProcessStateClientErrDomain pscDomain;

    result = noexcept(exm::psc::ExecException(araCoreErrCode));
    failureCount += printResult(
            239952,
            result,
            "ExecException constructor has <<noexcept>> identifier.",
            "ExecException constructor has not got <<noexcept>> identifier, but it should.");

    result = noexcept(exm::psc::ProcessStateClientErrDomain());
    failureCount += printResult(
            239955,
            result,
            "ProcessStateClientErrDomain constructor has <<noexcept>> identifier.",
            "ProcessStateClientErrDomain constructor has not got <<noexcept>> identifier, but it should.");

    result = noexcept(pscDomain.Name());
    failureCount += printResult(
            239956,
            result,
            "ProcessStateClientErrDomain::Name method has <<noexcept>> identifier.",
            "ProcessStateClientErrDomain::Name method has not got <<noexcept>> identifier, but it should.");

    result = noexcept(pscDomain.Message(1));
    failureCount += printResult(
            239957,
            result,
            "ProcessStateClientErrDomain::Message method has <<noexcept>> identifier.",
            "ProcessStateClientErrDomain::Message method has not got <<noexcept>> identifier, but it should.");

    result = noexcept(pscDomain.ThrowAsException(araCoreErrCode));
    failureCount += printResult(
            239958,
            !result,
            "ProcessStateClientErrDomain::ThrowAsException method has not got <<noexcept>> identifier.",
            "ProcessStateClientErrDomain::ThrowAsException method has got <<noexcept>> identifier, but it should not.");

    result = noexcept(exm::psc::GetProcessStateClientErrDomain());
    failureCount += printResult(
            239959,
            result,
            "GetProcessStateClientErrDomain method has <<noexcept>> identifier.",
            "GetProcessStateClientErrDomain method has not got <<noexcept>> identifier, but it should.");

    result = noexcept(exm::psc::MakeErrorCode(eCode, data));
    failureCount += printResult(
            239960,
            result,
            "MakeErrorCode method has <<noexcept>> identifier.",
            "MakeErrorCode method has not got <<noexcept>> identifier, but it should.");

    return (failureCount == 0);
}

bool isBaseOf()
{
    bool result = false;
    int failureCount = 0;

    result = std::is_base_of<ara::core::Exception, exm::psc::ExecException>::value;
    failureCount += printResult(
            239952,
            result,
            "ExecException is derived from 'ara::core::Exception'.",
            "ExecException is not derived from 'ara::core::Exception', but it should be.");

    result = std::is_base_of<ara::core::ErrorDomain, exm::psc::ProcessStateClientErrDomain>::value;
    failureCount += printResult(
            239954,
            result,
            "ProcessStateClientErrDomain is derived from 'ara::core::ErrorDomain'.",
            "ProcessStateClientErrDomain is not derived from 'ara::core::ErrorDomain', but it should be.");

    return (failureCount == 0);
}

bool isConstructible()
{
    bool result = false;
    int failureCount = 0;

    result = std::is_constructible<exm::psc::ExecException, ara::core::ErrorCode>::value;
    failureCount += printResult(
            239952,
            result,
            "ExecException can be constructed with a constructor using a suitable parameter.",
            "ExecException should be constructible with a constructor using a suitable parameter, but it can not.");

    result = std::is_constructible<exm::psc::ExecException>::value;
    failureCount += printResult(
            239952,
            !result,
            "ExecException can not be constructed with a constructor which has no parameters.",
            "ExecException should not be able to be constructed with a constructor which has no parameters, but it can.");

    result = std::is_constructible<exm::psc::ExecException, int>::value;
    failureCount += printResult(
            239952,
            !result,
            "ExecException can not be constructed with a constructor using an (invalid) 'int' parameter.",
            "ExecException should not be able to be constructed with a constructor using an (invalid) 'int' parameter, but it can.");

    result = std::is_constructible<exm::psc::ExecException, void*>::value;
    failureCount += printResult(
            239952,
            !result,
            "ExecException can not be constructed with a constructor using an (invalid) 'void*' parameter.",
            "ExecException should not be able to be constructed with a constructor using an (invalid) 'void*' parameter, but it can.");

    return (failureCount == 0);
}

bool isDefaultConstructible()
{
    bool result = false;
    int failureCount = 0;

    result = std::is_default_constructible<exm::psc::ExecException>::value;
    failureCount += printResult(
            239952,
            !result,
            "ExecException should not be constructible with a default constructor.",
            "ExecException should not be constructible with a default constructor, but it can.");

    result = std::is_default_constructible<exm::psc::ProcessStateClientErrDomain>::value;
    failureCount += printResult(
            239954,
            result,
            "ProcessStateClientErrDomain can be constructed with default constructor.",
            "ProcessStateClientErrDomain should be constructible with a default constructor, but it can not.");

    return (failureCount == 0);
}

// Create an instance of an ErrorCode object to pass in to other methods
const ara::core::ErrorCode gCoreErrCode = exm::psc::MakeErrorCode(exm::psc::ProcessStateClientErrc::kGeneralError, 1);

// Generate the templates needed to instantiate the objects
CONST_LVALUE_CALLABLE_TEMPLATE_0P(Name)
CONST_LVALUE_CALLABLE_TEMPLATE_1P(Message, 1)
CONST_LVALUE_CALLABLE_TEMPLATE_1P(ThrowAsException, gCoreErrCode)

int isConst()
{
    bool result = false;
    int failureCount = 0;

    result = CONST_LVALUE_CALLABLE_INSTANCE(exm::psc::ProcessStateClientErrDomain, Name);
    failureCount += printResult(
            239956,
            result,
            "ProcessStateClientErrDomain::Name is declared const.",
            "ProcessStateClientErrDomain::Name is not declared const, but it should.");

    result = CONST_LVALUE_CALLABLE_INSTANCE(exm::psc::ProcessStateClientErrDomain, Message);
    failureCount += printResult(
            239957,
            result,
            "ProcessStateClientErrDomain::Message is declared const.",
            "ProcessStateClientErrDomain::Message is not declared const, but it should.");

    result = CONST_LVALUE_CALLABLE_INSTANCE(exm::psc::ProcessStateClientErrDomain, ThrowAsException);
    failureCount += printResult(
            239958, true, "ProcessStateClientErrDomain::ThrowAsException takes a single const ara::core::ErrorCode reference.", "n/a.");

    result = CONST_LVALUE_CALLABLE_INSTANCE(exm::psc::ProcessStateClientErrDomain, ThrowAsException);
    failureCount += printResult(
            239958,
            result,
            "ProcessStateClientErrDomain::ThrowAsException is declared const.",
            "ProcessStateClientErrDomain::ThrowAsException is not declared const, but it should.");

    return (failureCount == 0);
}

bool hasExpectedReturnType()
{
    bool result = false;
    int failureCount = 0;
    exm::psc::ProcessStateClientErrc eCode = exm::psc::ProcessStateClientErrc::kGeneralError;
    ara::core::ErrorDomain::SupportDataType data = 1;
    exm::psc::ProcessStateClientErrDomain pscDomain;

    result = std::is_same<decltype(pscDomain.Name()), const char*>::value;
    failureCount += printResult(
            239956,
            result,
            "ProcessStateClientErrDomain::Name has a return type of 'const char*'.",
            "ProcessStateClientErrDomain::Name does not have a return type of 'const char*', but it should.");

    result = std::is_same<decltype(pscDomain.Message(1)), const char*>::value;
    failureCount += printResult(
            239957,
            result,
            "ProcessStateClientErrDomain::Message has a return type of 'const char*'.",
            "ProcessStateClientErrDomain::Message does not have a return type of 'const char*', but it should.");

    result = std::is_same<decltype(exm::psc::GetProcessStateClientErrDomain()), const ara::core::ErrorDomain&>::value;
    failureCount += printResult(
            239959,
            result,
            "ProcessStateClientErrDomain::GetProcessStateClientErrDomain has a return type of 'const ara::core::ErrorDomain&'.",
            "ProcessStateClientErrDomain::GetProcessStateClientErrDomain does not have a return type of 'const ara::core::ErrorDomain&', "
            "but it should.");

    result = std::is_same<decltype(exm::psc::MakeErrorCode(eCode, data)), ara::core::ErrorCode>::value;
    failureCount += printResult(
            239960,
            result,
            "ProcessStateClientErrDomain::MakeErrorCode has a return type of 'ara::core::ErrorCode'.",
            "ProcessStateClientErrDomain::MakeErrorCode does not have a return type of 'ara::core::ErrorCode', but it should.");

    return (failureCount == 0);
}

void runTests()
{
    bool result = true;

    // Use a BIT-wise & to compare the results. All tests will be performed (because there is no
    // short-circuit evaluation) and the result will be false if any test fails (or true if all pass).

    // Call your test functions here...
    result &= isClass();
    result &= isFinal();
    result &= isFunction();
    result &= isBaseOf();
    result &= isNoexcept();
    result &= isConstructible();
    result &= isDefaultConstructible();
    result &= isConst();
    result &= hasExpectedReturnType();

    // Write the final banner
    printResult(0, true);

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

    TEST_START("T_ProcessStateClientErrorCodes");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    return 0;
}
