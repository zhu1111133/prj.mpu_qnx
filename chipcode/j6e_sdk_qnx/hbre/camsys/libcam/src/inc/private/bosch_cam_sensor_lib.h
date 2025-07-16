/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 BOSCH, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file bosch_cam_sensor_lib.h
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#ifndef __BOSCH_CAM_SENSOR_LIB_H__
#define __BOSCH_CAM_SENSOR_LIB_H__

#include <stdint.h>

#include "hb_camera_data_config.h"
#include "hb_camera_data_info.h"

#include "camera_mod_deserial.h"
#include "camera_mod_sensor.h"
#include "camera_mod_calib.h"

#include "cam_handle.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MODULE_COMPONENT_SENSOR = 0,
    MODULE_COMPONENT_SERIALIZER,
    MODULE_COMPONENT_EEPROM,
    MODULE_COMPONENT_PMIC
} CameraModuleComponent;

extern int32_t camera_sensor_get_eeprom_data(sensor_info_t *const sen_if, uint32_t const address, uint32_t const length, uint8_t *const buffer);
extern int32_t camera_sensor_fw_update(sensor_info_t *const sen_if, uint32_t const length, uint8_t *const buffer);
extern int32_t camera_sensor_get_errb_status(sensor_info_t *const sen_if, void *const CamErrbStatus);

extern int32_t camera_sensor_get_module_error_info(sensor_info_t *const sen_if,
                                     void *const serializerErrorInfo,
                                     void *const sensorErrorInfo,
                                     uint8_t const errorsToRead);


/**
 * @brief Read the data from the register.
 *
 * @param[in]   sensorInfo       A pointer (of type @ref sensor_info_t) to the sensor information structure.
 *                               Valid value: [non-NULL]
 * @param[in]   componentId      The camera module component index (of type @ref CameraModuleComponent).
 * @param[in]   registerAddr     The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength       Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[out]  dataBuff         Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval 0 on success; otherwise, returns an error code.
 */
extern int32_t camera_read_register(sensor_info_t *const sensorInfo,
                                    uint16_t const componentId,
                                    uint16_t const registerAddr,
                                    uint16_t const dataLength,
                                    uint8_t *const dataBuffer);
/**
 * @brief Write the data from the register.
 *
 * @param[in]   sensorInfo       A pointer (of type @ref sensor_info_t) to the sensor information structure.
 *                               Valid value: [non-NULL]
 * @param[in]   componentId      The camera module component index (of type @ref CameraModuleComponent).
 * @param[in]   registerAddr     The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength       Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[out]  dataBuff         Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval 0 on success; otherwise, returns an error code.
 */
extern int32_t camera_write_register(sensor_info_t *const sensorInfo,
                                     uint16_t const componentId,
                                     uint16_t const registerAddr,
                                     uint16_t const dataLength,
                                     uint8_t *const dataBuffer);

#ifdef __cplusplus
}
#endif

#endif /* __BOSCH_CAM_SENSOR_LIB_H__ */
