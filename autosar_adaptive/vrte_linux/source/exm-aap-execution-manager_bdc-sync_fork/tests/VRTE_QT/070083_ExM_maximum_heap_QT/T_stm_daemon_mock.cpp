// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2023
/// @author    Yuki Yasui
//=============================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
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

/// @brief a StateClient for the MachineFG needs to be created and has to call the MachineFG::Off
/// @note this method is just for testing purposes. A proper implementation needs to be done, where there is 1 stateclient
///         needed FunctionGroup, without creating objects again and again.
void requestShutdown(ara::log::Logger& logger)
{
    // creating StateClient object for MachineFG
    ara::exec::MyStateClient MyMachineFGClient("MachineFG", logger);

    // requesting state transition
    MyMachineFGClient.ChangeStateTo("Shutdown");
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

    sleep(1);

    ara::exec::MyStateClientWait stateclient("DefaultFG", logger);

    // Request state transition and wait for exm to start the applications
    logger.LogInfo() << "Requesting DefaultFG::On...";
    auto stateclient_ret = stateclient.ChangeStateTo("On");
    if (stateclient_ret != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::On failed";
    }

    sleep(1);

    // Request state transition and wait for exm to do its job
    logger.LogInfo() << "Requesting DefaultFG::Off...";
    stateclient_ret = stateclient.ChangeStateTo("Off");
    if (stateclient_ret != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Off failed";
    }

    sleep(1);

    requestShutdown(logger);

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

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
