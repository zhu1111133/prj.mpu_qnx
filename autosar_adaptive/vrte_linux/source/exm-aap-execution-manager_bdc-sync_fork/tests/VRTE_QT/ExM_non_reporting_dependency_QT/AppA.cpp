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
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#include "test_support.hpp"

#include <stdio.h>
#include <unistd.h>

int main()
{
    TEST_START("AppA");

    TEST_PASSED();

    // sleep forever
    while(1)
    {
        // sleep 200ms
        usleep(200000);
    }

    return 0;
}
