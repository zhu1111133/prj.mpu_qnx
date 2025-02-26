// //=============================================================================
// // C O P Y R I G H T
// //-----------------------------------------------------------------------------
// // Copyright (c) 2023 by DENSO Corporation. All rights reserved.
// //
// // This file is property of DENSO Corporation. Any unauthorized copy, use or
// // distribution is an offensive act against international law and may be
// // prosecuted under federal law. Its content is company confidential.
// //=============================================================================
// //
// /// @file      T_iprocdatabasecl_mp.cpp
// /// @brief     Quality test for the IProcessDataBaseClient class and members
// /// @copyright DENSO Corporation 2023
// /// @author    Iulian Roman
// //=============================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

#include "exm/psc/IProcessDataBaseClient.hpp"
#include "exm/psc/ProcessDataBaseClient.hpp"
#include <experimental/functional>
#include <experimental/type_traits>
#include <type_traits>
#include <typeinfo>

bool isClass()
{
    if (std::is_class<exm::psc::IProcessDataBaseClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100151: TEST_RESULT = PASS -- > IProcessDataBaseClient is a class \n");
        return false;
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100151: TEST_RESULT = FAILED -- > IProcessDataBaseClient should be a class, but it is NOT \n");
        return true;
    }
}

bool isNoExcept()
{
    if (noexcept(exm::psc::IProcessDataBaseClient::~IProcessDataBaseClient))
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100153: TEST_RESULT = PASS -- > IProcessDataBaseClient's destructor has the noexcept exception safety specifier \n");
        return false;
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100153: TEST_RESULT = FAILED -- > IProcessDataBaseClient's destructor does NOT have the noexcept exception safety specifier \n");
        return true;
    }
}

bool isDestructible()
{
    if (std::is_destructible<exm::psc::IProcessDataBaseClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100153: TEST_RESULT = PASS -- > The IProcessDataBaseClient class is destructible \n");
        return false;
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100153: TEST_RESULT = FAILED -- > The IProcessDataBaseClient class is not destructible, but it should be \n");
        return true;
    }
}

bool isNotCopyConstructible()
{
    if (std::is_copy_constructible<exm::psc::IProcessDataBaseClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100154: TEST_RESULT = FAILED -- > IProcessDataBaseClient should be non-constructible with a copy constructor, but it is \n");
        return true;
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100154: TEST_RESULT = PASS -- > IProcessDataBaseClient cannot be constructed with copy constuctor \n");
        return false;
    }
}

bool isMoveAssignable()
{
    if (std::is_move_assignable<exm::psc::IProcessDataBaseClient>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100155: TEST_RESULT = FAILED -- > IProcessDataBaseClient shouldn't be able to use the move assignment operator, but it is \n");
        return true;
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100155: TEST_RESULT = PASS -- > IProcessDataBaseClient can't use move assignment operator \n");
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
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("T_iprocdatabasecl_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void)argc;
    return 0;
}
