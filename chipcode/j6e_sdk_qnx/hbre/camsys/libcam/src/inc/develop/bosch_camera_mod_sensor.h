/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Bosch, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file bosch_camera_mod_sensor.h
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#ifndef __BOSCHCAMERA_MOD_SENSOR_H__
#define __BOSCHCAMERA_MOD_SENSOR_H__

#include <stdint.h>

#include "hb_camera_data_info.h"

#include "camera_mod_sensor_data.h"
#include "camera_sensor_dev.h"

#include "cam_module.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BOSCH_DES_FUNC \
    int32_t (*get_lock_status)(deserial_info_t *const desInfo,          \
                               void *const lockStatus);                 \
    int32_t (*des_get_errb_status)(deserial_info_t *const desInfo,      \
                                   void *const errbStatus);             \
    int32_t (*do_poc_command)(deserial_info_t *const desInfo,           \
                              int32_t const link,                       \
                              uint8_t const cmd_type,                   \
                              void *const data);                        \
    int32_t (*read_register)(deserial_info_t *const desInfo,            \
                             uint16_t const registerAddr,               \
                             uint16_t const dataLength,                 \
                             uint8_t *const dataBuffer);                \
    int32_t (*write_register)(deserial_info_t *const desInfo,           \
                              uint16_t const registerAddr,              \
                              uint16_t const dataLength,                \
                              uint8_t *const dataBuffer);               \
    int32_t (*des_get_error_info)(deserial_info_t *const desInfo,       \
                              void *const deserializerErrorInfo,        \
                              void *const isRemoteError,                \
                              void *const linkErrorMask);               \

#define BOSCH_CAM_FUNC \
    int32_t (*read_eeprom_data)(sensor_info_t *const sensorInfo,        \
                                uint32_t const address,                 \
                                uint32_t const length,                  \
                                uint8_t *const buffer);                 \
    int32_t (*cam_get_errb_status)(sensor_info_t *const sensorInfo,     \
                                   void *const errbStatus);             \
    int32_t (*read_register)(sensor_info_t *const sensorInfo,           \
                             uint16_t const componentId,                \
                             uint16_t const registerAddr,               \
                             uint16_t const dataLength,                 \
                             uint8_t *const dataBuffer);                \
    int32_t (*write_register)(sensor_info_t *const sensorInfo,          \
                              uint16_t const componentId,               \
                              uint16_t const registerAddr,              \
                              uint16_t const dataLength,                \
                              uint8_t *const dataBuffer);               \
    int32_t (*cam_get_sensor_error_info)(sensor_info_t *const sensorInfo,   \
                                   void *const sensorErrorInfo);            \
    int32_t (*cam_get_serial_error_info)(sensor_info_t *const sensorInfo,   \
                                   void *const serializerErrorInfo);        \
    int32_t (*fw_update)(sensor_info_t *sensor_info,                    \
                         uint32_t const length,                         \
                         uint8_t *const buffer);                        \

#ifdef __cplusplus
}
#endif

#endif /* __BOSCHCAMERA_MOD_SENSOR_H__ */