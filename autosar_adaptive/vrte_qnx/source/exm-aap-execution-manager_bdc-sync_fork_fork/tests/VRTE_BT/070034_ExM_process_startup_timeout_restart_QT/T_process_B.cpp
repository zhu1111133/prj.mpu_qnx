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
/// @file      T_process_B.cpp
/// @brief     process_B implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Shota Inoue
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <cstring>
#include "test_support.hpp"
#include "T_common.hpp"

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROB", "process_B DLTLogChannel");

    // start count up
    auto count = countByFile(filenameB);
    count++;
    countUpdateByFile(filenameB, count);

    logger.LogInfo() << basename(argv[0]) << " is spawned. count:" << count;

    // report to EXM
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // check process_A start count
    auto countA = countByFile(filenameA);
    if (3 == countA)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02312, SWS_EM_02253, SWS_EM_02260 : TEST_RESULT=PASS --> the process_A has been "
                            "started three times when process_B is started.";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02312, SWS_EM_02253, SWS_EM_02260 : TEST_RESULT=FAILED --> the process_A has not "
                             "been started three times when process_B is started.";
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
    }

    logger.LogInfo() << basename(argv[0]) << " graceful terminated. count:" << count << " gSignalStatus:" << gSignalStatus;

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
