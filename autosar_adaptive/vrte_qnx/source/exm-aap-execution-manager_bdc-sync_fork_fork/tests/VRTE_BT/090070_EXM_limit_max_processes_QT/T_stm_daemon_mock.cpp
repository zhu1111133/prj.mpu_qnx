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
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2023
/// @author    Mikiyasu Maruse
//=============================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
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
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // DefaultFG create
        auto defaultFGResult = ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG");
        ara::exec::FunctionGroup defaultFG = std::move(defaultFGResult).Value();

        // Create valid states for DefaultFG
        ara::exec::FunctionGroupState defaultFGOn =
                std::move(ara::exec::FunctionGroupState::Create(defaultFG, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultFGOff =
                std::move(ara::exec::FunctionGroupState::Create(defaultFG, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto setstate_future = state_client.SetState(defaultFGOn);
        setstate_future.wait();
        auto defaultFGOn_result = setstate_future.GetResult();
        if (defaultFGOn_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239951 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239951 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        setstate_future = state_client.SetState(defaultFGOff);
        setstate_future.wait();
        auto defaultFGOff_result = setstate_future.GetResult();
        if (defaultFGOff_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239951 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/Off succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239951 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off failed";
        }

        // Request a state transition to MachineFG::Shutdown
        ara::exec::MyStateClient machinefg_client("/FunctionGroups/MachineFG", logger);
        machinefg_client.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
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
    (void)argv;
    return 0;
}
