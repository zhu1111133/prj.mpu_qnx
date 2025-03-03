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
/// @author    Yuki Yasui
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sys/resource.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void ExpectedLimit(int limitToCheck, rlim_t expectedLimit, const char* requirement, ara::log::Logger& logger)
{
    rlimit limits;

    switch (limitToCheck)
    {
        case 1:
            getrlimit(RLIMIT_STACK, &limits);
            if (limits.rlim_max == expectedLimit)
            {
                logger.LogInfo()
                        << "testing requirement " << requirement << " : TEST_RESULT=PASS --> The memory limit is " << limits.rlim_max;
            }
            else
            {
                logger.LogError() << "testing requirement " << requirement << " : TEST_RESULT=FAILED --> The memory limit is "
                                  << limits.rlim_max << ", but it should be " << expectedLimit;
            }
            break;

        case 2:
            getrlimit(RLIMIT_CPU, &limits);
            if (limits.rlim_max == expectedLimit)
            {
                logger.LogInfo() << "testing requirement " << requirement << " : TEST_RESULT=PASS --> The cpu limit is " << limits.rlim_max;
            }
            else
            {
                logger.LogError() << "testing requirement " << requirement << " : TEST_RESULT=FAILED --> The cpu limit is "
                                  << limits.rlim_max << ", but it should be " << expectedLimit;
            }
            break;

        default:
            logger.LogError() << "Value of limitToCheck is invalid!";
            break;
    }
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

#ifdef __QNX__
    ExpectedLimit(2, 500000, "SWS_EM_EXT_181290", logger);
#else  // Linux
    ExpectedLimit(1, 1000000, "SWS_EM_EXT_181290 and SWS_EM_02106", logger);
    ExpectedLimit(2, 500000, "SWS_EM_EXT_181290 and SWS_EM_02106", logger);
#endif // __QNX__

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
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
