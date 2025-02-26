// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // initialize ara::core
    auto rez = ara::core::Initialize();

    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // create an ara::log::Logger
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // InvalidFG create
    auto invalidFG_result = ara::exec::FunctionGroup::Create("InvalidFG");
    ara::exec::FunctionGroup invalidFG { invalidFG_result.Value().short_name };

    // InvalidFG state create
    auto invalidFGInvalidState_res = ara::exec::FunctionGroupState::Create(invalidFG, "InvalidState");
    ara::exec::FunctionGroupState invalidFGInvalidState { invalidFGInvalidState_res.Value().short_name_fg, invalidFGInvalidState_res.Value().short_name_state };

    // MachineFG create
    auto machineFG_result = ara::exec::FunctionGroup::Create("MachineFG");
    ara::exec::FunctionGroup machineFG { machineFG_result.Value().short_name };

    // MachineFG state create
    auto machineFGShutdown_res = ara::exec::FunctionGroupState::Create(machineFG, "Shutdown");
    ara::exec::FunctionGroupState machineFGShutdown { machineFGShutdown_res.Value().short_name_fg, machineFGShutdown_res.Value().short_name_state };

    // DefaultFG create
    auto defaultFG_result = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::FunctionGroup defaultFG { defaultFG_result.Value().short_name };

    // DefaultFG state create
    auto defaultFGOn_res = ara::exec::FunctionGroupState::Create(defaultFG, "On");
    ara::exec::FunctionGroupState defaultFGOn { defaultFGOn_res.Value().short_name_fg, defaultFGOn_res.Value().short_name_state };
    auto defaultFGVerify_res = ara::exec::FunctionGroupState::Create(defaultFG, "Verify");
    ara::exec::FunctionGroupState defaultFGVerify { defaultFGVerify_res.Value().short_name_fg, defaultFGVerify_res.Value().short_name_state };
    auto defaultFGRun_res = ara::exec::FunctionGroupState::Create(defaultFG, "Run");
    ara::exec::FunctionGroupState defaultFGRun { defaultFGRun_res.Value().short_name_fg, defaultFGRun_res.Value().short_name_state };
    auto defaultFGOff_res = ara::exec::FunctionGroupState::Create(defaultFG, "Off");
    ara::exec::FunctionGroupState defaultFGOff { defaultFGOff_res.Value().short_name_fg, defaultFGOff_res.Value().short_name_state };

    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
    ara::exec::StateClient state_client(undefinedStateCallback);

    // kInvalidArguments error testing
    // Request a state transition to InvalidFG::InvalidState
    logger.LogInfo() << "Requesting InvalidFG::InvalidState...";
    auto invalidFGInvalidState_future = state_client.SetState(invalidFGInvalidState);
    invalidFGInvalidState_future.wait();
    auto invalidFGInvalidState_future_result = invalidFGInvalidState_future.GetResult();
    if (!invalidFGInvalidState_future_result.HasValue())
    {
        auto expectedResult1 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInvalidArguments);

        if (invalidFGInvalidState_future_result.Error() == expectedResult1.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kInvalidArguments";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kInvalidArguments";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to InvalidFG::InvalidState succeeded";
    }

    sleep(5);

    // Request a state transition to DefaultFG::On
    logger.LogInfo() << "Requesting DefaultFG::On ";
    auto defaultFGOn_future = state_client.SetState(defaultFGOn);
    // This sleep time was added so that the state change has time to initiate before a new state change request
    sleep(1);

    // Request the state transition to DefaultFG::On a second time
    logger.LogInfo() << "Requesting DefaultFG::On - second time ";
    auto defaultFGOn_future2 = state_client.SetState(defaultFGOn);
    defaultFGOn_future2.wait();
    auto defaultFGOn_result2 = defaultFGOn_future2.GetResult();
    if (!defaultFGOn_result2.HasValue())
    {
        auto expectedResult2 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInTransitionToSameState);

        if (defaultFGOn_result2.Error() == expectedResult2.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kInTransitionToSameState";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kInTransitionToSameState";
        }
    }
    else
    {
        logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to DefaultFG::On succeeded";
    }

    sleep(5);

    // Request a state transition to DefaultFG::Verify
    logger.LogInfo() << "Requesting DefaultFG::Verify...";
    auto defaultFGVerify_future_first = state_client.SetState(defaultFGVerify);
    defaultFGVerify_future_first.wait();
    auto defaultFGVerify_result_first = defaultFGVerify_future_first.GetResult();

    // Request the state transition to DefaultFG::Verify a second time
    logger.LogInfo() << "Requesting DefaultFG::Verify...";
    auto defaultFGVerify_future = state_client.SetState(defaultFGVerify);
    defaultFGVerify_future.wait();
    auto defaultFGVerify_result = defaultFGVerify_future.GetResult();
    if (!defaultFGVerify_result.HasValue())
    {
        auto expectedResult3 = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kAlreadyInState);

        if (defaultFGVerify_result.Error() == expectedResult3.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kAlreadyInState";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kAlreadyInState";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to DefaultFG::Verify succeeded";
    }
    sleep(5);

    // Request a state transition to DefaultFG::Off
    logger.LogInfo() << "Requesting DefaultFG::Off...";
    auto defaultFGOff_future = state_client.SetState(defaultFGOff);
    defaultFGOff_future.wait();

    // Request a state transition to MachineFG::Shutdown
    logger.LogInfo() << "Requesting MachineFG::Shutdown...";
    state_client.SetState(machineFGShutdown);

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    (void)argc;
    return 0;
}
