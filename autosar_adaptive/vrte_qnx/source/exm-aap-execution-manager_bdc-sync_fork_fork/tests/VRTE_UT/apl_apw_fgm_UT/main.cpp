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
/// @brief     Main file of the apl_apw_fgm_UT folder
/// @author    Denis Gurita
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"

extern "C" void __gcov_flush();

TestLogger logger;

int main(int argc, char* argv[])
{
    ::testing::NiceMock<exm::testing::Mock_ILogStaticDataAccessor> iLogStaticDataAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> iFuncGroupUniqueIdTranslator;
    exm::log::ILog::SetLogger(logger, iLogStaticDataAccessor, iFuncGroupUniqueIdTranslator);

    // Suppress the warnings about calls inside the logger and FG translator
    EXPECT_CALL(iLogStaticDataAccessor, GetProcessName(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    EXPECT_CALL(iFuncGroupUniqueIdTranslator, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    EXPECT_CALL(iFuncGroupUniqueIdTranslator, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("apl_apw_fgm_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

#ifdef DO_COVERAGE
    __gcov_flush();
#endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
