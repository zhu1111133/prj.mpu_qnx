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
/// @author    Katsuya Ishii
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

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // create MachineFG
    auto Machinefg_result = ara::exec::FunctionGroup::Create("MachineFG");
    ara::exec::FunctionGroup Machinefg { Machinefg_result.Value().short_name };

    // create MachineFG state
    auto MachinefgShutdown_res = ara::exec::FunctionGroupState::Create(Machinefg, "Shutdown");
    ara::exec::FunctionGroupState MachinefgShutdown { MachinefgShutdown_res.Value().short_name_fg, MachinefgShutdown_res.Value().short_name_state };

    // create DefaultFG
    auto Defaultfg_result = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::FunctionGroup Defaultfg { Defaultfg_result.Value().short_name };

    // create DefaultFG state
    auto DefaultfgOn_res = ara::exec::FunctionGroupState::Create(Defaultfg, "On");
    ara::exec::FunctionGroupState DefaultfgOn { DefaultfgOn_res.Value().short_name_fg, DefaultfgOn_res.Value().short_name_state };

    // create DefaultFG2 state
    auto Defaultfg2_result = ara::exec::FunctionGroup::Create("DefaultFG2");
    ara::exec::FunctionGroup Defaultfg2 { Defaultfg2_result.Value().short_name };

    // create DefaultFG2 state
    auto Defaultfg2On_res = ara::exec::FunctionGroupState::Create(Defaultfg2, "On");
    ara::exec::FunctionGroupState Defaultfg2On { Defaultfg2On_res.Value().short_name_fg, Defaultfg2On_res.Value().short_name_state };

    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
    ara::exec::StateClient state_client(undefinedStateCallback);

    auto kFailedUTEnter = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter);

    // changeState DefaultFG::On
    logger.LogInfo() << "Requesting DefaultFG::On...";
    auto SetStateDefaultfg_Res = state_client.SetState(DefaultfgOn);
    SetStateDefaultfg_Res.wait();
    auto SetDefaultfg_result = SetStateDefaultfg_Res.GetResult();

    // check SetState
    if (!SetDefaultfg_result.HasValue())
    {
        if (SetDefaultfg_result.Error() == kFailedUTEnter.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02313 : TEST_RESULT=PASS --> SetState return value is kFailedUnexpectedTerminationOnEnter.";

            // check ExecutionError
            auto execError_result = state_client.GetExecutionError(Defaultfg);

            if (execError_result.HasValue())
            {
                if (execError_result.Value().executionError == static_cast<std::uint32_t>(1))
                {
                    logger.LogInfo() << "testing requirement SWS_EM_02543 : TEST_RESULT=PASS --> The ExecutionError error value is 1(default value).";
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02543 : TEST_RESULT=FAILED --> The ExecutionError error value is not 1(default value).";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02543 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState return value is not kFailedUnexpectedTerminationOnEnter.";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState is not failed.";
    }

    // changeState DefaultFG2::On
    logger.LogInfo() << "Requesting DefaultFG2::On...";
    auto SetStateDefaultfg2_Res = state_client.SetState(Defaultfg2On);
    SetStateDefaultfg2_Res.wait();
    auto SetDefaultfg2_result = SetStateDefaultfg2_Res.GetResult();

    if (!SetDefaultfg2_result.HasValue())
    {
        if (SetDefaultfg2_result.Error() == kFailedUTEnter.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02313 : TEST_RESULT=PASS --> SetState return value is kFailedUnexpectedTerminationOnEnter.";

            // ExecutionError check
            auto execError_result = state_client.GetExecutionError(Defaultfg2);

            if (execError_result.HasValue())
            {
                if (execError_result.Value().executionError == static_cast<std::uint32_t>(2))
                {
                    logger.LogInfo() << "testing requirement SWS_EM_02541 : TEST_RESULT=PASS --> The ExecutionError error value is 2(configured value).";
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02541 : TEST_RESULT=FAILED --> The ExecutionError error value is not 2(configured value).";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02541 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState return value is not kFailedUnexpectedTerminationOnEnter.";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02313 : TEST_RESULT=FAILED --> SetState is not failed.";
    }

    // shutdown
    state_client.SetState(MachinefgShutdown);

    // waiting until EXM request termination
    logger.LogInfo() << "Requesting MachineFG::Shutdown...";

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