//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("ExM_library_check_QT");

    //Copy the contents of the test folder [all the dependent libraries] to /usr/lib as ldd seems to work fine when the libraries are in /usr/lib!
    system("cp /_test_bin_qnx_x86_64/VRTE_QT/ExM_library_check_QT/*.so /usr/lib");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

#ifdef COVERAGE
    __gcov_flush();
#endif

    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
