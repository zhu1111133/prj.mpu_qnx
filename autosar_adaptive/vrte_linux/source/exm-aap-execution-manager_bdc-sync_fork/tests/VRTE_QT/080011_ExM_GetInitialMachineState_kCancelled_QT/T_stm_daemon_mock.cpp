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
/// @author    Katsuya Ishii
//=============================================================================

#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>

volatile std::sig_atomic_t g_signalStatus;

void signal_handler(int f_signal)
{
    g_signalStatus = f_signal;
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

    // MachineFG
    auto machinefgRes = ara::exec::FunctionGroup::Create("MachineFG");
    ara::exec::FunctionGroup Machinefg { machinefgRes.Value().short_name };

    // MachineFG state
    auto machinefgStartupRes = ara::exec::FunctionGroupState::Create(Machinefg, "Startup");
    ara::exec::FunctionGroupState machinefgStartup { machinefgStartupRes.Value().short_name_fg, machinefgStartupRes.Value().short_name_state };
    auto machinefgRunRes = ara::exec::FunctionGroupState::Create(Machinefg, "Run");
    ara::exec::FunctionGroupState machinefgRun { machinefgRunRes.Value().short_name_fg, machinefgRunRes.Value().short_name_state };
    auto machinefgShutdownRes = ara::exec::FunctionGroupState::Create(Machinefg, "Shutdown");
    ara::exec::FunctionGroupState machinefgShutdown { machinefgShutdownRes.Value().short_name_fg, machinefgShutdownRes.Value().short_name_state };

    auto kCancelled = static_cast<ara::core::ErrorCode>(ara::exec::ExecErrc::kCancelled);

    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
    ara::exec::StateClient StateClient(undefinedStateCallback);

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    auto setStateStartupRes = StateClient.SetState(machinefgRun);

    auto future = StateClient.GetInitialMachineStateTransitionResult();
    future.wait();

    if (future.valid())
    {
        auto getInRes = future.GetResult();
        if (!getInRes.HasValue())
        {
            if (getInRes.Error() == kCancelled)
            {
                logger.LogInfo() << "testing requirement SWS_EM_02279 : TEST_RESULT=PASS --> ara::exec::StateClient::GetInitialMachineStateTransitionResult is kCancelled.";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02279 : TEST_RESULT=FAILED --> ara::exec::StateClient::GetInitialMachineStateTransitionResult is other error:" << getInRes.Error() << ".";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02279 : TEST_RESULT=FAILED --> ara::exec::StateClient::GetInitialMachineStateTransitionResult is not failed.";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02279 : TEST_RESULT=FAILED --> ara::exec::StateClient::GetInitialMachineStateTransitionResult is non-valid future returned.";
    }

    // Waiting for MachineFG::Run transition to complete
    setStateStartupRes.wait();
    sleep(1);

    logger.LogInfo() << "Requesting MachineFG::Shutdown...";
    StateClient.SetState(machinefgShutdown);

    // waiting until EXM request termination
    while (g_signalStatus != SIGTERM)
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