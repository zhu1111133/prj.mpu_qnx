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
/// @file      App_ChangeToRunningError.cpp
/// @brief     App_ChangeToRunningError
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "test_support.hpp"
#include "exm_config/src/ExMConfig.hpp"
#include "AraExecMacros.hpp"
#include "ara/exec/execution_client.h"

#include <csignal>

id_t App_ChangeToRunningError_id;

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}


int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("App_ChangeToRunningError");
    TEST_PRINTF("In Application %s \n", argv[0]);
    
    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    //Not reporting Terminating state. Expected ChangeToTerminating error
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

    TEST_REPORT_STATE_OK(kRunning);


    (void) argc;
    return 0;
}