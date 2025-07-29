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
/// @file      test_app_NONE.cpp
/// @brief     Application to check exmd scheduling parameters
/// @copyright Robert Bosch GmbH 2019
/// @author    Daniel Unger
//=============================================================================

#include "ara/exec/execution_client.h"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

#include "exm_config/src/testhelper.hpp"
#include "test_support.hpp"
#include <sched.h>


int main( int argc, char* argv[] )
{
    TEST_START(argv[0]);
    TEST_PRINTF("%s started\n", argv[0]);

    TEST_REPORT_STATE_OK(kRunning);

    int app_policy = -1;
    sched_param app_sched_param;

    app_policy = sched_getscheduler(0);

    if (-1 == app_policy)
    {
        TEST_FAILED("Could not retrieve scheduling priority of the exmd");
    }

    if (0 != sched_getparam(0, &app_sched_param))
    {
        TEST_FAILED("Could not retrieve scheduling priority of the exmd");
    }

    // Check if the policy / priority of are as expected
    if ((app_policy != EXM_POLICY) || (app_sched_param.sched_priority != EXM_PRIORITY))
    {
        printf("\nScheduling parameters are NOT as expected: \n EXPECTED: policy = %d / priority = %d \n ACTUAL:   policy = %d / priority = %d \n ",
        EXM_POLICY, EXM_PRIORITY,
        app_policy, app_sched_param.sched_priority);

        TEST_FAILED("exmd scheduling policy and priority not as expected");
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if(FileSync::LockIfPossible("test_app_NONE_lock"))
    {
        TEST_PASSED();
    }

    FileSync::LockIfPossible("test_finished.log");

    (void) argc;
    return 0;
}

