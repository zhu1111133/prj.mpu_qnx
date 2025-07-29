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
/// @file      T_process_D.cpp
/// @brief     process_D implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Miho Kumazaki
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sched.h>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    CONSUME_ARGC_AND_ARGV_PARAM;

    // Used to get priority
    struct sched_param param;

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_D DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    int getparam_result = sched_getparam(0, &param);

    if (getparam_result == 0)
    {
        if (param.sched_priority == 99)
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_184468 : TEST_RESULT=PASS --> process_D scheduling priority is 99";
        }
        else
        {
            logger.LogInfo() << "testing requirement SWS_EM_EXT_184468 : TEST_RESULT=FAILED --> process_D scheduling priority is "
                             << param.sched_priority;
        }
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_184468 : TEST_RESULT=FAILED --> process_D scheduling priority acquisition failure";
    }

    int getscheduler_result = sched_getscheduler(0);

    if (getscheduler_result == SCHED_RR)
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_184467 : TEST_RESULT=PASS --> process_D scheduling policy is SCHED_RR";
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_EXT_184467 : TEST_RESULT=FAILED --> process_D scheduling policy is " << getscheduler_result;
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
