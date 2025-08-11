/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2016 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <ctype.h>
#include <pthread.h>
#include <errno.h>

#include "hb_vin_interface.h"
#include "hb_camera_interface.h"
#include "hbn_vpf_interface.h"
#include "vpf_inter_interface.h"
#include "hb_utils.h"
#include "hb_vpm_common.h"
#include "vpm_pipeline.h"

static camera_handle_t hb_vin_get_camera_handle(int32_t dev_port)
{
	return hbn_camera_get_handle(0, dev_port);
}

int32_t hb_vin_init(uint32_t cfg_index, const char *cfg_file)
{
	int32_t ret;

	if (cfg_file == NULL) {
		vio_err("cfg file is null!\n");
		return -HB_VIO_CAM_CFG_FILE_NULL;
	}

	ret = hbn_camera_init_cfg(cfg_file);
	if (ret < 0) {
		vio_err("vin hbn_camera_init_cfg failed!\n");
		return -HB_VIO_CAM_INIT_FAIL;
	}
	return ret;
}

int32_t hb_vin_deinit(uint32_t cfg_index)
{
	int32_t ret;
	ret = hbn_camera_init_cfg(NULL);
	if (ret < 0) {
		vio_err("vin hb_vin_deinit failed!\n");
		return -HB_VIO_CAM_DEINIT_FAIL;
	}
	return ret;
}

int32_t hb_vin_start(uint32_t port)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_start(cam_fd);
	if (ret < 0) {
		vio_err("vin hbn_camera_start failed!\n");
		return -HB_VIO_VIN_START_FAIL;
	}
	vio_log("vin hbn_camera_start done\n");
	return 0;
}

int32_t hb_vin_stop(uint32_t port)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_stop(cam_fd);
	if (ret < 0) {
		vio_err("vin hbn_camera_stop failed!\n");
		return -HB_VIO_VIN_STOP_FAIL;
	}
	vio_log("vin hbn_camera_stop done\n");
	return 0;
}

int32_t hb_vin_ipi_reset(uint32_t entry_num, uint32_t ipi_index, uint32_t enable)
{ //ret = hbn_vnode_set_attr_ex(vnode_fd, &set);
	vio_err("not support api function");
	return -HB_VIO_NOT_SUPPORT_FUNC;
}

int32_t hb_vin_get_fps(uint32_t port, uint32_t *fps)
{
	vio_err("not support api function");
	return -HB_VIO_NOT_SUPPORT_FUNC;
}

int32_t hb_vin_i2c_read(uint32_t port, uint32_t reg_addr)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd < 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_read_register(cam_fd, CAMERA_SENSOR_REG, reg_addr);
	if (ret < 0) {
		vio_err("vin hbn_camera_read_register failed!\n");
		return -HB_VIO_CAM_RAED_I2C_FAIL;
	}
	vio_log("hbn_camera_read_register success,cam fd = %ld\n", cam_fd);
	return ret;
}

int32_t hb_vin_i2c_write(uint32_t port, uint32_t reg_addr, uint16_t value)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd < 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_write_register(cam_fd, CAMERA_SENSOR_REG, reg_addr, value);
	if (ret < 0) {
		vio_err("vin hbn_camera_write_register failed!\n");
		return -HB_VIO_CAM_WRITE_I2C_FAIL;
	}
	vio_log("hbn_camera_write_register success,cam fd = %ld\n", cam_fd);
	return ret;
}

int32_t hb_vin_i2c_block_read(uint32_t port, uint32_t subdev, uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd < 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
	//coverity[ARRAY_VS_SINGLETON : SUPPRESS]
	ret = hbn_camera_read_registers(cam_fd, (camera_reg_type_t)subdev, &reg_addr, (uint32_t *)buffer, 0u, size);
	if (ret < 0) {
		vio_err("vin hbn_camera_read_registers failed!\n");
		return -HB_VIO_CAM_RAED_I2C_FAIL;
	}
	vio_log("hbn_camera_read_registers success,cam fd = %ld\n", cam_fd);
	return ret;
}

int32_t hb_vin_i2c_block_write(uint32_t port, uint32_t subdev, uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd < 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
	//coverity[ARRAY_VS_SINGLETON : SUPPRESS]
	ret = hbn_camera_write_registers(cam_fd, (camera_reg_type_t)subdev, &reg_addr, (uint32_t *)buffer, NULL, 0u, size);
	if (ret < 0) {
		vio_err("vin hbn_camera_write_registers failed!\n");
		return -HB_VIO_CAM_RAED_I2C_FAIL;
	}
	vio_log("hbn_camera_write_registers success,cam fd = %ld\n", cam_fd);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t hb_vin_set_fps_ctrl(uint32_t port, uint32_t skip_frame, uint32_t in_fps, uint32_t out_fps)
{
	hb_vio_pipeline_t *pipeline;
	vin_attr_ex_t vin_attr_ex = {0};
	hbn_vnode_handle_t vin_vnode_fd = 0;

	pipeline = g_pipeline[port];
	if (port >= HB_VIO_PIPELINE_MAX || pipeline == NULL || pipeline->vin_entity == NULL) {
		vio_err("%s pipeline or entity is null!\n", __func__);
		return -HB_VIO_CAM_CFG_FILE_NULL;
	}

	vin_vnode_fd = pipeline->vin_entity->vin_vnode_fd;

	if (skip_frame == (uint32_t)CIM_IN_RATIO_SKIP) {
		vin_attr_ex.fps_ctrl.in_fps = in_fps;
		vin_attr_ex.fps_ctrl.out_fps = out_fps;
		vin_attr_ex.fps_ctrl.skip_mode = CIM_IN_RATIO_SKIP;
	} else if (skip_frame == (uint32_t)CIM_HW_SKIP) {
		vin_attr_ex.fps_ctrl.hw_extract_m = in_fps;
		vin_attr_ex.fps_ctrl.hw_extract_n = out_fps;
		vin_attr_ex.fps_ctrl.skip_mode = CIM_HW_SKIP;
	} else if (skip_frame == (uint32_t)CIM_DISABLE_SKIP) {
		vin_attr_ex.fps_ctrl.skip_mode = CIM_DISABLE_SKIP;
	} else {
		vio_err("not support this skip mode %d\n", skip_frame);
		return -HB_VIO_NOT_SUPPORT_FUNC;
	}

	vin_attr_ex.ex_attr_type = VIN_DYNAMIC_FPS_CTRL;

	return hbn_vnode_set_attr_ex(vin_vnode_fd, &vin_attr_ex);
}


//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t hb_vin_set_lpwm_ctrl(uint32_t port, uint32_t lpwn_chn, lpwm_dynamic_t *lpwm_dynamic_attr)
{
	hb_vio_pipeline_t *pipeline;
	vin_attr_ex_t vin_attr_ex = {0};
	hbn_vnode_handle_t vin_vnode_fd = 0;

	pipeline = g_pipeline[port];
	if (port >= HB_VIO_PIPELINE_MAX || pipeline == NULL || pipeline->vin_entity == NULL) {
		vio_err("%s pipeline or entity is null!\n", __func__);
		return -HB_VIO_CAM_CFG_FILE_NULL;
	}

	vin_vnode_fd = pipeline->vin_entity->vin_vnode_fd;

	vin_attr_ex.dynamic_fps_attr.lpwn_chn = lpwn_chn;
	vin_attr_ex.dynamic_fps_attr.offset = lpwm_dynamic_attr->offset;
	vin_attr_ex.dynamic_fps_attr.duty_time = lpwm_dynamic_attr->duty_time;
	vin_attr_ex.dynamic_fps_attr.period = lpwm_dynamic_attr->period;
	vin_attr_ex.dynamic_fps_attr.trigger_source = lpwm_dynamic_attr->trigger_source;
	vin_attr_ex.dynamic_fps_attr.trigger_mode = lpwm_dynamic_attr->trigger_mode;

	vin_attr_ex.ex_attr_type = VIN_DYNAMIC_LPWM_TRIGGER_SOURCE;
	vio_err("%s pipeline or entity is null port = %d!\n", __func__, port);

	return hbn_vnode_set_attr_ex(vin_vnode_fd, &vin_attr_ex);
}


int32_t hb_vin_get_stat_info(uint32_t port, struct vio_statinfo *info)
{
	vio_err("not support api function");
	return -HB_VIO_NOT_SUPPORT_FUNC;
}

int32_t hb_vin_dynamic_switch_fps(uint32_t port, uint32_t fps)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_change_fps(cam_fd, (int32_t)fps);
	if (ret < 0) {
		vio_err("hbn_camera_change_fps failed!\n");
		return -HB_VIO_CAM_CHANGE_FPS_FAIL;
	}
	return ret;
}

int32_t hb_vin_reset(uint32_t port)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_reset(cam_fd);
	if (ret < 0) {
		vio_err("vin hbn_camera_reset failed!\n");
		return -HB_VIO_CAM_RESET_FAIL;
	}
	vio_log("hbn_camera_reset success,cam fd = %ld\n", cam_fd);
	return ret;
}

int32_t hb_vin_get_sns_info(uint32_t port, cam_parameter_t *sp, uint8_t type)
{
	int32_t ret;
	camera_handle_t cam_fd;
	if (sp == NULL) {
		vio_err("Port %u, sp is null\n", port);
		return -HB_VIO_NULL_POINTER;
	}
	if (type != (uint8_t)CAMERA_SENSOR_PARAM && type != (uint8_t)CAMERA_EEPROM_INTRI_PARAM && type != (uint8_t)CAMERA_EEPROM_FULL_PARAM) {
		vio_err("Port %u, type %d, is invalid\n", port, type);
		return -HB_VIO_INVALID_DATATYPE;
	}

	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		cam_fd = (camera_handle_t) port;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hbn_camera_get_sns_info(cam_fd, type, sp);
	if (ret < 0) {
		vio_err("vin hbn_camera_get_sns_info failed!\n");
		return -HB_VIO_CAM_GET_SNS_FAIL;
	}
	vio_log("hbn_camera_get_sns_info success,cam fd = %ld\n", cam_fd);
	return ret;
}

int32_t hb_vin_get_status(uint32_t port, camera_staus_t *info)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_get_status(cam_fd, info);
	if (ret < 0) {
		vio_err("hbn_camera_get_status failed!\n");
		return -HB_VIO_CAM_GET_STATUS_FAIL;
	}

	return ret;
}

int32_t hb_vin_parse_embed_data(uint32_t port, char *embed_raw, struct embed_data_info_s *embed_info)
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_parse_emb(cam_fd, embed_raw, embed_info);
	if (ret < 0) {
		vio_err("hbn_camera_parse_emb failed!\n");
		return -HB_VIO_CAM_PARSE_EMB_FAIL;
	}
	return ret;
}

int32_t hb_vin_set_event_callback(uint32_t port, void (*event_callback)(cam_event_t *fault_info))
{
	int32_t ret;
	camera_handle_t cam_fd;
	cam_fd = hb_vin_get_camera_handle((int32_t)port);
	if (cam_fd <= 0) {
		vio_err("hbn_camera_get_handle failed!\n");
		return -HB_VIO_GET_CAMERA_HANDLE_FAIL;
	}
	ret = hbn_camera_set_event_callback(cam_fd, event_callback);
	if (ret < 0) {
		vio_err("hbn_camera_set_event_callback failed!\n");
		ret = -HB_VIO_CAM_SET_CALLBACK_FAIL;
	}
	return ret;
}
