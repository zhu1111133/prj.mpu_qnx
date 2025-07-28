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
/// @file      App_UnexpectedTermination.cpp
/// @brief     App_UnexpectedTermination
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "test_support.hpp"
#include "exm_config/src/ExMConfig.hpp"
#include "AraExecMacros.hpp"

id_t App_UnexpectedTermination_id;

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("App_UnexpectedTermination");
    TEST_PRINTF("In Application %s \n", argv[0]);
    
    TEST_REPORT_STATE_OK(kRunning);
    // not reporting terminating, expecting unexpected_termination error

    TEST_PASSED();

    (void) argc;
    exit(EXIT_FAILURE);
}