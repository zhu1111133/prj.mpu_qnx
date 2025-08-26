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
/// @file      T_process_C.cpp
/// @brief     process_C implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Atsuki Sakai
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

    // File Create Result Definition
    int result_A;
    int result_B;

    // File Access Result Definition
    FILE* fd = NULL;
    FILE* fdLog = NULL;

    // File Create process_C_temp.txt & process_C_Log.txt
    if ((fd = fopen(process_C_Tmp, "w")) == NULL)
    {
        return EXIT_FAILURE;
    }
    fclose(fd);

    if ((fdLog = fopen(process_C_Log, "w")) == NULL)
    {
        return EXIT_FAILURE;
    }

    // Permission Change process_C_temp.txt & process_C_Log.txt
    chmod(process_C_Tmp, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);
    chmod(process_C_Log, 0777);

    // Rename process_C_temp.txt
    rename(process_C_Tmp, process_C);

    // report to EXM (this is a valid report)
    ara::exec::ExecutionClient client;
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!result.HasValue())
    {
        fprintf(fdLog, "TEST_RESULT=FAILED --> client.ReportExecutionState() failed\n");
    }

    // Get SGID of process_C
    gid_t list[10];
    int ret = getgroups(10, list);

    if (ret == 2)
    {
        if (list[0] == 0)
        {
            fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS --> SGID of process_C is %d \n", list[0]);
        }
        else
        {
            fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> SGID of process_C is %d \n", list[0]);
        }

        if (list[1] == 1000)
        {
            fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS --> SGID of process_C is %d \n", list[1]);
        }
        else
        {
            fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> SGID of process_C is %d \n", list[1]);
        }
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> The number of SGIDs in process_C is different \n");
    }

    // wait time configuration
    struct timespec ts = {0, Wait_Time};

    // Wait until the file is created in another process
    do
    {
        nanosleep(&ts, nullptr);
        result_A = access(process_A, F_OK);
        result_B = access(process_B, F_OK);
    } while ((result_A != 0) || (result_B != 0));

    // Open a file created by process_[A-C] with fopen and check file access.
    fd = fopen(process_C, "r");
    if (fd == NULL)
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> process_C is process_C read access NG\n");
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS   --> process_C is process_C read access OK\n");
        fclose(fd);
    }

    fd = fopen(process_C, "w");
    if (fd == NULL)
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> process_C is process_C write access NG\n");
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS   --> process_C is process_C write access OK\n");
        fclose(fd);
    }

    fd = fopen(process_A, "r");
    if (fd == NULL)
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> process_C is process_A read access NG\n");
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS   --> process_C is process_A read access OK\n");
        fclose(fd);
    }

    fd = fopen(process_A, "w");
    if (fd == NULL)
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> process_C is process_A write access NG\n");
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS   --> process_C is process_A write access OK\n");
        fclose(fd);
    }

    fd = fopen(process_B, "r");
    if (fd == NULL)
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS   --> process_C is process_B read access NG\n");
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> process_C is process_B read access OK\n");
        fclose(fd);
    }

    fd = fopen(process_B, "w");
    if (fd == NULL)
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=PASS   --> process_C is process_B write access NG\n");
    }
    else
    {
        fprintf(fdLog, "testing requirement SWS_EM_EXT_184469 : TEST_RESULT=FAILED --> process_C is process_B write access OK\n");
        fclose(fd);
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
