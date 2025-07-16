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
/// @file      CompletionApp.cpp
/// @brief     Simple application
/// @copyright Robert Bosch GmbH 2018
/// @author    Jyothi Kuntegowda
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

    //Waiting for appA,B,C,D,E to get finished
    sleep(5);

    if(access("appA_id_unexpected_termination.txt", F_OK) != 0)
    {
          TEST_FAILED("appA_id_unexpected_termination file not exists");
    }

    if(access("appB_id_unexpected_termination.txt", F_OK) != 0)
    {
          TEST_FAILED("appB_id_unexpected_termination file not exists");
    }

    if(access("appE_id_unexpected_termination.txt", F_OK) != 0)
    {
          TEST_FAILED("appE_id_unexpected_termination file not exists");
    }

    if(access("unexpected_termination.txt", F_OK) == 0)
    {
        TEST_FAILED("unexpected_termination file exists");
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    TEST_PASSED();
    FileSync::LockIfPossible("test_finished.log");

    (void) argc;
    return 0;
}
