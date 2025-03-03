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

#include "ara/exec/execution_client.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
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

    // Request a state transition to DefaultFG::On
    ara::exec::MyStateClientWait defaultfg_client("DefaultFG", logger);

    // Request state transition and wait for exm to start the applications
    auto stateclient_ret = defaultfg_client.ChangeStateTo("On");
    if (0 != stateclient_ret)
    {
        logger.LogInfo() << "TEST_RESULT=PASS --> State transition result to DefaultFG::On failed as expected";
    }
    else
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::On did not failed";
    }

    sleep(1);

    // Request state transition and wait for exm to start the applications
    stateclient_ret = defaultfg_client.ChangeStateTo("Verify");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Verify failed";
    }

    sleep(1);

    // Request state transition and wait for exm to do its job
    stateclient_ret = defaultfg_client.ChangeStateTo("Off");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Off failed";
    }
    sleep(1);

    // Preparing for request MachineFG::Shutdown
    // Request a state transition to MachineFG::Shutdown
    ara::exec::MyStateClient machinefg_client("MachineFG", logger);
    machinefg_client.ChangeStateTo("Shutdown");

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
