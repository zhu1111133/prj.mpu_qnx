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

volatile std::sig_atomic_t gSignalStatus;

void MoveFile(const char* from_file_path, const char* to_file_path)
{
    chmod(from_file_path, static_cast<mode_t>(511));
    remove(to_file_path);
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

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    sleep(2);
    {
        // Request a state transition to /FunctionGroups/DefaultFG/On
        ara::exec::MyStateClientWait defaultfg_client("/FunctionGroups/DefaultFG", logger);
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");

        sleep(1);

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_A is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_A is not running";
        }

        if (false == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B is running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify");

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_A is still running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_A was terminated";
        }

        if (true == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B is not running";
        }

        if (true == checkIfRunning("process_C"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_C is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_C is not running";
        }

        if (false == checkIfRunning("process_D"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_D is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_D is running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_A was terminated";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_A is still running";
        }

        if (false == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B was terminated";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B is still running";
        }

        if (false == checkIfRunning("process_C"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_C was terminated";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_C is still running";
        }

        // Replaced by After Reload Configuration
        MoveFile(
                "/opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/reload_090011/daemons/exm/etc/ecu-cfg/ar-21-11/"
                "exm__SWCL_ExM_QT_flatcfg.bin",
                "/opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/daemons/exm/etc/ecu-cfg/ar-21-11/"
                "exm__SWCL_ExM_QT_flatcfg.bin");

        // UCM trigger execution
        exm_client(logger);
        sleep(2);

        // check reload arxml
        // Request a state transition to /FunctionGroups/DefaultFG/On
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");
        sleep(1);

        if (true == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_A is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_A is not running";
        }

        if (true == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B is not running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Verify
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Verify");

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_A is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_A is stll running";
        }

        if (true == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B is still running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B is not running";
        }

        if (false == checkIfRunning("process_C"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_C is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_C is running";
        }

        if (true == checkIfRunning("process_D"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_D is running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_D is not running";
        }

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

        if (false == checkIfRunning("process_A"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_A is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_A is still running";
        }

        if (false == checkIfRunning("process_B"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B is still running";
        }

        if (false == checkIfRunning("process_D"))
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_D is not running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_D is still running";
        }

        // Request a state transition to /FunctionGroups/MachineFG/Shutdown
        ara::exec::MyStateClient machinefg_client("/FunctionGroups/MachineFG", logger);
        machinefg_client.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/process_B_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/process_B_running.txt file";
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
