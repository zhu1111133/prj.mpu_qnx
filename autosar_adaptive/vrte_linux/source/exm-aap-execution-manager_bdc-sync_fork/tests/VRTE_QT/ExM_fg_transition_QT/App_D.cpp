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
/// @file      App_D.cpp
/// @brief     Simple application
/// @copyright Robert Bosch GmbH 2021
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileSync.hpp"
#include "test_helper.hpp"

#include <stdio.h>
#include <unistd.h>
#include <csignal>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

int main( int argc, char* argv[] )
{
    TEST_START(argv[0]);
    DEBUG_INFO("App_D started\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    if(false == RemoveFile("App_D_terminated.txt"))
    {
        TEST_FAILED("file deletion failed during App_D running");
    }
    if(false == CreateFile("App_D_started.txt"))
    {
        TEST_FAILED("file creation failed during App_D running");
    }

    if(FileSync::LockIfPossible("App_D_Lock"))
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

    if(false == RemoveFile("App_D_started.txt"))
    {
        TEST_FAILED("file deletion failed during App_D termination");
    }
    if(false == CreateFile("App_D_terminated.txt"))
    {
        TEST_FAILED("file creation failed during App_D termination");
    }

    return 0;
}

