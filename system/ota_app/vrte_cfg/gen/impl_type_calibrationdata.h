#ifndef IMPL_TYPE_CALIBRATIONDATA_H
#define IMPL_TYPE_CALIBRATIONDATA_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_calibrationdata.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_psiskeytype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 16, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using CalibrationData = struct CalibrationData {
                           string module_name;
                           string key_name;
                           PsisKeyType key_type;
                           ara::core::Vector<uint8_t> key_value_uint8;
                           ara::core::Vector<int8_t> key_value_int8;
                           ara::core::Vector<uint16_t> key_value_uint16;
                           ara::core::Vector<int16_t> key_value_int16;
                           ara::core::Vector<uint32_t> key_value_uint32;
                           ara::core::Vector<int32_t> key_value_int32;
                           ara::core::Vector<uint64_t> key_value_uint64;
                           ara::core::Vector<int64_t> key_value_int64;
                           ara::core::Vector<float> key_value_float;
                           ara::core::Vector<double> key_value_double;
                           string key_value_string;
                         };

#endif

