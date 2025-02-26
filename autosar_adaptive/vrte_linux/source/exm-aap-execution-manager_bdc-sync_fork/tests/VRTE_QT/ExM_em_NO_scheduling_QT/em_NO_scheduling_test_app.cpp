//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      em_NO_scheduling_test_app.cpp
/// @brief     Application to check exmd scheduling parameters
/// @copyright Robert Bosch GmbH 2019
/// @author    Daniel Unger
//=============================================================================

#include "FileSync.hpp"
#include "test_support.hpp"

#include <sched.h>
#include <stdlib.h>

int main( int argc, char* argv[] )
{
    TEST_START("em_NO_scheduling_test_app");
    TEST_PRINTF("em_NO_scheduling_test_app started\n");
    
    int parent_policy;
    sched_param parent_sched_param;

    int expected_scheduling_policy = -1;
    int expected_scheduling_priority = -1;

    // Retrieve Arguments and convert to integer values if possible
    if (argc < 3)
    {
        TEST_FAILED("Arguments not passed correctly to test application");
    }
    else
    {
        expected_scheduling_policy = atoi(argv[1]);
        expected_scheduling_priority = atoi(argv[2]);
    }

    // Get the PID of the parent process / exmd
    pid_t ppid = getppid();

    // Get the scheduling policy of the exmd
    parent_policy = sched_getscheduler(ppid);

    // Check that getting the parent scheduling policy was okay
    if (-1 == parent_policy)
    {
        TEST_FAILED("Could not retrieve scheduling priority of the exmd");
    }

    // Get the scheduling priority of exmd
    if (0 != sched_getparam(ppid, &parent_sched_param))
    {
        TEST_FAILED("Could not retrieve scheduling priority of the exmd");
    }

    // Check if the policy / priority of the exmd are as expected
    if ((expected_scheduling_policy != parent_policy) || (expected_scheduling_priority != parent_sched_param.sched_priority))
    {
        printf("\nScheduling parameters are NOT as expected: \n   EXPECTED: EM policy = %d / EM priority = %d \n   ACTUAL:   EM policy = %d / EM priority = %d \n ", expected_scheduling_policy, expected_scheduling_priority, parent_policy, parent_sched_param.sched_priority);
        TEST_FAILED("exmd scheduling policy and priority not as expected");
    }

    printf("Scheduling parameters are as expected: EM policy = %d / EM priority = %d \n", parent_policy, parent_sched_param.sched_priority);

    // Test complete
    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");
    
    return 0;
}

