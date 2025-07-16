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
// /// @file      T_posixstruct_mp.cpp
// /// @brief     Quality test for the ProcessStateClientErrc enum class and PosixProcess struct
// /// @copyright DENSO Corporation 2023
// /// @author    Iulian Roman
// //=============================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

#include "exm/psc/PosixProcess.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include <experimental/functional>
#include <experimental/type_traits>
#include <string.h>
#include <type_traits>
#include <typeinfo>

bool isEnum()
{
    int fails = 0;

    if (std::is_enum<exm::psc::ProcessStateClientErrc>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = PASS -- > ProcessStateClientErrc is an enum class \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = FAILED -- > ProcessStateClientErrc should be an enum class, but it's NOT \n");
        fails++;
    }

    if (std::is_same<std::underlying_type<exm::psc::ProcessStateClientErrc>::type, ara::core::ErrorDomain::CodeType>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = PASS -- > ProcessStateClientErrc has an underlying type of 'ara::core::ErrorDomain::CodeType' \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = FAILED -- > ProcessStateClientErrc has not an underlying type of 'ara::core::ErrorDomain::CodeType' \n");
        fails++;
    }

    if (static_cast<int>(exm::psc::ProcessStateClientErrc::kGeneralError) == 1)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = PASS -- > ProcessStateClientErrc is an enum containing the entry kGeneralError with a value of 1. \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = FAILED -- > ProcessStateClientErrc is not an enum containing the entry kGeneralError with a value of 1, but it should be. \n");
        fails++;
    }

    if (static_cast<int>(exm::psc::ProcessStateClientErrc::kCommunicationError) == 2)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = PASS -- > ProcessStateClientErrc is an enum containing the entry kCommunicationError with a value of 2. \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = FAILED -- > ProcessStateClientErrc is not an enum containing the entry kCommunicationError with a value of 2, but it should be. \n");
        fails++;
    }

    if (static_cast<int>(exm::psc::ProcessStateClientErrc::kNoPosixProcess) == 3)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = PASS -- > ProcessStateClientErrc is an enum containing the entry kNoPosixProcess with a value of 3. \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = FAILED -- > ProcessStateClientErrc is not an enum containing the entry kNoPosixProcess with a value of 3, but it should be. \n");
        fails++;
    }

    if (static_cast<int>(exm::psc::ProcessStateClientErrc::kPosixProcessOverflow) == 4)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = PASS -- > ProcessStateClientErrc is an enum containing the entry kPosixProcessOverflow with a value of 4. \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100150: TEST_RESULT = FAILED -- > ProcessStateClientErrc is not an enum containing the entry kPosixProcessOverflow with a value of 4, but it should be. \n");
        fails++;
    }

    return fails != 0;
}

bool isStruct()
{
    int fails = 0;

    exm::psc::PosixProcess process;

    if (std::is_pod<exm::psc::PosixProcess>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = PASS -- > PosixProcess is a struct \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = FAILED -- > PosixProcess should be a struct, but it's NOT \n");
        fails++;
    }

    if (std::is_same<decltype(process.id), int16_t>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = PASS -- > PosixProcess struct has a field 'id' of type 'int16_t' \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = FAILED -- > PosixProcess struct doesn't have a field 'id' of type 'int16_t' \n");
        fails++;
    }

    if (std::is_same<decltype(process.processStateId), exm::apl::State>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = PASS -- > PosixProcess struct has a field 'processStateId' of type 'exm::apl::State' \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = FAILED -- > PosixProcess struct doesn't have a field 'processStateId' of type 'exm::apl::State' \n");
        fails++;
    }

    if (std::is_same<decltype(process.funcGroupStateId), int16_t>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = PASS -- > PosixProcess struct has a field 'funcGroupStateId' of type 'int16_t' \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = FAILED -- > PosixProcess struct doesn't have a field 'funcGroupStateId' of type 'int16_t' \n");
        fails++;
    }

    if (std::is_same<decltype(process.systemClockTimestamp), timespec>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = PASS -- > PosixProcess struct has a field 'systemClockTimestamp' of type 'timespec' \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = FAILED -- > PosixProcess struct doesn't have a field 'systemClockTimestamp' of type 'timespec' \n");
        fails++;
    }

    if (std::is_same<decltype(process.parsedByPHM), bool>::value)
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = PASS -- > PosixProcess struct has a field 'parsedByPHM' of type 'bool' \n");
    }
    else
    {
        TEST_PRINTF("----------------\nTesting SWS_EM_EXT_100169: TEST_RESULT = FAILED -- > PosixProcess struct doesn't have a field 'parsedByPHM' of type 'bool' \n");
        fails++;
    }

    return fails != 0;
}

void runTests()
{
    bool result = false;

    result |= isEnum();
    result |= isStruct();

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

    TEST_START("T_posixstruct_mp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    (void)argc;
    return 0;
}
