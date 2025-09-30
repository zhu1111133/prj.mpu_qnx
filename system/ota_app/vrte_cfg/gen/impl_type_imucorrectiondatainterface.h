#ifndef IMPL_TYPE_IMUCORRECTIONDATAINTERFACE_H
#define IMPL_TYPE_IMUCORRECTIONDATAINTERFACE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_imucorrectiondatainterface.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>
#include <cstdint>
#include "impl_type_cimubiasinterface.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ImuCorrectionDataInterface = struct ImuCorrectionDataInterface {
                                      CImuBiasInterface m_bias;
                                      uint64_t hw_sensor_ts;
                                      uint64_t sw_module_finish_ts;
                                      ara::core::Array<double, 3> m_angular_velocity;
                                      uint32_t number;
                                      uint32_t ara_sequence_number;
                                      ara::core::Array<float, 3> m_linear_acceleration;
                                      float m_temperature;
                                      uint32_t m_gps_sow;
                                      uint16_t m_gps_week;
                                      ara::core::Array<uint8_t, 2> pad;
                                    };

#endif

