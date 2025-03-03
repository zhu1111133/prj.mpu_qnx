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
/// @file      oneshot_application.cpp
/// @brief     Simple one shot application
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "FileSync.hpp"
#include "test_support.hpp"

int main(void)
{
    TEST_START("oneshot_application");

    if(FileSync::LockIfPossible("oneshot_application_lock"))
    {
        TEST_PASSED();
    }
    
    return 0;
}
