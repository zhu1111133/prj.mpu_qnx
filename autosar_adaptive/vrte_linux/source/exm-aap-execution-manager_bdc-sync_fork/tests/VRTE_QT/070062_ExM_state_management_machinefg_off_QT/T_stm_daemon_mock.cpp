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
/// @author    Hiroki Seki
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
#include <utility>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    // Install a signal handler for gracefull termination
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

    // report "running" to EXM
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // MachineFG create
    auto machinefg_result = ara::exec::FunctionGroup::Create("MachineFG");
    ara::exec::FunctionGroup machinefg { machinefg_result.Value().short_name };

    // MachineFG state create
    auto machinefgoff_res = ara::exec::FunctionGroupState::Create(machinefg, "Off");
    ara::exec::FunctionGroupState machinefgoff { machinefgoff_res.Value().short_name_fg, machinefgoff_res.Value().short_name_state };
    auto machinefgshutdown_res = ara::exec::FunctionGroupState::Create(machinefg, "Shutdown");
    ara::exec::FunctionGroupState machinefgshutdown { machinefgshutdown_res.Value().short_name_fg, machinefgshutdown_res.Value().short_name_state };

    // DefaultFG create
    auto defaultfg_result = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::FunctionGroup defaultfg { defaultfg_result.Value().short_name };

    // DefaultFG state create
    auto defaultfgon_res = ara::exec::FunctionGroupState::Create(defaultfg, "On");
    ara::exec::FunctionGroupState defaultfgon { defaultfgon_res.Value().short_name_fg, defaultfgon_res.Value().short_name_state };
    auto defaultfgoff_res = ara::exec::FunctionGroupState::Create(defaultfg, "Off");
    ara::exec::FunctionGroupState defaultfgoff { defaultfgoff_res.Value().short_name_fg, defaultfgoff_res.Value().short_name_state };

    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
    ara::exec::StateClient state_client(undefinedStateCallback);

    // Request a state transition to DefaultFG::On
    logger.LogInfo() << "Requesting DefaultFG::On...";
    auto defaultfgon_future = state_client.SetState(defaultfgon);
    defaultfgon_future.wait();
    auto defaultfgon_result = defaultfgon_future.GetResult();
    if (defaultfgon_result.HasValue())
    {
        logger.LogInfo() << "testing requirement SWS_EM_01067 : TEST_RESULT=PASS --> SetState to DefaultFG::On succeeded";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01067 : TEST_RESULT=FAILED --> SetState to DefaultFG::On failed";
    }

    // Request a state transition to MachineFG::Off
    logger.LogInfo() << "Requesting MachineFG::Off...";
    auto machinefgoff_future = state_client.SetState(machinefgoff);
    machinefgoff_future.wait();
    auto machinefgoff_result = machinefgoff_future.GetResult();
    if (!machinefgoff_result.HasValue())
    {
        auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInvalidTransition);
        if (machinefgoff_result.Error() == expectedResult.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02549 : TEST_RESULT=PASS --> SetState return value is kInvalidTransition";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02549 : TEST_RESULT=FAILED --> SetState return value is not kInvalidTransition";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02549 : TEST_RESULT=FAILED --> SetState to MachineFG::Verify succeeded";
    }

    // Request a state transition to DefaultFG::Off
    logger.LogInfo() << "Requesting DefaultFG::Off...";
    auto defaultfgoff_future = state_client.SetState(defaultfgoff);
    defaultfgoff_future.wait();
    auto defaultfgoff_result = defaultfgoff_future.GetResult();
    if (defaultfgoff_result.HasValue())
    {
        logger.LogInfo() << "testing requirement SWS_EM_01067 : TEST_RESULT=PASS --> SetState to DefaultFG::Off succeeded";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01067 : TEST_RESULT=FAILED --> SetState to DefaultFG::Off failed";
    }

    // Request a state transition to MachineFG::Shutdown
    logger.LogInfo() << "Requesting MachineFG::Shutdown...";
    state_client.SetState(machinefgshutdown);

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