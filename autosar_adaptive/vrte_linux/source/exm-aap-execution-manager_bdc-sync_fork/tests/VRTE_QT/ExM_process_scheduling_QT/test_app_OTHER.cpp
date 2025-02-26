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
/// @file      test_app_OTHER.cpp
/// @brief     Application to check exmd scheduling parameters
/// @copyright Robert Bosch GmbH 2019
/// @author    Daniel Unger
//=============================================================================

#include "ara/exec/execution_client.h"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

#include "exm_config/src/testhelper.hpp"
#include "test_support.hpp"



int main( int argc, char* argv[] )
{
    TEST_START(argv[0]);
    TEST_PRINTF("%s started\n", argv[0]);

    TEST_REPORT_STATE_OK(kRunning);

    if (0 != checkScheduling(TEST_APP_OTHER_POLICY, TEST_APP_OTHER_PRIORITY))
    {
        TEST_FAILED("Scheduling parameters incorrect");
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if(FileSync::LockIfPossible("test_app_OTHER_lock"))
    {
        TEST_PASSED();
    }

    (void) argc;
    return 0;
}

