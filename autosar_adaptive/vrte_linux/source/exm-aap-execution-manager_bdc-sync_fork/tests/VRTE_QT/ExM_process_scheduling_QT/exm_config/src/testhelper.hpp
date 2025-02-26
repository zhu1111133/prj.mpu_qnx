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
/// @file      demo_helper.hpp
/// @brief     Helper file for demo relevant applications
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#ifndef TESTHELPER_HPP_INCLUDED
#define TESTHELPER_HPP_INCLUDED

#include "log/Debug.hpp"
#include <sched.h>
#include <errno.h>
#include <string.h>

#include "testconfig.hpp"

int checkScheduling (int process_sched_policy_EXPECTED, int process_sched_priority_EXPECTED)
{
    int process_sched_policy;
    sched_param process_sched_param;
   
    int retVal = sched_getparam(0, &process_sched_param);
    // Get the scheduling priority of exmd
    if (0 != retVal)
    {
        printf("\n ERROR in checkScheduling - Could not retrieve scheduling priority of the exmd, ERRNO = %s \n", strerror(errno));
        if (errno == EPERM)
        {
            printf("\nEPERM \n");
        }
        else if (errno == ESRCH)
        {
            printf("\nESRCH \n");
        }
        else if (errno == EINVAL)
        {
            printf("\nEINVAL \n");
        }
        else if (errno == EFAULT)
        {
            printf("\nEFAULT \n");
        }
        return -1;
    }
    
    // Get the scheduling policy of the exmd
    process_sched_policy = sched_getscheduler(0);
    if (-1 == process_sched_policy)
    {
        printf("\n ERROR in checkScheduling - Could not retrieve scheduling policy of the exmd \n");
        return -1;
    }
    
    // Check if the policy / priority of the exmd are as expected
    if ((process_sched_policy_EXPECTED != process_sched_policy) || (process_sched_priority_EXPECTED != process_sched_param.sched_priority))
    {
        printf("\n ERROR in checkScheduling -  parameters of not as expected: EM policy = %d / EM priority = %d \n", process_sched_policy, process_sched_param.sched_priority);
        return -1;
    }

    printf("Scheduling parameters of are as expected: policy = %d / priority = %d", process_sched_policy, process_sched_param.sched_priority);

    return 0;
}



#endif
