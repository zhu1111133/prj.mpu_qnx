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
/// @file      T_process_A.cpp
/// @brief     process_A implementation
/// @copyright DENSO Corporation 2023
/// @author    Yuki Yasui
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sys/resource.h>
#include <malloc.h>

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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    struct rlimit curr_limits;
    uint8_t ret = getrlimit(RLIMIT_DATA, &curr_limits);
    if (ret==0)
    {
        if (curr_limits.rlim_max == 60000000)
        {
            logger.LogInfo() << "testing requirement SWS_EM_02107, SWS_EM_EXT_181290 : TEST_RESULT=PASS --> maximum heap matches config value : "<< curr_limits.rlim_max;
        }
        else
        {
            logger.LogError() << "testing requirement SWS_EM_02107. SWS_EM_EXT_181290 : TEST_RESULT=FAILED --> maximum heap not matches config value : "<< curr_limits.rlim_max;
        }
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02107, SWS_EM_EXT_181290 : TEST_RESULT=FAILED --> getrlimit error :"<< ret;
    }

    int* ret_malloc1 = static_cast<int*>(malloc(30000000));
    if (ret_malloc1 == nullptr)
    {
        logger.LogError() << "testing requirement SWS_EM_02107 : TEST_RESULT=FAILED --> Exceeded maximum heap on first malloc call";
    }
    else
    {
        logger.LogInfo() << "testing requirement SWS_EM_02107 : TEST_RESULT=PASS --> Not exceeded maximum heap on first malloc call";
    }
    int* ret_malloc2 = static_cast<int*>(malloc(30000000));
    if (ret_malloc2 == nullptr)
    {
        logger.LogInfo() << "testing requirement SWS_EM_02107 : TEST_RESULT=PASS --> Exceeded maximum heap on second malloc call";
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_02107 : TEST_RESULT=FAILED --> Not exceeded maximum heap on second malloc call";
    }

    if (ret_malloc1 != nullptr)
    {
        free(ret_malloc1);
    }
    if (ret_malloc2 != nullptr)
    {
        free(ret_malloc2);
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

    (void)argc;
    return 0;
}
