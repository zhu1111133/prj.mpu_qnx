//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      dummy_app.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "AraExecMacros.hpp"

#include <csignal>
#include <stdio.h>
#include <unistd.h>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
    gSignalStatus = signal;
}

extern char** environ;

int main(int argc, char* argv[])
{
    TEST_START("deamon_reporting");
    printf("dummy_app started\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    /* printing the arguments */
    printf("number of arguments: %d\n", argc);
    printf("list of arguments: ");
    for (int i = 0; i < argc; i++)
    {
        printf("%s, ", argv[i]);
    }
    printf("\n");

    /*printing the env variables */
    printf("list of env variables: ");
    do
    {
        printf("%s, ", *environ);
        environ++;
    } while (*environ != NULL);
    printf("\n");

    while (gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if (FileSync::LockIfPossible("state_client_ifs_lock_3"))
    {
        TEST_PASSED();
    }

    // We want to verify that a function group state transition is successful, even if one of the applications crashes during termination
    int* evil_ptr = nullptr;

    TEST_PRINTF("Value of evil_ptr = %d", *evil_ptr);

    TEST_FAILED("Control should not reach here");

    (void)argv;

    return 0;
}
