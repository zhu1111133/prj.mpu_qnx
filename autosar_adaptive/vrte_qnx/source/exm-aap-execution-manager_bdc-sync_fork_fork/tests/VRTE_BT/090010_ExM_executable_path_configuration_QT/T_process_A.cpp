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
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jin Imamura
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // Variable definition
    char currentDirectory[255];
    std::string correctExecutablePath =
            "/opt/vrte/tests/VRTE_BT/090010_ExM_executable_path_configuration_QT/apps/process_A/bin/process_A_090010";
    std::string workingDirectory = "/opt/vrte/tests/VRTE_BT/090010_ExM_executable_path_configuration_QT/apps/process_A/bin";

    // Get current working directory
    static_cast<void>(!getcwd(currentDirectory, sizeof(currentDirectory)));
    std::string currentCwd(currentDirectory);

// Variable definition
#ifdef __QNX__
    std::string executablePath = currentCwd + "/" + argv[0];
    logger.LogInfo() << "--- QNX Environment ---";
#else  // Linux
    std::string executablePath = argv[0];
    logger.LogInfo() << "--- Linux Environment ---";
#endif // __QNX__

    if (1 == argc)
    {
        // SWS_EM_EXT_180768
        if (correctExecutablePath == executablePath)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_180768 : TEST_RESULT=PASS --> executable path is " << executablePath;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_180768 : TEST_RESULT=FAILED --> executable path is " << executablePath;
        }

        // SWS_EM_EXT_182552
        if (workingDirectory == currentCwd)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_182552 : TEST_RESULT=PASS   --> working directory is " << currentCwd;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_182552 : TEST_RESULT=FAILED --> working directory is " << currentCwd;
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_180768 : TEST_RESULT=FAILED --> argumentcount is " << argc;
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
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
