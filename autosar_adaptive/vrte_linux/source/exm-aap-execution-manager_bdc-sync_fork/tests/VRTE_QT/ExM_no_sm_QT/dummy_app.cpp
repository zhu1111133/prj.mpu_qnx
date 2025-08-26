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

#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "FileSync.hpp"
#include "test_support.hpp"
#include "AraExecMacros.hpp"
#include <stdio.h>
#include <unistd.h>
#include <csignal>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

extern char** environ;

int main( int argc, char* argv[] )
{
    TEST_START("no_sm_dummy");
    TEST_PRINTF("no_sm_dummy started\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    /* printing the arguments */
    TEST_PRINTF("number of arguments: %d\n", argc);
    TEST_PRINTF("list of arguments: ");
    for(int i=0; i<argc; i++) {
        TEST_PRINTF("%s, ", argv[i]);
    }
    TEST_PRINTF("\n");

    /*printing the env variables */
    TEST_PRINTF("list of env variables: ");
    do {
        TEST_PRINTF("%s, ", *environ);
        environ++;
    } while(*environ != NULL);
    TEST_PRINTF("\n");

    TEST_PASSED();
    FileSync::LockIfPossible("test_finished.log");

    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}

