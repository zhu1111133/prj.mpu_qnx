//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright DENSO Corporation 2021
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include <unistd.h>
#include "TestLogger.hpp"

TestLogger logger;

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    char cwd[1024];
    static_cast<void>(!getcwd(cwd, sizeof(cwd)));

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("psn_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();
    #ifdef COVERAGE
        __gcov_flush();
    #endif

    static_cast<void>(!chdir(cwd));

    if(FileSync::LockIfPossible("test_finished.log"))
    {
        printf("test_finished created\n");
    }
    else
    {
        printf("test_finished not created\n");
    }

    return 0;
}

