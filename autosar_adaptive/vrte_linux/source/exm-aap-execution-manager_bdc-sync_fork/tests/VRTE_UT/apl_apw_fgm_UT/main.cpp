//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     main entry point for APL, APW, FGM component tests
 *  \copyright Robert Bosch GmbH  2017
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */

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

#ifdef COVERAGE
    __gcov_flush();
#endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
