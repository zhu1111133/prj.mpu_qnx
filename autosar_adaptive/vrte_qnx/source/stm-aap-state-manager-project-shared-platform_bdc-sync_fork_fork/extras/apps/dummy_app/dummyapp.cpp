//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/apps/dummy_app/dummyapp.cpp
/// @brief     Dummy application assigned to default FG
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"

#include <chrono>
// RULECHECKER_comment(1, 1, check_include_signal, "needed for using sigaction, analyzed by PWI #31496", true);
#include <csignal>
#include <cstdlib>
#include <thread>

namespace
{
std::atomic<bool> g_dummy_app_stop{false};

void s_signal_handler(int signal_value)
{
    if (signal_value == SIGTERM)
    {
        g_dummy_app_stop = true;
    }
}

int s_dummy_app_catch_signals(void)
{
    /* RULECHECKER_comment(2, 1, check_union_object,
     "sigaction is required for signal handling, analyzed by PWI #34869", true); */
    struct sigaction action;
    action.sa_handler = s_signal_handler;
    action.sa_flags   = 0;
    if (sigemptyset(&action.sa_mask) < 0)
    {
        std::cerr << "Sigterm handler: sigemptyset failed\n";
        return EXIT_FAILURE;
    }

    if (sigaction(SIGTERM, &action, NULL) < 0)
    {
        std::cerr << "Sigterm handler: sigaction failed\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
}  // anonymous namespace

// RULECHECKER_comment(5,1,check_definition_duplicate,"false positive - see PWI #29943",false)
// #58889: adding try-catch doesn't make sense without exception handling design
// coverity[autosar_cpp14_a15_3_3_violation]
// coverity[autosar_cpp14_a15_5_2_violation]
// coverity[autosar_cpp14_a15_5_3_violation]
int main(int argc, char* argv[])
{
    int retVal{EXIT_SUCCESS};

    std::string appName{};
    if (argc > 1)
    {
        appName = argv[1];
    }

    // sigterm handler
    if (EXIT_SUCCESS != s_dummy_app_catch_signals())
    {
        return EXIT_FAILURE;
    }

    ara::core::Result<void> rt{};
    rt = ara::core::Initialize();

    if (true == rt.HasValue())
    {
        ara::log::Logger& logger{ara::log::CreateLogger(ara::core::StringView("FGDU"),
                                                        ara::core::StringView("State Management - DummyFG App"))};

        if (argc > 2)
        {
            std::string delay_str{argv[2]};
            int         delay_ms{std::atoi(delay_str.c_str())};
            logger.LogInfo() << "Delaying startup for " << delay_ms << "ms ...";
            std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
        }

        logger.LogInfo() << "Hello VRTE World! " << appName;

        // Reporting Running State to ExM
        ara::exec::ExecutionClient client{};

        auto rvRunning{client.ReportExecutionState(ara::exec::ExecutionState::kRunning)};
        if (false == rvRunning.HasValue())
        {
            logger.LogInfo() << argv[0] << ": ExecutionState::kRunning failed";
        }
        else
        {
            logger.LogInfo() << argv[0] << ": ExecutionState::kRunning successful";
        }

        const std::chrono::milliseconds mainLoopSleep{1000};
        while (!g_dummy_app_stop)
        {
            std::this_thread::sleep_for(mainLoopSleep);
        }

        logger.LogInfo() << "Bye VRTE World! " << appName;

        rt = ara::core::Deinitialize();

        if (false == rt.HasValue())
        {
            ara::core::ErrorCode ec{rt.Error()};
            std::cerr << "De-initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

            retVal = EXIT_FAILURE;
        }
    }
    else
    {
        ara::core::ErrorCode ec{rt.Error()};
        std::cerr << "Initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

        retVal = EXIT_FAILURE;
    }

    return retVal;
}
