//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      completion_test_app.cpp
/// @brief     Test application to check if all dependent apps started and completed successfully.
/// @author    baetz
//=============================================================================

#include "FileSync.hpp"
#include "test_support.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

int main( int argc, char* argv[] )
{
    TEST_START(argv[0]);

    TEST_REPORT_STATE_OK(kRunning);
    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    (void) argc;
    return 0;
}
