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
/// @file      AppB.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#include "test_support.hpp"

#include <stdio.h>
#include <unistd.h>


#include "exm_config/src/Semaphore.hpp"

Semaphore ErrorSemaphore("/ExmErrorSem");

int main()
{
    TEST_START("AppB");

    TEST_PASSED();

    // sleep forever
    while(1)
    {
        ErrorSemaphore.wait();
        TEST_FAILED("exmd reported an error!");
    }

    return 0;
}
