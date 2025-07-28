//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2017-2023, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2023
/// @author    Laura Strizu
//=============================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ucm/ipc/ipc_client.h>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sys/stat.h>
#include <fstream>
#include <stdio.h>
#include <vector>
#include <ucm_trigger.hpp>
#include "test_support.hpp"
#include "utils/PrimaryConfig.hpp"

volatile std::sig_atomic_t gSignalStatus;
using namespace bosch::vrte::ucm::ipc;

void MoveFile(const char* from_file_path, const char* to_file_path)
{
    chmod(from_file_path, static_cast<mode_t>(511));

    std::ifstream ifs(from_file_path, std::ios::in | std::ios::binary);
    std::ofstream ofs(to_file_path, std::ios::out | std::ios::binary);

    ofs << ifs.rdbuf();
    ofs.close();
    chmod(to_file_path, static_cast<mode_t>(511));
    remove(from_file_path);
}

bool checkIfRunning(std::string processName)
{
    // we open "/proc" directory which contains data about all running processes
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
        printf("opendir() failed");
    }
    return false;
}

void signal_handler(int signal)
{
    gSignalStatus = signal;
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

    sleep(2);
    {
        // MachineFG create
        ara::exec::FunctionGroup machineFg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/MachineFG")).Value();

        // DefaultFG create
        ara::exec::FunctionGroup defaultFg = std::move(ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG")).Value();

        // MachineFG state create
        ara::exec::FunctionGroupState machineFgShutdown =
                std::move(ara::exec::FunctionGroupState::Create(machineFg, "/FunctionGroups/MachineFG/Shutdown")).Value();

        // DefaultFG On state create
        ara::exec::FunctionGroupState defaultFgOn =
                std::move(ara::exec::FunctionGroupState::Create(defaultFg, "/FunctionGroups/DefaultFG/On")).Value();

        // DefaultFG Off state create
        ara::exec::FunctionGroupState defaultFgOff =
                std::move(ara::exec::FunctionGroupState::Create(defaultFg, "/FunctionGroups/DefaultFG/Off")).Value();

        std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
        ara::exec::StateClient stateClient(undefinedStateCallback);

        // Request a state transition to /FunctionGroups/DefaultFG/On
        auto resultSetState = stateClient.SetState(defaultFgOn);
        resultSetState.wait();

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_100113 : TEST_RESULT=PASS --> process_A is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_100113 : TEST_RESULT=FAILED --> process_A is not running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        resultSetState = stateClient.SetState(defaultFgOff);
        resultSetState.wait();

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_100113 : TEST_RESULT=PASS --> process_A was terminated";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_100113 : TEST_RESULT=FAILED --> process_A is still running";
        }

        // Remove current configuration and ask for update;
        const char* old_config =
                "/opt/vrte/tests/VRTE_BT/090013_EXM_UCM_rollback_fail_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin";
        remove(old_config);

        // UCM trigger first update; it's expected to fail because of no configuration
        exm_client(Message::Action::kUpdate, Message::UpdateContext::kActivate, logger);
        sleep(2);

        // Move corrupted config at location
        MoveFile(
                "/opt/vrte/tests/VRTE_BT/090013_EXM_UCM_rollback_fail_QT/reload_090013/daemons/exm/etc/ecu-cfg/ar-21-11/"
                "exm__SWCL_ExM_QT_flatcfg.bin",
                "/opt/vrte/tests/VRTE_BT/090013_EXM_UCM_rollback_fail_QT/daemons/exm/etc/ecu-cfg/ar-21-11/exm__SWCL_ExM_QT_flatcfg.bin");

        // UCM trigger rollback, it's expected to fail because of corrupted configuration
        exm_client(Message::Action::kUpdate, Message::UpdateContext::kRollback, logger);
        sleep(5);

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        resultSetState = stateClient.SetState(machineFgShutdown);
        resultSetState.wait();
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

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
