#ifndef IMPL_TYPE_CIMURBVCALIBRINTERFACE_H
#define IMPL_TYPE_CIMURBVCALIBRINTERFACE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_cimurbvcalibrinterface.h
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
// RULECHECKER_comment(1, 15, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using CImuRbvCalibrInterface = struct CImuRbvCalibrInterface {
                                  uint64_t hw_sensor_ts;
                                  uint64_t sw_module_finish_ts;
                                  uint32_t number;
                                  uint32_t ara_sequence_number;
                                  float m_x_rbv;
                                  float m_y_rbv;
                                  float m_z_rbv;
                                  float m_x_rbv_std;
                                  float m_y_rbv_std;
                                  float m_z_rbv_std;
                                  uint8_t m_source_status;
                                  uint8_t ins_alttitude_flag;
                                  ara::core::Array<uint8_t, 6> pad;
                                };

#endif

