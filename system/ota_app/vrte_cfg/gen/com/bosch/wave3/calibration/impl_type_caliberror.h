#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_CALIBERROR_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_CALIBERROR_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_caliberror.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                using CalibError = enum class CalibError:uint8_t {
                                      CALIB_SUCCESS = 0U, 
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
                                      /**********************************************
                                       * added in mid-trim proj
                                       */
                                      CALIB_ERROR_VEHICLE_VIN_ABNORMAL, 
                                      CALIB_ERROR_PRE_CONDITION_CHASIS_PORT_ABNORMAL, 
                                      CALIB_ERROR_PRE_CONDITION_BODY_PORT_ABNORMAL, 
                                      CALIB_ERROR_CONFIG_FILE_DAMAGE, 
                                      CALIB_ERROR_INIT_FAIL, 
                                      CALIB_ERROR_RESULT_ABNORMAL, 
                                      CALIB_ERROR_MAX
                                    };
            }
        }
    }
}

#endif

