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
/// @file      em_scheduling_test_app.cpp
/// @brief     Application to check exmd scheduling parameters
/// @copyright Robert Bosch GmbH 2019
/// @author    Daniel Unger
//=============================================================================

#include "FileSync.hpp"
#include "test_support.hpp"
#include "log/Debug.hpp"

#include "exm_config/src/testconfig.hpp"

#include <sched.h>


int main( int argc, char* argv[] )
{
    TEST_START("em_scheduling_test_app");
    TEST_PRINTF("em_scheduling_test_app started\n");
    
    int parent_policy;
    sched_param parent_sched_param;

    // Get the PID of the parent process / exmd
    pid_t ppid = getppid();

    // Get the scheduling priority of exmd
    if (0 != sched_getparam(ppid, &parent_sched_param))
    {
        TEST_FAILED("Could not retrieve scheduling priority of the exmd");
    }

    // Get the scheduling policy of the exmd
    parent_policy = sched_getscheduler(ppid);
    if (-1 == parent_policy)
    {
        TEST_FAILED("Could not retrieve scheduling priority of the exmd");
    }

    // Check if the policy / priority of the exmd are as expected
    if ((EM_POLICY != parent_policy) || (EM_PRIORITY != parent_sched_param.sched_priority))
    {
        DEBUG_ERROR_F("Scheduling parameters not as expected: EM policy = %d / EM priority = %d", parent_policy, parent_sched_param.sched_priority);
        TEST_FAILED("exmd scheduling policy and priority not expected");
    }

    DEBUG_INFO_F("Scheduling parameters are as expected: EM policy = %d / EM priority = %d", parent_policy, parent_sched_param.sched_priority);

    // Test complete
    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");
    
    (void) argc;
    (void) argv;
    return 0;
}

