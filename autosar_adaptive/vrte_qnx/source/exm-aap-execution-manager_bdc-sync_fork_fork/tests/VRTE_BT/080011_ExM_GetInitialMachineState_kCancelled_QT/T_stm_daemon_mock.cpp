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
/// @author    Katsuya Ishii
//====================================================================================

#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t g_signalStatus;

void signal_handler(int f_signal)
{
    g_signalStatus = f_signal;
}

void callback(const ara::exec::ExecutionErrorEvent& event)
{
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");
    logger.LogInfo() << "StateClient callback function is called. functionGroup:" << event.functionGroup.GetFunctionGroupNamePath()
                     << " executionError:" << event.executionError;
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
    {
        // MachineFG
        ara::exec::FunctionGroup Machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

        // MachineFG state
        ara::exec::FunctionGroupState machinefgStartup =
                std::move(ara::exec::FunctionGroupState::Create(Machinefg, "/FunctionGroups/MachineFG/Startup")).Value();
        ara::exec::FunctionGroupState machinefgRun =
                std::move(ara::exec::FunctionGroupState::Create(Machinefg, "/FunctionGroups/MachineFG/Run")).Value();
        ara::exec::FunctionGroupState machineFGShutdown =
                std::move(ara::exec::FunctionGroupState::Create(Machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        auto kCancelled = static_cast<ara::core::ErrorCode>(ara::exec::ExecErrc::kCancelled);

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
        ara::exec::StateClient StateClient(undefinedStateCallback);

        // report kRunning to EXM (this is a valid report)
        ara::exec::ExecutionClient client;
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (!result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
        }

        auto setStateStartupRes = StateClient.SetState(machinefgRun);

        auto future = StateClient.GetInitialMachineStateTransitionResult();
        future.wait();

        if (future.valid())
        {
            auto getInRes = future.GetResult();
            if (!getInRes.HasValue())
            {
                if (getInRes.Error() == kCancelled)
                {
                    logger.LogInfo() << "testing requirement SWS_EM_02279 : TEST_RESULT=PASS --> "
                                        "ara::exec::StateClient::GetInitialMachineStateTransitionResult is kCancelled.";
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02279 : TEST_RESULT=FAILED --> "
                                         "ara::exec::StateClient::GetInitialMachineStateTransitionResult is other error:"
                                      << getInRes.Error() << ".";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02279 : TEST_RESULT=FAILED --> "
                                     "ara::exec::StateClient::GetInitialMachineStateTransitionResult is not failed.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02279 : TEST_RESULT=FAILED --> "
                                 "ara::exec::StateClient::GetInitialMachineStateTransitionResult is non-valid future returned.";
        }

        // Waiting for /FunctionGroups/MachineFG/Run transition to complete
        setStateStartupRes.wait();
        sleep(1);

        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        StateClient.SetState(machineFGShutdown);
    }
    // waiting until EXM request termination
    while (g_signalStatus != SIGTERM)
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