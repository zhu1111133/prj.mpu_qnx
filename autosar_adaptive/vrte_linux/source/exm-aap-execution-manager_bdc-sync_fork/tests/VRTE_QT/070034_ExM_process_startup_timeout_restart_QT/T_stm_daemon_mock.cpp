// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_stm_daemon_mock.cpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2023
/// @author    Shota Inoue
//=============================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

#include "T_common.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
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

int main(int argc, char* argv[])
{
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

    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }


    // Request a state transition to DefaultFG::On
    logger.LogInfo() << "State transition to DefaultFG::On start.";
    ara::exec::MyStateClientWait defaultfg_client("DefaultFG", logger);

    auto stateclient_ret = defaultfg_client.ChangeStateTo("On");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::On failed";
    }

    logger.LogInfo() << "State transition to DefaultFG::On end.";

    // check process_A start count
    auto count = countByFile(filenameA);
    if (3 == count)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02312, SWS_EM_02253, SWS_EM_02260 : TEST_RESULT=PASS --> process_A is started three times.";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02312, SWS_EM_02253, SWS_EM_02260 : TEST_RESULT=FAILED --> process_A is not started three times(" << count << ").";
    }

    // check process_B start count
    count = countByFile(filenameB);
    if (1 == count)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02312, SWS_EM_02253, SWS_EM_02260 : TEST_RESULT=PASS --> process_B is started one time.";
    }
    else{
        logger.LogError() << "testing requirement SWS_EM_02312, SWS_EM_02253, SWS_EM_02260 : TEST_RESULT=FAILED --> process_B is not started one time(" << count << ").";
    }

    // Request a state transition to DefaultFG::Verify
    logger.LogInfo() << "State transition to DefaultFG::Verify start.";
    stateclient_ret = defaultfg_client.ChangeStateTo("Verify");
    if (0 == stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Verify succeeded.";
    }

    logger.LogInfo() << "State transition to DefaultFG::Verify end.";

    // wait for process_C is completely terminated
    sleep(1);

    // check process_C start count
    count = countByFile(filenameC);
    if (2 == count)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02312, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310 : TEST_RESULT=PASS --> process_C is started two times.";
    }
    else{
        logger.LogError() << "testing requirement SWS_EM_02312, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310 : TEST_RESULT=FAILED --> process_C is not started two times(" << count << ").";
    }

    // check process_C does not exist.
    if (false == checkIfRunning("process_C"))
    {
        logger.LogInfo() << "testing requirement SWS_EM_02260 : TEST_RESULT=PASS --> process_C was terminated.";
    }
    else {
        logger.LogError() << "testing requirement SWS_EM_02260 : TEST_RESULT=FAILED --> process_C was not terminated.";
    }

    // check process_D start count
    count = countByFile(filenameD);
    if (0 == count)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02312, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310 : TEST_RESULT=PASS --> process_D is not started.";
    }
    else{
        logger.LogError() << "testing requirement SWS_EM_02312, SWS_EM_02260, SWS_EM_02280, SWS_EM_02310 : TEST_RESULT=FAILED --> process_D is started(" << count << ").";
    }

    // Request a state transition to DefaultFG::Off
    stateclient_ret = defaultfg_client.ChangeStateTo("Off");
    if (0 != stateclient_ret)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> State transition result to DefaultFG::Off failed.";
    }

    // Request a state transition to MachineFG::Shutdown
    ara::exec::MyStateClient machinefg_client("MachineFG", logger);
    machinefg_client.ChangeStateTo("Shutdown");

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(2);
    }

    logger.LogInfo() << "SIGTERM sent. About to terminate...";
    logger.LogInfo() << "Cleanup...";

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/070034_ExM_process_startup_timeout_restart_QT/process_*.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/070034_ExM_process_startup_timeout_restart_QT/process_*.txt file";
    }

    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    (void)argc;
    (void)argv;
    return 0;
}
