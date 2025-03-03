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

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START("func_group_tests");

    TEST_REPORT_STATE_OK(kRunning);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
      TEST_FAILED("One or more test cases failed.");
      return result;
    }

    if(FileSync::LockIfPossible("func_group_tests_lock_1"))
    {
        TEST_PASSED();
    }

    FileSync::LockIfPossible("test_finished.log");

    while (1)
    {
        sleep(1);
    }

    // Reporting Terminating State, ignore result.
    //TODO: unreachable, add signal handler and abort loop if signal arrives.
    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}

