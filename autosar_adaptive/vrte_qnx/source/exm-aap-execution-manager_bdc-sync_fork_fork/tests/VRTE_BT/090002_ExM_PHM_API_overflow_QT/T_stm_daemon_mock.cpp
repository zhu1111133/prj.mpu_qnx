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
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    EXM PiNTeam
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include "test_support.hpp"
#include <STM_App.hpp>
#include <csignal>
#include <unistd.h>
#include "OverseerClient.hpp"
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
std::atomic<bool> terminate{false};

void signal_handler(int signal)
{
    static_cast<void>(signal);
    terminate.store(true);
    cv.notify_one();
}

/// @brief a StateClient for the MachineFG needs to be created and has to call the /FunctionGroups/MachineFG/Off
/// @note this method is just for testing purposes. A proper implementation needs to be done, where there is 1 stateclient
///         needed FunctionGroup, without creating objects again and again.
void requestShutdown(ara::log::Logger& logger)
{
    // creating StateClient object for MachineFG
    ara::exec::MyStateClient MyMachineFGClient("/FunctionGroups/MachineFG", logger);

    // requesting state transition
    MyMachineFGClient.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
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
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    ara::exec::MyStateClientWait DefaultFGClient("/FunctionGroups/DefaultFG", logger);

    // requesting state transition
    for (int i = 1; i <= 33; i++)
    {
        DefaultFGClient.ChangeStateTo("/FunctionGroups/DefaultFG/On");
        DefaultFGClient.ChangeStateTo("/FunctionGroups/DefaultFG/Off");
    }

    DefaultFGClient.ChangeStateTo("/FunctionGroups/DefaultFG/Verify");

    // requesting state transition to /FunctionGroups/DefaultFG/Off
    DefaultFGClient.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

    // Preparing for request /FunctionGroups/MachineFG
    logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
    requestShutdown(logger);

    // wait until we got a signal
    std::unique_lock<std::mutex> lk(mtx);
    cv.wait(lk, [] { return terminate.load(); });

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
