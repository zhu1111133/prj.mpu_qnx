//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      completion_test_app.cpp
/// @brief     Test application to check if all dependent apps started and completed successfully.
/// @author    baetz
//====================================================================================

#include "FileSync.hpp"
#include "test_support.hpp"
#include "ara/exec/execution_client.h"
#include "AraExecMacros.hpp"

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);

    TEST_REPORT_STATE_OK(kRunning);

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    (void)argc;
    return 0;
}
