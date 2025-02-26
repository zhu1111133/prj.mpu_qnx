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
/// @file      App_Completion.cpp
/// @brief     App_Completion
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);

    TEST_PRINTF(" In Application %s", argv[0]);

    TEST_REPORT_STATE_OK(kRunning);


    if(access("App_ChangeToRunningError.txt", F_OK) != 0)
    {
          TEST_FAILED("App_ChangeToRunningError.txt does not exist");
    }

    if(access("App_ChangeToTerminatingError.txt", F_OK) != 0)
    {
          TEST_FAILED("App_ChangeToTerminatingError.txt does not exist");
    }

    if(access("App_EnterTimeout.txt", F_OK) != 0)
    {
          TEST_FAILED("App_EnterTimeout.txt does not exist");
    }

    if(access("App_ExitTimeout.txt", F_OK) != 0)
    {
          TEST_FAILED("App_ExitTimeout.txt does not exist");
    }
    if(access("App_UnexpectedTermination.txt", F_OK) != 0)
    {
          TEST_FAILED("App_UnexpectedTermination.txt does not exist");
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    TEST_PASSED();

    (void) argc;
    return 0;
}
