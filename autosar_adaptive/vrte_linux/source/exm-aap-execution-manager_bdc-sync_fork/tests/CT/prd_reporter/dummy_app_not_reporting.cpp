//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      dummy_app_not_reporting.cpp
 *  \brief     main entry point for PRD component tests
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#include "FileSync.hpp"
#include "test_support.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

int main()
{
    TEST_START("dummy_app_not_reporting");

    TEST_REPORT_STATE_NOK(kRunning);

    #if (EXM_AR_VERSION_R1911)
        TEST_REPORT_STATE_NOK(kTerminating);
    #endif

    if(FileSync::LockIfPossible("file_lock2"))
    {
        TEST_PASSED();
    }

    return 0;
}
