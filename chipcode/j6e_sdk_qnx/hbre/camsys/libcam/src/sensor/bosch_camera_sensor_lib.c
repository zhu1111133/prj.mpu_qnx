/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Bosch, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file bosch_camera_sensor_lib.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */
#define pr_mod	"sensor_lib"

#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include "cam_sensor_lib.h"
#include "camera_sensor_dev.h"
#include "camera_log.h"

#include "bosch_cam_sensor_lib.h"
#include "serial/max_serial.h"

int32_t camera_sensor_get_eeprom_data(sensor_info_t *const sen_if, uint32_t const address, uint32_t const length, uint8_t *const buffer)
{
	int32_t status = HBN_STATUS_SUCESS;
	sensor_module_t *sensor_module = NULL;

	if (sen_if->sensor_ops == NULL) {
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	sensor_module = SENSOR_MODULE_T(sen_if->sensor_ops);
	if (sensor_module->read_eeprom_data == NULL) {
		cam_err("sensor%d %s call no read_eeprom_data error\n",
			sen_if->port, sen_if->sensor_name);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	status = sensor_module->read_eeprom_data(sen_if, address, length, buffer);

	return status;
}

int32_t camera_sensor_get_errb_status(sensor_info_t *const sen_if, void *const CamErrbStatus)
{

	int32_t status = HBN_STATUS_SUCESS;
	sensor_module_t *sensor_module = NULL;

	if (sen_if->sensor_ops == NULL) {
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	sensor_module = SENSOR_MODULE_T(sen_if->sensor_ops);
	if (sensor_module->cam_get_errb_status == NULL) {
		cam_err("sensor%d %s call no cam_get_errb_status error\n",
			sen_if->port, sen_if->sensor_name);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	status = sensor_module->cam_get_errb_status(sen_if, CamErrbStatus);

	return status;
}

int32_t
camera_read_register(sensor_info_t *const sensorInfo,
                     uint16_t const componentId,
                     uint16_t const registerAddr,
                     uint16_t const dataLength,
                     uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    if (NULL == sensorInfo || NULL == dataBuffer) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    sensor_module_t *sensor_module = NULL;
    sensor_module = SENSOR_MODULE_T(sensorInfo->sensor_ops);
    if (NULL == sensor_module) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    if (NULL == sensor_module->read_register) {
        return -HBN_STATUS_CAM_NOT_SUPPORT;
    }

    status = sensor_module->read_register(sensorInfo,
                                          componentId,
                                          registerAddr,
                                          dataLength,
                                          dataBuffer);

    return status;
}

int32_t
camera_write_register(sensor_info_t *const sensorInfo,
                      uint16_t const componentId,
                      uint16_t const registerAddr,
                      uint16_t const dataLength,
                      uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;

    if (NULL == sensorInfo || NULL == dataBuffer) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    sensor_module_t *sensor_module = NULL;
    sensor_module = SENSOR_MODULE_T(sensorInfo->sensor_ops);
    if (NULL == sensor_module) {
        return -HBN_STATUS_INVALID_NULL_PTR;
    }

    if (NULL == sensor_module->write_register) {
        return -HBN_STATUS_CAM_NOT_SUPPORT;
    }

    status = sensor_module->write_register(sensorInfo,
                                           componentId,
                                           registerAddr,
                                           dataLength,
                                           dataBuffer);

    return status;
}


int32_t camera_sensor_get_module_error_info(sensor_info_t *const sen_if,
                                     void *const serializerErrorInfo,
                                     void *const sensorErrorInfo,
                                     uint8_t const errorsToRead)
{

	int32_t status = HBN_STATUS_SUCESS;
	sensor_module_t *sensor_module = NULL;

	if (sen_if->sensor_ops == NULL) {
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	sensor_module = SENSOR_MODULE_T(sen_if->sensor_ops);

    if(CAM_MODULE_ERROR_READ_SENSOR == errorsToRead || CAM_MODULE_ERROR_READ_ALL == errorsToRead) {
        if (sensor_module->cam_get_sensor_error_info == NULL) {
            cam_err("sensor%d %s call no cam_get_sensor_error_info error\n",
                sen_if->port, sen_if->sensor_name);
            return -HBN_STATUS_CAM_NOT_SUPPORT;
	    }
        status = sensor_module->cam_get_sensor_error_info(sen_if, sensorErrorInfo);
    }

    if(CAM_MODULE_ERROR_READ_SERIALIZER == errorsToRead || CAM_MODULE_ERROR_READ_ALL == errorsToRead)
    {
        if (sensor_module->cam_get_serial_error_info == NULL) {
            cam_err("sensor%d %s call no cam_get_serial_error_info error\n",
                sen_if->port, sen_if->sensor_name);
            return -HBN_STATUS_CAM_NOT_SUPPORT;
	    }
        status = sensor_module->cam_get_serial_error_info(sen_if, serializerErrorInfo);
    }

	return status;
}

int32_t camera_sensor_fw_update(sensor_info_t *const sen_if, uint32_t const length, uint8_t *const buffer)
{
    int32_t status = HBN_STATUS_SUCESS;
    sensor_module_t *sensor_module = NULL;

    if (sen_if->sensor_ops == NULL) {
        return -HBN_STATUS_CAM_INVALID_NULL_PTR;
    }

    sensor_module = SENSOR_MODULE_T(sen_if->sensor_ops);
    if (sensor_module->fw_update == NULL) {
        cam_err("sensor%d %s call no fw_update error\n",
                sen_if->port, sen_if->sensor_name);
        return -HBN_STATUS_CAM_NOT_SUPPORT;
    }

    status = sensor_module->fw_update(sen_if, length, buffer);

    return status;
}