/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Bosch, Inc.
* All rights reserved.
***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <ctype.h>
#include <pthread.h>
#include <errno.h>

#include "bosch_vin_interface.h"
#include "bosch_camera_interface.h"
#include "bosch_deserializer_interface.h"


int32_t hb_vin_eeprom_read(uint32_t const port, uint32_t const address, uint32_t const length, uint8_t *const buffer)
{
	int32_t status = HB_VIO_NO_ERR;

	if (buffer == NULL) {
		vio_err("buffer is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	camera_handle_t cam_fd = hbn_camera_get_handle(0, (int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}

	status = hbn_cam_eeprom_read(cam_fd, address, length, buffer);

	return status;
}

int32_t hb_vin_get_lock_status(uint32_t const deserial_index, void *const lock_status)
{
	int32_t status = HB_VIO_NO_ERR;

	if (lock_status == NULL) {
		vio_err("params is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	status = hbn_des_get_lock_status(deserial_index, lock_status);
	return status;
}

int32_t hb_vin_read_channel_state(uint32_t const deserial_idx, uint8_t const cmd_type, void *const data)
{
	int32_t status = HB_VIO_NO_ERR;

	if (data == NULL) {
		vio_err("params is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	status = hbn_cam_read_channel_state(deserial_idx, cmd_type, data);
	return status;
}

int32_t hb_vin_read_voltage_current_value(uint32_t const port, uint8_t const cmd_type, void *const data)
{
	int32_t status = HB_VIO_NO_ERR;
	camera_handle_t cam_fd;
	if (data == NULL) {
		vio_err("params is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	cam_fd = hbn_camera_get_handle(0, (int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}

	status = hbn_cam_read_voltage_current_value(cam_fd, cmd_type, data);
	return status;
}

int32_t hb_vin_des_errb_status(uint8_t const deserial_index, void *const DesErrbStatus)
{
	int32_t status = HB_VIO_NO_ERR;

	if (DesErrbStatus == NULL) {
		vio_err("params is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	status = hbn_des_get_errb_status(deserial_index, DesErrbStatus);
	return status;
}

int32_t hb_vin_cam_errb_status(uint32_t const port, void *const CamErrbStatus)
{
	int32_t status = HB_VIO_NO_ERR;
	camera_handle_t cam_fd;
	if (CamErrbStatus == NULL) {
		vio_err("params is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	cam_fd = hbn_camera_get_handle(0, (int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}

	status = hbn_cam_get_errb_status(cam_fd, CamErrbStatus);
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
 * @retval 0 on success; otherwise, returns an error code.
 */
int32_t hb_vin_set_register_value(uint32_t const deviceIdx,
                                  DeviceType const deviceType,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer)
{
    int32_t status = HB_VIO_NO_ERR;

    if ((DEVICE_TYPE_SENSOR == deviceType) || (DEVICE_TYPE_SERIALIZER == deviceType)) {
        camera_handle_t camera_handle = hbn_camera_get_handle(0, (int32_t)deviceIdx);
        if (camera_handle <= 0) return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
        status = hbn_cam_set_register_value(camera_handle, deviceType, registerAddr, dataLength, dataBuffer);
    } else if (DEVICE_TYPE_DESERILIZER == deviceType) {
        status = hbn_des_set_register_value(deviceIdx, registerAddr, dataLength, dataBuffer);
    } else if (DEVICE_TYPE_POWERSWITCH == deviceType) {
        status = hbn_poc_set_register_value(deviceIdx, registerAddr, dataLength, dataBuffer);
    } else {
        status = HB_VIO_CAM_PARAM_INVAID;
    }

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
int32_t hb_vin_get_register_value(uint32_t const deviceIdx,
                                  DeviceType const deviceType,
                                  uint16_t const registerAddr,
                                  uint16_t const dataLength,
                                  uint8_t *const dataBuffer)
{
    int32_t status = HB_VIO_NO_ERR;

    if ((DEVICE_TYPE_SENSOR == deviceType) || (DEVICE_TYPE_SERIALIZER == deviceType)) {
        camera_handle_t camera_handle = hbn_camera_get_handle(0, (int32_t)deviceIdx);
        if (camera_handle <= 0) return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
        status = hbn_cam_get_register_value(camera_handle, deviceType, registerAddr, dataLength, dataBuffer);
    } else if (DEVICE_TYPE_DESERILIZER == deviceType) {
        status = hbn_des_get_register_value(deviceIdx, registerAddr, dataLength, dataBuffer);
    } else if (DEVICE_TYPE_POWERSWITCH == deviceType) {
        status = hbn_poc_get_register_value(deviceIdx, registerAddr, dataLength, dataBuffer);
    } else {
        status = HB_VIO_CAM_PARAM_INVAID;
    }

    return status;
}


int32_t hb_vin_cam_get_module_error_info(uint32_t const index,
                                     void *const serializerErrorInfo,
                                     void *const sensorErrorInfo,
                                     uint8_t const errorsToRead)
{
	int32_t status = HB_VIO_NO_ERR;
	camera_handle_t cam_fd;

	cam_fd = hbn_camera_get_handle(0, (int32_t)index);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}

	status = hbn_cam_get_module_error_info(cam_fd, serializerErrorInfo, sensorErrorInfo, errorsToRead);
	return status;
}

int32_t hb_vin_get_des_error_info(uint32_t const index,
                                  void *const deserializerErrorInfo,
                                  void *const isRemoteError,
                                  void *const linkErrorMask)
{
	int32_t status = HB_VIO_NO_ERR;

	status = hbn_des_get_error_info(index, deserializerErrorInfo, isRemoteError, linkErrorMask);
	return status;
}

int32_t hb_vin_get_des_pin_state(void *const deserializerPinState)
{
	int32_t status = HB_VIO_NO_ERR;

	status = hbn_des_get_pin_state(deserializerPinState);
	return status;
}

int32_t hb_vin_fw_update(uint32_t const port, uint32_t const length, uint8_t *const buffer)
{
	int32_t status = HB_VIO_NO_ERR;

	if (buffer == NULL) {
		vio_err("buffer is null\n");
		return -HB_VIO_NULL_POINTER;
	}

	camera_handle_t cam_fd = hbn_camera_get_handle(0, (int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}

	status = hbn_cam_fw_update(cam_fd, length, buffer);

	return status;
}