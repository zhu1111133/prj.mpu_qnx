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
/// @file      T_process_E.cpp
/// @brief     process_E implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Masato Ieda
//====================================================================================

#include "ara/exec/execution_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <csignal>
#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <sys/stat.h>
#include <string>
#include <iostream>
#include <cstring>
#include <sys/time.h>
#include "T_common.hpp"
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

    FILE* fdLog = NULL;

    // File Create process_E_Log.txt
    if ((fdLog = fopen(process_E_Log, "w")) == NULL)
    {
        return EXIT_FAILURE;
    }

    // Permission Change process_E_Log.txt
    chmod(process_E_Log, 0777);

    // Get SGID of process_E
    gid_t list[384];
    int ret = getgroups(384, list);

    if (ret == 384)
    {
        for (int i = 0; i < 384; i++)
        {
            gid_t sgid = 3000 + i;
            if (list[i] == sgid)
            {
                fprintf(fdLog, "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=PASS --> SGID of process_E is %d \n", list[i]);
            }
            else
            {
                fprintf(fdLog, "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> SGID of process_E is %d \n", list[i]);
            }
        }
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_239968 : TEST_RESULT=FAILED --> The number of SGIDs in process_E is different \n");
    }

    fclose(fdLog);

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
