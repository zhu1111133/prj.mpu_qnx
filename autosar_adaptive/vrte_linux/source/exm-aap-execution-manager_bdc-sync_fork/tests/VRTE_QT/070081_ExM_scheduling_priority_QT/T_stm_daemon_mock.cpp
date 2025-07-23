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
/// @author    Junya Sakamoto
//=============================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <sys/stat.h>
#include <csignal>
#include <unistd.h>

#include "T_common.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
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

    // Request a state transition to DefaultFG::On
    ara::exec::MyStateClientWait defaultfg_client("DefaultFG", logger);
    defaultfg_client.ChangeStateTo("On");

    // wait for process_runnning.txt is completely deployed
    sleep(8);

    struct stat buffer;

    if(!fileExists(filenameA))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_A_running.txt not found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_A_running.txt found";
    }

    if(fileExists(filenameB))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_B_running.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_B_running.txt not found";
    }

    if(fileExists(filenameD))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_D_running.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_D_running.txt not found";
    }

    if(!fileExists(filenameF))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_F_running.txt not found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_F_running.txt found";
    }

#ifdef __QNX__ 
    if(fileExists(filenameC))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_C_running.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_C_running.txt not found";
    }

    if(fileExists(filenameE))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_E_running.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_E_running.txt not found";
    }

    if(!fileExists(filenameG))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_G_running.txt not found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_G_running.txt found";
    }

    if(fileExists(filenameH))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_H_running.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_H_running.txt not found";
    }
#else  // Linux
    if(!fileExists(filenameC))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_C_running.txt not found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_C_running.txt found";
    }

    if(!fileExists(filenameE))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_E_running.txt not found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_E_running.txt found";
    }

    if(fileExists(filenameG))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_G_running.txt found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_G_running.txt not found";
    }

    if(!fileExists(filenameH))
    {
        logger.LogInfo() << "testing requirement SWS_EM_01015 : TEST_RESULT=PASS --> process_H_running.txt not found";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01015 : TEST_RESULT=FAILED --> process_H_running.txt found";
    }
#endif // __QNX__

    // Request a state transition to DefaultFG::Off
    defaultfg_client.ChangeStateTo("Off");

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

    if (system(std::string("rm /opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_*.txt").c_str()) == -1)
    {
        logger.LogError() << "Fail to remove /opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_*.txt file";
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
