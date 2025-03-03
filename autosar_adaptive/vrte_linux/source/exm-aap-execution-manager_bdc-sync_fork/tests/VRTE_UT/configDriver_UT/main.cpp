//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief     Main entry point for Flat Buffer tests
/// @copyright DENSO Corporation 2022
/// @author    David Bogdan
//=============================================================================
#include "FileSync.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"


extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("gtest_config_driver_unit");

     int result = RUN_ALL_TESTS();
     ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

#ifdef COVERAGE
    __gcov_flush();
#endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
