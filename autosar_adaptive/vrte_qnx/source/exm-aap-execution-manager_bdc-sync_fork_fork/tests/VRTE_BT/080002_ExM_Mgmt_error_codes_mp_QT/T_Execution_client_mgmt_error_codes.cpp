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
/// @file      T_Execution_client_mgmt_error_codes.cpp
/// @brief     Quality test for the Execution Management Error Codes
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita
//====================================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

#include "ara/exec/IExecutionClient.hpp"
#include "ara/exec/execution_client.h"

bool enumkGeneralError()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kGeneralError) == 1 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kGeneralError should be 1 but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kGeneralError is as expected \n");

    return !result;
}

bool enumkInvalidArguments()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kInvalidArguments) == 2 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kInvalidArguments should be 2 but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kInvalidArguments is as expected \n");

    return !result;
}

bool enumkCommunicationError()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kCommunicationError) == 3 ? 1 : 0);

    result == 0
            ? TEST_PRINTF(
                    "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kCommunicationError should be 3 but it "
                    "isn't! \n")
            : TEST_PRINTF(
                    "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kCommunicationError is as expected \n");

    return !result;
}

bool enumkMetaModelError()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kMetaModelError) == 4 ? 1 : 0);

    return result == 0
                   ? TEST_PRINTF(
                           "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kMetaModelError should be 4 but "
                           "it isn't! \n")
                   : TEST_PRINTF(
                           "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kMetaModelError is as expected \n");

    return !result;
}

bool enumkCancelled()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kCancelled) == 5 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kCancelled should be 5 but it isn't! \n")
                : TEST_PRINTF("----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kCancelled is as expected \n");

    return !result;
}

bool enumkFailed()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kFailed) == 6 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kFailed should be 6 but it isn't! \n")
                : TEST_PRINTF("----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kFailed is as expected \n");

    return !result;
}

bool enumkFailedUnexpectedTerminationOnExit()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kFailedUnexpectedTerminationOnExit) == 7 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kFailedUnexpectedTerminationOnExit should be 7 "
            "but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kFailedUnexpectedTerminationOnExit is "
                        "as expected \n");

    return !result;
}

bool enumkFailedUnexpectedTerminationOnEnter()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter) == 8 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kFailedUnexpectedTerminationOnEnter should be 8 "
            "but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kFailedUnexpectedTerminationOnEnter "
                        "is as expected \n");

    return !result;
}

bool enumkInvalidTransition()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kInvalidTransition) == 9 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kInvalidTransition should be 9 but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kInvalidTransition is as expected \n");

    return !result;
}

bool enumkAlreadyInState()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kAlreadyInState) == 10 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kAlreadyInState should be 10 but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kAlreadyInState is as expected \n");

    return !result;
}

bool enumkInTransitionToSameState()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kInTransitionToSameState) == 11 ? 1 : 0);

    result == 0
            ? TEST_PRINTF(
                    "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kInTransitionToSameState should be 11 "
                    "but it isn't! \n")
            : TEST_PRINTF(
                    "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kTransitionToSameState is as expected \n");

    return !result;
}

bool enumkNoTimeStamp()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kNoTimeStamp) == 12 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kNoTimeStamp should be 12 but it isn't! \n")
                : TEST_PRINTF("----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kNoTimeStamp is as expected \n");

    return !result;
}

bool enumkCycleOverrun()
{
    bool result = (static_cast<int>(ara::exec::ExecErrc::kCycleOverrun) == 13 ? 1 : 0);

    result == 0 ? TEST_PRINTF(
            "----------------\nTesting SWS_EM_02281: TEST_RESULT = FAILED --> The value of kCycleOverrun should be 13 but it isn't! \n")
                : TEST_PRINTF(
                        "----------------\nTesting SWS_EM_02281: TEST_RESULT = PASS --> The value of kCycleOverrun is as expected \n");

    return !result;
}

void runTests()
{
    bool result = 0;

    // call your test function here
    result |= enumkGeneralError();
    result |= enumkInvalidArguments();
    result |= enumkCommunicationError();
    result |= enumkMetaModelError();
    result |= enumkCancelled();
    result |= enumkFailed();
    result |= enumkFailedUnexpectedTerminationOnExit();
    result |= enumkFailedUnexpectedTerminationOnEnter();
    result |= enumkInvalidTransition();
    result |= enumkAlreadyInState();
    result |= enumkInTransitionToSameState();
    result |= enumkNoTimeStamp();
    result |= enumkCycleOverrun();

    // verifying the result
    TEST_PRINTF("----------------\n");

    if (!result)
    {
        TEST_FAILED("One or more tests failed");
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

    TEST_START("T_Execution_client_mgmt_error_codes");
    TEST_PRINTF("In Application %s \n", argv[0]);

    runTests();

    return 0;
}
