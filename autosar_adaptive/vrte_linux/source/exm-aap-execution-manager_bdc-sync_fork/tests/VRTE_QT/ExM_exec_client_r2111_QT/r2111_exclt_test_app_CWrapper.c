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
/// @file      r1911_execution_client_test_app.cpp
/// @brief     Application to check execution client interface
/// @copyright Robert Bosch GmbH 2019
/// @author    
//====================================================l=========================


#include "ara/exec/execution_client.h"
#include "test_support.hpp"

int main(int argc, char* argv[])
{
    TEST_START("r2111_exclt_test_app_CWrapper");
    TEST_PRINTF("r2111_exclt_test_app_CWrapper started\n");

    //Reporting Running State
    int8_t rv = ara_exec_ReportExecutionStateRunning();
    if (rv == 1)
    {
        TEST_FAILED("Could not report state 'Running'");
    }

    // Test complete
    TEST_PASSED();

    (void)argc;
    (void)argv;
    return 0;
}
