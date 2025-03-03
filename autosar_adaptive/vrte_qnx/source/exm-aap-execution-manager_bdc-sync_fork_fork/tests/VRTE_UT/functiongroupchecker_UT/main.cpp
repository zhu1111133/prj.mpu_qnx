//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      main.cpp
/// @brief     Main file of the funtiongroupchecker_UT folder
/// @author    Iulian Roman
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include <unistd.h>

TestLogger logger;

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    char cwd[1024];
    static_cast<void>(!getcwd(cwd, sizeof(cwd)));

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("functiongroupchecker_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();
#ifdef DO_COVERAGE
    __gcov_flush();
#endif

    static_cast<void>(!chdir(cwd));

    if (FileSync::LockIfPossible("test_finished.log"))
    {
        printf("test_finished created\n");
    }
    else
    {
        printf("test_finished not created\n");
    }

    return 0;
}
