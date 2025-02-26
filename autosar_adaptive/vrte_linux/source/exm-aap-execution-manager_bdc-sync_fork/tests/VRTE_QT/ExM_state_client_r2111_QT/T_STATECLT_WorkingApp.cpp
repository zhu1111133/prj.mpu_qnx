//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      T_STATECLT_WorkingApp.cpp
/// @brief     T_STATECLT_WorkingApp
/// @copyright Robert Bosch GmbH 2021
/// @author    Avnish kasbi
//=============================================================================
#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

#include <stdio.h>
#include <unistd.h>
#include <csignal>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

int main(void)
{
    TEST_START("T_STATECLT_WorkingApp");
    TEST_PRINTF("T_STATECLT_WorkingApp started\n");

        // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    TEST_PASSED();

    return 0;
}
