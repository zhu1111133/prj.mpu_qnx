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

#include <cstdint>

// Includes from the project
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "bosch/vrte/exm/Thread.hpp"

// Test relevant includes
#include "ExpectationsWrapper.hpp"
#include "FileSync.hpp"
#include "test_support.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"
#include "TestMacros.hpp"
#include <csignal>

volatile std::sig_atomic_t gSignalStatus = SIGTERM + 1;

void signal_handler(int signal) { gSignalStatus = signal; }

int main(int argc, char* argv[])
{
    TEST_START("CruiseControlExecWoCodeGen");
    printf(
        "############################### START OF CruiseControlExec "
        "###############################\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }

    if (FileSync::LockIfPossible("CruiseControlExec.lock"))
    {
        TEST_PASSED();
    }

    return result;
}

TEST(CityManager, UidGidSgids)
{
    gid_t list[1024];
    int ret = getgroups(1024, list);

    std::vector<gid_t> vGid;
    for (int i = 0u; i < ret; i++)
    {
        vGid.push_back(list[i]);
    }

    sort(vGid.begin(), vGid.end());

    ASSERT_EQ(ret, 2);
    ASSERT_THAT(vGid, ::testing::ElementsAre(13, 21));

    uid_t uid = getuid();
    ASSERT_EQ(uid, 0);

    gid_t gid = getgid();
    ASSERT_EQ(gid, 0);
}

TEST(HighWayManager, UidGidSgids)
{
    gid_t list[1024];
    int ret = getgroups(1024, list);

    std::vector<gid_t> vGid;
    for (int i = 0u; i < ret; i++)
    {
        vGid.push_back(list[i]);
    }

    sort(vGid.begin(), vGid.end());

    ASSERT_EQ(ret, 3);
    ASSERT_THAT(vGid, ::testing::ElementsAre(105, 347, 555));

    uid_t uid = getuid();
    ASSERT_EQ(uid, 0);

    gid_t gid = getgid();
    ASSERT_EQ(gid, 0);
}

TEST(CityManager, RunTest)
{
    bosch::vrte::exm::ExecutionClientExt clientExt;

    ASSERT_STREQ(clientExt.GetProcessIdentifier(), "CityManager");

    // Reporting Running State --> complete startup state
    EXPECT_REPORT_STATE_OK(kRunning);

    {
        std::string name0;
        std::string name1;

        bosch::vrte::exm::Thread thread0("TestAttr0", "MyThread", [&]{
            char buffer[512] = {0};
            (void)pthread_getname_np(pthread_self(), buffer, sizeof(buffer));
            name0 = buffer;
        });

        bosch::vrte::exm::Thread thread1("TestAttr1", "MyThread", [&]{
            char buffer[512] = {0};
            (void)pthread_getname_np(pthread_self(), buffer, sizeof(buffer));
            name1 = buffer;
        });

        ASSERT_OK(thread0.assertion());
        ASSERT_OK(thread1.assertion());


        ASSERT_OK(thread0.join());
        ASSERT_OK(thread1.join());

        ASSERT_EQ(name0, "threadName0/MyThread");
        ASSERT_EQ(name1, "threadName1/MyThread");
    }

    do
    {
        usleep(200000);
    } while (gSignalStatus != SIGTERM);

    // Reporting Running State --> complete startup state
    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif
}

TEST(HighWayManager, RunTest)
{
    bosch::vrte::exm::ExecutionClientExt clientExt;

    ASSERT_STREQ(clientExt.GetProcessIdentifier(), "HighWayManager");

    // Reporting Running State --> complete startup state
    EXPECT_REPORT_STATE_OK(kRunning);

    do
    {
        usleep(200000);
    } while (gSignalStatus != SIGTERM);

    // Reporting Running State --> complete startup state
    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif
}
