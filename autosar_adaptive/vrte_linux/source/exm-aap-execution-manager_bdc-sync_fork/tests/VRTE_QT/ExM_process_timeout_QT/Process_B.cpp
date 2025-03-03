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
 *  \brief    Main function for Process_B
 *  \copyright Robert Bosch GmbH  2017
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"


int main( int argc, char* argv[] )
{
    TEST_START("Process_B");
    TEST_PRINTF("Process_B started\n");

    if(FileSync::Exists("ProcessBEnterTimeout.txt"))
    {
        while(1)sleep(1);
    }

    TEST_REPORT_STATE_OK(kRunning);

    if(FileSync::LockIfPossible("Process_B_lock"))
    {
        TEST_PASSED();
    }

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}