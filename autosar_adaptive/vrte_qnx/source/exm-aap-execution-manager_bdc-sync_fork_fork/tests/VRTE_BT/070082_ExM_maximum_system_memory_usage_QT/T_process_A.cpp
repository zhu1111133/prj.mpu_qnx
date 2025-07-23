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
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/resource.h>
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

    struct rlimit curr_limits;
    uint8_t ret = getrlimit(RLIMIT_AS, &curr_limits);
    if (ret == 0)
    {
        if (curr_limits.rlim_max == 60000000)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02108, SWS_EM_EXT_181290 : TEST_RESULT=PASS --> maximum system memory usage "
                                "matches config value : "
                             << curr_limits.rlim_max;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02108, SWS_EM_EXT_181290 : TEST_RESULT=FAILED --> maximum system memory usage "
                                 "not matches config value : "
                              << curr_limits.rlim_max;
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02108, SWS_EM_EXT_181290 : TEST_RESULT=FAILED --> getrlimit error :" << ret;
    }

    void* mmapaddr1 = mmap(nullptr, 30000000, (PROT_READ | PROT_WRITE), (MAP_PRIVATE | MAP_ANONYMOUS), -1, 0);
    if (mmapaddr1 == MAP_FAILED)
    {
        logger.LogError()
                << "testing requirement SWS_EM_02108 : TEST_RESULT=FAILED --> Exceeded maximum system memory usage on first mmap call";
    }
    else
    {
        logger.LogInfo()
                << "testing requirement SWS_EM_02108 : TEST_RESULT=PASS --> Not exceeded maximum system memory usage on first mmap call";
    }
    void* mmapaddr2 = mmap(nullptr, 30000000, (PROT_READ | PROT_WRITE), (MAP_PRIVATE | MAP_ANONYMOUS), -1, 0);
    if (mmapaddr2 == MAP_FAILED)
    {
        logger.LogInfo()
                << "testing requirement SWS_EM_02108 : TEST_RESULT=PASS --> Exceeded maximum system memory usage on second mmap call";
    }
    else
    {
        logger.LogError()
                << "testing requirement SWS_EM_02108 : TEST_RESULT=FAILED --> Not exceeded maximum system memory usage on second mmap call";
    }

    if (mmapaddr1 != MAP_FAILED)
    {
        munmap(mmapaddr1, 30000000);
    }
    if (mmapaddr2 != MAP_FAILED)
    {
        munmap(mmapaddr2, 30000000);
    }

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
