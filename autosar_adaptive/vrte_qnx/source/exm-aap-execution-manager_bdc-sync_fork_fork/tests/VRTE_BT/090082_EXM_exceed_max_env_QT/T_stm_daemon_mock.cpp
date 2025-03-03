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
#include <fstream>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

bool checkIfRunning(std::string processName, ara::log::Logger& logger)
{
    // we open "/proc" directory wich contains data about all running processes
    DIR* directory = opendir("/proc");
    struct dirent* entry;

    if (directory != NULL)
    {
        // we check all the entries of "/proc" directory
        while ((entry = readdir(directory)) != NULL)
        {
            std::string pid(entry->d_name);

            // here we check if the string "pid" contains only digits
            //"pid" should contains only digits because those are the entries we look for
            if (std::all_of(pid.begin(), pid.end(), ::isdigit))
            {
// here we just load the first line of the /proc/(pid)/status (for Linux) or /proc/(pid)/exefile(for QNX)
// because that is the line that contains the name of the process(for Linux) or the absolute path of the
// process(for QNX)
#ifdef __QNX__
                std::ifstream status("/proc/" + pid + "/exefile");
#else  // Linux
                std::ifstream status("/proc/" + pid + "/status");
#endif // __QNX__
                std::string name;
                std::getline(status, name);
                status.close();
                if (name.find(processName) != std::string::npos)
                {
                    return true;
                }
            }
        }
    }
    else
    {
        logger.LogError() << "opendir() failed";
    }
    return false;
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

    sleep(1);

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
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SetState to /FunctionGroups/DefaultFG/On succeeded";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SetState to /FunctionGroups/DefaultFG/On failed";
        }

        sleep(1);

        // check why here is not working
        if (checkIfRunning("process_A", logger) == false)
        {
            logger.LogError() << "testing requirement SWS_EM_01002 : TEST_RESULT=PASS --> process_A in idle!";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01002 : TEST_RESULT=FAILED --> process_A not in idle!";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        auto defaultfgoff_future = state_client.SetState(defaultfgoff);
        defaultfgoff_future.wait();
        auto defaultfgoff_result = defaultfgoff_future.GetResult();
        if (defaultfgoff_result.HasValue())
        {
            logger.LogError()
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