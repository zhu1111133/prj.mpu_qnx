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
/// @author    EXM PiNTeam
//====================================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include "test_support.hpp"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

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

/// @brief a StateClient for the MachineFG needs to be created and has to call the /FunctionGroups/MachineFG/Off
/// @note this method is just for testing purposes. A proper implementation needs to be done, where there is 1 stateclient
///         needed FunctionGroup, without creating objects again and again.
void requestShutdown(ara::log::Logger& logger)
{
    // creating StateClient object for MachineFG
    ara::exec::MyStateClient MyMachineFGClient("/FunctionGroups/MachineFG", logger);

    // requesting state transition
    MyMachineFGClient.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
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

    sleep(5);
    // check why here is not working
    if (checkIfRunning("process_A", logger) == false)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01002 : TEST_RESULT=PASS --> process_A in idle!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01002 : TEST_RESULT=FAILED --> process_A not in idle!";
    }

    if (checkIfRunning("process_B", logger) == false)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01002 : TEST_RESULT=PASS --> process_B in idle!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01002 : TEST_RESULT=FAILED --> process_B not in idle!";
    }

    ara::exec::MyStateClient stateclient("/FunctionGroups/DefaultFG", logger);

    // Request state transition and wait for exm to start the applications
    stateclient.ChangeStateTo("/FunctionGroups/DefaultFG/On");

    sleep(5);

    if (checkIfRunning("process_A", logger) == true)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01003 : TEST_RESULT=PASS --> process_A has STARTED!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01003 : TEST_RESULT=FAILED --> process_A has not STARTED!";
    }

    if (checkIfRunning("process_B", logger) == true)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01003 : TEST_RESULT=PASS --> process_B has STARTED!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01003 : TEST_RESULT=FAILED --> process_B has not STARTED!";
    }

    sleep(3);

    struct stat buffer;
    if (stat(std::string("/opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_A_running.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01004 : TEST_RESULT=PASS --> process_A_running.txt found!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01004 : TEST_RESULT=FAILED --> process_A_running.txt not found!";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_B_running.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01004 : TEST_RESULT=PASS --> process_B_running.txt found!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01004 : TEST_RESULT=FAILED --> process_B_running.txt not found!";
    }

    // Request state transition and wait for exm to do its job
    stateclient.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

    sleep(6);

    if (stat(std::string("/opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_A_terminating.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01404 : TEST_RESULT=PASS --> process_A_terminating.txt found!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01404 : TEST_RESULT=FAILED --> process_A_terminating.txt not found!";
    }

    if (stat(std::string("/opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_B_terminating.txt").c_str(), &buffer) == 0)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01404 : TEST_RESULT=PASS --> process_B_terminating.txt found!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01404 : TEST_RESULT=FAILED --> process_B_terminating.txt not found!";
    }

    if (checkIfRunning("process_A", logger) == false)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01006 : TEST_RESULT=PASS --> process_A is not running!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01006 : TEST_RESULT=FAILED --> process_A is running!";
    }

    if (checkIfRunning("process_B", logger) == false)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01006 : TEST_RESULT=PASS --> process_B is not running!";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01006 : TEST_RESULT=FAILED --> process_B is running!";
    }

    requestShutdown(logger);

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";

    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_A_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_A_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_B_running.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_B_running.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_A_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_A_terminating.txt file";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_B_terminating.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070030_ExM_process_states_QT/process_B_terminating.txt file";
    }

    return 0;
}