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
#include <sched.h>
#include <iostream>
#include <thread>
#include "test_support.hpp"

#ifdef __QNX__
#include <sys/syspage.h>
#include <sys/neutrino.h>

#define CPU_CHECK RMSK_ISSET
#else // Linux
#define CPU_CHECK CPU_ISSET
#endif // __QNX__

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_B DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

#ifdef __QNX__
    unsigned int CpuMask = 0;

    if (ThreadCtl(_NTO_TCTL_RUNMASK_GET_AND_SET, &CpuMask))
    {
        logger.LogError() << "TEST_RESULT=FAILED --> ThreadCtl() failed";
    }

#else // Linux
    cpu_set_t CpuMask;
    CPU_ZERO(&CpuMask);
    if (sched_getaffinity(0, sizeof(CpuMask), &CpuMask))
    {
        logger.LogError() << "TEST_RESULT=FAILED --> sched_getaffinity() failed";
    }

#endif // __QNX__

    for (unsigned int i = 0; i < std::thread::hardware_concurrency(); i++)
    {
        if (i == 1)
        {
            if ((CPU_CHECK(i, &CpuMask) != 0))
            {
                logger.LogInfo()
                        << "testing requirement SWS_EM_02104 : TEST_RESULT=PASS --> process_B cpu mask is match to ARXML. cpu1 = 1";
            }
            else
            {
                logger.LogError()
                        << "testing requirement SWS_EM_02104 : TEST_RESULT=FAILED --> process_B cpu mask is unmatch to ARXML. cpu1 = "
                        << CPU_CHECK(1, &CpuMask);
            }
        }
        else
        {
            if ((CPU_CHECK(i, &CpuMask) == 0))
            {
                logger.LogInfo() << "testing requirement SWS_EM_02104 : TEST_RESULT=PASS --> process_B cpu mask is match to ARXML. cpu" << i
                                 << " = 0";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_02104 : TEST_RESULT=FAILED --> process_B cpu mask is match to ARXML. cpu"
                                  << i << "=" << CPU_CHECK(1, &CpuMask);
            }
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
