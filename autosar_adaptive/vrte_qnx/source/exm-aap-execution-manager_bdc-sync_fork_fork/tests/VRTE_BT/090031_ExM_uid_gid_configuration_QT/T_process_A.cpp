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
#include <sys/types.h>
#include <fstream>
#include <sstream>
#include <dirent.h>
#include <algorithm>
#include <cctype>
#include <fcntl.h>
#include "test_support.hpp"

#ifdef __QNX__
#include <sys/debug.h>
#include <devctl.h>
#include <sys/procfs.h>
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
    ara::log::Logger& logger = ara::log::CreateLogger("PROA", "process_A DLTLogChannel");

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // uid/gid defined at ARXML
    const uid_t set_Uid = 1000;
    const gid_t set_Gid = 2000;

    // SWS_EM_EXT_175211 Testing UID Check uid same with ARXML configuration.
    if (set_Uid == getuid())
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_175211 : TEST_RESULT=PASS --> process_A uid is " << getuid();
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_175211 : TEST_RESULT=FAILED --> process_A uid is " << getuid();
    }

    // SWS_EM_EXT_175211 Testing GID Check gid same with ARXML configuration.
    if (set_Gid == getgid())
    {
        logger.LogInfo() << "testing requirement SWS_EM_EXT_175211 : TEST_RESULT=PASS --> process_A gid is " << getgid();
    }
    else
    {
        logger.LogError() << "testing requirement SWS_EM_EXT_175211 : TEST_RESULT=FAILED --> process_A gid is " << getgid();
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
