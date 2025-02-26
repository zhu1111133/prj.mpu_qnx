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
/// @file      one_shot_not_reporting.cpp
/// @brief     Simple one shot application
/// @copyright Robert Bosch GmbH 2018
/// @author    Arnaud Riess
//=============================================================================

#include "test_support.hpp"
#include "FileSync.hpp"
#include "FileOpen.hpp"

int main(void)
{
    TEST_START("one_shot_not_reporting");

    //Increased count from 3 to 4 (1 for App control FIFO call to ARALOG)
    if(3 != get_n_of_opened_files())
    {
        TEST_FAILED("too many file descriptors open");
    }

    if(FileSync::LockIfPossible("fg_limits_lock_2"))
    {
        TEST_PASSED();
    }

    return 0;
}
