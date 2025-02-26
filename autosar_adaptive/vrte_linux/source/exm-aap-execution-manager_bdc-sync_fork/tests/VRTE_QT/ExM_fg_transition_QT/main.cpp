//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     main entry point for the ExM_fg_transition_QT
 *  \copyright Robert Bosch GmbH  2021
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "ara/exec/execution_client.h"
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
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START("ExM_fg_transition_QT");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
      TEST_FAILED("One or more test cases failed.");
      return result;
    }
    else
    {
        TEST_PASSED();
    }

    FileSync::LockIfPossible("test_finished.log");


    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }
    // Reporting Terminating State, ignore result.
     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}

