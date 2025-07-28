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
/// @file      subfolder_application.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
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
    TEST_START("subfolder_application");
    TEST_PRINTF("subfolder_application started\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // Check ProcessIdentifier
    bosch::vrte::exm::ExecutionClientExt exec_client_ext;

    const char* processIdentifier=exec_client_ext.GetProcessIdentifier();
    if ( strcmp(processIdentifier, argv[1]) != 0 )
    {
        TEST_FAILED("Process Identifier not as expected");
    }
    TEST_PRINTF("Process Identifier = %s\n", processIdentifier);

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

    /* Check if PID and PGID are equal */
    if (getpid() != getpgid(0))
    {
        TEST_FAILED("PID of process oes not match PGID");
    }
    else
    {
        TEST_PRINTF("Subfolder_App PID: %d\nSubfolder_App PGID: %d", getpid(), getpgid(0));
    }

    if(FileSync::LockIfPossible("subfolder_app_lock"))
    {
        TEST_PASSED();
    }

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

