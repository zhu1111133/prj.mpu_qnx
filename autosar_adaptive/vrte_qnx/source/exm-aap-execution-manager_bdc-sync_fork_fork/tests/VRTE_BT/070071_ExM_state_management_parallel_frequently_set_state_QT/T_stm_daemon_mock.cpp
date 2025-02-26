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
/// @author    Yuki Shimaoka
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
#include <utility>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    // Install a signal handler for graceful termination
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

    // report "running" to EXM
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // MachineFG create
    ara::exec::FunctionGroup machinefg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

    // MachineFG state create
    ara::exec::FunctionGroupState machinefgshutdown =
            std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

    // DefaultFG2 create
    ara::exec::FunctionGroup defaultfg2 = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG2")).Value();

    // DefaultFG2 state create
    ara::exec::FunctionGroupState defaultfg2On =
            std::move(ara::exec::FunctionGroupState::Create(defaultfg2, "/FunctionGroups/DefaultFG2/On")).Value();
    ara::exec::FunctionGroupState defaultfg2Off =
            std::move(ara::exec::FunctionGroupState::Create(defaultfg2, "/FunctionGroups/DefaultFG2/Off")).Value();

    // DefaultFG create
    ara::exec::FunctionGroup defaultfg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

    // DefaultFG state create
    ara::exec::FunctionGroupState defaultFGOff =
            std::move(ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/Off")).Value();

    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
    ara::exec::StateClient state_client(undefinedStateCallback);

    // Request a state transition to /FunctionGroups/DefaultFG2/On
    logger.LogError() << "Requesting /FunctionGroups/DefaultFG2/On...";
    auto defaultfg2On_future = state_client.SetState(defaultfg2On);

    // Request a state transition to /FunctionGroups/DefaultFG/Off
    for(auto id = 0; id < 256; id++){
        logger.LogError() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client.SetState(defaultFGOff);
        defaultfgoff_future.wait();
        auto defaultfgoff_result = defaultfgoff_future.GetResult();
        if (defaultfgoff_result.HasValue())
        {
            logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off succeeded";
        }
        else
        {
            auto expectedResult = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kAlreadyInState);
            if (defaultfgoff_result.Error() == expectedResult.Error())
            {
                logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=PASS --> SetState return value is already it is this state";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02278 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/Off failed";
            }
        }
    }

    defaultfg2On_future.wait();
    auto defaultfg2On_result = defaultfg2On_future.GetResult();
    if (!defaultfg2On_result.HasValue())
    {
        logger.LogError() << "testing requirement SWS_EM_100170 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG2/On failed";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_100170 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG2/On succeeded";
    }
    logger.LogError() << "Requesting /FunctionGroups/DefaultFG2/Off...";
    auto defaultfg2Off_future = state_client.SetState(defaultfg2Off);
    defaultfg2Off_future.wait();
    auto defaultfg2Off_result = defaultfg2Off_future.GetResult();
    if (!defaultfg2Off_result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG2/Off failed";
    }

    // Request a state transition to /FunctionGroups/MachineFG/Shutdown
    logger.LogError() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
    state_client.SetState(machinefgshutdown);

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogError() << "SIGTERM sent. About to terminate...";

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
