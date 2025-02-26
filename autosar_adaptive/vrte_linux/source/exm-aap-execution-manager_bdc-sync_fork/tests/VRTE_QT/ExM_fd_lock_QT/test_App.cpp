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
/// @file   test_App.cpp
/// @brief  Integration test for synchronised file descriptor access
/// @copyright Robert Bosch GmbH 2019
/// @author    Avnish Kasbi
//=============================================================================
//=============================================================================
#include <stdint.h>
#include "ara/exec/execution_client.h"
#include "gtest/gtest.h"
#include "FileOpen.hpp"
#include "FileSync.hpp"
#include "integration_test_helper.hpp"
#include "AraExecMacros.hpp"

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);

    ::testing::InitGoogleTest(&argc, &argv[1]);

    int result = RUN_ALL_TESTS();

    if (result != 0)
    {
      TEST_FAILED("One or more test cases failed.");
      FileSync::LockIfPossible("test_finished.log");
      return result;
    }

    usleep(100);

    //Comparing against last process to print TEST_PASSED
    if(strcmp(argv[1],"app_39") == 0)
    {
        TEST_PASSED();
        FileSync::LockIfPossible("test_finished.log");
    }

    return 0;
}

TEST(OneshotReportingApp, TestNofFd)
{
    EXPECT_REPORT_STATE_OK(kRunning);

    const int n_of_opened_fd = get_n_of_opened_files();

    // Here we expect 5 file descriptors to be opened:
    //    - 0, 1 and 2 for stdin, stderr, stdout 
    //    - one fdesc for the execution client state reporting (there are two of them, but since one of them is closed, only one remains)
    //    - 4 : App control FIFO call to ARALOG
    ASSERT_EQ(n_of_opened_fd, 4);

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif
}


