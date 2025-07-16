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
/// @author    Atsuki Sakai
//====================================================================================

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/state_client.h"
#include "bosch/vrte/exm/Thread.hpp"
#include "dirent.h"
#include "test_support.hpp"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <sys/stat.h>
#include <thread>
#include <unistd.h>

volatile std::sig_atomic_t gSignalStatus;
// create an ara::log::Logger
ara::log::Logger logger = nullptr;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void threadMainFunction(
        std::shared_ptr<ara::exec::IStateClient> p_client,
        std::shared_ptr<ara::exec::FunctionGroup> p_defaultfg,
        std::uint32_t expected_value)
{
    // defaultfg GetExecutionError
    ara::core::Result<ara::exec::ExecutionErrorEvent> execError = p_client->GetExecutionError(*p_defaultfg);

    // check GetExecutionError defaultfg
    if (execError.HasValue())
    {
        if (execError.Value().functionGroup == *p_defaultfg)
        {
            if (execError.Value().executionError == expected_value)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> The ExecutionError "
                                 << p_defaultfg->GetFunctionGroupNamePath() << " error value is " << expected_value;
            }
            else
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> The ExecutionError "
                                 << p_defaultfg->GetFunctionGroupNamePath() << " error functionGroup is wrong";
            }
        }
        else
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> The ExecutionError error functionGroup is wrong"
                    << p_defaultfg->GetFunctionGroupNamePath();
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> Failed to get ExecutionError"
                          << p_defaultfg->GetFunctionGroupNamePath();
    }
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
    logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");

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
        auto defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();
        std::shared_ptr<ara::exec::FunctionGroup> sp_defaultfg = std::make_shared<ara::exec::FunctionGroup>(std::move(defaultfg));

        // DefaultFG state create
        ara::exec::FunctionGroupState defaultfgon =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg, "/FunctionGroups/DefaultFG/On")).Value();
        ara::exec::FunctionGroupState defaultfgverify =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg, "/FunctionGroups/DefaultFG/Verify")).Value();
        ara::exec::FunctionGroupState defaultfgoff =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

        // DefaultFG2 create
        ara::exec::FunctionGroup defaultfg2 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG2")).Value();
        std::shared_ptr<ara::exec::FunctionGroup> sp_defaultfg2 = std::make_shared<ara::exec::FunctionGroup>(std::move(defaultfg2));

        // DefaultFG2 state create
        ara::exec::FunctionGroupState defaultfg2on =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg2, "/FunctionGroups/DefaultFG2/On")).Value();
        ara::exec::FunctionGroupState defaultfg2off =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg2, "/FunctionGroups/DefaultFG2/Off")).Value();

        // DefaultFG3 create
        ara::exec::FunctionGroup defaultfg3 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG3")).Value();
        std::shared_ptr<ara::exec::FunctionGroup> sp_defaultfg3 = std::make_shared<ara::exec::FunctionGroup>(std::move(defaultfg3));

        // DefaultFG3 state create
        ara::exec::FunctionGroupState defaultfg3on =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg3, "/FunctionGroups/DefaultFG3/On")).Value();
        ara::exec::FunctionGroupState defaultfg3off =
                std::move(ara::exec::FunctionGroupState::Create(*sp_defaultfg3, "/FunctionGroups/DefaultFG3/Off")).Value();

        // state_client object allocated as pointer.
        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        std::shared_ptr<ara::exec::IStateClient> state_client = std::make_shared<ara::exec::StateClient>(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        auto defaultfgon_future = state_client->SetState(defaultfgon);
        defaultfgon_future.wait();
        auto defaultfgon_result = defaultfgon_future.GetResult();
        if (defaultfgon_result.HasValue())
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG2/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG2/On...";
        auto defaultfg2on_future = state_client->SetState(defaultfg2on);
        defaultfg2on_future.wait();
        auto defaultfg2on_result = defaultfg2on_future.GetResult();
        if (defaultfg2on_result.HasValue())
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG2/On succeeded";
        }
        else
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG2/On failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG3/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG3/On...";
        auto defaultfg3on_future = state_client->SetState(defaultfg3on);
        defaultfg3on_future.wait();
        auto defaultfg3on_result = defaultfg3on_future.GetResult();
        if (defaultfg3on_result.HasValue())
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG3/On succeeded";
        }
        else
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_100170 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG3/On failed";
        }

        // Parallel GetExecutionError
        std::thread thread_defaultfg(threadMainFunction, state_client, sp_defaultfg, 1);
        std::thread thread_defaultfg2(threadMainFunction, state_client, sp_defaultfg2, 2);
        std::thread thread_defaultfg3(threadMainFunction, state_client, sp_defaultfg3, 3);
        thread_defaultfg.join();
        thread_defaultfg2.join();
        thread_defaultfg3.join();

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client->SetState(defaultfgoff);
        defaultfgoff_future.wait();
        auto defaultfgoff_result = defaultfgoff_future.GetResult();
        if (defaultfgoff_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG/Off succeeded";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG/Off failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG2/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG2/Off...";
        auto defaultfg2off_future = state_client->SetState(defaultfg2off);
        defaultfg2off_future.wait();
        auto defaultfg2off_result = defaultfg2off_future.GetResult();
        if (defaultfg2off_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG2/Off succeeded";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG2/Off failed";
        }

        // Request a state transition to /FunctionGroups/DefaultFG3/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG3/Off...";
        auto defaultfg3off_future = state_client->SetState(defaultfg3off);
        defaultfg3off_future.wait();
        auto defaultfg3off_result = defaultfg3off_future.GetResult();
        if (defaultfg3off_result.HasValue())
        {
            logger.LogInfo() << "SetState to /FunctionGroups/DefaultFG3/Off succeeded";
        }
        else
        {
            logger.LogError() << "SetState to /FunctionGroups/DefaultFG3/Off failed";
        }

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        state_client->SetState(machinefgshutdown);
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