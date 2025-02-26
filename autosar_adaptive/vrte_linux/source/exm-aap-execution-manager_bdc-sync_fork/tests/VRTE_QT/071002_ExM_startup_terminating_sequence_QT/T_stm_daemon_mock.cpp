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
/// @author    Shota Inoue
//=============================================================================

#include "STM_App.hpp"
#include "ara/exec/execution_client.h"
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

    // Request a state transition to DefaultFG::On
    ara::exec::MyStateClientWait defaultfg_client("DefaultFG", logger);
    auto stateclient_ret = defaultfg_client.ChangeStateTo("On");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::On failed";
    }

    // Request a state transition to DefaultFG::Off
    stateclient_ret = defaultfg_client.ChangeStateTo("Off");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Off failed";
    }

    // wait for process_*_terminating.txt deployed
    sleep(1);

    struct stat buffer;
    if (stat(std::string("/opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_A_terminating.txt does not exist.";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_A_terminating.txt does not exist.";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_A_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_A_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_B_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_B_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_B_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/071002_ExM_startup_terminating_sequence_QT/process_B_terminating.txt file";
    }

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
    (void)argv;
    return 0;
}
