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
/// @file      T_process_C.cpp
/// @brief     process_C implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Hiroyuki Wakayama
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <chrono>
#include <csignal>
#include <iostream>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

/*  function that prints the time to standard output */
void ctimedump(ara::log::Logger& logger)
{
    auto now = std::chrono::system_clock::now();

    std::time_t end_time = std::chrono::system_clock::to_time_t(now);
    char timestring[sizeof("yyyy-mm-dd hh:mm:ss.")];
    std::strftime(timestring, sizeof(timestring), "%F %T.", std::localtime(&end_time));

    auto msec = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;

    logger.LogInfo() << "[Time: " << timestring << msec << "]";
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_C DLTLogChannel");

    sleep(1);

    ctimedump(logger);
    logger.LogInfo() << "process_C is running.";

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    if (system(std::string("touch /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to create /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_running.txt file";
    }

    struct stat buffer;
    if (stat(std::string("/opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_running.txt").c_str(), &buffer) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_C_running.txt does not exist.";
    }

    sleep(1);

    if (stat(std::string("/opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_D_running.txt").c_str(), &buffer) != 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01050, SWS_EM_01000, SWS_EM_02245 : TEST_RESULT=PASS --> process_C doesn't find "
                            "process_D_running.txt!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01050, SWS_EM_01000, SWS_EM_02245 : TEST_RESULT=FAILED --> process_C finds "
                             "process_D_running.txt!";
    }

    ctimedump(logger);

    logger.LogInfo() << "process_C terminating.";

    if (system(std::string("touch /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_terminating.txt").c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to create /opt/vrte/tests/VRTE_BT/071002_ExM_startup_terminating_sequence_QT/process_C_terminating.txt file";
    }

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
