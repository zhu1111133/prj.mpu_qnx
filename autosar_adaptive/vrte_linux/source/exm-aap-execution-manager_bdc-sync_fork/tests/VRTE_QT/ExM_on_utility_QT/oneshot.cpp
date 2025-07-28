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
 *  \brief     main entry point for FGM component tests
 *  \copyright Robert Bosch GmbH  2017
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

#include <unistd.h>
#include <stdio.h>
#include <limits.h>

TEST(AppStartedWithOn, ReportRunning)
{
    EXPECT_REPORT_STATE_OK(kRunning);
}

#if (EXM_AR_VERSION_R1911)
TEST(AppStartedWithOn, ReportTerminating)
{
    EXPECT_REPORT_STATE_OK(kTerminating);
}
#endif

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START("no_sm_oneshot_on_utility");

    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) != NULL)
    {
        printf("Current working dir: %s\n", cwd);
    }
    else
    {
        perror("getcwd() error");
        return 1;
    }

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
        return result;
    }

    TEST_PASSED();

    FileSync::LockIfPossible("/_test_bin_qnx_x86_64/VRTE_QT/ExM_on_utility_QT/test_finished.log");

    return 0;
}
