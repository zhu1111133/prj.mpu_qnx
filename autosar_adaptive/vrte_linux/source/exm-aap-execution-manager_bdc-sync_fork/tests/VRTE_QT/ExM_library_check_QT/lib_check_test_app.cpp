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
/// @file      execution_client_test_app.cpp
/// @brief     Application to check execution client interface
/// @copyright Robert Bosch GmbH 2019
/// @author    Daniel Unger
//=============================================================================

#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/StateClient.hpp"
#include "FileSync.hpp"
#include "test_support.hpp"
#include "log/Debug.hpp"

#if (EXM_AR_VERSION_R1911)

#include "ara/exec/state_client.h"
#include "bosch/vrte/exm/Thread.hpp"

int main( int argc, char* argv[] )
{

    TEST_START("lib_check_test_app");
    TEST_PRINTF("lib_check_test_app started\n");

    ara::exec::ExecutionClient client;

    ara::exec::StateClient stateClient;

    bosch::vrte::exm::Thread appThread(nullptr, nullptr, [](){});

    stateClient.GetInitialMachineStateTransitionResult();

    //Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (false == rv.HasValue())
    {
        TEST_FAILED("Could not report 'Running'");
    }

    //Reporting Terminating State
    auto rval = client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);
    if (false == rval.HasValue())
    {
        TEST_FAILED("Could not report 'Terminating'");
    }

    // Test complete
    TEST_PASSED();

    (void) argc;
    (void) argv;
    return 0;

}
#elif (EXM_AR_VERSION_R2011)

#include "ara/exec/state_client.h"
#include "bosch/vrte/exm/Thread.hpp"
#include "ara/exec/function_group.h"

int main( int argc, char* argv[] )
{

    TEST_START("lib_check_test_app");
    TEST_PRINTF("lib_check_test_app started\n");

    auto lm = [](ara::exec::FunctionGroup &FGObg)
    {
        TEST_PRINTF("Inside Lambda of T_SetState Test\n");
    };

    ara::exec::ExecutionClient client;

    ara::exec::StateClient stateClient(lm);

    bosch::vrte::exm::Thread appThread(nullptr, nullptr, [](){});

    stateClient.GetInitialMachineStateTransitionResult();

    //Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (false == rv.HasValue())
    {
        TEST_FAILED("Could not report 'Running'");
    }

    // Test complete
    TEST_PASSED();

    (void) argc;
    (void) argv;
    return 0;

}
#elif (EXM_AR_VERSION_R2111)

#include "ara/exec/state_client.h"
#include "bosch/vrte/exm/Thread.hpp"
#include "ara/exec/function_group.h"

int main( int argc, char* argv[] )
{

    TEST_START("lib_check_test_app");
    TEST_PRINTF("lib_check_test_app started\n");

    auto lm = [](ara::exec::FunctionGroup &FGObg)
    {
        TEST_PRINTF("Inside Lambda of T_SetState Test\n");
    };
    static_cast<void>(!lm);

    std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback;

    ara::exec::ExecutionClient client;

    ara::exec::StateClient stateClient(undefinedStateCallback);

    bosch::vrte::exm::Thread appThread(nullptr, nullptr, [](){});

    stateClient.GetInitialMachineStateTransitionResult();

    //Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (false == rv.HasValue())
    {
        TEST_FAILED("Could not report 'Running'");
    }

    // Test complete
    TEST_PASSED();

    (void) argc;
    (void) argv;
    return 0;

}
#else
class NotificationHandler : public bosch::vrte::exm::IStateClientNotificator
{
public:
    NotificationHandler()
    {
    }

    void ExpectNotifications(uint32_t amount)
    {

    }

    void SetStateFinished(bosch::vrte::exm::StateClientResult result,
            uint32_t nrOfFailedTransitions)
    {

    }

    void SetStatePartFinished(bosch::vrte::exm::StateClientResult result,
            const char* funcGroup, const char* funcGroupState)
    {

    }

    void GetStateFinished(bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t funcGroupStateSize)
    {
        (void)funcGroupState;
        (void)funcGroupStateSize;
    }
};

int main( int argc, char* argv[] )
{
    TEST_START("lib_check_test_app");
    TEST_PRINTF("lib_check_test_app started\n");

    ara::exec::ExecutionClient client;

    bosch::vrte::exm::StateClient stateClient;
    #if((EXM_CONFIG_TYPE_ECUCFG == 1) && (EXM_AR_VERSION_R1911 == 1))
        bosch::vrte::exm::Thread appThread(nullptr, nullptr, [](){});
    #endif
    NotificationHandler handler;

    stateClient.GetState(nullptr, nullptr, 0, handler);

    //Reporting Running State
    if (ara::exec::ExecutionReturnType::kSuccess != client.ReportExecutionState(ara::exec::ExecutionState::kRunning))
    {
        TEST_FAILED("Could not report 'Running'");
    }

    //Reporting Running State
    if (ara::exec::ExecutionReturnType::kSuccess != client.ReportExecutionState(ara::exec::ExecutionState::kTerminating))
    {
        TEST_FAILED("Could not report 'Terminating'");
    }

    // Test complete
    TEST_PASSED();

    (void) argc;
    (void) argv;
    return 0;
}
#endif
