// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2024
/// @author    Masato Ieda
//=============================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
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

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // MachineFG create
        auto machinefg_result = ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG");
        ara::exec::FunctionGroup machinefg = std::move(machinefg_result).Value();

        // MachineFG state create
        ara::exec::FunctionGroupState machinefgshutdown =
                std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // DefaultFG create
        ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // DefaultFG state create
        ara::exec::FunctionGroupState defaultfgon =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultfgverify1 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify1")).Value();
        ara::exec::FunctionGroupState defaultfgverify2 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify2")).Value();
        ara::exec::FunctionGroupState defaultfgverify3 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify3")).Value();
        ara::exec::FunctionGroupState defaultfgverify4 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify4")).Value();
        ara::exec::FunctionGroupState defaultfgverify5 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify5")).Value();
        ara::exec::FunctionGroupState defaultfgverify6 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify6")).Value();
        ara::exec::FunctionGroupState defaultfgverify7 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify7")).Value();
        ara::exec::FunctionGroupState defaultfgverify8 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify8")).Value();
        ara::exec::FunctionGroupState defaultfgverify9 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify9")).Value();
        ara::exec::FunctionGroupState defaultfgverify10 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify10")).Value();
        ara::exec::FunctionGroupState defaultfgverify11 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify11")).Value();
        ara::exec::FunctionGroupState defaultfgverify12 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify12")).Value();
        ara::exec::FunctionGroupState defaultfgverify13 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify13")).Value();
        ara::exec::FunctionGroupState defaultfgverify14 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify14")).Value();
        ara::exec::FunctionGroupState defaultfgverify15 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify15")).Value();
        ara::exec::FunctionGroupState defaultfgverify16 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify16")).Value();
        ara::exec::FunctionGroupState defaultfgverify17 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify17")).Value();
        ara::exec::FunctionGroupState defaultfgverify18 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify18")).Value();
        ara::exec::FunctionGroupState defaultfgoff =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto defaultfgon_future = state_client.SetState(defaultfgon);
        defaultfgon_future.wait();
        auto defaultfgon_result = defaultfgon_future.GetResult();
        if (defaultfgon_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify1
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify1...";
        auto defaultfgverify1_future = state_client.SetState(defaultfgverify1);
        defaultfgverify1_future.wait();
        auto defaultfgverify1_result = defaultfgverify1_future.GetResult();
        if (defaultfgverify1_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify1 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify1 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify2
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify2...";
        auto defaultfgverify2_future = state_client.SetState(defaultfgverify2);
        defaultfgverify2_future.wait();
        auto defaultfgverify2_result = defaultfgverify2_future.GetResult();
        if (defaultfgverify2_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify2 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify2 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify3
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify3...";
        auto defaultfgverify3_future = state_client.SetState(defaultfgverify3);
        defaultfgverify3_future.wait();
        auto defaultfgverify3_result = defaultfgverify3_future.GetResult();
        if (defaultfgverify3_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify3 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify3 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify4
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify4...";
        auto defaultfgverify4_future = state_client.SetState(defaultfgverify4);
        defaultfgverify4_future.wait();
        auto defaultfgverify4_result = defaultfgverify4_future.GetResult();
        if (defaultfgverify4_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify4 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify4 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify5
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        auto defaultfgverify5_future = state_client.SetState(defaultfgverify5);
        defaultfgverify5_future.wait();
        auto defaultfgverify5_result = defaultfgverify5_future.GetResult();
        if (defaultfgverify5_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify5 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify5 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify6
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify6...";
        auto defaultfgverify6_future = state_client.SetState(defaultfgverify6);
        defaultfgverify6_future.wait();
        auto defaultfgverify6_result = defaultfgverify6_future.GetResult();
        if (defaultfgverify6_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify6 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify6 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify7
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify7...";
        auto defaultfgverify7_future = state_client.SetState(defaultfgverify7);
        defaultfgverify7_future.wait();
        auto defaultfgverify7_result = defaultfgverify7_future.GetResult();
        if (defaultfgverify7_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify7 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify7 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify8
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify8...";
        auto defaultfgverify8_future = state_client.SetState(defaultfgverify8);
        defaultfgverify8_future.wait();
        auto defaultfgverify8_result = defaultfgverify8_future.GetResult();
        if (defaultfgverify8_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify8succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify8 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify9
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify9...";
        auto defaultfgverify9_future = state_client.SetState(defaultfgverify9);
        defaultfgverify9_future.wait();
        auto defaultfgverify9_result = defaultfgverify9_future.GetResult();
        if (defaultfgverify9_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify9 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify9 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify10
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify10...";
        auto defaultfgverify10_future = state_client.SetState(defaultfgverify10);
        defaultfgverify10_future.wait();
        auto defaultfgverify10_result = defaultfgverify10_future.GetResult();
        if (defaultfgverify10_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify10 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify10 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify11
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify11...";
        auto defaultfgverify11_future = state_client.SetState(defaultfgverify11);
        defaultfgverify11_future.wait();
        auto defaultfgverify11_result = defaultfgverify11_future.GetResult();
        if (defaultfgverify11_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify11 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify11 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify12
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify12...";
        auto defaultfgverify12_future = state_client.SetState(defaultfgverify12);
        defaultfgverify12_future.wait();
        auto defaultfgverify12_result = defaultfgverify12_future.GetResult();
        if (defaultfgverify12_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify12 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify12 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify13
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify13...";
        auto defaultfgverify13_future = state_client.SetState(defaultfgverify13);
        defaultfgverify13_future.wait();
        auto defaultfgverify13_result = defaultfgverify13_future.GetResult();
        if (defaultfgverify13_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify13 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify13 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify14
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify14...";
        auto defaultfgverify14_future = state_client.SetState(defaultfgverify14);
        defaultfgverify14_future.wait();
        auto defaultfgverify14_result = defaultfgverify14_future.GetResult();
        if (defaultfgverify14_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify14 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify14 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify15
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify15...";
        auto defaultfgverify15_future = state_client.SetState(defaultfgverify15);
        defaultfgverify15_future.wait();
        auto defaultfgverify15_result = defaultfgverify15_future.GetResult();
        if (defaultfgverify15_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify15 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify15 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify16
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify16...";
        auto defaultfgverify16_future = state_client.SetState(defaultfgverify16);
        defaultfgverify16_future.wait();
        auto defaultfgverify16_result = defaultfgverify16_future.GetResult();
        if (defaultfgverify16_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify16 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify16 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify17
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify17...";
        auto defaultfgverify17_future = state_client.SetState(defaultfgverify17);
        defaultfgverify17_future.wait();
        auto defaultfgverify17_result = defaultfgverify17_future.GetResult();
        if (defaultfgverify17_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify17 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify17 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify18
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify18...";
        auto defaultfgverify18_future = state_client.SetState(defaultfgverify18);
        defaultfgverify18_future.wait();
        auto defaultfgverify18_result = defaultfgverify18_future.GetResult();
        if (defaultfgverify18_result.HasValue())
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to "
                                "/FunctionGroups/DefaultFG/Verify18 succeeded";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to "
                                 "/FunctionGroups/DefaultFG/Verify18 failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client.SetState(defaultfgoff);
        defaultfgoff_future.wait();
        auto defaultfgoff_result = defaultfgoff_future.GetResult();
        if (defaultfgon_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/Off succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off failed";
        }

        sleep(1);

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        state_client.SetState(machinefgshutdown);
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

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