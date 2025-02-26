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
/// @file      some_app.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#include "ldr/LoaderConfig.hpp"
#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

int argc;
char** argv;

int main( int argc_, char* argv_[] )
{
    TEST_START("some_app");
    TEST_PRINTF("some_app started\n");

    argc = argc_;
    argv = argv_;

    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (0 != result) {
      TEST_FAILED("One or more test cases failed.");
      FileSync::LockIfPossible("test_finished.log");
      return result;
    }

    TEST_PASSED();
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}

TEST(some_app, ReportRunning)
{
    EXPECT_REPORT_STATE_OK(kRunning);
}

TEST(some_app, CheckArguments)
{
    ASSERT_EQ(argc, 7);     //check a number of parameters
    ASSERT_STREQ(argv[0], "some_app");  //argument 0 must coincide with the name of the executable
    ASSERT_EQ(strlen(argv[5]), 255); // the first non-option argument has 255 characters (In Adaptive Studio ProcessArgument having the maximum limitation of 255 character bytes).
    ASSERT_EQ(strlen(argv[6]), 255); // the second non-option argument has 255 characters (In Adaptive Studio ProcessArgument having the maximum limitation of 255 character bytes).
}

TEST(some_app, CheckOptions)
{
    int ret;
    bool foundOption_f = false;
    bool foundOption_g = false;
    bool foundOption_i = false;
    bool foundOption_m = false;

    while ( -1 != (ret = getopt(argc, argv, "f:m:g")) )
    {

        switch (ret)
        {
        case 'f':
            foundOption_f = true;
            ASSERT_STREQ(optarg, "3");   //check the option argument
            break;
        case 'g':
            foundOption_g = true;
            break;
        case 'm':
            foundOption_m = true;

            ASSERT_STREQ(optarg, "7");   //check the option argument
            break;
        case '?':
            ASSERT_EQ(optopt, 'i');  //check for the illegal options
            if ('i' == optopt)
            {
                foundOption_i = true;
            }
            break;
        default:
            ASSERT_TRUE(0); //getopt failed
        }
    }
    ASSERT_EQ(foundOption_f, true);
    ASSERT_EQ(foundOption_g, true);
    ASSERT_EQ(foundOption_i, true);
    ASSERT_EQ(foundOption_m, true);

    ASSERT_EQ(optind, 5);  //index of the first non-option argument
}

#if (EXM_AR_VERSION_R1911)
TEST(some_app, ReportTerminating)
{
    EXPECT_REPORT_STATE_OK(kTerminating);
}
#endif