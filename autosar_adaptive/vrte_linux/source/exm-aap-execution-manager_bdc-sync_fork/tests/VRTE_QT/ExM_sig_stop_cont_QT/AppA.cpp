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
/// @file      AppA.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "test_support.hpp"
#include "AraExecMacros.hpp"

#include <signal.h>
#include <iostream>
#include <fstream>
#include <sys/types.h>
#include <unistd.h>

int main()
{
    TEST_START("SigStopAppA");

    std::ofstream pid_file;
    pid_file.open ("SigStopAppA_pid.txt");
    pid_file << getpid();
    pid_file.close();
    TEST_PRINTF("SigStopAppA: SigStopAppA has pid %d\n", getpid());

    TEST_REPORT_STATE_OK(kRunning);

    // send SIGSTOP to self
    if(raise(SIGSTOP) != 0)
    {
        TEST_FAILED("raise(SIGSTOP) failed");
        return -1;
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    TEST_PASSED();

    return 0;
}
