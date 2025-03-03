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
/// @file      App_ChangeToTerminatingError.cpp
/// @brief     App_ChangeToTerminatingError
/// @copyright Robert Bosch GmbH 2018
/// @author    Avnish kasbi
//=============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "test_support.hpp"
#include "AraExecMacros.hpp"

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("T_STATECLT_ErrorApp");
    TEST_PRINTF("In Application %s \n", argv[0]);

    TEST_PASSED();

    (void) argc;
    abort();
    return 0;
}