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
/// @file      AppF.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2018
/// @author    Avnish Kasbi
//=============================================================================

#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

#include <csignal>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);

    TEST_PRINTF(" In Application %s", argv[0]);

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    //Wait until we received SIGTERM.
    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if(FileSync::LockIfPossible("appF_termination.txt"))
    {
        TEST_PASSED();
    }

    return 0;
}
