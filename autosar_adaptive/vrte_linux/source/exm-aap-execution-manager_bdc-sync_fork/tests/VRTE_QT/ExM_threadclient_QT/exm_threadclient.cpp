//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      main.cpp
/// @brief     main function for exm_threadclient QT
/// @author    Avnish Kasbi
//=============================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

int main(int largc, char* largv[])
{
    TEST_START(largv[0]);

    ::testing::InitGoogleTest(&largc, largv);

    TEST_REPORT_STATE_OK(kRunning);

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
        return result;
    }

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return 0;
}
