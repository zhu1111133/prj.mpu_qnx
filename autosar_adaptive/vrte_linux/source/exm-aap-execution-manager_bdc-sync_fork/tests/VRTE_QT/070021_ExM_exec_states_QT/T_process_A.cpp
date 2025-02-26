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
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (result.HasValue())
    {
        logger.LogInfo() << "testing requirement SWS_EM_01401 : TEST_RESULT=PASS --> Successfully reported own ExecutionState";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01401 : TEST_RESULT=FAILED --> Failed to report own ExecutionState";
    }

    // waiting 2 seconds
    sleep(2);

    // second report to EXM (this should not be valid)

    result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInvalidTransition);
    if (result.Error() == expectedResult.Error())
    {
        logger.LogInfo() << "testing requirement SWS_EM_02243 : TEST_RESULT=PASS --> Execution Management returned kInvalidTransition via ara::exec::ExecutionClient::ReportExecutionState";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02243 : TEST_RESULT=FAILED --> Execution Management has not returned kInvalidTransition via ara::exec::ExecutionClient::ReportExecutionState";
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

    (void)argc;
    return 0;
}