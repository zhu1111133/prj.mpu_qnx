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
/// @author    Jin Imamura
//====================================================================================

#include "ara/exec/execution_client.h"
#include "dirent.h"
#include <STM_App.hpp>
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <string>
#include <stdio.h>
#include "test_support.hpp"
#include "T_common.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

// Log Output
bool log_output(const std::string& fileName, ara::log::Logger& logger)
{
    char line[256];
    logger.LogInfo() << "open file name:" << fileName;
    FILE* fd = fopen(fileName.c_str(), "r");
    if (fd != NULL)
    {
        while (fgets(line, sizeof(line), fd) != NULL)
        {
            logger.LogInfo() << line;
        }
        fclose(fd);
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

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // Binary File Permission Change process_[A-D]
    if (system(std::string("chmod 777 /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/apps/process_A/bin/process_A_090033")
                       .c_str())
        == -1)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_A_090033 chmod failed";
    }

    if (system(std::string("chmod 777 /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/apps/process_B/bin/process_B_090033")
                       .c_str())
        == -1)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_B_090033 chmod failed";
    }

    if (system(std::string("chmod 777 /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/apps/process_C/bin/process_C_090033")
                       .c_str())
        == -1)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_C_090033 chmod failed";
    }

    if (system(std::string("chmod 777 /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/apps/process_D/bin/process_D_090033")
                       .c_str())
        == -1)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_D_090033 chmod failed";
    }

    if (system(std::string("chmod 777 /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/apps/process_E/bin/process_E_090033")
                       .c_str())
        == -1)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_E_090033 chmod failed";
    }

    // Create a directory to store test files
    if (mkdir("/opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/Test_File", S_IRWXU | S_IRWXG | S_IRWXO) != 0)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> process_090033 mkdir Test_File failed";
    }

    // Permission Change Test_File directory
    chmod("/opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/Test_File", 0777);
    {
        // Request a state transition to /FunctionGroups/DefaultFG/On
        ara::exec::MyStateClientWait defaultfg_client("/FunctionGroups/DefaultFG", logger);
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/On");

        // wait until the test is completed
        sleep(1);

        // Request a state transition to /FunctionGroups/DefaultFG/Off
        defaultfg_client.ChangeStateTo("/FunctionGroups/DefaultFG/Off");

        // Log output process_[A-E].
        if (log_output(process_A_Log, logger) == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> log_output() of process_A failed";
        }
        if (log_output(process_B_Log, logger) == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> log_output() of process_B failed";
        }
        if (log_output(process_C_Log, logger) == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> log_output() of process_C failed";
        }
        if (log_output(process_D_Log, logger) == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> log_output() of process_D failed";
        }
        if (log_output(process_E_Log, logger) == false)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> log_output() of process_E failed";
        }

        // Remove a directory to store test files
        if (system(std::string("rm -rf /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/Test_File").c_str()) == -1)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Fail to remove /opt/vrte/tests/VRTE_BT/090033_ExM_sgid_configuration_QT/Test_File";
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
