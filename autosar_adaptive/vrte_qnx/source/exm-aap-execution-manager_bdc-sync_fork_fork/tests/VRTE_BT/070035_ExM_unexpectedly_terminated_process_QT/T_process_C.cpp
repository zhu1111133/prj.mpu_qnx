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
/// @author    Masato Ieda
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <cstring>
#include <unistd.h>
#include <sys/stat.h>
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROC", "process_C DLTLogChannel");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    struct stat buffer;

    while ((stat(std::string("/opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_A_terminated.txt").c_str(),
                 &buffer)
            != 0)
           || (stat(std::string("/opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_B_terminated.txt").c_str(),
                    &buffer)
               != 0))
    {
        sleep(1);
    }

    logger.LogInfo() << "EXIT_FAILURE sent. Unexpected termination...";

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    if (system(std::string("touch /opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_C_terminated.txt").c_str())
        == -1)
    {
        logger.LogError()
                << "Fail to create /opt/vrte/tests/VRTE_BT/070035_ExM_unexpectedly_terminated_process_QT/process_C_terminated.txt file";
    }

    // sent the EXIT_FAILURE signal to generate the unexpected termination of process_C
    return EXIT_FAILURE;
}