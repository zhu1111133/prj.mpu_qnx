#ifndef IMPL_TYPE_CALIBRATIONRESULT_H
#define IMPL_TYPE_CALIBRATIONRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_calibrationresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using CalibrationResult = enum class CalibrationResult:uint8_t {
                             kSuccess = 0U, 
                             /**********************************************
                              * fine
                              */
                             kUnKnown = 1U, 
                             /**********************************************
                              * unknown error.
                              */
                             kNotImpl = 2U, 
                             /**********************************************
                              * this function is not implement.
                              */
                             kNotExist = 3U
                           };

#endif

