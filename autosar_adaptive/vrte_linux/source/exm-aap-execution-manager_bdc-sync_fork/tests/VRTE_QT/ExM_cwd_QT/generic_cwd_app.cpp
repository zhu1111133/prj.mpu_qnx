//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      generic_cwd_app.cpp
/// @brief     Simple application to check the CWD
/// @copyright Robert Bosch GmbH 2019
/// @author    Daniel Unger
//=============================================================================

#include "test_support.hpp"
#include <unistd.h>
#include <stdio.h>
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

void checkCWD (const char* expectedCWD)
{
    char cwd[500];

    if (getcwd(cwd, sizeof(cwd)) == nullptr)
    {
        TEST_FAILED("Could not retrieve the current working directory");
    }
    else
    {
        // Check if the expected value matches the actual value
        if (0 != strncmp(cwd, expectedCWD, sizeof(cwd)))
        {
            printf("\nExpected working directory: %s\n", expectedCWD);
            printf("Actual working directory: %s\n", cwd);
            TEST_FAILED("Working directory is not as expected");
        }
    }
}

int main( int argc, char* argv[] )
{
    TEST_START(argv[0]);
    TEST_PRINTF("%s started\n", argv[0]);

    TEST_REPORT_STATE_OK(kRunning);

    const size_t app_name_size = strlen(argv[0]) + 1;
    const char* app_name = argv[0];

    // check which executable is launched
    if (0 == strncmp("root_app", app_name, app_name_size))
    {
        const char* expectedCWD = "/_test_bin_qnx_x86_64/VRTE_QT/ExM_cwd_QT";
        checkCWD(expectedCWD);
    }
    else if (0 == strncmp("root_app_absoluteCWDpath", app_name, app_name_size))
    {
        const char* expectedCWD = "/_test_bin_qnx_x86_64/VRTE_QT/ExM_cwd_QT";
        checkCWD(expectedCWD);
    }
    else if (0 == strncmp("subfolder_1_app", app_name, app_name_size))
    {
        const char* expectedCWD = "/_test_bin_qnx_x86_64/VRTE_QT/ExM_cwd_QT/subfolder_1";
        checkCWD(expectedCWD);
    }
    else if (0 == strncmp("subsubfolder_2_app", app_name, app_name_size))
    {
        const char* expectedCWD = "/_test_bin_qnx_x86_64/VRTE_QT/ExM_cwd_QT/subfolder_1/subsubfolder_2";
        checkCWD(expectedCWD);
    }
    else
    {
        printf("Executable name: %s", app_name);
        TEST_FAILED("executable name not expected");
    }
     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif
    TEST_PASSED();

    (void) argc;
    return 0;
}

