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
/// @file      process_X.cpp
/// @brief     process_X is an AUTOSAR reporting process, which is started and
///            stopped by the ExecutionManager.
/// @copyright DENSO Corporation 2023
/// @author    PiNTeam
//=============================================================================

#include "app.hpp"
#include "logging.hpp"

#include "ara/exec/execution_client.h"

#include <cstdlib>  // EXIT_FAILURE
#include <chrono>
#include <csignal>
#include <thread>


static constexpr char c_AppName[]       = "/dummy_process";
static constexpr char c_aralogContext[] = "Dum";

int main()
{
    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    char* waitkRunning = std::getenv("waitkRunning");
    if (waitkRunning != nullptr)
        {
            int         delay_s{std::atoi(waitkRunning)};
            LOG_INFO() << "Delaying startup for " << delay_s << "s ...";
            std::this_thread::sleep_for(std::chrono::seconds(delay_s));
        }
    
    // Reporting Running State to ExM
    if (!ara::exec::ExecutionClient().ReportExecutionState(ara::exec::ExecutionState::kRunning))
    {
        LOG_ERROR() << c_AppName << ": ExecutionState::kRunning FAILED";
        return EXIT_FAILURE;
    }

    app.waitForSigterm();

    return app.deinit();
}