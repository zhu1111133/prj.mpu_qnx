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
/// @brief     Main file of the prd_linux_UT folder
/// @author    Iulian Roman
//====================================================================================

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include <unistd.h>
#include "TestLogger.hpp"

TestLogger logger;

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    exm::testing::Mock_ILogStaticDataAccessor ILogStaticDataAccessor;
    exm::testing::Mock_IFuncGroupUniqueIdTranslator IFuncGroupUniqueIdTranslator;
    exm::log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    char cwd[1024];
    getcwd(cwd, sizeof(cwd));

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("prd_linux_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();
#ifdef DO_COVERAGE
    __gcov_flush();
#endif

    chdir(cwd);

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
