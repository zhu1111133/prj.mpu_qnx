#ifndef IMPL_TYPE_INSINTERFACE_H
#define IMPL_TYPE_INSINTERFACE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_insinterface.h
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
// RULECHECKER_comment(1, 47, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using INSInterface = struct INSInterface {
                        uint64_t hw_sensor_ts;
                        uint64_t sw_module_finish_ts;
                        double m_longitude;
                        double m_latitude;
                        double delta_x;
                        double delta_y;
                        double delta_z;
                        uint32_t number;
                        uint32_t ara_sequence_number;
                        uint32_t m_gps_sow;
                        float m_altitude;
                        float m_longitude_std;
                        float m_latitude_std;
                        float m_altitude_std;
                        float m_course_angle;
                        float m_course_angle_std;
                        float m_yaw_angle;
                        float m_pitch;
                        float m_roll;
                        float m_yaw_angle_std;
                        float m_pitch_std;
                        float m_roll_std;
                        float m_velocity;
                        float m_velocity_east;
                        float m_velocity_north;
                        float m_velocity_up;
                        float m_velocity_std;
                        float m_velocity_east_std;
                        float m_velocity_north_std;
                        float m_velocity_up_std;
                        float delta_roll;
                        float delta_pitch;
                        float delta_yaw;
                        float m_temperature;
                        uint16_t m_gps_week;
                        uint8_t m_ins_status;
                        uint8_t m_pos_type;
                        uint8_t time_sync_status;
                        uint8_t ins_combination_status;
                        uint8_t ins_postion_available_status;
                        uint8_t ins_alttitude_flag;
                        uint8_t ins_pose_available_status;
                        uint8_t ins_speed_available_status;
                        ara::core::Array<uint8_t, 2> pad;
                        ara::core::Array<float, 3> m_lever_arm;
                      };

#endif

