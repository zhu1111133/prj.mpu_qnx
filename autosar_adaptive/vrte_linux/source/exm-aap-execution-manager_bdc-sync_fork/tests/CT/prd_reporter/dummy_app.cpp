//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      dummy_app.cpp
 *  \brief     main entry point for PRD component tests
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#include "FileSync.hpp"
#include "test_support.hpp"
#include "ara/exec/execution_client.h"
#include "utils/EnVariables.hpp"
#include "AraExecMacros.hpp"

#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>     // write
#include <stdio.h>      // sscanf
#include <stdlib.h>     // getenv

int main()
{
    TEST_START("dummy_app_prd_reporter");

    TEST_REPORT_STATE_OK(kRunning);
     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    // Now we get the write end of the pipe and we close it.
    // Expectation is that it is open again, after the Process restarts.
    {
        int fd = -1;
        const char *ExecutionClientEnv = getenv(exm::utils::EXE_CLIENT_ENV_VAR);
        if(nullptr != ExecutionClientEnv)
        {
            if(sscanf(ExecutionClientEnv,"%d",&fd) != 1)
            {
                TEST_FAILED("no fd found");
                return 1;
            }
            else if(fd == -1)
            {
                TEST_FAILED("found fd is invalid");
                return 1;
            }
            else if(close(fd) != 0)
            {
                TEST_FAILED("close failed");
                return 1;
            }

            TEST_PRINTF("successfully close write channel %d\n", fd);
        }
    }

    if(FileSync::LockIfPossible("file_lock"))
    {
        TEST_PASSED();
    }

    return 0;
}
