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
/// @file      AppA.cpp
/// @brief     Simple application
/// @copyright Robert Bosch GmbH 2018
/// @author    Jyothi Kuntegowda
//=============================================================================

#include "test_support.hpp"

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);

    TEST_PRINTF(" In Application %s", argv[0]);

    int *dummy_ptr = nullptr ;
 
    TEST_PASSED();

    TEST_PRINTF("Value of dummy_ptr = %d", *dummy_ptr);

    TEST_FAILED("Control should not reach here");

    (void) argc;
    return 0;
}
