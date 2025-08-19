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
/// @file      demo_state_manager.cpp
/// @brief     Execution Manager Integration Test
/// @copyright Robert Bosch GmbH 2018
/// @author    Arnaud Riess
//=============================================================================

// Includes from the project
#include "bosch/vrte/exm/ExecutionClientExt.hpp"

// Test relevant includes
#include "exm_config/src/EmSched.hpp"
#include "FileSync.hpp"
#include "test_support.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <pthread.h>
#include "AraExecMacros.hpp"

int my_argc;
char** my_argv;

TEST(OneShotNonReportingExec, Sgids)
{
    gid_t list[1024];
    int ret = getgroups(1024, list);
    ASSERT_EQ(ret, 1);

    std::vector<gid_t> vGid;
    for (int i = 0u; i < ret; i++)
    {
        vGid.push_back(list[i]);
    }

    sort(vGid.begin(), vGid.end());

    ASSERT_THAT(vGid, ::testing::ElementsAre(1));
}

TEST(OneShotNonReportingExec, ExecClientExtCheck)
{
    bosch::vrte::exm::ExecutionClientExt client;

    ASSERT_STREQ(client.GetProcessIdentifier(), "OneShotNonReportingProc");
   // ASSERT_STREQ(client.GetlogTraceProcessId(), "");
   // ASSERT_STREQ(client.GetlogTraceDefaultLogLevel(), "");
}

TEST(OneShotNonReportingExec, ReportRunning)
{
    // Reporting Running State --> complete startup state
    EXPECT_REPORT_STATE_NOK(kRunning);
}

TEST(OneShotNonReportingExec, UidGid)
{
    uid_t uid = getuid();
    ASSERT_EQ(uid, 1000);

    gid_t gid = getgid();
    ASSERT_EQ(gid, 1001);
}

TEST(OneShotExec, TestScheduling)
{
    struct sched_param param;
    int policy = -1;
    const int ret = pthread_getschedparam(pthread_self(), &policy, &param);
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(policy, EM_POLICY);
    ASSERT_EQ(param.sched_priority, EM_PRIOITY);
}

#if (EXM_AR_VERSION_R1911)
TEST(OneShotNonReportingExec, ReportTerminating)
{
    // Reporting Running State --> complete startup state
    EXPECT_REPORT_STATE_NOK(kTerminating);
}
#endif

int main(int argc, char* argv[])
{
    TEST_START("OneShotNonReportingExecWoCodeGen");
    printf(
        "############################### START OF OneShotNonReportingExec "
        "###############################\n");

    ::testing::InitGoogleTest(&argc, argv);
    my_argc = argc;
    my_argv = argv;
    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }

    TEST_PASSED();

    return result;
}
