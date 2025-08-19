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

#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"

#ifdef __QNX__
#include <sys/neutrino.h>
#include <sys/trace.h>
#endif

#include <unistd.h>

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START("fg_limits");

    TEST_REPORT_STATE_OK(kRunning);

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
        return result;
    }
    #ifdef __QNX__
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 104, "Test finished");
    #endif
    if (FileSync::LockIfPossible("fg_limits_lock_1"))
    {
        TEST_PASSED();
    }

    FileSync::LockIfPossible("test_finished.log");

    while (1)
    {
        sleep(1);
    }
    // Reporting Terminating State, ignore result.
    // TODO: unreachable, add signal handler and abort loop if signal arrives.
     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif
    return 0;
}
