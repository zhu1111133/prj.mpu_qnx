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
/// @file      demo_helper.hpp
/// @brief     Helper file for demo relevant applications
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Daniel Unger
//====================================================================================

#ifndef DEMO_HELPER_HPP_INCLUDED
#define DEMO_HELPER_HPP_INCLUDED

#include "test_support.hpp"

// Defines for positive/negative returns from function calls:
// - ChangeStateTo(...)
// - GetState(...)
// - GetState_timeout(...)
#define POS_RESPONSE 0
#define NEG_RESPONSE -1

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