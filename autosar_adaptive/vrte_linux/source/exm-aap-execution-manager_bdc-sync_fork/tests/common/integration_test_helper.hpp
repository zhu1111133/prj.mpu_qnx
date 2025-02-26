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
/// @file      demo_helper.hpp
/// @brief     Helper file for demo relevant applications
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#ifndef DEMO_HELPER_HPP_INCLUDED
#define DEMO_HELPER_HPP_INCLUDED

#include "test_support.hpp"

// Defines for positive/negative returns from function calls:
// - ChangeStateTo(...)
// - GetState(...)
// - GetState_timeout(...)
#define POS_RESPONSE    0
#define NEG_RESPONSE    -1

void checkIfEqual(int32_t expected, int32_t actual)
{
    // Check if the expected value matches the actual value
    if (expected != actual)
    {
        // Test is failed
        TEST_FAILED("checkIfEqual() parameters are not equal");
    }
}

#endif