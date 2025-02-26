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
/// @file      T_process_C.cpp
/// @brief     process_C implementation
/// @copyright DENSO Corporation 2023
/// @author    Shota Inoue
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <cstring>

#include "T_common.hpp"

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROC", "process_C DLTLogChannel");

    // start count up
    auto count = countByFile(filenameC);
    count++;
    countUpdateByFile(filenameC, count);

    logger.LogInfo() << basename(argv[0]) << " is spawned. count:" << count;

    // wait for the startup timeout.
    sleep(3);

    // report to EXM
    // startup timeout causes that process_C receives SIGTERM, so it shouldn't report kRunning.
    if (gSignalStatus != SIGTERM)
    {
        ara::exec::ExecutionClient client;
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning); 
        if (!result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
        }
    }
    else
    {
        logger.LogInfo() << basename(argv[0]) << "process_C received SIGTERM.";
    }

    logger.LogInfo() << basename(argv[0]) << " graceful terminated. count:" << count << " gSignalStatus:" << gSignalStatus;
    logger.LogError() << "testing requirement SWS_EM_02260 : TEST_RESULT=FAILED --> process_C graceful terminated(without SIGKILL). gSignalStatus:" << gSignalStatus;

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
