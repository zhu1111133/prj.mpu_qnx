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
/// @author    Junya Sakamoto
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROB", "process_B DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

// Variable definition
#ifdef __QNX__
    std::string executable_file = "process_B_070070";
#else  // Linux
    std::string executable_file = "/opt/vrte/tests/VRTE_BT/070070_ExM_process_argument_QT/apps/process_B/bin/process_B_070070";
#endif // __QNX__

    // Variable definition
    std::string argumentvector0 = argv[0];
    std::string argumentvector1 = argv[1];
    std::string argumentvector2 = argv[2];

    if (3 == argc)
    {
        logger.LogInfo() << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=PASS --> argumentcount is 3";

        if (executable_file == argumentvector0)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=PASS --> argumentvector0 is " << argumentvector0;
        }
        else
        {
            logger.LogError()
                    << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=FAILED --> argumentvector0 is not " << executable_file;
        }

        if ("1st" == argumentvector1)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=PASS --> argumentvector1 is " << argumentvector1;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=FAILED --> argumentvector1 is not \"1st\"";
        }

        if ("2nd" == argumentvector2)
        {
            logger.LogInfo()
                    << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=PASS --> argumentvector2 is " << argumentvector2;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=FAILED --> argumentvector2 is not \"2nd\"";
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_01012 SWS_EM_01078 : TEST_RESULT=FAILED --> argumentcount is " << argc;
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
