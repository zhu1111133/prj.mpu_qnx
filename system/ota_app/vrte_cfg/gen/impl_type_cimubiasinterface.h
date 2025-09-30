#ifndef IMPL_TYPE_CIMUBIASINTERFACE_H
#define IMPL_TYPE_CIMUBIASINTERFACE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_cimubiasinterface.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using CImuBiasInterface = struct CImuBiasInterface {
                             uint64_t hw_sensor_ts;
                             uint64_t sw_module_finish_ts;
                             double m_angle_rate_bias_x;
                             double m_angle_rate_bias_y;
                             double m_angle_rate_bias_z;
                             uint32_t number;
                             uint32_t ara_sequence_number;
                             float m_acc_bias_x;
                             float m_acc_bias_y;
                             float m_acc_bias_z;
                             ara::core::Array<uint8_t, 4> pad;
                           };

#endif

