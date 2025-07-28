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

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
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

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // create MachineFG
        ara::exec::FunctionGroup machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

        // create MachineFG state
        ara::exec::FunctionGroupState machinefgshutdown =
                std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // create DefaultFG
        ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // create DefaultFG state
        ara::exec::FunctionGroupState defaultfgon =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultfgoff =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // changeState /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto defaultfgon_future = state_client.SetState(defaultfgon);
        defaultfgon_future.wait();
        auto defaultfgon_result = defaultfgon_future.GetResult();

        // check SetState
        if (defaultfgon_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG/On succeeded...";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG/On failed...";
        }

        sleep(5);

        // set expected Result(kFailed)
        auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed);

        ara::core::Result<ara::exec::ExecutionErrorEvent> execError = state_client.GetExecutionError(defaultfg);

        if (execError.HasValue())
        {
            logger.LogError() << "testing requirement SWS_EM_02542 : TEST_RESULT=FAILED --> The ExecutionError succeeded";
        }
        else
        {
            if (execError.Error() == expectedResult.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02542 : TEST_RESULT=PASS --> ExecutionError return value is kFailed";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02542 : TEST_RESULT=FAILED --> ExecutionError return value is wrong("
                                  << execError.Error() << ")";
            }
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client.SetState(defaultfgoff);
        defaultfgoff_future.wait();

        // shutdown
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        state_client.SetState(machinefgshutdown);
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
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