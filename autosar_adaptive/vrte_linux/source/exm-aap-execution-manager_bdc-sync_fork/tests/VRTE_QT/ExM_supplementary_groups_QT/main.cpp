//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   main.cpp
/// @brief  Integration test for checking supplementary groups
/// @copyright Robert Bosch GmbH 2019
/// @author    Jyothi Kuntegowda
//=============================================================================
//=============================================================================
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileSync.hpp"

bool last_test_finished = false;

int main(int argc, char *argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START(argv[0]);

    if(argc < 2)
    {
        TEST_FAILED("filter is missing");
    }

    ::testing::GTEST_FLAG(filter) = argv[1];
    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }

    if(true == last_test_finished)
    {
        TEST_PASSED();
        FileSync::LockIfPossible("test_finished.log");
    }

    return result;
}
