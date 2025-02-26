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
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

bool checkIfRunning(std::string processName, std::string pid)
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

    return false;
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
        ara::exec::MyStateClient DefaultFGClient("/FunctionGroups/DefaultFG", logger);
        ara::exec::MyStateClient MachineFGClient("/FunctionGroups/MachineFG", logger);

        // request a state transition to /FunctionGroups/DefaultFG/On
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/On...";
        DefaultFGClient.ChangeStateTo("/FunctionGroups/DefaultFG/On");

        sleep(5);

        // get process_A pid
        std::string pid_proc_A;
        std::ifstream pid_proc_A_file("/opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_A_pid.txt");
        std::getline(pid_proc_A_file, pid_proc_A);

        if (!checkIfRunning("process_A", pid_proc_A) == true)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> process_A not spawned and started";
        }

        // get process_B pid
        std::string pid_proc_B;
        std::ifstream pid_proc_B_file("/opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_B_pid.txt");
        std::getline(pid_proc_B_file, pid_proc_B);

        if (!checkIfRunning("process_B", pid_proc_B) == true)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> process_B not spawned and started";
        }

        // request a state transition to /FunctionGroups/DefaultFG/Off
        logger.LogInfo() << "Requesting /FunctionGroups/DefaultFG/Off...";
        DefaultFGClient.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

        timespec sleepTime{0, 100 * 1000 * 1000};
        uint32_t count;

        // Wait for process_B to receive SIGTERM signal
        for (count = 0; count < 30; count++)
        {
            struct stat buffer;

            if (stat(std::string("/opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_B_SIGTERM.txt").c_str(), &buffer) == 0)
            {
                break;
            }

            clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
        }

        if (count < 20)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01065 : TEST_RESULT=PASS --> process_B received SIGTERM signal";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01065 : TEST_RESULT=FAILED --> waiting for process_B to receive SIGTERM "
                                 "signal timed out";
        }

        if (!checkIfRunning("process_A", pid_proc_A) == true)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01065 : TEST_RESULT=PASS --> process_A was terminated";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01065 : TEST_RESULT=FAILED --> process_A was not terminated";
        }

        if (checkIfRunning("process_B", pid_proc_B) == true)
        {
            logger.LogInfo() << "testing requirement SWS_EM_01065 : TEST_RESULT=PASS --> process_B is still running";
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01065 : TEST_RESULT=FAILED --> process_B is not running";
        }

        // wait for exit timeout of process_B
        sleep(2);

        if (!checkIfRunning("process_B", pid_proc_B) == true)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_02255 : TEST_RESULT=PASS --> process_B was forcibly terminated due to timeout reaction";
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_02255 : TEST_RESULT=FAILED --> process_B was not forcibly terminated and still running";
        }

        // request a state transition to /FunctionGroups/MachineFG/Shutdown
        logger.LogInfo() << "Requesting /FunctionGroups/MachineFG/Shutdown...";
        MachineFGClient.ChangeStateTo("/FunctionGroups/MachineFG/Shutdown");
    }
    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogError() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_A_pid.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_A_pid.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_B_pid.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_B_pid.txt";
    }

    if (system(std::string("rm /opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_B_SIGTERM.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_BT/070032_ExM_termination_timeout_QT/process_B_SIGTERM.txt";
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
