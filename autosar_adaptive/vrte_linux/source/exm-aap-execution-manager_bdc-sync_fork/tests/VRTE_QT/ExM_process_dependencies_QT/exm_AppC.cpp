//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      exm_AppC.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2019
/// @author    Yohan Pistor
//=============================================================================

#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "log/Debug.hpp"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"

#include <stdio.h>
#include <unistd.h>
#include <csignal>

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_START(argv[0]);

    ::testing::GTEST_FLAG(filter) = "*StartDependencies";

    int result = RUN_ALL_TESTS();
    if (result != 0) {
        TEST_FAILED("One or more test cases failed.");
    }

    while(gSignalStatus != SIGTERM)
    {
        // sleep 100ms
        usleep(100000);
    }

    ::testing::GTEST_FLAG(filter) = "*StopDependencies";

    result = RUN_ALL_TESTS();
    if (result != 0) {
        TEST_FAILED("One or more test cases failed.");
    }

    TEST_PASSED();

    return 0;
}

TEST(exm_AppC, StartDependencies)
{
    // Create started file
    char filename[50];
    bosch::vrte::exm::ExecutionClientExt clientExt;
    ASSERT_GT(sprintf(filename, "%s_Started",clientExt.GetProcessIdentifier()),0);
    ASSERT_TRUE(FileSync::LockIfPossible(filename));

    // Verify start dependency handling
    ASSERT_FALSE(FileSync::Exists("exm_AppB0_Started"));
    ASSERT_FALSE(FileSync::Exists("exm_AppB1_Started"));
    ASSERT_FALSE(FileSync::Exists("exm_AppB2_Started"));
    ASSERT_FALSE(FileSync::Exists("exm_AppB3_Started"));
    ASSERT_FALSE(FileSync::Exists("exm_AppB4_Started"));
    ASSERT_TRUE(FileSync::Exists("exm_AppD0_Stopped"));

    EXPECT_REPORT_STATE_OK(kRunning);
}

TEST(exm_AppC, StopDependencies)
{
    // Verify stop dependency handling
    ASSERT_TRUE(FileSync::Exists("exm_AppB0_Stopped"));
    ASSERT_TRUE(FileSync::Exists("exm_AppB1_Stopped"));
    ASSERT_TRUE(FileSync::Exists("exm_AppB2_Stopped"));
    ASSERT_TRUE(FileSync::Exists("exm_AppB3_Stopped"));
    ASSERT_TRUE(FileSync::Exists("exm_AppB4_Stopped"));

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif

    // Create stopped file
    char filename[50];
    bosch::vrte::exm::ExecutionClientExt clientExt;
    ASSERT_GT(sprintf(filename, "%s_Stopped",clientExt.GetProcessIdentifier()),0);
    ASSERT_TRUE(FileSync::LockIfPossible(filename));
}
