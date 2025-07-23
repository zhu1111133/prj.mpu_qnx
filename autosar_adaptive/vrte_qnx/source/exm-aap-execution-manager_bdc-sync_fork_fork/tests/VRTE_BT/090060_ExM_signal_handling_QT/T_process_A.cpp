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
/// @author    Junya Sakamoto
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <fstream>
#include <array>
#include "test_support.hpp"

volatile std::sig_atomic_t gSignalStatus;

#ifdef __QNX__
#define SIGNAL_SEND_NUM 23
#else // Linux
#define SIGNAL_SEND_NUM 21
#endif

// Structure that stores posix signals used in signalTable.
struct signalInfo
{
    int posixSignal;
    std::string strSignal;
};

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

    // process_A get Execution Manager pid
    const std::string fileName = "/tmp/exmpid";

    std::ifstream file(fileName);
    if (!file.is_open())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> open() failed";
    }
    else
    {
        pid_t pid;
        file >> pid;
        file.close();

        std::array<signalInfo, SIGNAL_SEND_NUM> signalTable = {
                SIGHUP,  "SIGHUP",  SIGINT,    "SIGINT",    SIGQUIT, "SIGQUIT",
                SIGUSR1, "SIGUSR1", SIGUSR2,   "SIGUSR2",   SIGALRM, "SIGALRM",
                SIGTERM, "SIGTERM", SIGVTALRM, "SIGVTALRM", SIGPROF, "SIGPROF", SIGIO, "SIGIO",   
        };

        // Sends SIGTERM to Execution Management Daemon
        for (const auto& entry : signalTable)
        {
            if (kill(pid, entry.posixSignal) == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_175215 SWS_EM_EXT_175217: TEST_RESULT=PASS -->  Successfully to Send"
                                 << entry.strSignal << "(" << entry.posixSignal << ")"
                                 << "to Execution Management daemon";
            }
            else
            {
                logger.LogError() << "testing requirement SWS_EM_EXT_175215 SWS_EM_EXT_175217: TEST_RESULT=FAILED -->  Failed to Send"
                                  << entry.strSignal << "(" << entry.posixSignal << ")"
                                  << "to Execution Management daemon";
            }

            sleep(1);

            if (kill(pid, 0) == 0)
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_175215 SWS_EM_EXT_175217: TEST_RESULT=PASS -->  The Execution "
                                    "Management daemon is running, ignoring the"
                                 << entry.strSignal << "(" << entry.posixSignal << ")";
            }
            else
            {
                logger.LogInfo() << "testing requirement SWS_EM_EXT_175215 SWS_EM_EXT_175217: TEST_RESULT=FAILED --> The Execution "
                                    "Management daemon catching a"
                                 << entry.strSignal << "(" << entry.posixSignal << ")"
                                 << "and terminated";
            }
        }
    }

    if (system(std::string("touch /opt/vrte/tests/VRTE_BT/090060_ExM_signal_handling_QT/process_A_test_end.txt").c_str()) == -1)
    {
        logger.LogError()
                << "TEST_RESULT=FAILED --> create /opt/vrte/tests/VRTE_BT/090060_ExM_signal_handling_QT/process_A_test_end.txt file";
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
