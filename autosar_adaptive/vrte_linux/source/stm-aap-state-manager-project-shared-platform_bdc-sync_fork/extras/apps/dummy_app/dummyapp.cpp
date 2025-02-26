//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/apps/dummy_app/dummyapp.cpp
/// @brief     Dummy application assigned to default FG
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <thread>

static std::atomic<bool>                   g_stop{false};
static constexpr std::chrono::milliseconds g_mainLoopSleep(1000);

static void s_signal_handler(int signal_value)
{
    if (signal_value == SIGTERM)
    {
        g_stop = true;
    }
}

static void die(const char* msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

static void s_catch_signals(void)
{
    struct sigaction action;
    action.sa_handler = s_signal_handler;
    action.sa_flags   = 0;
    if (sigemptyset(&action.sa_mask) < 0)
    {
        die("sigemptyset");
    }

    if (sigaction(SIGTERM, &action, NULL) < 0)
    {
        die("sigaction");
    }
}

// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
int main(int /* argc */, char** argv)
{
    int retVal = EXIT_SUCCESS;

    // sigterm handler
    s_catch_signals();

    ara::core::Result<void> rt = ara::core::Initialize();

    if (true == rt.HasValue())
    {
        ara::log::Logger& logger =
            ara::log::CreateLogger(ara::core::String("TEST"), ara::core::String("State Management - DefaultFG App"));

        logger.LogInfo() << "Hello VRTE World!";

        // Reporting Running State to ExM
        ara::exec::ExecutionClient client;
        auto                       rvRunning = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (false == rvRunning.HasValue())
        {
            logger.LogInfo() << argv[0] << ": ExecutionState::kRunning failed";
        }
        else
        {
            logger.LogInfo() << argv[0] << ": ExecutionState::kRunning successfull";
        }

        while (!g_stop)
        {
            std::this_thread::sleep_for(g_mainLoopSleep);
        }

        logger.LogInfo() << "Bye VRTE World!";

        rt = ara::core::Deinitialize();

        if (false == rt.HasValue())
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "De-initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

            retVal = EXIT_FAILURE;
        }
    }
    else
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "Initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

        retVal = EXIT_FAILURE;
    }

    return retVal;
}
