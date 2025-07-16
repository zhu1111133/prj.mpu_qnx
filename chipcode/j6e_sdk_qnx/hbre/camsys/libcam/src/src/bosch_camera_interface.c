/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 BOSCH, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file bosch_camera_interface.c
 *
 * @NO{S10E02C01}
 * @ASIL{B}
 */

#define pr_mod	"camera_if"

#include <string.h>
#include <stdlib.h>

#include "bosch_camera_interface.h"
#include "cam_sensor_lib.h"
#include "bosch_cam_sensor_lib.h"
#include "bosch_camera_deserial_dev.h"
#include "camera_log.h"
#include "cam_runtime.h"


int32_t hbn_cam_eeprom_read(camera_handle_t const cam_fd, uint32_t const address, uint32_t const length, uint8_t *const buffer)
{
	int32_t status = HBN_STATUS_SUCESS;
	sensor_info_t *sen_if = NULL;

	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	if (hcam == NULL ) {
		cam_err("camera handle is NULL\n");
		return -HBN_STATUS_INVALID_PARAMETER;
	}
	if (hcam->camera_index < 0) {
		cam_err("camera %s eeprom_read not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if (status < 0 || sen_if == NULL) {
		cam_err("camera%d %s get runtime error\n", hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_sensor_get_eeprom_data(sen_if, address, length, buffer);

	return status;
}


int32_t hbn_des_get_lock_status(uint32_t const deserial_index, void *const lock_status)
{
	int32_t status = HBN_STATUS_SUCESS;
	deserial_info_t *des_if;

	if (deserial_index < 0) {
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);

	if (status < 0 || des_if == NULL) {
		cam_err(" get deserial_%d info error\n", deserial_index);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_deserial_get_link_status(des_if, lock_status);

	return status;
}

int32_t hbn_cam_read_voltage_current_value(camera_handle_t const cam_fd, uint8_t const cmd_type, void *const data)
{
	int32_t status = HBN_STATUS_SUCESS;
	sensor_info_t *sen_if = NULL;

	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	if (hcam == NULL ) {
		cam_err("camera handle is NULL\n");
		return -HBN_STATUS_INVALID_PARAMETER;
	}
	if (hcam->camera_index < 0) {
		cam_err("camera %s eeprom_read not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if (status < 0 || sen_if == NULL) {
		cam_err("camera%d %s get runtime error\n", hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	status = camera_deserial_do_poc_command(sen_if->deserial_info, sen_if->deserial_port, cmd_type, data);
	return status;
}

int32_t hbn_cam_read_channel_state(uint32_t const deserial_index, uint8_t const cmd_type, void *const data)
{

	int32_t status = HBN_STATUS_SUCESS;
	deserial_info_t *des_if;

	if (deserial_index < 0) {
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);

	if (status < 0 || des_if == NULL) {
		cam_err(" get deserial_%d info error\n", deserial_index);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_deserial_do_poc_command(des_if, -1, cmd_type, data);

	return status;
}

int32_t hbn_des_get_errb_status(uint8_t const deserial_index, void *const DesErrbStatus)
{
	int32_t status = HBN_STATUS_SUCESS;
	deserial_info_t *des_if;

	if (deserial_index < 0) {
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);

	if (status < 0 || des_if == NULL) {
		cam_err(" get deserial_%d info error\n", deserial_index);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_deserial_get_errb_status(des_if, DesErrbStatus);

	return status;
}

int32_t hbn_cam_get_errb_status(camera_handle_t const cam_fd, void *const CamErrbStatus)
{
	int32_t status = HBN_STATUS_SUCESS;
	sensor_info_t *sen_if = NULL;

	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	if (hcam == NULL ) {
		cam_err("camera handle is NULL\n");
		return -HBN_STATUS_INVALID_PARAMETER;
	}
	if (hcam->camera_index < 0) {
		cam_err("camera %s eeprom_read not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if (status < 0 || sen_if == NULL) {
		cam_err("camera%d %s get runtime error\n", hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_sensor_get_errb_status(sen_if, CamErrbStatus);

	return status;
}

int32_t
hbn_cam_set_register_value(camera_handle_t const camera_handle,
                           uint16_t const componentId,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;
    camera_handle_st *camera_handle_s = camera_handle_st_by_fd(camera_handle, __func__);

    if (NULL == camera_handle_s) return -HBN_STATUS_INVALID_PARAMETER;
    if (camera_handle_s->camera_index < 0)  return -HBN_STATUS_CAM_NOT_BINDED;

    sensor_info_t *sensor_info = NULL;
    status = camera_run_cam_get(camera_handle_s->camera_index, NULL, NULL, &sensor_info, NULL);
    if (status < 0 || NULL == sensor_info) return -HBN_STATUS_CAM_NOT_INITIALIZED;

    status = camera_write_register(sensor_info, componentId, registerAddr, dataLength, dataBuffer);

    return status;
}

int32_t
hbn_cam_get_register_value(camera_handle_t const camera_handle,
                           uint16_t const componentId,
                           uint16_t const registerAddr,
                           uint16_t const dataLength,
                           uint8_t *const dataBuffer)
{
    int32_t status = HBN_STATUS_SUCESS;
    camera_handle_st *camera_handle_s = camera_handle_st_by_fd(camera_handle, __func__);

    if (NULL == camera_handle_s) return -HBN_STATUS_INVALID_PARAMETER;
    if (camera_handle_s->camera_index < 0)  return -HBN_STATUS_CAM_NOT_BINDED;

    sensor_info_t *sensor_info = NULL;
    status = camera_run_cam_get(camera_handle_s->camera_index, NULL, NULL, &sensor_info, NULL);
    if (status < 0 || NULL == sensor_info) return -HBN_STATUS_CAM_NOT_INITIALIZED;

    status = camera_read_register(sensor_info, componentId, registerAddr, dataLength, dataBuffer);

    return status;
}


int32_t hbn_cam_get_module_error_info(camera_handle_t const cam_fd,
                                     void *const serializerErrorInfo,
                                     void *const sensorErrorInfo,
                                     uint8_t const errorsToRead)
{
	int32_t status = HBN_STATUS_SUCESS;
	sensor_info_t *sen_if = NULL;

	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	if (hcam == NULL ) {
		cam_err("camera handle is NULL\n");
		return -HBN_STATUS_INVALID_PARAMETER;
	}
	if (hcam->camera_index < 0) {
		cam_err("camera %s eeprom_read not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if (status < 0 || sen_if == NULL) {
		cam_err("camera%d %s get runtime error\n", hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_sensor_get_module_error_info(sen_if, serializerErrorInfo, sensorErrorInfo, errorsToRead);

	return status;
}

int32_t hbn_des_get_error_info(uint32_t const index,
                              void *const deserializerErrorInfo,
                              void *const isRemoteError,
                              void *const linkErrorMask)
{
	int32_t status = HBN_STATUS_SUCESS;
	deserial_info_t *des_if;

	if (index < 0) {
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	status = camera_run_des_get(index, NULL, NULL, &des_if, NULL);

	if (status < 0 || des_if == NULL) {
		cam_err(" get deserial_%d info error\n", index);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	status = camera_deserial_get_error_info(des_if, deserializerErrorInfo, isRemoteError, linkErrorMask);

	return status;
}


int32_t hbn_des_get_pin_state(void *const deserializerPinState)
{
	int32_t status = HBN_STATUS_SUCESS;

	status = camera_deserial_get_pin_state(deserializerPinState);

	return status;
}

int32_t hbn_cam_fw_update(camera_handle_t const cam_fd, uint32_t const length, uint8_t *const buffer)
{
    int32_t status = HBN_STATUS_SUCESS;
    sensor_info_t *sen_if = NULL;

    camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
    if (hcam == NULL) {
        cam_err("camera handle is NULL\n");
        return -HBN_STATUS_INVALID_PARAMETER;
    }
    if (hcam->camera_index < 0) {
        cam_err("camera %s fw_update not attach error\n", hcam->cam_config.name);
        return -HBN_STATUS_CAM_NOT_BINDED;
    }

    status = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
    if (status < 0 || sen_if == NULL) {
        cam_err("camera%d %s get runtime error\n", hcam->camera_index, hcam->cam_config.name);
        return -HBN_STATUS_CAM_NOT_INITIALIZED;
    }

    status = camera_sensor_fw_update(sen_if, length, buffer);

    return status;
}