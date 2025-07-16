/*
 * Copyright (C) 2024 Bosch Inc.
 * All rights reserved.
 * Author: 
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include "bosch_vio_interface.h"
#include "hb_vio_log.h"
#include "bosch_vin_interface.h"

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Reads from an EEPROM in the camera module
 *
 * @param[in] port      The port number (of type uint32_t) defined in the configuration file.
 * @param[in] address   The EEPROM address (of type uint32_t) to read from. The valid ranges for this parameter are device-specific.
 * @param[in] length    The length (of type uint32_t) of the buffer, in bytes. Valid ranges are dependent on 'address' and are device specific.
 * @param[out] buffer	A buffer pointer (of type uint8_t) of at least 'length' bytes. Valid range : [non-NULL].
 *
 * @retval E_OK      On success
 * @retval E_NOT_OK  Error codes returned by driver implementations. (Failure)
 *
 * @data_read g_multi_flag:multi process flag;多进程共享处理标志
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_cam_eeprom_block_read(uint32_t const port, uint32_t const address, uint32_t const length, uint8_t *const buffer)
{
	int32_t status = HB_VIO_NO_ERR;

	if (port > HB_VIO_PIPELINE_MAX_ID) {
		vcs_err("Port:%u Wrong port was set. Max allow %d\n", port, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_CAM_PORT_ID_INVALID;
	}

	status = hb_vin_eeprom_read(port, address, length, buffer);

	return status;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Reads all link status from deserializer
 *
 * @param[in] deserial_index   The deserializer index
 * @param[out] lock_status    Store the deserializer lock status. Field description show below:
 *                             -isLockPinAsserted: Bool value. Set to true if deserializer lock pin asserted.
 *                             -linkEnableMask: Mask for link enable state.
 *                             -lockStatus: For each bit, 0: not locked, 1: locked. [0:3]: Link Lock, [4:7] Video Lock
 * @retval E_OK      On success
 * @retval E_NOT_OK  Error codes returned by driver implementations. (Failure)
 *
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_des_get_lock_status(uint32_t const deserial_index, DeserializerLockStatus *const lock_status)
{
	int32_t status = HB_VIO_NO_ERR;

	status = hb_vin_get_lock_status(deserial_index, (void *)lock_status);

	return status;
}


/**
 * @brief read power switch chennel voltage and current.
 *
 * This function read power switch chennel voltage and current by `camera port
 * and stores the result in the `ChannelVoltageCurrentValue` structure.
 *
 * @param[in] port   The port number (of type uint32_t) defined in the configuration file.
 * @param[out] value Pointer to a structure that stores the channel voltage and current result.
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t hb_ps_read_voltage_current_value(uint32_t const port, ChannelVoltageCurrentValue *const data)
{
	int status = 0;
	status = hb_vin_read_voltage_current_value(port, CMD_GET_VOLTAGE_CURRENT, (void*)data);
	return status;
}

/**
 * @brief read power switch chennel state.
 *
 * This function read power switch chennel voltage and current by `camera port
 * and stores the result in the `ChannelVoltageCurrentValue` structure.
 *
 * @param[in] deserial_index   The deserializer index
 * @param[out] poc_state Pointer to a structure that stores the channel state.
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t hb_ps_read_channel_state(uint32_t const deserial_index, PSChannelState *const poc_state)
{
	int status = 0;
	status = hb_vin_read_channel_state(deserial_index, CMD_GET_CHANNEL_STATE, (void*)poc_state);

	return status;
}

/**
 * @brief read the deserializer errb state.
 *
 * This function read the deserializer errb state by `desIdx
 * and stores the result in the `errbStatus` structure.
 *
 * @param[in] desIdx The deserializer index. The index has value 0,1,4.
 * @param[out] DesErrbStatus Stores the errb state.The fileds include blow:
 *                              -isErrbAsserted: Bool value. Set to true if deserializer errb asserted.
                                -isRemoteError: Bool value. Set to true if remote serializer error detected.
                                -linkErrorMask: Mask for link error state. Valid range: [0x0000, 0x1111].
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t hb_des_get_errb_status(uint8_t const desIdx, DeserializerErrbStatus *const DesErrbStatus)
{
	int status = 0;
	status = hb_vin_des_errb_status(desIdx, (void*)DesErrbStatus);

	return status;
}

/**
 * @brief read the sensor、serializer、 PMIC errb state.
 *
 * This function read the deserializer errb state by `desIdx
 * and stores the result in the `errbStatus` structure.
 *
 * @param[in] port   The port number (of type uint32_t) defined in the configuration file.
 * @param[out] CamErrbStatus Stores the errb state.The fileds include blow:
                                -isSnrErrbAsserted：Bool value. Sensor errb asserted
                                -isSerErrbAsserted: Bool value. Serializer errb asserted
                                -isPoCErrbAsserted: Bool value. PMIC errb asserted
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t hb_cam_get_errb_status(uint32_t const port, CameraModuleErrbStatus *const CamErrbStatus)
{
	int status = 0;
	status = hb_vin_cam_errb_status(port, (void*)CamErrbStatus);

	return status;
}

/**
 * @brief Write the data to a register.
 *
 * @param[in]   deviceIndex       Index of the device.
 * @param[in]   deviceType        Type of the device.
 * @param[in]   registerNum       The register number. Valid range: [0U, 0xFFFFU].
 * @param[in]   dataLength        Length of @a dataBuff, in bytes. Valid range: [0U, UINT16_MAX].
 * @param[in]   dataBuff          Pointer to an 8-bit buffer. Valid value: [non-NULL].
 *
 * @retval  0 on success; otherwise, returns an error code.
 */
int32_t hb_cam_set_register_value(uint32_t const deviceIdx,
                                  DeviceType const deviceType,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer)
{
    int32_t status = HB_VIO_NO_ERR;

    if (NULL == dataBuffer) {
        return -HB_VIO_NULL_POINTER;
    }

    status = hb_vin_set_register_value(deviceIdx, deviceType, registerAddr, dataLength, dataBuffer);

    return status;
}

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
int32_t hb_cam_get_register_value(uint32_t const deviceIdx,
                                  DeviceType const deviceType,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer)
{
    int32_t status = HB_VIO_NO_ERR;

    if (NULL == dataBuffer) {
        return -HB_VIO_NULL_POINTER;
    }

    status = hb_vin_get_register_value(deviceIdx, deviceType, registerAddr, dataLength, dataBuffer);

    return status;
}

/**
 * @brief Gets generic module error information
 *
 * @param[in]  index                    ID of the sensor associated with the devices
 * @param[out] serializerErrorInfo      Buffer to populate with serializer error information
 * @param[out] sensorErrorInfo          Buffer to populate with sensor error information
 * @param[in]  errorsToRead             Flag indicating which errors to read
 *
 * @return Returns 0 on success; otherwise, returns an error code.
 */
int32_t hb_cam_get_module_error_info(uint32_t const index,
                                     void *const serializerErrorInfo,
                                     void *const sensorErrorInfo,
                                     ModuleErrorReadFlag const errorsToRead)
{
    int32_t status = HB_VIO_NO_ERR;
    if(sensorErrorInfo == NULL && CAM_MODULE_ERROR_READ_SENSOR == errorsToRead)
    {
        return -HB_VIO_NULL_POINTER;
    }

    if(serializerErrorInfo == NULL && CAM_MODULE_ERROR_READ_SERIALIZER == errorsToRead)
    {
        return -HB_VIO_NULL_POINTER;
    }

    if((serializerErrorInfo == NULL || sensorErrorInfo == NULL) && CAM_MODULE_ERROR_READ_ALL == errorsToRead)
    {
        return -HB_VIO_NULL_POINTER;
    }

    status = hb_vin_cam_get_module_error_info(index, (void*)serializerErrorInfo, (void*)sensorErrorInfo, (uint8_t)errorsToRead);
    return status;
}

/**
 * @brief Get generic deserializer error information
 *
 * @param[in]  index                    Index of the device associated with deserializer
 * @param[out] deserializerErrorInfo    Buffer to populate with deserializer error information
 * @param[out] isRemoteError            uint8_t to store remote (serializer) error state.
 * @param[out] linkErrorMask            uint8_t to store link mask for link error state.
 */
int32_t hb_des_get_error_info(uint32_t const index,
                              void *const deserializerErrorInfo,
                              uint8_t *const isRemoteError,
                              uint8_t *const linkErrorMask)
{
    int32_t status = HB_VIO_NO_ERR;

    if(deserializerErrorInfo == NULL || isRemoteError == NULL || linkErrorMask == NULL) {
        return -HB_VIO_NULL_POINTER;
    }

    status = hb_vin_get_des_error_info(index, (void*)deserializerErrorInfo, (void*)isRemoteError, (void*)linkErrorMask);
    return status;
}

/**
 * @brief Get generic deserializer gpio level
 *
 * @param[out] deserializerPinState     Buffer to populate with deserializer Pin level
 */
int32_t hb_des_get_pin_state(void *const deserializerPinState)
{
    int32_t status = HB_VIO_NO_ERR;

    if(deserializerPinState == NULL) {
        return -HB_VIO_NULL_POINTER;
    }

    status = hb_vin_get_des_pin_state((void*)deserializerPinState);
    return status;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief camera module firmware update
 *
 * @param[in] port      The port number (of type uint32_t) defined in the configuration file.
 * @param[in] buffer	A buffer pointer (of type uint8_t) of at least 'length' bytes. Valid range : [non-NULL].
 * @param[in] length    The length (of type uint32_t) of the buffer, in bytes. Valid ranges  are device specific.
 *
 * @retval E_OK      On success
 * @retval E_NOT_OK  Error codes returned by driver implementations. (Failure)
 *
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_cam_fw_update(uint32_t const port, uint32_t const length, uint8_t *const buffer)
{
	int32_t status = HB_VIO_NO_ERR;

	if (port > HB_VIO_PIPELINE_MAX_ID) {
		vcs_err("Port:%u Wrong port was set. Max allow %d\n", port, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_CAM_PORT_ID_INVALID;
	}

	status = hb_vin_fw_update(port, length, buffer);

	return status;
}
