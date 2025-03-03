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
/// @file      AppD.cpp
/// @brief     Simple application
/// @copyright Robert Bosch GmbH 2018
/// @author    Jyothi Kuntegowda
//=============================================================================

#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "AraExecMacros.hpp"

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);
    TEST_PRINTF("%s started\n", argv[0]);

    TEST_REPORT_STATE_OK(kRunning);

   //Not reporting Terminating state. Expected UNEXPECTED_TERMINATION error

    TEST_PASSED();

    (void) argc;
    return 0;
}
