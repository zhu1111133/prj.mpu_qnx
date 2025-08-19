//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      demo_state_manager.cpp
/// @brief     Execution Manager Integration Test
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

// Includes from the project
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "bosch/vrte/exm/StateClient.hpp"

// Test relevant includes
#include "ExpectationsWrapper.hpp"
#include "FileSync.hpp"
#include "test_support.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"

class MyStateClient : public bosch::vrte::exm::IStateClientNotificator
{
public:
    MyStateClient(const char* fg_name_)
        : error(0)
    {
        memset(fg_name, 0, sizeof(fg_name));
        size_t length = strnlen(fg_name_, sizeof(fg_name));
        memcpy(this->fg_name, fg_name_, length);
    }

    void SetStateFinished(bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions)
    {
        switch (result)
        {
            case bosch::vrte::exm::StateClientResult::OK:
                printf("Set state successfully finished.\n");
                break;
            case bosch::vrte::exm::StateClientResult::CANCELLED:
            case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            case bosch::vrte::exm::StateClientResult::FAILED:
            case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
            case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
            case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            case bosch::vrte::exm::StateClientResult::TIMEOUT:
            default:
                error--;
                printf(
                    "Set State transition failed with: %d. Nr of failed transitions: %d\n",
                    result,
                    nrOfFailedTransitions);
                break;
        }
        expecWaiter.SignalOneCall();
    }

    void SetStatePartFinished(
        bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState)
    {
        switch (result)
        {
            case bosch::vrte::exm::StateClientResult::OK:
                printf(
                    "Set State transition for FuncGroup %s successfully completed transition to "
                    "%s.\n",
                    funcGroup,
                    funcGroupState);
                break;
            case bosch::vrte::exm::StateClientResult::CANCELLED:
            case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            case bosch::vrte::exm::StateClientResult::FAILED:
            case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
            case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
            case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            case bosch::vrte::exm::StateClientResult::TIMEOUT:
            default:
                error--;
                printf(
                    "Set State transition for FuncGroup %s failed with: %d. State: %s\n",
                    funcGroup,
                    result,
                    funcGroupState);
                break;
        }
    }

    void GetStateFinished(
        bosch::vrte::exm::StateClientResult result, const char* funcGroupState, uint32_t funcGroupStateSize)
    {
        (void)funcGroupState;
        (void)funcGroupStateSize;
        switch (result)
        {
            case bosch::vrte::exm::StateClientResult::OK:
                printf("Got state: %s\n", funcGroupState);
                break;
            case bosch::vrte::exm::StateClientResult::CANCELLED:
            case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            case bosch::vrte::exm::StateClientResult::FAILED:
            case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
            case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
            case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            case bosch::vrte::exm::StateClientResult::TIMEOUT:
            default:
                error--;
                printf("Get state failed with %d\n", static_cast<uint32_t>(result));
                break;
        }
        expecWaiter.SignalOneCall();
    }

    int ChangeStateTo(const char* state_name)
    {
        if (stateClient.SetState(fg_name, state_name, *this) != bosch::vrte::exm::StateClientResult::OK)
        {
            // error!
            return -1;
        }
        expecWaiter.IncrementExpectationsBy(1);
        // successful set state request
        return 0;
    }

    int GetState(char* state_buffer, int max_size)
    {      
        if (stateClient.GetState(fg_name, state_buffer, max_size, *this)
            != bosch::vrte::exm::StateClientResult::OK)
        {
            // error!
            return -1;
        }
        // successful set state request
        expecWaiter.IncrementExpectationsBy(1);
        return 0;
    }

    int GetState_timeout(char* state_buffer, int max_size, int timeout)
    {
        if (stateClient.GetState(fg_name, state_buffer, max_size, *this, timeout)
            != bosch::vrte::exm::StateClientResult::OK)
        {
            // error!
            return -1;
        }
        // successful set state request
        expecWaiter.IncrementExpectationsBy(1);
        return 0;
    }

    int StartWaiting()
    {
        expecWaiter.StartWaiting(60000);

        return error;
    }

    void GetExecutionErrorFinished(::bosch::vrte::exm::StateClientResult result,
                    const char* process, uint32_t processNameSize){}

private:
    int error;
    char fg_name[100];
    bosch::vrte::exm::StateClient stateClient;
    exm::testing::ExpectationsWrapper expecWaiter;
};

TEST(ecucfgIntTest, InstanceSmSgids)
{
    gid_t list[1024];
    int ret = getgroups(1024, list);
    ASSERT_EQ(ret, 8);

    std::vector<gid_t> vGid;
    for (int i = 0u; i < ret; i++)
    {
        vGid.push_back(list[i]);
    }

    sort(vGid.begin(), vGid.end());

    ASSERT_THAT(vGid, ::testing::ElementsAre(4, 11, 14, 23, 76, 500, 20648, 5006467));
}

TEST(ecucfgIntTest, UidGid)
{
    uid_t uid = getuid();
    ASSERT_EQ(uid, 0);

    gid_t gid = getgid();
    ASSERT_EQ(gid, 0);
}

TEST(ecucfgIntTest, ReportRunning)
{
    // Reporting Running State --> complete startup state
    EXPECT_REPORT_STATE_OK(kRunning);
}

TEST(ecucfgIntTest, ExecClientExtCheck)
{
    bosch::vrte::exm::ExecutionClientExt client;

    ASSERT_STREQ(client.GetProcessIdentifier(), "InstanceSM");
    //ASSERT_STREQ(client.GetlogTraceProcessId(), "SM");
    //ASSERT_STREQ(client.GetlogTraceDefaultLogLevel(), "info");
}

TEST(ecucfgIntTest, WaitForStartupStateCompletion)
{
    MyStateClient machine_state("MachineFG");
    char state_str[1024];
    int rv;

    rv = machine_state.GetState_timeout(state_str, sizeof(state_str), 5000);
    ASSERT_EQ(rv, 0);

    rv = machine_state.StartWaiting();
    ASSERT_EQ(rv, 0);
    ASSERT_STREQ(state_str, "Startup");
}

TEST(ecucfgIntTest, GetStateCruiseControl)
{
    MyStateClient CruiseControl("CruiseControl");
    char state_str[1024];
    int rv;

    rv = CruiseControl.GetState(state_str, sizeof(state_str));
    ASSERT_EQ(rv, 0);

    rv = CruiseControl.StartWaiting();
    ASSERT_EQ(rv, 0);
    ASSERT_STREQ(state_str, "Off");
}

// This test can be uncommented once following PWI is closed : 16217 - [EXM][STUDIO][PIN] EXM nodeData not considering FunctionGroups without mapped processes
// TEST(ecucfgIntTest, GetStateEmptyFuncGroup)
// {
//     MyStateClient EmptyFuncGroup("EmptyFuncGroup");
//     char state_str[1024];
//     int rv;

//     rv = EmptyFuncGroup.GetState(state_str, sizeof(state_str));
//     ASSERT_EQ(rv, 0);

//     rv = EmptyFuncGroup.StartWaiting();
//     ASSERT_EQ(rv, 0);
//     ASSERT_STREQ(state_str, "Off");
// }

TEST(ecucfgIntTest, SetStateCruiseControlCity)
{
    MyStateClient CruiseControl("CruiseControl");
    int rv;

    rv = CruiseControl.ChangeStateTo("City");
    ASSERT_EQ(rv, 0);

    rv = CruiseControl.StartWaiting();
    ASSERT_EQ(rv, 0);
}

TEST(ecucfgIntTest, SetStateCruiseControlHighWay)
{
    MyStateClient CruiseControl("CruiseControl");
    int rv;

    rv = CruiseControl.ChangeStateTo("HighWay");
    ASSERT_EQ(rv, 0);

    rv = CruiseControl.StartWaiting();
    ASSERT_EQ(rv, 0);
}

TEST(ecucfgIntTest, SetStateCruiseControlOff)
{
    MyStateClient CruiseControl("CruiseControl");
    int rv;

    rv = CruiseControl.ChangeStateTo("Off");
    ASSERT_EQ(rv, 0);

    rv = CruiseControl.StartWaiting();
    ASSERT_EQ(rv, 0);
}

int main(int argc, char* argv[])
{
    TEST_START("sm_ecucfg_int_test_wo_codegen");

    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    while (1)
    {
        sleep(1);
    }

    return result;
}
