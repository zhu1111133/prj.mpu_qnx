#ifndef IMPL_TYPE_IMURAWDATAINTERFACE_H
#define IMPL_TYPE_IMURAWDATAINTERFACE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_imurawdatainterface.h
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
using ImuRawDataInterface = struct ImuRawDataInterface {
                               uint64_t hw_sensor_ts;
                               uint64_t sw_module_finish_ts;
                               ara::core::Array<float, 3> angular_velocity;
                               uint32_t number;
                               uint32_t ara_sequence_number;
                               ara::core::Array<float, 3> linear_acceleration;
                               float temperature;
                               uint32_t m_gps_sow;
                               uint16_t m_gps_week;
                               uint8_t imu_status;
                               uint8_t imu_anomal;
                             };

#endif

