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
/// @author    Hiroki Seki
//====================================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "dirent.h"
#include "test_support.hpp"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>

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

    // SWS_EM_02254 is not properly implemented, PWI 37409 shall solve it.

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

    sleep(5);

    {
        // MachineFG create
        ara::exec::FunctionGroup machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

        // MachineFG state create
        ara::exec::FunctionGroupState machineFGShutdown =
                std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // DefaultFG create
        ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // DefaultFG state create
        ara::exec::FunctionGroupState defaultFGOn =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultFGOff =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto defaultfgon_future = state_client.SetState(defaultFGOn);

        sleep(5);

        struct stat buffer;

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_B_initializing.txt").c_str(), &buffer) != 0)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> process_B_initializing.txt not found";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";

        auto defaultfgoff_future = state_client.SetState(defaultFGOff);
        std::chrono::milliseconds span(101);
        while (defaultfgoff_future.wait_for(span) == ara::core::future_status::kTimeout)
        {
            sleep(10);
            logger.LogInfo() << "Still waiting..";
        }

        // State transition result to /FunctionGroups/DefaultFG/Off
        auto defaultfgoff_result = defaultfgoff_future.GetResult();
        if (!defaultfgoff_result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> State transition result to /FunctionGroups/DefaultFG/Off failed";
        }

        // State transition result to /FunctionGroups/DefaultFG/On
        auto defaultfgon_result = defaultfgon_future.GetResult();
        if (!defaultfgon_result.HasValue())
        {
            auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCancelled);
            if (defaultfgon_result.Error() == expectedResult.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02278, SWS_EM_02298 : TEST_RESULT=PASS --> SetState return value is kCancelled";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_02298 : TEST_RESULT=FAILED --> SetState return value is not kCancelled";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02278, SWS_EM_02298 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/MachineFG/On was "
                                 "not canceled";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_A_terminating.txt").c_str(), &buffer) == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01055 : TEST_RESULT=PASS --> process_A_terminating.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01055 : TEST_RESULT=FAILED --> process_A_terminating.txt not found";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_B_terminating.txt").c_str(), &buffer) == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01055 : TEST_RESULT=PASS --> process_B_terminating.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01055 : TEST_RESULT=FAILED --> process_B_terminating.txt not found";
        }

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_C_terminating.txt").c_str(), &buffer) == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01314 : TEST_RESULT=PASS --> process_C_terminating.txt found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01314 : TEST_RESULT=FAILED --> process_C_terminating.txt not found";
        }

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        state_client.SetState(machineFGShutdown);
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_B_initializing.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_B_initializing.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_A_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_A_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_B_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_B_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_C_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070020_ExM_execution_states_QT/process_C_terminating.txt file";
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
