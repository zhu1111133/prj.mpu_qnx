// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright DENSO Corporation 2024
/// @author    Masato Ieda
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

extern char** environ;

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // Variable definition
    ara::core::size_type Max = 500;
    std::string envVar = environ[3];

    // verify the requirements
    if (Max == envVar.length())
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> The env var is " << envVar.length();
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> The env var is " << envVar.length();
    }

    // Variable definition
    std::string argumentVector = argv[1];

    // verify the requirements
    if (Max == argumentVector.length())
    {
        logger.LogInfo()
                << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> argumentVector size is " << argumentVector.length();
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> argumentVector size is " << argumentVector.length();
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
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
