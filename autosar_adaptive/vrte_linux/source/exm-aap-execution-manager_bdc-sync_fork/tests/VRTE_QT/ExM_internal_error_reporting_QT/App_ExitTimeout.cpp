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
/// @file      App_ExitTimeout.cpp
/// @brief     App_ExitTimeout
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "AraExecMacros.hpp"
#include "utils/AppInstId.hpp"
#include "FileSync.hpp"
#include <csignal>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("App_ExitTimeout");
    TEST_PRINTF("In Application %s \n", argv[0]);

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    TEST_PASSED();

    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    if(gSignalStatus == SIGTERM)
    {
        TEST_PRINTF("Received SIGTERM report terminating");
    }

    while(1) sleep(1);

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}
