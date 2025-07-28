//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      gtest_main.cpp
/// @brief     Declaration/Definition of gtest_main
/// @author    baetz
//=============================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("gtest_StateClient");

    int result = RUN_ALL_TESTS();
    if (result == 0)
    {
        TEST_PASSED();
    }
    else
    {
        TEST_FAILED("One or more test cases failed.");
    }
#ifdef COVERAGE
    __gcov_flush();
#endif

    return result;
}
