/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_BOSCH_VIN_INTERFACE_H
#define J6_BOSCH_VIN_INTERFACE_H

#include "hb_camera_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_log.h"
#include "hb_camera_interface.h"
#include "bosch_def.h"


int32_t hb_vin_eeprom_read(uint32_t const port, uint32_t const address, uint32_t const length, uint8_t *const buffer);

int32_t hb_vin_get_lock_status(uint32_t const deserial_index, void *const lock_status);

int32_t hb_vin_read_channel_state(uint32_t const deserial_index, uint8_t const cmd_type, void *const data);

int32_t hb_vin_read_voltage_current_value(uint32_t const port, uint8_t const cmd_type, void *const data);

int32_t hb_vin_des_errb_status(uint8_t const deserial_index, void *const DesErrbStatus);

int32_t hb_vin_get_des_errors(uint8_t const deserial_index, void *const DesErrors);

int32_t hb_vin_cam_errb_status(uint32_t const port, void *const CamErrbStatus);

int32_t hb_vin_fw_update(uint32_t const port, uint32_t const length, uint8_t *const buffer);

/**
 * @brief Write the data to a register.
 *
 * @param[in]   deviceIndex       Index of the device.
 * @param[in]   deviceType        Type of the device.
 * @param[in]   registerNum       The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength        Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[in]   dataBuff          Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval 0 on success; otherwise, returns an error code.
 */
int32_t hb_vin_set_register_value(uint32_t const deviceIdx,
                                  DeviceType const deviceType,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer);

/**
 * @brief Read the data from the register.
 *
 * @param[in]   deviceIndex       Index of the device.
 * @param[in]   deviceType        Type of the device.
 * @param[in]   registerNum       The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength        Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[out]  dataBuff          Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval 0 on success; otherwise, returns an error code.
 */
int32_t hb_vin_get_register_value(uint32_t const deviceIdx,
                                  DeviceType const deviceType,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer);


/**
 * @brief Gets generic module error information
 *
 * This method queries the drivers for detailed error information and populates a provided buffer
 * for module devices (sensor, serializer) associated with the index.
 * The contents, size written, and order are determined by each driver.
 *
 * It is expected that the provided buffers are the correct size for the driver-provided errors.
 *
 * A flag is provided indicating whether sensor, serializer, or both errors should be read.
 * If not read, the errorInfo may be null for that device.
 *
 * @param[in]  index                    ID of the sensor associated with the devices
 *                                      to retrieve error information from.
 * @param[out] serializerErrorInfo      Buffer to populate
 *                                      with serializer error information
 *                                      and the size of data written.
 *                                      Zero size means that no valid data was written.
 * @param[out] sensorErrorInfo          Buffer to populate
 *                                      with sensor error information
 *                                      and the size of data written.
 *                                      Zero size means that no valid data was written.
 * @param[in]  errorsToRead             Flag indicating which errors to read -
 *                                      sensor, serializer, or both.
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t hb_vin_cam_get_module_error_info(uint32_t const index,
                                     void *const serializerErrorInfo,
                                     void *const sensorErrorInfo,
                                     uint8_t const errorsToRead);

/**
 * @brief Get generic deserializer error information
 * This method queries the driver for detailed error information and populates a provided buffer
 * for the deserializer associated with the device index.
 * The contents, size written, and order are determined by the driver.
 *
 * @param[in]  Index                    Index of the device associated with the
 *                                      deserializer to retrieve information from.
 * @param[out] deserializerErrorInfo    ErrorDetails buffer to populate
 *                                      with error information
 *                                      and the size of data written.
 *                                      Zero size means that no valid data was written.
 * @param[out] isRemoteError            uint8_t to store remote (serializer) error state.
 * @param[out] linkErrorMask            uint8_t to store link mask for link error state
 *                                      (1 in index position indicates error;
 *                                      all 0 means no link error detected).
 */
int32_t hb_vin_get_des_error_info(uint32_t const index,
                              void *const deserializerErrorInfo,
                              void *const isRemoteError,
                              void *const linkErrorMask);


/**
 * @brief Get generic deserializer pin level
 * This method queries the driver for detailed error information and populates a provided buffer
 * for the deserializer associated with the device index.
 * The contents, size written, and order are determined by the driver.
 *
 * @param[out] deserializerPinState    Buffer to populate with deserializer Pin level
 */
int32_t hb_vin_get_des_pin_state(void *const deserializerPinState);

//---------------------------------------------------------
#endif // J6_BOSCH_VIN_INTERFACE_H
