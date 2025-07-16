//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      dummy_app.cpp
/// @brief     Declaration/Definition of dummy_app
/// @author    Bastian Baetz
//=============================================================================

#include <libgen.h>
#include "test_support.hpp"
#include "log/Debug.hpp"
#include "FileSync.hpp"

int main(int largc, char* largv[])
{
    static_cast<void>(largc);
    TEST_START(basename(largv[0]));

    DEBUG_INFO("Dummy app successfully started.");

    if(FileSync::LockIfPossible("dummy-app_lock"))
    {
            TEST_PASSED();
    }
}

