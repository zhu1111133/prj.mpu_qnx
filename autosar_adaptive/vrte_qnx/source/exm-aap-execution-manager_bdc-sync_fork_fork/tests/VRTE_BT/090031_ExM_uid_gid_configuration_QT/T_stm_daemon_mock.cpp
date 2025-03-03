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
/// @author    Jin Imamura
//====================================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/core/string.h>
#include <ara/log/logger.h>
#include <csignal>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}
void getExecutionError(ara::exec::StateClient& state_client, ara::log::Logger& logger)
{
    // DefaultFG create
    ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

    ara::core::Result<ara::exec::ExecutionErrorEvent> execError = state_client.GetExecutionError(defaultfg);
    if (execError.HasValue())
    {
        if (execError.Value().executionError == static_cast<std::uint32_t>(1))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_184465 : TEST_RESULT=PASS --> The ExecutionError error value is 1";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_184465 : TEST_RESULT=FAILED --> The ExecutionError error value is wrong";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_184465 : TEST_RESULT=FAILED --> Failed to get ExecutionError";
    }
}
void SetStateOn(ara::exec::StateClient& state_client, ara::exec::FunctionGroupState& targetState, ara::log::Logger& logger)
{
    // Request a state transition to /FunctionGroups/DefaultFG/On
    logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
    auto defaultfgon_future = state_client.SetState(targetState);
    defaultfgon_future.wait();

    auto defaultfgon_result = defaultfgon_future.GetResult();
    if (!defaultfgon_result.HasValue())
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_184465 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
    }
    // wait until the test is completed
    sleep(2);
}
void SetStateOff(ara::exec::StateClient& state_client, ara::exec::FunctionGroupState& targetState, ara::log::Logger& logger)
{
    // Request a state transition to /FunctionGroups/DefaultFG/On
    logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
    auto defaultfgoff_future = state_client.SetState(targetState);
    defaultfgoff_future.wait();
    auto defaultfgoff_result = defaultfgoff_future.GetResult();
    if (!defaultfgoff_result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off failed";
    }
    // wait until the test is completed
    sleep(2);
}
void SetStateVerify(ara::exec::StateClient& state_client, ara::exec::FunctionGroupState& targetState, ara::log::Logger& logger)
{
    // Request a state transition to /FunctionGroups/DefaultFG/On
    logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify[2-3]...";
    auto defaultfgverify_future = state_client.SetState(targetState);
    defaultfgverify_future.wait();

    auto defaultfgverify_result = defaultfgverify_future.GetResult();
    if (!defaultfgverify_result.HasValue())
    {
        auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed);

        if (defaultfgverify_result.Error() == expectedResult.Error())
        {
            logger.LogInfo() << "testing requirement SWS_EM_02278, SWS_EM_EXT_184465 : TEST_RESULT=PASS --> SetState return value is kFailed";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_EXT_184465 : TEST_RESULT=FAILED --> SetState return value is not kFailed";
        }
        getExecutionError(state_client, logger);
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_184465 : TEST_RESULT=FAILED --> SetState to "
                             "/FunctionGroups/DefaultFG/Verify[2-3] succeeded";
    }
    // wait until the test is completed
    sleep(2);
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

    // chmod process_A
    if (system(std::string("chmod 777 /opt/vrte/tests/VRTE_BT/090031_ExM_uid_gid_configuration_QT/apps/process_A/bin/process_A_090031")
                       .c_str())
        == -1)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_A_090031 chmod failed";
    }
    {
        // MachineFG create
        ara::exec::FunctionGroup machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

        // MachineFG state create

        ara::exec::FunctionGroupState machinefgshutdown =
                std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // DefaultFG create
        ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // DefaultFG state create

        ara::exec::FunctionGroupState defaultfgon =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultfgverify =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify")).Value();
        ara::exec::FunctionGroupState defaultfgverify2 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify2")).Value();
        ara::exec::FunctionGroupState defaultfgverify3 =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Verify3")).Value();
        ara::exec::FunctionGroupState defaultfgoff =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        SetStateOn(state_client, defaultfgon, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        SetStateOff(state_client, defaultfgoff, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        SetStateVerify(state_client, defaultfgverify, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        SetStateOff(state_client, defaultfgoff, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify2
        SetStateVerify(state_client, defaultfgverify2, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        SetStateOff(state_client, defaultfgoff, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Verify3
        SetStateVerify(state_client, defaultfgverify3, logger);

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        SetStateOff(state_client, defaultfgoff, logger);

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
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
