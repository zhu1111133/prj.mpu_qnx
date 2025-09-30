#ifndef IMPL_TYPE_RB_ARADIAGGW_CALIBERROR_H
#define IMPL_TYPE_RB_ARADIAGGW_CALIBERROR_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_caliberror.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace rb {
    namespace aradiaggw {
        using CalibError = enum class CalibError:uint8_t {
                              CALIB_SUCCESS = 0U, 
                              u, 
                              /**********************************************
                               * 0106 zeeker RID 306D: 0x0 no error/successful
                               */
                              CALIB_ERROR_FRONT_LEFT_DOOR_OPEN, 
                              /**********************************************
                               * offline calibration pre-condition check
                               */
                              CALIB_ERROR_FRONT_RIGHT_DOOR_OPEN, 
                              CALIB_ERROR_REAR_LEFT_DOOR_OPEN, 
                              CALIB_ERROR_REAR_RIGHT_DOOR_OPEN, 
                              CALIB_ERROR_HOOD_OPEN, 
                              CALIB_ERROR_TRUNK_OPEN, 
                              CALIB_ERROR_REARVIEW_MIRROR_FOLD, 
                              /**********************************************
                               * left and right
                               */
                              CALIB_ERROR_NO_SENSOR_INSTALL, 
                              CALIB_ERROR_POWER_OFF, 
                              CALIB_ERROR_FRONT_WIPER_OPEN, 
                              CALIB_ERROR_HEADBEAM_OPEN, 
                              CALIB_ERROR_LIDAR_POINTCLOUD_ABNORMAL, 
                              /**********************************************
                               * sensor data check
                               */
                              CALIB_ERROR_CAMERA_IMAGE_ABNORMAL, 
                              CALIB_ERROR_CAMERA_INTRINSIC_ABNORMAL, 
                              CALIB_ERROR_VEHICLE_SPEED_NO_ZERO, 
                              /**********************************************
                               * vehicle information and status check
                               */
                              CALIB_ERROR_VEHICLE_INFO_ABNORMAL, 
                              CALIB_ERROR_SUSPENSION_NOT_NORMAL_LEVEL, 
                              CALIB_ERROR_TIRE_PRESSURE_ABNORMAL, 
                              CALIB_ERROR_NO_TARGET_GROUNDTRUTH, 
                              /**********************************************
                               * target check
                               */
                              CALIB_ERROR_TARGET_DETECT_ABNORMAL, 
                              CALIB_ERROR_RESERVE, 
                              CALIB_ERROR_DIAGNOISE_IO, 
                              /**********************************************
                               * diagnoise input/output check
                               */
                              CALIB_ERROR_TIMEOUT, 
                              CALIB_ERROR_SUSPENSION_HIGH_ABNORMAL, 
                              CALIB_ERROR_VEHICLE_VIN_ABNORMAL, 
                              CALIB_ERROR_PRE_CONDITION_CHASIS_PORT_ABNORMAL, 
                              CALIB_ERROR_PRE_CONDITION_BODY_PORT_ABNORMAL, 
                              CALIB_ERROR_CONFIG_FILE_DAMAGE, 
                              CALIB_ERROR_INIT_FAIL, 
                              CALIB_ERROR_RESULT_ABNORMAL, 
                              CALIB_ERROR_GEAR_NOT_ENGAGED, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x02 gear not engaged
                               */
                              CALIB_ERROR_DRIVE_MODE_MISMATCH, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x01
                               */
                              CALIB_ERROR_REAR_CAMERA_FAULT_PRESENT, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x10
                               */
                              CALIB_ERROR_LEFT_CAMERA_FAULT_PRESENT, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x11
                               */
                              CALIB_ERROR_RIGHT_CAMERA_FAULT_PRESENT, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x12
                               */
                              CALIB_ERROR_FRONT_CAMERA_FAULT_PRESENT, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0xF
                               */
                              CALIB_ERROR_CAR_MODE_MISMATCH, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x013
                               */
                              CALIB_ERROR_TRAILER_CONNECTED, 
                              /**********************************************
                               * 0106 zeeker RID 306D 0x03
                               */
                              CALIB_ERROR_MAX
                            };
    }
}

#endif

