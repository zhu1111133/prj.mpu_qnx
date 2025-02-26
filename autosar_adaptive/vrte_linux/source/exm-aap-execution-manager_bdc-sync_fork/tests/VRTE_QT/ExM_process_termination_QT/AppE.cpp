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
/// @file     AppE.cpp
/// @brief     Simple application
/// @copyright Robert Bosch GmbH 2018
/// @author    Jyothi Kuntegowda
//=============================================================================

#include "log/Debug.hpp"
#include "test_support.hpp"
#include <stdlib.h>

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);

    TEST_PRINTF(" In Application %s", argv[0]);
 
    TEST_PASSED();

    //The abort() unblocks the SIGABRT signal, and then raises that signal for the calling process.
    //This results in the abnormal termination of the process

    abort();

    TEST_FAILED("Control Should not reach here");

    (void) argc;
    return EXIT_SUCCESS;
}

