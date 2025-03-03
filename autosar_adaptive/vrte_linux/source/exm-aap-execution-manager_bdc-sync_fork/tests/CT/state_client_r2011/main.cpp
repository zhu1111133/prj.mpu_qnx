//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      T_StateClient.cpp
/// @brief     sample state_client app
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "test_support.hpp"
#include "FileSync.hpp"
#include "gtest/gtest.h"
#include "log/Debug.hpp"
#include "AraExecMacros.hpp"

#include "ara/exec/state_client.h"
#include "ara/exec/execution_client.h"

int main(int argc, char* argv[])
{
    TEST_START("gtest_state_client_r2011");

    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
      TEST_FAILED("One or more test cases failed.");
    }

    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    return result;
}
