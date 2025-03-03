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
//
/// @file      main.cpp
/// @brief     Main entry point for Flat Buffer tests
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    David Bogdan
//====================================================================================
#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"

TestLogger logger;

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    exm::testing::Mock_ILogStaticDataAccessor ILogStaticDataAccessor;
    exm::testing::Mock_IFuncGroupUniqueIdTranslator IFuncGroupUniqueIdTranslator;
    exm::log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);

    TEST_START("flatbuffer_parser_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

#ifdef DO_COVERAGE
    __gcov_flush();
#endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
