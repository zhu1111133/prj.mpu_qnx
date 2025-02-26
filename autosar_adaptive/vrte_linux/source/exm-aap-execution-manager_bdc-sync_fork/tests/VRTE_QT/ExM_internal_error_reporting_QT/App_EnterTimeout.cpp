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
/// @file      App_EnterTimeout.cpp
/// @brief     App_EnterTimeout
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "test_support.hpp"
#include "exm_config/src/ExMConfig.hpp"

id_t App_EnterTimeout_id;

int main(int argc, char* argv[])
{

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("App_EnterTimeout");
    TEST_PRINTF("In Application %s \n", argv[0]);

    //Not reporting Terminating state. Expected Enter_Timeout error

    TEST_PASSED();

    (void) argc;
    return 0;
}