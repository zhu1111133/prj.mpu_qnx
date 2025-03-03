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

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    // SWS_EM_02254 is not properly implemented, PWI 37409 shall solve it.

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

    sleep(5);

    // MachineFG create
    auto machinefg_result = ara::exec::FunctionGroup::Create("MachineFG");
    ara::exec::FunctionGroup machinefg { machinefg_result.Value().short_name };

    // MachineFG state create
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

    sleep(5);

    struct stat buffer;

    if (stat(std::string("/opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_B_initializing.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_B_initializing.txt not found";
    }

    // Request a state transition to DefaultFG::Off
    logger.LogInfo() << "Requesting DefaultFG::Off...";
    auto defaultfgoff_future = state_client.SetState(defaultfgoff);
    defaultfgoff_future.wait();

    // State transition result to DefaultFG::Off
    auto defaultfgoff_result = defaultfgoff_future.GetResult();
    if (!defaultfgoff_result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Off failed";
    }

    // State transition result to DefaultFG::On
    auto defaultfgon_result = defaultfgon_future.GetResult();
    if (!defaultfgon_result.HasValue())
    {
        auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCancelled);
        if (defaultfgon_result.Error() == expectedResult.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02298 : TEST_RESULT=PASS --> SetState return value is kCancelled";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02298 : TEST_RESULT=FAILED --> SetState return value is not kCancelled";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02298 : TEST_RESULT=FAILED --> SetState to MachineFG::On was not canceled";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_A_terminating.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01055 : TEST_RESULT=PASS --> process_A_terminating.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01055 : TEST_RESULT=FAILED --> process_A_terminating.txt not found";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_B_terminating.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01055 : TEST_RESULT=PASS --> process_B_terminating.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01055 : TEST_RESULT=FAILED --> process_B_terminating.txt not found";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_C_terminating.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01314 : TEST_RESULT=PASS --> process_C_terminating.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01314 : TEST_RESULT=FAILED --> process_C_terminating.txt not found";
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

    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_B_initializing.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_B_initializing.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_A_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_A_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_B_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_B_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_C_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/070020_ExM_execution_states_QT/process_C_terminating.txt file";
    }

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
