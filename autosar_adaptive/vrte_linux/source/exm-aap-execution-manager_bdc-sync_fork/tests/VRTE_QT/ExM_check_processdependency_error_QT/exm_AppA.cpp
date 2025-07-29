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
/// @file      exm_AppA.cpp
/// @brief     exm_AppA application
/// @copyright Robert Bosch GmbH 2019
/// @author    Avnish Kasbi
//=============================================================================

#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"
#include "gtest/gtest.h"

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START(argv[0]);

    ::testing::GTEST_FLAG(filter) = "*StartDependencies";

    int result = RUN_ALL_TESTS();
    if (result != 0) {
        TEST_FAILED("One or more test cases failed.");
    }

    ::testing::GTEST_FLAG(filter) = "*StopDependencies";

    result = RUN_ALL_TESTS();
    if (result != 0) {
        TEST_FAILED("One or more test cases failed.");
    }

    TEST_PASSED();

    return 0;
}

TEST(exm_AppA, StartDependencies)
{
    // Create started file
    char filename[50];
    bosch::vrte::exm::ExecutionClientExt clientExt;
    ASSERT_GT(sprintf(filename, "%s_Started",clientExt.GetProcessIdentifier()),0);
    ASSERT_TRUE(FileSync::LockIfPossible(filename));

    // Verify start dependency handling
    do
    {
        usleep(100000);
    }while(!FileSync::LockIfPossible("exm_AppA_Lock"));

    ASSERT_EQ(remove("exm_AppA_Lock"),0);
    ASSERT_FALSE(FileSync::Exists("exm_AppBO_Started"));
    ASSERT_TRUE(FileSync::Exists("exm_AppA1_Started"));
    EXPECT_REPORT_STATE_OK(kRunning);
    ASSERT_EQ(remove(filename),0);
}

TEST(exm_AppA, StopDependencies)
{
    // Verify stop dependency handling
    do{
        usleep(100000);
    }while(!FileSync::LockIfPossible("exm_AppA_Lock"));
    ASSERT_EQ(remove("exm_AppA_Lock"),0);

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif

    // Create stopped file
    char filename[50];
    bosch::vrte::exm::ExecutionClientExt clientExt;
    ASSERT_GT(sprintf(filename, "%s_Stopped",clientExt.GetProcessIdentifier()),0);
    ASSERT_TRUE(FileSync::LockIfPossible(filename));
}
