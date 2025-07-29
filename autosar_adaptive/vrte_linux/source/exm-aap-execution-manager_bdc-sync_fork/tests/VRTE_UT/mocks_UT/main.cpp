//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2020
 *  \author    Avnish Kasbi
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "ara/core/promise.h"
#include "test_support.hpp"
#include "FileSync.hpp"

#include "gtest/gtest.h"

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("mocks_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

#ifdef COVERAGE
    __gcov_flush();
#endif

    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
