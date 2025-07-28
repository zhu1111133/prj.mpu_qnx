//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Shota Inoue
//====================================================================================

#include "STM_App.hpp"
#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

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

    // Request a state transition to /FunctionGroups/DefaultFG/On
    ara::exec::MyStateClientWait defaultfg_client("/FunctionGroups/DefaultFG", logger);
    auto stateclient_ret = defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/On failed";
    }

    sleep(1);

    // Request a state transition to /FunctionGroups/DefaultFG/Off
    stateclient_ret = defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/Off failed";
    }

    // wait for process_*_terminating.txt deployed
    sleep(1);

    struct stat buffer;
    if (stat(std::string("/opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_A_terminating.txt does not exist.";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_B_terminating.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_B_terminating.txt does not exist.";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_A_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_A_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt").c_str()) == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_A_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_B_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_B_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_B_terminating.txt").c_str()) == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_B_terminating.txt file";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_D_terminating.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_D_terminating.txt does not exist.";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_terminating.txt").c_str()) == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_D_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_D_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_D_terminating.txt").c_str()) == -1)
    {
        logger.LogError()
                << "Fail to remove /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_D_terminating.txt file";
    }

    // Request a state transition to /FunctionGroups/MachineFG/Shutdown
    ara::exec::MyStateClient machinefg_client("/FunctionGroups/MachineFG", logger);
    machinefg_client.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");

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

    return 0;
}
