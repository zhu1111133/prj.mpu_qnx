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
 *  \brief     main entry point for APL component tests
 *  \copyright Robert Bosch GmbH  2018
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */

#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "AraExecMacros.hpp"

int main( int argc, char* argv[] )
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_REPORT_STATE_OK(kRunning);

    TEST_START(argv[0]);

    int res = RUN_ALL_TESTS();
    if (res != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }

    TEST_PASSED();

    #if(EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return res;
}