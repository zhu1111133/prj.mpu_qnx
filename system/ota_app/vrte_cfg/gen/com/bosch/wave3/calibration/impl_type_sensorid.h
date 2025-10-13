#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_SENSORID_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_SENSORID_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_sensorid.h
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
                using SensorId = enum class SensorId:uint8_t {
                                    SI_UNSUPPORT = 0U, 
                                    /**********************************************
                                     * not supported
                                     */
                                    IMU, 
                                    /**********************************************
                                     * deluxe not applicable , for bosch 0 is used
                                     */
                                    FRONT_LIDAR, 
                                    /**********************************************
                                     * Front Lidar Module(FLM)
                                     */
                                    LEFT_LIDAR, 
                                    /**********************************************
                                     * Front Left Lidar Module(FLLM)  deluxe only
                                     */
                                    RIGHT_LIDAR, 
                                    /**********************************************
                                     * Front Right Lidar Module(FRLM) deluxe only
                                     */
                                    SIDE_VIEW_CAMERA_FRONT_TELE, 
                                    /**********************************************
                                     * Front Long View Camera(FLVC)
                                     */
                                    SIDE_VIEW_CAMERA_FRONT_WIDE, 
                                    /**********************************************
                                     * Front Wide View Camera(FWVC)
                                     */
                                    SIDE_VIEW_CAMERA_FRONT_LEFT, 
                                    /**********************************************
                                     * Left Front Wing Camera(LFWC)
                                     */
                                    SIDE_VIEW_CAMERA_FRONT_RIGHT, 
                                    /**********************************************
                                     * Right Front Wing Camera(RFWC)
                                     */
                                    SIDE_VIEW_CAMERA_REAR_LEFT, 
                                    /**********************************************
                                     * Left Rear Wing Camera(LRWC)
                                     */
                                    SIDE_VIEW_CAMERA_REAR_RIGHT, 
                                    /**********************************************
                                     * Right RearWing Camera(RRWC)
                                     */
                                    SIDE_VIEW_CAMERA_REAR, 
                                    /**********************************************
                                     * Rear Center Camera(RCC)
                                     */
                                    SURROUND_VIEW_CAMERA_FRONT, 
                                    /**********************************************
                                     * Front Center Around View Camera(FCAVC)
                                     */
                                    SURROUND_VIEW_CAMERA_REAR, 
                                    /**********************************************
                                     * Rear Center Around View Camera(RCAVC)
                                     */
                                    SURROUND_VIEW_CAMERA_LEFT, 
                                    /**********************************************
                                     * Left Side Around View Camera(LSAVC)
                                     */
                                    SURROUND_VIEW_CAMERA_RIGHT, 
                                    /**********************************************
                                     * Right Side Around View Camera(RSAVC)
                                     */
                                    SENSOR_ID_MAX
                                  };
            }
        }
    }
}

#endif

