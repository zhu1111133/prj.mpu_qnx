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
#include "FileSync.hpp"
#include "test_support.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <pthread.h>
#include "AraExecMacros.hpp"

int my_argc;
char** my_argv;

TEST(OneShotExec, Sgids)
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

    ASSERT_THAT(vGid, ::testing::ElementsAre(0));
}

TEST(OneShotExec, ExecClientExtCheck)
{
    bosch::vrte::exm::ExecutionClientExt client;

    ASSERT_STREQ(client.GetProcessIdentifier(), "OneShotProc");
   // ASSERT_STREQ(client.GetlogTraceProcessId(), "");
   // ASSERT_STREQ(client.GetlogTraceDefaultLogLevel(), "");
}

TEST(OneShotExec, ReportRunning)
{
    EXPECT_REPORT_STATE_OK(kRunning);
}

TEST(OneShotExec, TestArguments)
{
    ASSERT_EQ(my_argc, 6);
    ASSERT_STREQ(my_argv[0], "OneShotExecWoCodeGen");
    ASSERT_STREQ(my_argv[1], "arg1");
    ASSERT_STREQ(my_argv[2], "arg2");
    ASSERT_STREQ(my_argv[3], "arg3");
    ASSERT_STREQ(my_argv[4], "arg4");
    ASSERT_STREQ(my_argv[5], "arg5");
}

TEST(OneShotExec, TestEnvVariables)
{
    char* var;

    var = getenv("VAR1");
    ASSERT_STREQ(var, "a");

    var = getenv("VAR2");
    ASSERT_STREQ(var, "b");
}

TEST(OneShotExec, TestScheduling)
{
    struct sched_param param;
    int policy = -1;
    const int ret = pthread_getschedparam(pthread_self(), &policy, &param);
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(policy, SCHED_FIFO);
    ASSERT_EQ(param.sched_priority, 20);
}

#if (EXM_AR_VERSION_R1911)
TEST(OneShotExec, ReportTerminating)
{
    EXPECT_REPORT_STATE_OK(kTerminating);
}
#endif

int main(int argc, char* argv[])
{
    TEST_START("OneShotExecWoCodeGen");
    printf(
        "############################### START OF OneShotExec ###############################\n");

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
