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
/// @file   AppB.cpp
/// @brief  Integration test for checking uid and gid of process
/// @copyright Robert Bosch GmbH 2019
/// @author    Arnaud Riess
//=============================================================================
//=============================================================================


#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileOpen.hpp"
#include "AraExecMacros.hpp"

int main(int argc, char** argv)
{
    TEST_START("FdAppB_Reporting");

    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
      TEST_FAILED("One or more test cases failed.");
      return result;
    }

    TEST_PASSED();

    return 0;
}

TEST(ReportingApp, ReportRunning)
{
    EXPECT_REPORT_STATE_OK(kRunning);
}

TEST(ReportingApp, TestNofFd)
{
    const int n_of_opened_fd = get_n_of_opened_files();

    // Here we expect 4 file descriptors to be opened:
    //    - 0, 1 and 2 for stdin, stderr, stdout
    //    - one fdesc for the execution client state reporting (there are two of them, but since one of them is closed, only one remains)
    //    - 5 : App control FIFO call to ARALOG
    ASSERT_EQ(n_of_opened_fd, 4);
}

#if (EXM_AR_VERSION_R1911)
TEST(ReportingApp, ReportTerminating)
{
    EXPECT_REPORT_STATE_OK(kTerminating);
}
#endif