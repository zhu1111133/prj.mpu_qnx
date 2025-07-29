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
/// @file      PHMMock.cpp
/// @brief     PHMMock implementation
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/exec/execution_client.h"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include <algorithm>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <exm/psc/ProcessDataBaseClient.hpp>
#include <exm/psc/ProcessStateClient.hpp>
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
    ara::log::Logger& logger = ara::log::CreateLogger("PHM", "PHMMock DLTLogChannel");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // declaring and initializing ProcessStateClient
    exm::psc::ProcessStateClient pscClient;
    if (pscClient.Init() == ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError).Error())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> ProcessStateClient initialization failed!";
    }

    sleep(35);

    // we verify if an overflow occured on the socket
    if (pscClient.QueuedPosixProcessesOverflow() == true)
    {
        logger.LogInfo() << "testing requirements SWS_EM_EXT_100167: TEST_RESULT=PASS --> Overflow on socket occured";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100167: TEST_RESULT=FAILED--> Overflow on socket not occured";
    }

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
