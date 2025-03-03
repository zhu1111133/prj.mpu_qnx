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
/// @file      oneshot.cpp
/// @brief     Simple one shot application
/// @copyright Robert Bosch GmbH 2018
/// @author    Arnaud Riess
//=============================================================================

#include "test_support.hpp"
#include "FileSync.hpp"

int main(void)
{
    TEST_START("fg_test_app_not_reporting");
    
    if(FileSync::LockIfPossible("function_group_tests_lock_2"))
    {
        TEST_PASSED();
    }

    return 0;
}
