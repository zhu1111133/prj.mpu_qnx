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
/// @file      T_iprocstatecl_mp.cpp
/// @brief     Quality test for the IProcessStateClient class and members
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita
//====================================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

#include "exm/psc/IProcessStateClient.hpp"
#include <experimental/functional>
#include <experimental/type_traits>
#include <type_traits>
#include <typeinfo>

bool isClass()
{
    if (std::is_class<exm::psc::IProcessStateClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100160: TEST_RESULT = PASS --> IProcessStateClient is a class \n");
        return false;
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100160: TEST_RESULT = FAILED --> IProcessStateClient should be a class, but it is "
                "NOT \n");
        return true;
    }
}

bool isNoExcept()
{
    if (noexcept(exm::psc::IProcessStateClient::~IProcessStateClient))
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100162: TEST_RESULT = PASS --> IProcessStateClient's destructor has the noexcept "
                "exception safety specifier \n");
        return false;
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100162: TEST_RESULT = FAILED --> IProcessStateClient's destructor does NOT have the "
                "noexcept exception safety specifier \n");
        return true;
    }
}

bool isDestructible()
{
    if (std::is_destructible<exm::psc::IProcessStateClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100162: TEST_RESULT = PASS --> The IProcessStateClient class is destructible \n");
        return false;
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100162: TEST_RESULT = FAILED --> The IProcessStateClient class is not destructible, "
                "but it should be \n");
        return true;
    }
}

bool isNotCopyConstructible()
{
    if (std::is_copy_constructible<exm::psc::IProcessStateClient>::value)
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100163: TEST_RESULT = FAILED --> IProcessStateClient should be non-constructible "
                "with a copy constructor, but it is \n");
        return true;
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100163: TEST_RESULT = PASS --> IProcessStateClient cannot be constructed with copy "
                "constuctor \n");
        return false;
    }
}

bool isMoveAssignable()
{
    if (std::is_move_assignable<exm::psc::IProcessStateClient>::value)
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100164: TEST_RESULT = FAILED --> IProcessStateClient shouldn't be able to use the "
                "move assignment operator, but it is \n");
        return true;
    }
    else
    {
        TEST_PRINTF(
                "----------------\nTesting SWS_EM_EXT_100164: TEST_RESULT = PASS --> IProcessStateClient can't use move assignment "
                "operator \n");
        return false;
    }
}

void runTests()
{
    bool result = false;

    result |= isClass();
    result |= isNoExcept();
    result |= isDestructible();
    result |= isNotCopyConstructible();
    result |= isMoveAssignable();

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

    TEST_START("T_iprocstatecl_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    return 0;
}
