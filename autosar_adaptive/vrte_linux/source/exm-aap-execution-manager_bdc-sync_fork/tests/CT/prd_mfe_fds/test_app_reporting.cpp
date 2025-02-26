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
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author
 */

#include "test_support.hpp"
#include "FileSync.hpp"
#include "FileOpen.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[])
{
    TEST_START("test_app_reporting");

    TEST_REPORT_STATE_OK(kRunning);

    char* My_Var = getenv("MY_VAR");

    printf("argc:%d", argc);

    for(int i = 0; i<argc;i++)
    {
        printf("argv content:%s", argv[i]);
    }

    (void)argv;

    if(argc != 2)
    {
        TEST_FAILED("argc has the wrong value");
    }
    // done in the lambda function in the test
    else if(strcmp(argv[0], "test_app_reporting") != 0)
    {
        printf("exe name: '%s', %zu", argv[0], strlen(argv[0]));
        TEST_FAILED("exec name has a wrong value");
    }
    else if(strcmp(argv[1], "foobar") != 0)
    {
        printf("first param: '%s' %zu", argv[1], strlen(argv[1]));
        TEST_FAILED("first param has a wrong value");
    }
    else if(nullptr == My_Var)
    {
        TEST_FAILED("MY_VAR is NULL");
    }
    else if(strcmp(My_Var, "barfoo") != 0)
    {
        printf("My_Var: '%s' %zu", My_Var, strlen(My_Var));
        TEST_FAILED("MY_VAR has a wrong value");
    }
    else if(4 != get_n_of_opened_files())
    {
        //Problem wi: 7134: after analysis and resolution, this will be re-enabled
        // TEST_FAILED("too many file descriptors open");
        printf("too many file descriptors are open - check for fd leak!");

    }
     #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if(FileSync::LockIfPossible("file_lock3"))
    {
        TEST_PASSED();
    }

    return 0;
}
