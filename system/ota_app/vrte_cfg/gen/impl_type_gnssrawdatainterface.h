#ifndef IMPL_TYPE_GNSSRAWDATAINTERFACE_H
#define IMPL_TYPE_GNSSRAWDATAINTERFACE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_gnssrawdatainterface.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>
#include <ara/core/vector.h>
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 40, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using GNSSRawDataInterface = struct GNSSRawDataInterface {
                                uint64_t hw_sensor_ts;
                                uint64_t sw_module_finish_ts;
                                double m_longitude;
                                double m_latitude;
                                uint32_t number;
                                uint32_t ara_sequence_number;
                                uint32_t m_gps_sow;
                                float m_altitude;
                                float m_longitude_std;
                                float m_latitude_std;
                                float m_altitude_std;
                                float m_course_angle;
                                float m_course_angle_std;
                                float m_pdop;
                                float m_hdop;
                                float m_vdop;
                                uint32_t m_gnss_age;
                                float utm_delta_poseX;
                                float utm_delta_poseY;
                                float utm_delta_poseZ;
                                ara::core::Array<float, 64> m_sat_used_pitch;
                                ara::core::Array<float, 64> m_sat_used_yaw;
                                uint16_t m_gps_week;
                                uint8_t m_pos_type;
                                uint8_t m_gnss_num_sats;
                                uint8_t m_gnss_num_sats_used;
                                uint8_t m_snr_avg;
                                uint8_t gnss_antenna_status;
                                uint8_t gnss_info_available_status;
                                uint8_t utm_delta_counter;
                                ara::core::Vector<uint8_t> pad;
                                float m_velocity;
                                float m_velocity_east;
                                float m_velocity_north;
                                float m_velocity_up;
                                float m_velocity_east_std;
                                float m_velocity_north_std;
                                float m_velocity_up_std;
                              };

#endif

