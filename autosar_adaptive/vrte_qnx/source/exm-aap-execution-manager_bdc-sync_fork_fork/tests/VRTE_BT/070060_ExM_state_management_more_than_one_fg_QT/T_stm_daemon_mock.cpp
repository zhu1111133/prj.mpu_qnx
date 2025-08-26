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
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include "test_support.hpp"
#include <csignal>
#include <sys/stat.h>
#include <unistd.h>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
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
        ara::exec::FunctionGroupState defaultfgoff =
                std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto defaultfgon_future = state_client.SetState(defaultfgon);
        defaultfgon_future.wait();
        auto defaultfgon_result = defaultfgon_future.GetResult();
        if (defaultfgon_result.HasValue())
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_02254 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02254 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Verify...";
        auto defaultfgverify_future = state_client.SetState(defaultfgverify);
        defaultfgverify_future.wait();
        auto defaultfgverify_result = defaultfgverify_future.GetResult();
        if (!defaultfgverify_result.HasValue())
        {
            auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed);
            if (defaultfgverify_result.Error() == expectedResult.Error())
            {
                logger.LogInfo() << "testing requirement SWS_EM_02254, SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is kFailed";

                ara::core::Result<ara::exec::ExecutionErrorEvent> execError = state_client.GetExecutionError(defaultfg);
                if (execError.HasValue())
                {
                    if (execError.Value().executionError == static_cast<std::uint32_t>(1))
                    {
                        logger.LogInfo() << "testing requirement SWS_EM_02543 : TEST_RESULT=PASS --> The ExecutionError error value is 1";
                    }
                    else
                    {
                        logger.LogError()
                                << "testing requirement SWS_EM_02543 : TEST_RESULT=FAILED --> The ExecutionError error value is wrong";
                    }
                }
                else
                {
                    logger.LogError() << "testing requirement SWS_EM_02254 : TEST_RESULT=FAILED --> Failed to get ExecutionError";
                }
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02254, SWS_EM_02278 : TEST_RESULT=FAILED --> SetState return value is not kFailed";
            }
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02254 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Verify succeeded";
        }

        sleep(5);

        struct stat buffer;

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/070060_ExM_state_management_more_than_one_fg_QT/process_B_running.txt").c_str(),
                 &buffer)
            != 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02254 : TEST_RESULT=PASS --> process_B_running.txt not found";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02254 : TEST_RESULT=FAILED --> process_B_running.txt found";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client.SetState(defaultfgoff);
        defaultfgoff_future.wait();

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