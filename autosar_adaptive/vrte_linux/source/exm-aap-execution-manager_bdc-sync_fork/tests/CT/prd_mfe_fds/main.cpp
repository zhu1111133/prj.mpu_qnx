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
 */

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "TestLogger.hpp"

TestLogger logger;

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    exm::testing::Mock_ILogStaticDataAccessor ILogStaticDataAccessor;
    exm::testing::Mock_IFuncGroupUniqueIdTranslator IFuncGroupUniqueIdTranslator;
    exm::log::ILog::SetLogger(logger, ILogStaticDataAccessor, IFuncGroupUniqueIdTranslator);
    
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("gtest_prd_mfe_fds");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");
    TEST_PASSED();

#ifdef COVERAGE
    __gcov_flush();
#endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
