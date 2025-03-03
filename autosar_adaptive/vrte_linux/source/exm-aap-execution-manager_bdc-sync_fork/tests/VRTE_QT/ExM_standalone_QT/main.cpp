//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("ExM_standalone_QT");

    TEST_REPORT_STATE_OK(kRunning);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
      TEST_FAILED("One or more test cases failed.");
      return result;
    }

    if(FileSync::LockIfPossible("ExM_standalone_QT_lock"))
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
