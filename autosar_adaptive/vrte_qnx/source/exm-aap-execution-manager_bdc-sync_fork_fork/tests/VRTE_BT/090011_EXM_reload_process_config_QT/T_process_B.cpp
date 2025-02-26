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
/// @file      T_process_B.cpp
/// @brief     process_B implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Hiroki Seki
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sched.h>
#include <sys/stat.h>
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROB", "process_B DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    struct stat buffer;

    // check for updates to StartupConfiguration(arguments)
    if (1 == argc)
    {
        if (stat(std::string("/opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/process_B_running.txt").c_str(), &buffer) == -1)
        {
            if (system(std::string("touch /opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/process_B_running.txt").c_str())
                == -1)
            {
                logger.LogError() << "TEST_RESULT=FAILED --> Fail to create "
                                     "/opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/process_B_running.txt";
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B_running.txt is found.";
        }
    }
    else
    {
        std::string argValue = "Arg1";

        if (stat(std::string("/opt/vrte/tests/VRTE_BT/090011_EXM_reload_process_config_QT/process_B_running.txt").c_str(), &buffer) == 0)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> process_B_running.txt found.";

            if (argValue.compare(argv[1]) == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=PASS --> Argument value is the StartConfiguration "
                                    "set after reloading. argv[1]:"
                                 << argv[1];
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> Argument value is the not "
                                     "StartConfiguration set after reloading. argv[1]:"
                                  << argv[1];
            }
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_EXT_090000 : TEST_RESULT=FAILED --> process_B_running.txt is not found.";
        }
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
