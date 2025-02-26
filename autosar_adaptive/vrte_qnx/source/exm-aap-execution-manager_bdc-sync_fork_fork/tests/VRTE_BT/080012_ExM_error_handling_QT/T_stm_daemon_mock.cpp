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
/// @author    Shota Inoue
//====================================================================================

#include "STM_App.hpp"
#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"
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

    overseer::client::OverseerClient overseer{logger};
    static_cast<void>(overseer.Init());

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // Request a state transition to /FunctionGroups/DefaultFG/On
        ara::exec::MyStateClientWait defaultfg_client("/FunctionGroups/DefaultFG", logger);
        auto stateclient_ret = defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");
        if (0 != stateclient_ret)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/On failed";
        }

        overseer.ReadyAndWait();

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        stateclient_ret = defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");
        if (0 != stateclient_ret)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/Off failed";
        }

        overseer.Done();

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        ara::exec::MyStateClient machinefg_client("/FunctionGroups/MachineFG", logger);
        machinefg_client.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
    }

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
