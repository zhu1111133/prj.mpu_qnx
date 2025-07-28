// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_phm_daemon_mock.cpp
/// @brief     phm_daemon_mock implementation
/// @copyright DENSO Corporation 2024
/// @author    Junya Sakamoto
//=============================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sched.h>
#include <iostream>
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "pipc_sa/pimp/Socket.hpp"
#include "test_support.hpp"

// Flag variables for use in each decision
bool gCancelFlag = false;

// Variable for storing timestamps
uint64_t gCompTimestamp = 0U;

// The payload and element size of the socket combined with the PHM and configuration
constexpr uint8_t tPayload = 255;
constexpr std::uint16_t tMaxNumberElements = 512U;

// Defines a socket
pipc_sa::pimp::Socket<tPayload, tMaxNumberElements, true> t_IpcServer;

// Structure for receiving data from a socket
struct tCheckpointBufferElement
{
    uint64_t tTimestamp{0U};    ///< Timestamp
    uint32_t tCheckpointId{0U}; ///< Checkpoint ID
};

volatile std::sig_atomic_t gSignalStatus;

// create an ara::log::Logger
ara::log::Logger logger = nullptr;

void signal_handler(int signal)
{
    gSignalStatus = signal;
    gCancelFlag = true;
}

// monitoring thread function
void* checkPointMonitor(void* arg)
{
    static_cast<void>(arg);
    // 10 ms set
    timespec sleepTime{0, 10 * 1000 * 1000};
    bool firstReceive = false;

    while (!gCancelFlag)
    {
        tCheckpointBufferElement* peek_element_p{nullptr};

        if (t_IpcServer.tryPeek(peek_element_p) == pipc_sa::ReturnCode::kOk)
        {
            tCheckpointBufferElement message;
            auto res = t_IpcServer.tryReceive(message);

            if (res == pipc_sa::ReturnCode::kOk)
            {
                if (!firstReceive)
                {
                    // Checking the first checkpoint notification after kRunning report
                    if ((gCompTimestamp != 0) && (message.tTimestamp >= gCompTimestamp) && (message.tCheckpointId == 0U))
                    {
                        logger.LogInfo() << "testing requirements SWS_EM_EXT_239961:"
                                            "TEST_RESULT=PASS --> checkpoint ID is"
                                         << message.tCheckpointId << ","
                                         << "firstReceive Timestamp Difference =" << (message.tTimestamp - gCompTimestamp);
                    }
                    else
                    {
                        logger.LogError() << "testing requirements SWS_EM_EXT_239961:"
                                             "TEST_RESULT=FAILED --> checkpoint ID is"
                                          << message.tCheckpointId << ","
                                          << "firstReceive Timestamp Difference =" << (message.tTimestamp - gCompTimestamp);
                    }

                    firstReceive = true;
                }
                else
                {
                    // check the validity of the timestamp
                    if (message.tTimestamp >= gCompTimestamp)
                    {
                        // check that the timestamp of the received checkpoint notification is within 900 ms and that the checkpoint ID is
                        // 0.
                        if (((message.tTimestamp - gCompTimestamp) <= (900 * 1000)) && (message.tCheckpointId == 0U))
                        {
                            logger.LogInfo()
                                    << "testing requirements SWS_EM_EXT_239961, SWS_EM_EXT_239964, SWS_EM_EXT_239965, SWS_EM_EXT_239967:"
                                       "TEST_RESULT=PASS --> checkpoint ID is"
                                    << message.tCheckpointId << ","
                                    << "Timestamp Difference =" << (message.tTimestamp - gCompTimestamp);
                        }
                        else
                        {
                            logger.LogError()
                                    << "testing requirements SWS_EM_EXT_239961, SWS_EM_EXT_239964, SWS_EM_EXT_239965, SWS_EM_EXT_239967:"
                                       "TEST_RESULT=FAILED --> checkpoint ID is"
                                    << message.tCheckpointId << ","
                                    << "Timestamp Difference =" << (message.tTimestamp - gCompTimestamp);
                        }
                    }
                    else
                    {
                        logger.LogError() << "testing requirements SWS_EM_EXT_239961:"
                                             "TEST_RESULT=FAILED--> The timestamp on the checkpoint notification is incorrect";
                    }
                }

                // update timestamp
                gCompTimestamp = message.tTimestamp;
            }
            else
            {
                logger.LogError() << "TEST_RESULT=FAILED--> Alive Supervision socket tryReceive() failed";
            }
        }
        else
        {
            // 10 ms wait
            clock_nanosleep(CLOCK_MONOTONIC, 0, &sleepTime, nullptr);
        }
    }

    return nullptr;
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

    // execution an ara::log::Logger
    logger = ara::log::CreateLogger("PHMM", "phm_daemon_mock DLTLogChannel");

    // socket name is provisional
    auto res = t_IpcServer.create("SE_ALIVE_EXM", 0660U);

    if (res != pipc_sa::ReturnCode::kOk)
    {
        logger.LogError() << "TEST_RESULT=FAILED--> Alive Supervision socket create() failed";
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    // thread create
    pthread_t checkPointMonitorThread;
    pthread_create(&checkPointMonitorThread, nullptr, checkPointMonitor, nullptr);

    // kRunning report timestamp
    timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);

    gCompTimestamp = (static_cast<uint64_t>(tp.tv_nsec) / 1000U);
    gCompTimestamp += (static_cast<uint64_t>(tp.tv_sec) * 1000000U);

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }

    // waiting until EXM request termination
    while (gSignalStatus != SIGTERM)
    {
        sleep(1);
    }

    pthread_join(checkPointMonitorThread, nullptr);

    t_IpcServer.close();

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
