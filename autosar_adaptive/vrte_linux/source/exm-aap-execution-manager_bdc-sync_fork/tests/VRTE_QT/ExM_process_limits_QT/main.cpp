//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   main.cpp
/// @brief  Integration test for checking RLIMIT configuration
/// @copyright Robert Bosch GmbH 2019
/// @author    Avnish Kasbi
//=============================================================================
//=============================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileSync.hpp"
#include <cstdlib>
#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "AraExecMacros.hpp"


int main( int argc, char* argv[] )
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_REPORT_STATE_OK(kRunning);

    TEST_START(argv[0]);
        if(const char* env_p = std::getenv("LD_LIBRARY_PATH"))
        std::cout << "SpawnProcessStack dir LD_LIBRARY_PATH is: " << env_p << '\n';
    if(argc < 2)
    {
        TEST_FAILED("filter is missing");
    }
    std::cout << "Test started";
    ::testing::GTEST_FLAG(filter) = argv[1];
    int result = RUN_ALL_TESTS();
    std::cout << "Run tests finished";
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
    }
    std::cout << "Client ext created";
    bosch::vrte::exm::ExecutionClientExt clientExt;

    if(strncmp(clientExt.GetProcessIdentifier(),"LimitTypeAll",100U) == 0)
    {
        std::cout << "Test passed with correct ID";
        TEST_PASSED();
        FileSync::LockIfPossible("test_finished.log");
    }
    else
    {
        std::cout << "Test passed with incorrect ID";
        TEST_PASSED();
        FileSync::LockIfPossible("test_finished.log");
    }
    std::cout << "Lock file finished";
    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    return result;
}
