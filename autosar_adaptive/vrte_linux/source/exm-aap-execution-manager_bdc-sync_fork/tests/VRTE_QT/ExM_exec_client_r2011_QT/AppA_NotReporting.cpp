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
/// @file   AppA.cpp
/// @brief  Integration test for checking uid and gid of process
/// @copyright Robert Bosch GmbH 2019
/// @author    Arnaud Riess
//=============================================================================
//=============================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileOpen.hpp"
#include "ara/exec/execution_client.h"
#include "FileSync.hpp"
#include <typeinfo>

int main(int argc, char** argv)
{
    TEST_START("AppA_NotReporting");
    
    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
      TEST_FAILED("One or more test cases failed.");
      return result;
    }
FileSync::LockIfPossible("test_finished.log");
    TEST_PASSED();

    return 0;
}

TEST(Not_Reporting_App, TestNoRet)
{
    const int n_of_opened_fd = get_n_of_opened_files();

    ara::exec::ExecutionClient client;   
                                     
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning); 
    ASSERT_FALSE(rv.HasValue());
    ASSERT_EQ(ara::exec::ExecErrc::kCommunicationError, rv.Error());

    // Here we expect 3 file descriptors to be opened:
    //    - 0, 1, 2 and 3 for stdin, stderr, stdout, App control FIFO call to ARALOG
    ASSERT_EQ(n_of_opened_fd, 3);
}
