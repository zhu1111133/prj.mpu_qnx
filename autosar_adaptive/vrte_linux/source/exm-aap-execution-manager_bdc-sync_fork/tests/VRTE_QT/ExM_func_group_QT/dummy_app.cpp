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
#include "AraExecMacros.hpp"
#include "test_support.hpp"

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
    TEST_START("fg_test_app_reporting");
    DEBUG_INFO("dummy_app started\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    /* printing the arguments */
    DEBUG_INFO_F("number of arguments: %d\n", argc);
    DEBUG_INFO("list of arguments: ");
    for(int i=0; i<argc; i++) {
        (void)argv;
        DEBUG_INFO_F("%s, ", argv[i]);
    }
    DEBUG_INFO("\n");

    /*printing the env variables */
    DEBUG_INFO("list of env variables: ");
    do {
        DEBUG_INFO_F("%s, ", *environ);
        environ++;
    } while(*environ != NULL);
    DEBUG_INFO("\n");

    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if(FileSync::LockIfPossible("function_group_tests_lock_3"))
    {
        TEST_PASSED();
    }

    return 0;
}

