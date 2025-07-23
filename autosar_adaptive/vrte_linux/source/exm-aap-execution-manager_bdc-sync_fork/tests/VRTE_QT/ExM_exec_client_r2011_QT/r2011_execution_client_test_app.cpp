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
/// @file      r2011_execution_client_test_app.cpp
/// @brief     Application to check execution client interface
/// @copyright Robert Bosch GmbH 2019
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "test_support.hpp"

int main(int argc, char* argv[])
{
    TEST_START("r2011_execution_client_test_app");
    TEST_PRINTF("r2011_execution_client_test_app started\n");

    ara::exec::ExecutionClient client;

    //Reporting Running State
    auto rv = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (false == rv.HasValue())
    {
        TEST_FAILED("Could not report 'Running'");
    }

    // Test complete
    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    (void)argc;
    (void)argv;
    return 0;
}
