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
/// @author    Yuki Yasui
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
ara::core::String functionGropARPath;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

void callback(const ara::exec::ExecutionErrorEvent& event)
{
    functionGropARPath = event.functionGroup.GetFunctionGroupNamePath();
    ara::log::Logger& logger = ara::log::CreateLogger("STMM", "stm_daemon_mock");
    logger.LogInfo() << "StateClient callback function is called. executionError: " << event.executionError;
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

    // report kRunning to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    {
        // StateClient object create
        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
        ara::exec::StateClient state_client(undefinedStateCallback);

        // MachineFG create
        auto machinefg_result = ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG");
        const ara::exec::FunctionGroup& machinefg = std::move(machinefg_result).Value();

        // MachineFG state create
        ara::exec::FunctionGroupState machinefgshutdown =
                std::move(ara::exec::FunctionGroupState::Create(machinefg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // DefaultFG create
        auto defaultfg = ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG");
        if (!defaultfg.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> FunctionGroup::Create() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> FunctionGroup::Create() successful";
        }

        // DefaultFG State create
        auto defaultfgon = ara::exec::FunctionGroupState::Create(defaultfg.Value(), "/FunctionGroups/DefaultFG/On");
        if (!defaultfgon.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> FunctionGroupState::Create() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> FunctionGroupState::Create() successful";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On ...";
        auto defaultfgon_future = state_client.SetState(defaultfgon.Value());
        defaultfgon_future.wait();
        auto defaultfgon_result = defaultfgon_future.GetResult();
        if (!defaultfgon_result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> state_client.SetState() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> state_client.SetState() successful";
        }

        sleep(2);

        // DefaultFG State create
        auto defaultfgoff = ara::exec::FunctionGroupState::Create(defaultfg.Value(), "/FunctionGroups/DefaultFG/Off");
        if (!defaultfgoff.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> FunctionGroupState::Create() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> FunctionGroupState::Create() successful";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off ...";
        auto defaultfgoff_future = state_client.SetState(defaultfgoff.Value());
        defaultfgoff_future.wait();
        auto defaultfgoff_result = defaultfgoff_future.GetResult();
        if (!defaultfgoff_result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> state_client.SetState() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> state_client.SetState() successful";
        }

        sleep(2);

        // FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
        // create
        auto fg128 = ara::exec::FunctionGroup::Create(
                "/package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/"
                "package02_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package03_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package04_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package05_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FunctionGroups128_"
                "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FG128_"
                "7890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567"
                "8");
        if (!fg128.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> FunctionGroup::Create() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> FunctionGroup::Create() successful";
        }

        // FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
        // State create
        auto fgs128 = ara::exec::FunctionGroupState::Create(
                fg128.Value(),
                "/package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/"
                "package02_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package03_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package04_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package05_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FunctionGroups128_"
                "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FG128_"
                "78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678"
                "/"
                "FGS128_"
                "890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567"
                "8");
        if (!fgs128.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> FunctionGroupState::Create() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> FunctionGroupState::Create() successful";
        }

        // Request a state transition to
        // /package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/package02_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/package03_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/package04_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/package05_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/FunctionGroups128_90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/FGS128_8901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
        logger.LogInfo()
                << "Requesting "
                   "/package01_128_"
                   "5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/"
                   "package02_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "package03_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "package04_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "package05_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "FunctionGroups128_"
                   "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "FG128_"
                   "78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345"
                   "678/"
                   "FGS128_"
                   "89012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456"
                   "78 "
                   "...";
        auto fgs128_future = state_client.SetState(fgs128.Value());
        fgs128_future.wait();
        auto fgs128_result = fgs128_future.GetResult();
        if (!fgs128_result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> state_client.SetState() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> state_client.SetState() successful";
        }

        // check ExecutionError
        sleep(4); // Sleep 4 sec to be finalized the process_[a-b] termination
        auto bExecError = state_client.GetExecutionError(fg128.Value());
        if (bExecError.HasValue())
        {
            if (bExecError.Value().executionError == static_cast<std::uint32_t>(1))
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> The ExecutionError error value is 1.";
            }
            else
            {
                logger.LogError()
                        << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> The ExecutionError error value is not 1.";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> Failed to get ExecutionError.";
        }

        std::string fgName =
                "/package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/"
                "package02_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package03_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package04_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package05_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FunctionGroups128_"
                "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FG128_"
                "7890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567"
                "8";
        if (fgName.compare(functionGropARPath.c_str()) == 0)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> Callback notification Function Group Name matches.";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> Callback notification Function Group Name mismatch.";
        }

        sleep(2);

        // FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678
        // State create
        auto fg128Off = ara::exec::FunctionGroupState::Create(
                fg128.Value(),
                "/package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/"
                "package02_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package03_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package04_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "package05_128_"
                "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FunctionGroups128_"
                "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                "FG128_"
                "78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678"
                "/"
                "Off");
        if (!fg128Off.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> FunctionGroupState::Create() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> FunctionGroupState::Create() successful";
        }

        // Request a state transition to
        // /package01_128_5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/package02_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/package03_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/package04_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/package05_128_567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/FunctionGroups128_90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/FG128_78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/Off
        logger.LogInfo()
                << "Requesting "
                   "/package01_128_"
                   "5678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890/"
                   "package02_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "package03_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "package04_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "package05_128_"
                   "567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "FunctionGroups128_"
                   "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678/"
                   "FG128_"
                   "78901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345"
                   "678/"
                   "Off ...";
        auto fg128Off_future = state_client.SetState(fg128Off.Value());
        fg128Off_future.wait();
        auto fg128Off_result = fg128Off_future.GetResult();
        if (!fg128Off_result.HasValue())
        {
            logger.LogError() << "TEST_RESULT=FAILED --> state_client.SetState() failed";
        }
        else
        {
            logger.LogInfo() << "TEST_RESULT=PASSED --> state_client.SetState() successful";
        }

        sleep(2);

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
