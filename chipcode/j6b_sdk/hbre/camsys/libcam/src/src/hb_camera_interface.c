//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file hbn_camera_interface.c
 *
 * @NO{S10E02C01}
 * @ASIL{B}
 */

#define pr_mod	"camera_if"

#include <string.h>
#include <stdlib.h>

#include "hb_camera_interface.h"
#include "hb_deserial_interface.h"
#include "hb_txser_interface.h"
#include "hb_camera_error.h"

#include "camera_json.h"
#include "camera_env.h"
#include "camera_log.h"
#include "camera_sys.h"

#include "cam_config.h"
#include "cam_runtime.h"
#include "cam_vpf.h"
#include "cam_sensor_lib.h"
#include "cam_calib_lib.h"
#include "cam_deserial_lib.h"
#include "cam_poc_lib.h"
#include "cam_debug.h"

/**
 * @var g_camera_attach_state_names
 * global name string of camera attach state
 */
static const char *g_camera_attach_state_names[] = CAMERA_ATTACH_STATE_NAMES;

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief check mipi config struct if full with end_flag
 *
 * @param[in] mipi_config: the mipi config struct to check
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mipi_config_full_check(mipi_config_t *mipi_config)
{
	mipi_bypass_t *bypass;

	if (mipi_config == NULL)
		return RET_OK;
	if (mipi_config->end_flag != MIPI_CONFIG_END_FLAG) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("mipi_config end_flag 0x%x not match error\n",
				mipi_config->end_flag);
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		} else {
			if (mipi_config->end_flag != 0U) {
				cam_warn("mipi_config end_flag 0x%x not match\n",
					mipi_config->end_flag);
			}
		}
	}
	bypass = mipi_config->bypass;
	if (bypass == NULL)
		return RET_OK;
	if (bypass->end_flag != MIPI_BYPASS_END_FLAG) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("mipi_bypass end_flag 0x%x not match error\n",
				bypass->end_flag);
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		} else {
			if (bypass->end_flag != 0U) {
				cam_warn("mipi_bypass end_flag 0x%x not match\n",
					bypass->end_flag);
			}
		}
	}

	return RET_OK;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief check camera config struct if full with end_flag
 *
 * @param[in] cam_config: the camera config struct to check
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_config_full_check(camera_config_t *cam_config)
{
	int32_t ret;

	if (cam_config->end_flag != CAMERA_CONFIG_END_FLAG) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("cam_config end_flag 0x%x not match error\n",
				cam_config->end_flag);
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		} else {
			if (cam_config->end_flag != 0U) {
				cam_warn("cam_config end_flag 0x%x not match\n",
					cam_config->end_flag);
			}
		}
	}
	ret = mipi_config_full_check(cam_config->mipi_cfg);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hbn_camera_create(camera_config_t *cam_config, camera_handle_t *cam_fd)
{
	int32_t ret = RET_OK;
	camera_handle_head_t *head;
	camera_handle_st *hcam;
	const char *cname;
	const char *calib_lname = NULL, *calib_version = NULL;

	/* params check */
	if ((cam_config == NULL) || (cam_fd == NULL)) {
		ret = -HBN_STATUS_CAM_INVALID_NULL_PTR;
		cam_err("cam_config %p cam_fd %p invalid error %d\n", cam_config, cam_fd, ret);
		return ret;
	}
	cname = cam_config->name;
	cam_dbg("create camera %s\n", cname);

	/* config check */
	ret = camera_config_full_check(cam_config);
	if (ret < 0) {
		cam_err("create %s cam_config full check error %d\n", cname, ret);
		return ret;
	}
	/* handle malloc */
	head = camera_handle_malloc(CAM_HANDLE_CAMERA, cam_config->sensor_param);
	if (head == NULL) {
		ret = -HBN_STATUS_CAM_NOMEM;
		cam_err("create %s handle malloc error %d\n", cname, ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	hcam = CAMERA_HANDLE_ST(head);
	camera_debug_init(hcam);
	camera_debug_hcall_rti(hcam, "create");
	/* sensor lib pre process */
	ret = camera_module_lib_pre(cname, CAM_MODULE_SENSOR, &hcam->sensor_lib);
	if (ret < 0) {
		camera_debug_deinit(hcam);
		camera_handle_free(head);
		cam_err("create %s lib pre error %d\n", cname, ret);
		return ret;
	}
	/* sensor config check */
	ret = camera_sensor_config_check(&hcam->sensor_lib, cam_config);
	if (ret < 0) {
		cam_err("create %s check %s error %d\n", cname, hcam->sensor_lib.so_name, ret);
		camera_module_lib_post(&hcam->sensor_lib);
		camera_debug_deinit(hcam);
		camera_handle_free(head);
		return ret;
	}
	/* sensor config store */
	memcpy(&hcam->cam_config, cam_config, sizeof(camera_config_t));
	if (cam_config->mipi_cfg != NULL) {
		/* copy mipi_cfg if need */
		memcpy(&hcam->mipi_config, cam_config->mipi_cfg, sizeof(mipi_config_t));
		hcam->cam_config.mipi_cfg = &hcam->mipi_config;
		if (cam_config->mipi_cfg->bypass != NULL) {
			/* copy mipi bypass config if need */
			memcpy(&hcam->mipi_bypass, cam_config->mipi_cfg->bypass, sizeof(mipi_bypass_t));
			hcam->cam_config.mipi_cfg->bypass = &hcam->mipi_bypass;
		}
	}
	if (cam_config->sensor_param != NULL)
		hcam->cam_config.sensor_param = hcam->head.param_buffer;
	calib_lname = camera_sensor_config_calib_lname(hcam);
	if (calib_lname != NULL) {
		ret = camera_module_lib_pre(calib_lname, CAM_MODULE_CALIB, &hcam->calib_lib);
		if (ret < 0) {
			cam_err("create %s calib %s lib pre error %d\n",
				cname, calib_lname, ret);
			camera_module_lib_post(&hcam->sensor_lib);
			camera_debug_deinit(hcam);
			camera_handle_free(head);
			return ret;
		}
		calib_version = camera_sensor_config_calib_version(hcam);
		ret = camera_calib_config_check(&hcam->calib_lib, calib_version);
		if (ret < 0) {
			cam_err("create %s calib check %s error %d\n",
				hcam->calib_lib.so_name, calib_version, ret);
			camera_module_lib_post(&hcam->calib_lib);
			camera_module_lib_post(&hcam->sensor_lib);
			camera_debug_deinit(hcam);
			camera_handle_free(head);
			return ret;
		}
	}
	/* create as invalid index */
	hcam->camera_index = CAM_HANDLE_INDEX_INVALID;
	/* done */
	*cam_fd = CAMERA_HANDLE_T(hcam);
	cam_info("create %d: camera %s %s fd 0x%llx\n", head->id, cam_config->name,
		(calib_lname != NULL) ? calib_lname : "as", head->fd);

	camera_debug_hcall_rto(hcam, "create");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_destroy(camera_handle_t cam_fd)
{
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(hcam, "destroy");

	/* auto detach */
	switch (hcam->attach_state) {
	case CAM_ATTACH_DES_VIN:
	case CAM_ATTACH_DESERIAL:
		(void)hbn_camera_detach_from_deserial(cam_fd);
		break;
	case CAM_ATTACH_VIN:
		(void)hbn_camera_detach_from_vin(cam_fd);
		break;
	default:
		cam_dbg("default : status\n");
		break;
	}
	/* calib lib post process */
	if (camera_sensor_config_calib_lname(hcam) != NULL)
		camera_module_lib_post(&hcam->calib_lib);
	/* sensor lib post process */
	camera_module_lib_post(&hcam->sensor_lib);
	/* show done */
	cam_dbg("destroy %d: %s\n", hcam->head.id, hcam->cam_config.name);
	camera_debug_hcall_rto(hcam, "destroy");
	/* hadle free */
	camera_debug_deinit(hcam);
	camera_handle_free(&hcam->head);

	return RET_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_camera_attach_to_vin(camera_handle_t cam_fd, vpf_handle_t vin_fd)
{
	int32_t ret = RET_OK;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	const char *cam_name, *attach_name;
	int32_t cam_index;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (vin_fd == 0L)
		return -HBN_STATUS_CAM_INVALID_FLOW;
	camera_debug_hcall_rti(hcam, "attach_vin");

	cam_name = (const char *)(hcam->cam_config.name);
	cam_index = hcam->camera_index;
	attach_name = g_camera_attach_state_names[hcam->attach_state];
	switch (hcam->attach_state) {
	case CAM_ATTACH_DEFAULT:
		cam_dbg("camera %s attached to %s vin 0x%llx\n",
			cam_name, attach_name, vin_fd);
		ret = camera_attach_to_vin(hcam, vin_fd);
		cam_index = hcam->camera_index;
		attach_name = g_camera_attach_state_names[hcam->attach_state];
		if (ret < 0)
			cam_err("camera%d %s attach to vin 0x%llx error %d\n",
				cam_index, cam_name, vin_fd, ret);
		else
			cam_info("camera%d %s attach to vin 0x%llx as %s done\n",
				cam_index, cam_name, vin_fd, attach_name);
		break;
	case CAM_ATTACH_VIN:
		if (hcam->vin_handle == vin_fd) {
			cam_warn("camera%d %s has attached to %s 0x%llx ignore\n",
				cam_index, cam_name, attach_name, vin_fd);
		} else {
			cam_err("camera%d %s has attached to %s 0x%llx error\n",
					cam_index, cam_name, attach_name, hcam->vin_handle);
			ret = -HBN_STATUS_CAM_FLOW_EXIST;
		}
		break;
	case CAM_ATTACH_DESERIAL:
		if (hcam->des_handle != NULL) {
			cam_err("camera %s has attached to %s %s error\n",
				cam_name, attach_name, hcam->des_handle->des_config.name);
			ret = -HBN_STATUS_CAM_ALREADY_BINDED;
		} else {
			cam_err("camera %s attach state %s error\n",
				cam_name, attach_name);
			ret = -HBN_STATUS_CAM_NOT_PERM;
		}
		break;
	case CAM_ATTACH_DES_VIN:
		cam_err("camera%d %s has attached to %s %s 0x%llx error\n",
			cam_index, cam_name, attach_name,
			(hcam->des_handle != NULL) ? hcam->des_handle->des_config.name : "unknown", hcam->vin_handle);
		ret = -HBN_STATUS_CAM_ALREADY_BINDED;
		break;
	case CAM_ATTACH_INVALID:
	default:
		attach_name = g_camera_attach_state_names[CAM_ATTACH_INVALID];
		cam_err("camera%d %s attach state %s error\n",
			cam_index, cam_name, attach_name);
		ret = -HBN_STATUS_CAM_NOT_SUPPORT;
		break;
	}

	camera_debug_hcall_rto(hcam, "attach_vin");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_detach_from_vin(camera_handle_t cam_fd)
{
	int32_t ret = RET_OK;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	const char *cam_name, *attach_name;
	int32_t cam_index;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(hcam, "detach_vin");

	cam_name = (const char *)(hcam->cam_config.name);
	cam_index = hcam->camera_index;
	attach_name = g_camera_attach_state_names[hcam->attach_state];
	switch (hcam->attach_state) {
	case CAM_ATTACH_DEFAULT:
		cam_warn("camera%d %s not attched ignore\n", cam_index, cam_name);
		break;
	case CAM_ATTACH_VIN:
		cam_dbg("camera%d %s detach from vin 0x%llx\n",
			cam_index, cam_name, hcam->vin_handle);
		ret = camera_detach_from_vin(hcam);
		attach_name = g_camera_attach_state_names[hcam->attach_state];
		if (ret < 0)
			cam_err("camera%d %s detach from vin 0x%llx error %d\n",
				cam_index, cam_name, hcam->vin_handle, ret);
		else
			cam_info("camera%d %s detach from vin 0x%llx as %s done\n",
				cam_index, cam_name, hcam->vin_handle, attach_name);
		break;
	case CAM_ATTACH_DESERIAL:
		cam_err("camera%d %s has attached to %s %serror\n",
			cam_index, cam_name, attach_name,
			(hcam->des_handle != NULL) ? hcam->des_handle->des_config.name : "unknown");
		break;
	case CAM_ATTACH_DES_VIN:
		cam_err("camera%d %s has attached to %s %s 0x%llx error\n",
			cam_index, cam_name, attach_name,
			(hcam->des_handle != NULL) ? hcam->des_handle->des_config.name : "unknown", hcam->vin_handle);
		break;
	case CAM_ATTACH_INVALID:
	default:
		attach_name = g_camera_attach_state_names[CAM_ATTACH_INVALID];
		cam_err("camera%d %s attach state %s error\n",
			cam_index, cam_name, attach_name);
		ret = -HBN_STATUS_CAM_NOT_SUPPORT;
		break;
	}

	camera_debug_hcall_rto(hcam, "detach_vin");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_camera_attach_to_deserial(camera_handle_t cam_fd, deserial_handle_t des_fd, camera_des_link_t link)
{
	int32_t ret = RET_OK;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	deserial_handle_st *hdes = deserial_handle_st_by_fd(des_fd, __func__);
	const char *cam_name, *des_name, *attach_name;
	int32_t cam_index;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (hdes == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((DESERIAL_HANDLE_TCHECK(des_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (link >= CAMERA_DES_LINKMAX) {
		cam_err("link %d over range 0~%d error\n", (uint32_t)link, (uint32_t)CAMERA_DES_LINKMAX - 1u);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}
	camera_debug_hcall_rti(hcam, "attach_des");
	cam_name = (const char *)(hcam->cam_config.name);
	des_name = (const char *)(hdes->des_config.name);
	cam_index = hcam->camera_index;
	attach_name = g_camera_attach_state_names[hcam->attach_state];

	switch (hcam->attach_state) {
	case CAM_ATTACH_DEFAULT:
		cam_dbg("camera %s attach to %s link %d\n", cam_name, des_name, link);
		ret = camera_attach_to_deserial(hcam, hdes, link);
		cam_index = hcam->camera_index;
		attach_name = g_camera_attach_state_names[hcam->attach_state];
		if (ret < 0)
			cam_err("camera %s attach to %s link %d error %d\n",
				cam_name, des_name, link, ret);
		else if (hcam->attach_state == CAM_ATTACH_DES_VIN)
			cam_info("camera%d %s attached to %s link %d vin 0x%llx as %s done\n",
				cam_index, cam_name, des_name, link, hcam->vin_handle, attach_name);
		else
			cam_info("camera %s attached to %s link %d as %s done\n",
				cam_name, des_name, link, attach_name);
		break;
	case CAM_ATTACH_VIN:
		cam_err("camera%d %s has attached to %s 0x%llx error\n",
			cam_index, cam_name, attach_name, hcam->vin_handle);
		ret = -HBN_STATUS_CAM_ALREADY_BINDED;
		break;
	case CAM_ATTACH_DESERIAL:
		if (hcam->des_handle == hdes) {
			cam_warn("camera%d %s has attached to %s %s ignore\n",
				cam_index, cam_name, attach_name, des_name);
		} else if (hcam->des_handle != NULL) {
			cam_err("camera%d %s has attached to %s %s error\n",
				cam_index, cam_name, attach_name, hcam->des_handle->des_config.name);
			ret = -HBN_STATUS_CAM_ALREADY_BINDED;
		} else {
			cam_err("camera%d %s attach state %s error\n",
				cam_index, cam_name, attach_name);
			ret = -HBN_STATUS_CAM_NOT_PERM;
		}
		break;
	case CAM_ATTACH_DES_VIN:
		cam_err("camera%d %s has attached to %s %s 0x%llx error\n",
			cam_index, cam_name, attach_name,
			(hcam->des_handle != NULL) ? hcam->des_handle->des_config.name : "unknown", hcam->vin_handle);
		ret = -HBN_STATUS_CAM_ALREADY_BINDED;
		break;
	case CAM_ATTACH_INVALID:
	default:
		attach_name = g_camera_attach_state_names[CAM_ATTACH_INVALID];
		cam_err("camera%d %s attach state %s error\n",
			cam_index, cam_name, attach_name);
		ret = -HBN_STATUS_CAM_NOT_SUPPORT;
		break;
	}

	camera_debug_hcall_rto(hcam, "attach_des");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
int32_t hbn_camera_detach_from_deserial(camera_handle_t cam_fd)
{
	int32_t ret = RET_OK;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	deserial_handle_st *hdes;
	const char *cam_name, *des_name, *attach_name;
	int32_t cam_index, des_link;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(hcam, "detach_des");
	cam_name = (const char *)(hcam->cam_config.name);
	cam_index = hcam->camera_index;
	des_link = hcam->deserial_link;
	attach_name = g_camera_attach_state_names[hcam->attach_state];

	switch (hcam->attach_state) {
	case CAM_ATTACH_DEFAULT:
		cam_warn("camera%d %s not attched ignore\n", cam_index, cam_name);
		break;
	case CAM_ATTACH_VIN:
		cam_err("camera%d %s has attached to %s 0x%llx error\n",
			cam_index, cam_name, attach_name, hcam->vin_handle);
		ret = -HBN_STATUS_CAM_ALREADY_BINDED;
		break;
	case CAM_ATTACH_DESERIAL:
	case CAM_ATTACH_DES_VIN:
		hdes = hcam->des_handle;
		if (hdes == NULL) {
			cam_info("camera%d %s detach des handle wrong\n",
				cam_index, cam_name);
			ret = -HBN_STATUS_CAM_NOT_BINDED;
			break;
		}
		des_name = (const char *)(hdes->des_config.name);
		cam_dbg("camera%d %s detach from %s link %d\n",
			cam_index, cam_name, des_name, des_link);
		ret = camera_detach_from_deserial(hcam);
		attach_name = g_camera_attach_state_names[hcam->attach_state];
		if (ret < 0)
			cam_err("camera%d %s detach from %s link %d error %d\n",
				cam_index, cam_name, des_name, des_link, ret);
		else
			cam_info("camera%d %s detach from %s link %d as %s done\n",
				cam_index, cam_name, des_name, des_link, attach_name);
		break;
	case CAM_ATTACH_INVALID:
	default:
		attach_name = g_camera_attach_state_names[CAM_ATTACH_INVALID];
		cam_err("camera%d %s attach state %s error\n",
			cam_index, cam_name, attach_name);
		ret = -HBN_STATUS_CAM_NOT_SUPPORT;
		break;
	}

	camera_debug_hcall_rto(hcam, "detach_des");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_start(camera_handle_t cam_fd)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(hcam, "cam_start");
	if (hcam->camera_index < 0) {
		cam_err("camera %s start not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s start runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	camera_handle_lock(hcam);
	ret = camera_sensor_pre_start(sen_if);
	if (ret < 0)
		cam_warn("camera%d %s pre start ret %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);
	ret = camera_sensor_start(sen_if);
	camera_handle_unlock(hcam);
	if (ret < 0)
		cam_err("camera%d %s start error %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);

	camera_debug_hcall_rto(hcam, "cam_start");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_stop(camera_handle_t cam_fd)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(hcam, "cam_stop");
	if (hcam->camera_index < 0) {
		cam_err("camera %s stop not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s stop runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	camera_handle_lock(hcam);
	ret = camera_sensor_wait_fe(sen_if);
	if (ret < 0)
		cam_warn("camera%d %s wait fe ret %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);
	ret = camera_sensor_stop(sen_if);
	camera_handle_unlock(hcam);
	if (ret < 0)
		cam_err("camera%d %s stop error %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);

	camera_debug_hcall_rto(hcam, "cam_stop");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_reset(camera_handle_t cam_fd)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);
	ret = camera_run_reset(hcam);
	if (ret < 0)
		cam_err("camera %s reset error %d\n",
			hcam->cam_config.name, ret);

	camera_debug_hcall_ro(hcam);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_change_fps(camera_handle_t cam_fd, int32_t fps)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);
	if (hcam->camera_index < 0) {
		cam_err("camera %s change_fps not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s change_fps runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_dynamic_switch_fps(sen_if, fps);
	if (ret < 0)
		cam_err("camera%d %s change_fps %d error %d\n",
			hcam->camera_index, hcam->cam_config.name, fps, ret);

	camera_debug_hcall_ro(hcam);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_read_register(camera_handle_t cam_fd, camera_reg_type_t type, uint32_t reg_addr)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);

	if (hcam->camera_index < 0) {
		cam_err("camera %s read_register not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s read_register runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_read_register(sen_if, type, reg_addr);
	if (ret < 0)
		cam_err("camera%d %s read_register %d 0x%x error %d\n",
			hcam->camera_index, hcam->cam_config.name, type, reg_addr, ret);

	camera_debug_hcall_ro(hcam);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_write_register(camera_handle_t cam_fd, camera_reg_type_t type, uint32_t reg_addr, uint32_t reg_value)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);

	if (hcam->camera_index < 0) {
		cam_err("camera %s write_register not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s write_register runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_write_register(sen_if, type, reg_addr, reg_value);
	if (ret < 0)
		cam_err("camera%d %s write_register %d 0x%x=0x%x error %d\n",
			hcam->camera_index, hcam->cam_config.name, type, reg_addr, reg_value, ret);

	camera_debug_hcall_ro(hcam);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_read_registers(camera_handle_t cam_fd, camera_reg_type_t type, uint32_t *reg_addr,
		uint32_t *reg_value, uint32_t size_addr, uint32_t size_value)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if ((reg_addr == NULL) || (reg_value == NULL)) {
		cam_err("camera read_registers reg_addr %p reg_value %p invalid\n", reg_addr, reg_value);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	camera_debug_hcall_ri(hcam);

	if (hcam->camera_index < 0) {
		cam_err("camera %s read_registers not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s read_registers runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_read_registers(sen_if, type, reg_addr, reg_value, size_addr, size_value);
	if (ret < 0)
		cam_err("camera%d %s read_registers %d 0x%x %d/%d error %d\n",
			hcam->camera_index, hcam->cam_config.name, type, *reg_addr,
			size_addr, size_value, ret);

	camera_debug_hcall_ro(hcam);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_write_registers(camera_handle_t cam_fd, camera_reg_type_t type, uint32_t *reg_addr,
		uint32_t *reg_value, uint32_t *reg_hist, uint32_t size_addr, uint32_t size_value)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if ((reg_addr == NULL) || (reg_value == NULL)) {
		cam_err("camera write_registers reg_addr %p reg_value %p invalid\n", reg_addr, reg_value);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	camera_debug_hcall_ri(hcam);

	if (hcam->camera_index < 0) {
		cam_err("camera %s write_registers not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s write_registers runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_write_registers(sen_if, type, reg_addr, reg_value, reg_hist, size_addr, size_value);

	if (ret < 0)
		cam_err("camera%d %s write_registers %d 0x%x=0x%x%s %d/%d error %d\n",
			hcam->camera_index, hcam->cam_config.name, type, *reg_addr, *reg_value,
			(reg_hist != NULL) ? " hist" : "",size_addr, size_value, ret);

	camera_debug_hcall_ro(hcam);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_parse_emb(camera_handle_t cam_fd, char* embed_raw, embed_data_info_t *embed_info)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);
	if (hcam->camera_index < 0) {
		cam_err("camera %s parse_emb not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	if ((embed_raw == NULL) || (embed_info == NULL)) {
		cam_err("camera%d %s parse_emb embed_raw %p embed_info %p invalid error\n",
			hcam->camera_index, hcam->cam_config.name, embed_raw, embed_info);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s parse_emb runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_parse_embed_data(sen_if, embed_raw, embed_info);
	if (ret < 0)
		cam_err("camera%d %s parse_emb error %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);

	camera_debug_hcall_ro(hcam);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_update_ae_info(camera_handle_t cam_fd, camera_ae_info_t *ae_info)
{
	int32_t ret;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);
	if (hcam->camera_index < 0) {
		cam_err("camera %s update_ae_info not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	if (ae_info == NULL) {
		cam_err("camera%d %s update_ae_info %p invalid error\n",
			hcam->camera_index, hcam->cam_config.name, ae_info);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s update_ae_info runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_sensor_update_ae_info(sen_if, ae_info);
	if (ret < 0)
		cam_err("camera%d %s update_ae_info error %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);

	camera_debug_hcall_ro(hcam);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_camera_get_sns_info(camera_handle_t cam_fd, camera_param_type_t type, cam_parameter_t *sp)
{
	int32_t ret, camera_index;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;

	if (sp == NULL) {
		cam_err("camera 0x%llx get_sns_info type %d sp invalid error\n", cam_fd, type);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	if (hcam == NULL) {
		camera_index = (int32_t)cam_fd;
		if ((camera_index < 0) || (camera_index >= (int32_t)CAM_CONFIG_CAMERA_MAX)) {
			cam_err("camera get_sns_info not attach and index error\n");
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		}
		camera_debug_call_cami((uint32_t)camera_index);
		cam_info("get sns info without initing for camera_index %d\n", camera_index);
		ret = camera_sensor_get_sensor_info_from_driver(camera_index, sp);
		if (ret < 0) {
			cam_err("camera%d get_sensor_info_from_driver %d error %d\n",
				camera_index, type, ret);
			return ret;
		}
		camera_debug_call_camo((uint32_t)camera_index);
	} else {
		camera_debug_hcall_ri(hcam);
		if (hcam->camera_index < 0) {
			cam_err("camera %s get_sns_info not attach error\n", hcam->cam_config.name);
			return -HBN_STATUS_CAM_NOT_BINDED;
		}
		ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
		if ((ret < 0) || (sen_if == NULL)) {
			if (sen_if == NULL) {
				cam_err("camera%d %s get_status runtime error\n",
					hcam->camera_index, hcam->cam_config.name);
				return -HBN_STATUS_CAM_NOT_INITIALIZED;
			} else {
				cam_info("camera%d %s get sns info before attach from driver\n",
					hcam->camera_index, hcam->cam_config.name);
				ret = camera_sensor_get_sensor_info_from_driver(hcam->camera_index, sp);
				if (ret < 0)
					cam_err("camera%d %s get_sns_info from driver %d error %d\n",
						hcam->camera_index, hcam->cam_config.name, type, ret);
			}
		} else {
			cam_info("camera%d %s get sns info after attach\n",
				hcam->camera_index, hcam->cam_config.name);
			if (sen_if->iparam_mode != 0 || type == CAMERA_SENSOR_PARAM) {
				ret = camera_sensor_get_sensor_info(sen_if, type, sp);
				if (ret < 0)
					cam_err("camera%d %s get_sns_info %d error %d\n",
						hcam->camera_index, hcam->cam_config.name, type, ret);
			} else {
				ret = camera_sensor_get_sensor_info_from_driver(hcam->camera_index, sp);
				if (ret < 0)
					cam_err("camera%d %s get_sns_info from driver %d error %d\n",
						hcam->camera_index, hcam->cam_config.name, type, ret);
			}
		}
		if (ret == 0)
			camera_debug_hcall_ro(hcam);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_camera_get_status(camera_handle_t cam_fd, camera_staus_t *status)
{
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;
	int32_t ret, good = 0;
#if defined CAM_DIAG || defined CAM_RECOV
	camera_global_config_t *gcfg = camera_g_cfg();
#endif

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);
	if (hcam->camera_index < 0) {
		cam_err("camera %s get_status not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	if (status == NULL) {
		cam_err("camera%d %s get_status status %p invalid error\n",
			hcam->camera_index, hcam->cam_config.name, status);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	ret = camera_run_cam_get(hcam->camera_index, &good, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s get_status runtime error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	memset(status, 0, sizeof(camera_staus_t));
	status->inited = ((good != 0) && (camera_sensor_is_inited(sen_if) != 0)) ? 1U : 0U;
	status->started = ((status->inited != 0U) && (camera_sensor_is_started(sen_if) != 0)) ? 1U : 0U;
#ifdef CAM_DIAG
	if ((gcfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		status->diag_enable = 1U;
#endif
#ifdef CAM_RECOV
	if (gcfg->recov_enable != 0U) {
		status->recov_enable = gcfg->recov_enable;
		(void)cam_recov_status(hcam->camera_index, &status->link_status, &status->recoving);
	}
#endif

	camera_debug_hcall_ro(hcam);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_camera_set_event_callback(camera_handle_t cam_fd, void (*event_callback)(cam_event_t* fault_info))
{
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	int32_t ret;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_ri(hcam);

	ret = camera_run_set_event_callback(hcam, event_callback);

	camera_debug_hcall_ro(hcam);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_camera_get_version(camera_handle_t cam_fd, camera_version_type_t type, char *name, char *version)
{
	int32_t ret = RET_OK;
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	sensor_info_t *sen_if = NULL;
	calib_info_t *cal_if = NULL;
	deserial_info_t *des_if = NULL;
	poc_info_t *poc_if = NULL;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (hcam->camera_index < 0) {
		cam_err("camera %s get_version not attach error\n", hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	switch (type) {
	case CAMERA_CAM_VERSION:
		if (name != NULL)
			//coverity[misra_c_2012_rule_21_18_violation:SUPPRESS], ## violation reason SYSSW_V_21.18.01
			strncpy(name, "libcam.so", CAMERA_MODULE_NAME_LEN);
		if (version != NULL)
			//coverity[misra_c_2012_rule_21_18_violation:SUPPRESS], ## violation reason SYSSW_V_21.18.01
			strncpy(version, VERSION, CAMERA_VERSON_LEN_MAX);
		break;
	case CAMERA_SENSOR_VERSION:
		ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
		if (ret == RET_OK)
			ret = camera_sensor_get_version(sen_if, name, version);
		break;
	case CAMERA_CALIB_VERSION:
		ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, NULL, &cal_if);
		if (ret == RET_OK)
			ret = camera_calib_get_version(cal_if, name, version);
		break;
	case CAMERA_DESERIAL_VERSION:
		ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
		if (ret == RET_OK) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
			des_if = (deserial_info_t *)(sen_if->deserial_info);
			ret = camera_deserial_get_version(des_if, name, version);
		}
		break;
	case CAMERA_POC_VERSION:
		ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
		if (ret == RET_OK) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
			des_if = (deserial_info_t *)(sen_if->deserial_info);
			if (des_if != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
				poc_if = (poc_info_t *)(des_if->poc_info);
				ret = camera_poc_get_version(poc_if, name, version);
			} else {
				ret = -HBN_STATUS_CAM_NOT_PERM;
			}
		}
		break;
	case CAMERA_TXSER_VERSION:
	default:
		cam_err("camera%d %s get_version type %d invalid\n",
			hcam->camera_index, hcam->cam_config.name, type);
		ret = -HBN_STATUS_CAM_NOT_SUPPORT;
		break;
	}

	return ret;
}

static int32_t hbn_camera_set_handle(camera_handle_t cam_fd, int32_t camera_port)
{
	camera_handle_st *hcam = camera_handle_st_by_fd(cam_fd, __func__);
	int32_t ret;

	if (hcam == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((CAMERA_HANDLE_TCHECK(cam_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));

	ret = camera_run_cam_port_bind(camera_port, hcam);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
camera_handle_t hbn_camera_get_handle(vpf_handle_t vin_fd, int32_t camera_port)
{
	int32_t ret;
	camera_handle_st *hcam = NULL;
	camera_handle_t htcam = 0L;

	if (vin_fd != 0L)
		ret = camera_run_cam_get_by_vin(vin_fd, NULL, &hcam, NULL, NULL);
	else
		ret = camera_run_cam_get_by_port(camera_port, NULL, &hcam, NULL, NULL);

	if ((ret == RET_OK) && (hcam != NULL)) {
		htcam = hcam->head.fd;
	} else {
		ret = camera_run_cam_partial_get_hcam_by_port(camera_port, vin_fd, &hcam);
		if ((ret == RET_OK) && (hcam != NULL))
			htcam = hcam->head.fd;
	}

	return htcam;
}

static int32_t hbn_camera_init_global_config(camera_global_config_t *global_config)
{
	int32_t ret;

	if (global_config == NULL) {
		cam_err("global_config invalid error\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	ret = camera_global_config_init(global_config);
	if (ret < 0) {
		cam_err("global_config init error\n");
		return ret;
	}

	return ret;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera init with json config stuct in seq
 *
 * @param[in] jcfg: json file config struct to init
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t camera_config_init_seq(camera_json_cfg_t *jcfg)
{
	int32_t ret = RET_OK;
	int32_t ret_error = -HBN_STATUS_CAM_ERR_UNKNOW;
	uint32_t i, j, ncam = 0, ndes = 0, ntxs = 0;
	deserial_config_t **cdes = jcfg->deserial;
	camera_config_t **csen = jcfg->sensor;
	txser_config_t **ctxs = jcfg->txser;
	camera_json_attach_t *att = jcfg->attach;
	camera_json_bypass_t *byp = jcfg->bypass;
	camera_global_config_t *gcfg = &jcfg->gconfig;
	camera_handle_t tcam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	deserial_handle_t tdes[CAM_CONFIG_DESERIAL_MAX] = { 0 };
	txser_handle_t ttxs[CAM_CONFIG_TXSER_MAX] = { 0 };
	uint32_t acam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	uint32_t ades[CAM_CONFIG_CAMERA_MAX] = { 0 };
	uint32_t atxs[CAM_CONFIG_TXSER_MAX] = { 0 };
	vpf_handle_t vin[CAM_CONFIG_CAMERA_MAX] = { 0 };
	vpf_handle_t vtx[CAM_CONFIG_TXSER_MAX][CAMERA_TXS_CSIMAX] = { 0 };
	uint32_t bad_mask = 0U, good_mask = 0U;

	/* create all handles */
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (csen[i] == NULL)
			continue;
		ret = hbn_camera_create(csen[i], &tcam[i]);
		if (ret < 0) {
			cam_err("json create camera %d %s error %d\n",
				i, csen[i]->name, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_camcreate;
		}
		ncam++;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		if (cdes[i] == NULL)
			continue;
		ret = hbn_deserial_create(cdes[i], &tdes[i]);
		if (ret < 0) {
			cam_err("json create deserial %d %s error %d\n",
				i, cdes[i]->name, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_descreate;
		}
		ndes++;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ctxs[i] == NULL)
			continue;
		ret = hbn_txser_create(ctxs[i], &ttxs[i]);
		if (ret < 0) {
			cam_err("json create txser %d %s error %d\n",
				i, ctxs[i]->name, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
			goto err_config_init_txscreate;
		}
		ntxs++;
	}
	/* prepare vin fd */
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] == 0L)
			continue;
		vin[i] = camera_vpf_get_vin_fd((int32_t)i);
		if (vin[i] <= 0L) {
			cam_err("json camera %d get vin fd error\n", i);
			ret = -HBN_STATUS_CAM_FLOW_UNEXIST;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_txscreate;
		}
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ttxs[i] == 0L)
			continue;
		for (j = 0u; j < (uint32_t)CAMERA_TXS_CSIMAX; j++) {
			if (byp[i].csi_from[j] < 0)
				continue;
			vtx[i][j] = camera_vpf_get_vin_fd(byp[i].csi_from[j]);
			if (vtx[i][j] <= 0L) {
				cam_err("json txser %d csi %d get port %d vin fd error\n",
					i, j, byp[i].csi_from[j]);
				ret = -HBN_STATUS_CAM_FLOW_UNEXIST;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err_config_init_txscreate;
			}
		}
	}
	/* attach them */
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] == 0L)
			continue;
		if (att[i].deserial_index >= 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			ret = hbn_camera_attach_to_deserial(tcam[i],
				tdes[att[i].deserial_index], att[i].deserial_link);
			if (ret < 0) {
				cam_err("json attach camera %d to deserial %d:%d error %d\n",
					i, att[i].deserial_index, att[i].deserial_link, ret);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err_config_init_camattach;
			}
			ades[i] = 1;
		}
	}
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] == 0L)
			continue;
		if (att[i].deserial_index >= 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			ret = hbn_deserial_attach_to_vin(tdes[att[i].deserial_index], att[i].deserial_link, vin[i]);
			if (ret < 0) {
				if (gcfg->partial_enable != 0U) {
					bad_mask |= ((uint32_t)0x1U << (uint32_t)i);
					ret_error = ret;
					cam_warn("json attach deserial %d:%d (camera %d) to vin ret %d\n",
						att[i].deserial_index, att[i].deserial_link, i, ret);
				} else {
					cam_err("json attach deserial %d:%d (camera %d) to vin error %d\n",
						att[i].deserial_index, att[i].deserial_link, i, ret);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_config_init_camattach;
				}
			} else {
				good_mask |= ((uint32_t)0x1U << (uint32_t)i);
			}
		} else {
			ret = hbn_camera_attach_to_vin(tcam[i], vin[i]);
			if (ret < 0) {
				if (gcfg->partial_enable != 0U) {
					bad_mask |= ((uint32_t)0x1U << (uint32_t)i);
					ret_error = ret;
					cam_warn("json attach camera %d to vin ret %d\n",
						i, ret);
				} else {
					cam_err("json attach camera %d to vin error %d\n",
						i, ret);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_config_init_camattach;
				}
			} else {
				good_mask |= ((uint32_t)0x1U << i);
			}
		}
		ret = hbn_camera_set_handle(tcam[i], (int32_t)i);
		if (ret < 0) {
			cam_warn("json attach camera %d bind %d\n", i, ret);
		}
		acam[i] = 1;
	}
	/* partial good ? */
	if (bad_mask != 0U) {
		if (good_mask == 0U) {
			ret = ret_error;
			cam_err("json attach camera all 0x%x error %d\n", bad_mask, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_camattach;
		}
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ttxs[i] == 0L)
			continue;
		for (j = 0; j < (uint32_t)CAMERA_TXS_CSIMAX; j++) {
			if (vtx[i][j] <= 0L)
				continue;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			ret = hbn_txser_attach_to_vin(ttxs[i], j, vtx[i][j]);
			if (ret < 0) {
				cam_err("json attach txser %d to vin error %d\n",
					i, ret);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err_config_init_txsattach;
			}
			atxs[i] |= ((uint32_t)0x1u << (uint32_t)j);
		}
	}

	if (bad_mask == 0U) {
		cam_dbg("json init seq %d camera %d deserial %d txser done\n", ncam, ndes, ntxs);
	} else {
		cam_dbg("json init seq %d camera(0x%x good) %d deserial %d txser done\n", ncam, good_mask, ndes, ntxs);
		ret = (int32_t)good_mask;
	}
	return ret;

err_config_init_txsattach:
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		for (j = 0u; j < (uint32_t)CAMERA_TXS_CSIMAX; j++) {
			if ((ttxs[i] != 0L) && ((atxs[i] & ((uint32_t)0x1u << j)) != 0u))
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
				hbn_txser_detach_from_vin(ttxs[i], j);
		}
	}
err_config_init_camattach:
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if ((tcam[i] != 0L) && (acam[i] != 0u)) {
			if (att[i].deserial_index >= 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				hbn_deserial_detach_from_vin(tdes[att[i].deserial_index], att[i].deserial_link);
			} else {
				hbn_camera_detach_from_vin(tcam[i]);
			}
		}
	}
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if ((tcam[i] != 0L) && (ades[i] != 0u))
			hbn_camera_detach_from_deserial(tcam[i]);
	}

	/* debug show before destroy */
	camera_debug_show();
	camera_debug_dump_err(NULL);

err_config_init_txscreate:
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ttxs[i] != 0L)
			hbn_txser_destroy(ttxs[i]);
	}
err_config_init_descreate:
	for (i = 0u; i < (uint32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		if (tdes[i] != 0L)
			hbn_deserial_destroy(tdes[i]);
	}
err_config_init_camcreate:
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] != 0L)
			hbn_camera_destroy(tcam[i]);
	}

	return ret;
}

/**
 * @def CAMERA_INIT_THREAD_SLEEP_MS
 * camera config: the multi init thread sleep time ms
 */
#define CAMERA_INIT_THREAD_SLEEP_MS	(10u)

/**
 * @struct camera_init_th_info_s
 * camera init thread info struct
 * @NO{S10E02C01}
 */
typedef struct camera_init_th_info_s {
	int16_t valid;
	int16_t thread_created;
	int32_t ret;
	camera_pthread_t thread_id;
} camera_init_th_info_t;

/**
 * @struct camera_init_cam_info_s
 * camera init camera info struct
 * @NO{S10E02C01}
 */
typedef struct camera_init_cam_info_s {
	camera_init_th_info_t th;
	int32_t camera_index;
	int32_t deserial_link;
	int32_t *des_hdl_ready;
	int8_t *des_link_ready;
	int8_t *des_cam_attached;
	int8_t *des_vin_attached;
	int32_t partial_bad;
	int32_t vin_attached;
	camera_config_t *cam_cfg;
	camera_global_config_t *gcfg;
	camera_handle_t cam_hdl;
	deserial_handle_t *p_des_hdl;
	vpf_handle_t vin_hdl;
} camera_init_cam_info_t;

/**
 * @struct camera_init_des_info_s
 * camera init deserial  info struct
 * @NO{S10E02C01}
 */
typedef struct camera_init_des_info_s {
	camera_init_th_info_t th;
	int32_t deserial_index;
	int32_t des_hdl_ready;
	int8_t link_exist[CAMERA_DES_LINKMAX];
	int8_t link_ready[CAMERA_DES_LINKMAX];
	int8_t cam_attached[CAMERA_DES_LINKMAX];
	int8_t vin_attached[CAMERA_DES_LINKMAX];
	deserial_config_t *des_cfg;
	camera_global_config_t *gcfg;
	deserial_handle_t des_hdl;
} camera_init_des_info_t;

/**
 * @struct camera_init_txs_info_s
 * camera init txser info struct
 * @NO{S10E02C01}
 */
typedef struct camera_init_txs_info_s {
	camera_init_th_info_t th;
	int32_t txser_index;
	int32_t vin_attached;
	int32_t *cam_vin_attached[CAMERA_TXS_CSIMAX];
	txser_config_t *txs_cfg;
	camera_global_config_t *gcfg;
	camera_json_bypass_t *byp;
	txser_handle_t txs_hdl;
	vpf_handle_t vtx_hdl[CAMERA_TXS_CSIMAX];
} camera_init_txs_info_t;

/** * @NO{S10E02C01} * @ASIL{B} * @brief camera init one camera for multi thread * * @param[in] arg: the init sensor info struct * * @data_read None * @data_updated None * @compatibility None * * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void *camera_config_init_cam_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	camera_init_cam_info_t *icam = (camera_init_cam_info_t *)arg;
	camera_init_th_info_t *th;
	camera_config_t *cam_cfg;
	camera_global_config_t *gcfg;
	camera_handle_st *hcam;
	int32_t ret, camera_index;
	uint64_t start_us, use_us;
	char tname[32];

	if (icam == NULL)
		return NULL;
	th = &icam->th;
	if ((icam->th.valid == 0) || (icam->cam_cfg == NULL) || (icam->gcfg == NULL)) {
		th->ret = -HBN_STATUS_CAM_INVALID_NULL_PTR;
		return NULL;
	}
	camera_index = icam->camera_index;
	cam_cfg = icam->cam_cfg;
	gcfg = icam->gcfg;

	(void)snprintf(tname, sizeof(tname), "init:sen%d", camera_index);
	camera_prctl_setname(tname);

	start_us = camera_sys_gettime_us();
	cam_info("thread %s work\n", tname);
	/* create handle */
	ret = hbn_camera_create(cam_cfg, &icam->cam_hdl);
	if (ret < 0) {
		cam_err("init create camera %d %s error %d\n",
			camera_index, cam_cfg->name, ret);
		/* camera error sync to deserial */
		if (icam->des_cam_attached != NULL)
			*icam->des_cam_attached = -2;
		th->ret = ret;
		return NULL;
	}
	/* NOTE: handle not destroy here if error for debug show dump */
	/* SEE: camera_config_init_mul error handle */

	hcam = camera_handle_st_by_fd(icam->cam_hdl, __func__);
	camera_debug_hcall_rti(hcam, "init");

	/* get vin  handle */
	icam->vin_hdl = camera_vpf_get_vin_fd(camera_index);
	if (icam->vin_hdl <= 0L) {
		cam_err("init camera %d get vin fd error\n", camera_index);
		/* camera error sync to deserial */
		if (icam->des_cam_attached != NULL)
			*icam->des_cam_attached = -2;
		th->ret = -HBN_STATUS_CAM_FLOW_UNEXIST;
		return NULL;
	}

	/* do attach without deserial */
	if (icam->p_des_hdl == NULL) {
		ret = hbn_camera_attach_to_vin(icam->cam_hdl, icam->vin_hdl);
		if (ret < 0) {
			if (gcfg->partial_enable != 0U) {
				icam->partial_bad = 1;
				cam_warn("init attach camera %d to vin ret %d\n",
					camera_index, ret);
			} else {
				cam_err("json attach camera %d to vin error %d\n",
					camera_index, ret);
			}
			icam->vin_attached = -1;
		} else {
			icam->vin_attached = 1;
		}
		if ((icam->vin_attached != 0) || (icam->partial_bad != 0)) {
			ret = hbn_camera_set_handle(icam->cam_hdl, camera_index);
			if (ret < 0) {
				cam_warn("json attach camera %d bind %d\n", camera_index, ret);
			}
		}
		use_us = camera_sys_gettime_us() - start_us;
		cam_info("thread %s exit %s %lu.%03lums\n", tname,
				(ret == 0) ? "done" : "wrong",
				CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
		if (ret == 0)
			camera_debug_hcall_rto(hcam, "init");
		th->ret = ret;
		return NULL;
	}

	/* do attach with deserial */
	if ((icam->des_hdl_ready == NULL) || (icam->des_link_ready == NULL) ||
		(icam->des_cam_attached == NULL) || (icam->des_vin_attached == NULL)) {
		cam_err("init camera %d with des invalid\n", camera_index);
		th->ret = -HBN_STATUS_CAM_INVALID_PARAMETER;
		return NULL;
	}
	while (th->thread_created <= 1) {
		if (*icam->des_hdl_ready == 0) {
			/* wait deserial handle created */
			camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
			continue;
		} else {
			if (*icam->des_hdl_ready < 0) {
				/* break if deserial created failed */
				*icam->des_cam_attached = -1;
				break;
			}
		}

		if (*icam->des_cam_attached == 0) {
			/* this cam attach to deserial link */
			cam_dbg("init attach camera %d to deserial 0x%llx link %d\n",
				camera_index, *icam->p_des_hdl, icam->deserial_link);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			ret = hbn_camera_attach_to_deserial(icam->cam_hdl, *icam->p_des_hdl, icam->deserial_link);
			if (ret < 0) {
				cam_err("init attach camera %d to deserial link %d error %d\n",
					camera_index, icam->deserial_link, ret);
				*icam->des_cam_attached = -1;
				break;
			}
			*icam->des_cam_attached = 1;
		}
		/* wait deserail link ready */
		if (*icam->des_link_ready != 0) {
			/* do attach to vin */
			cam_dbg("init attach camera %d as deserial 0x%llx link %d to vin 0x%llx\n",
				camera_index, *icam->p_des_hdl, icam->deserial_link, icam->vin_hdl);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			ret = hbn_deserial_attach_to_vin(*icam->p_des_hdl, icam->deserial_link, icam->vin_hdl);
			if (ret < 0) {
				if (gcfg->partial_enable != 0U) {
					icam->partial_bad = 1;
					cam_warn("init attach deserial link %d (camera %d) to vin ret %d\n",
						icam->deserial_link, camera_index, ret);
				} else {
					cam_err("init attach deserial link %d (camera %d) to vin error %d\n",
						icam->deserial_link, camera_index, ret);
				}
				*icam->des_vin_attached = -1;
				icam->vin_attached = -1;
			} else {
				*icam->des_vin_attached = 1;
				icam->vin_attached = 1;
			}
			if ((icam->vin_attached != 0) || (icam->partial_bad != 0)) {
				ret = hbn_camera_set_handle(icam->cam_hdl, camera_index);
				if (ret < 0) {
					cam_warn("json attach camera %d bind %d\n", camera_index, ret);
				}
			}

			break;
		}
		camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
	}
	th->thread_created = 0;
	use_us = camera_sys_gettime_us() - start_us;
	cam_info("thread %s exit %s %lu.%03lums\n", tname,
		(ret == 0) ? "done" : "wrong",
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	if (ret == 0)
		camera_debug_hcall_rto(hcam, "init");

	th->ret = ret;
	return NULL;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera init one deserial for multi thread
 *
 * @param[in] arg: the init deserial info struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void *camera_config_init_des_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	camera_init_des_info_t *ides = (camera_init_des_info_t *)arg;
	camera_init_th_info_t *th;
	deserial_config_t *des_cfg;
	camera_global_config_t *gcfg;
	deserial_handle_st *hdes;
	int32_t i, ret, deserial_index;
	uint32_t des_link_exist = 0U, des_link_ready = 0U;
	uint32_t cam_attached_done = 0U, cam_attached_ok = 0U, cam_attached_err = 0U;
	uint32_t vin_attached_done = 0U, vin_attached_ok = 0U;
	uint64_t start_us, use_us;
	char tname[32];

	if (ides == NULL)
		return NULL;
	th = &ides->th;
	if ((ides->th.valid == 0) || (ides->des_cfg == NULL) || (ides->gcfg == NULL)) {
		th->ret = -HBN_STATUS_CAM_INVALID_NULL_PTR;
		return NULL;
	}
	deserial_index = ides->deserial_index;
	des_cfg = ides->des_cfg;
	gcfg = ides->gcfg;

	(void)snprintf(tname, sizeof(tname), "init:des%d", deserial_index);
	camera_prctl_setname(tname);
	start_us = camera_sys_gettime_us();
	cam_info("thread %s work\n", tname);
	/* get link mask */
	for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
		if (ides->link_exist[i] != 0)
			des_link_exist |= ((uint32_t)0x1U << (uint32_t)i);
	}
	if (des_link_exist == 0U) {
		cam_err("init deserial %d %s no valid link\n",
			deserial_index, des_cfg->name);
		th->ret = -HBN_STATUS_CAM_INVALID_PARAMETER;
		return NULL;
	}
	/* create handle */
	ret = hbn_deserial_create(des_cfg, &ides->des_hdl);
	if (ret < 0) {
		cam_err("init create deserial %d %s error %d\n",
			deserial_index, des_cfg->name, ret);
		/* deserial error sysnc to camera */
		ides->des_hdl_ready = -1;
		th->ret = ret;
		return NULL;
	}
	ides->des_hdl_ready = 1;
	/* NOTE: handle not destroy here if error for debug show dump */
	/* SEE: camera_config_init_mul error handle */

	hdes = deserial_handle_st_by_fd(ides->des_hdl, __func__);
	camera_debug_hcall_rti(hdes, "init");

	/* do attach for all link camera */
	while (th->thread_created <= 1) {
		/* wait for camera attach to des */
		if (cam_attached_done != des_link_exist) {
			for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
				if (ides->cam_attached[i] != 0) {
					cam_attached_done |= ((uint32_t)0x1U << (uint32_t)i);
					if (ides->cam_attached[i] > 0) {
						cam_attached_ok |= ((uint32_t)0x1U << (uint32_t)i);
					} else {
						if (ides->cam_attached[i] < -1)
							cam_attached_err |= ((uint32_t)0x1U << (uint32_t)i);
					}
				}
			}
			if (cam_attached_done != des_link_exist) {
				camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
				continue;
			}
			cam_dbg("init deserial %d camera attached link 0x%x ok 0x%x\n",
				deserial_index,  cam_attached_done, cam_attached_ok);
			if (cam_attached_done != cam_attached_ok) {
				if (cam_attached_ok == 0U) {
					cam_err("init deserial %d no cam attached\n",
						deserial_index);
					ides->des_hdl_ready = -1;
					break;
				}
				if (cam_attached_err != 0U) {
					/* advanced exit if cam create/vin_fd error */
					cam_err("init deserial %d want 0x%x but 0x%x cam error\n",
						deserial_index, cam_attached_done, cam_attached_err);
					ides->des_hdl_ready = -1;
					break;
				}
				cam_warn("init deserial %d want 0x%x but 0x%x cam attached\n",
					deserial_index, cam_attached_done, cam_attached_ok);
			}
			/* trigger vin attach */
			for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
				if ((cam_attached_ok & ((uint32_t)0x1U << (uint32_t)i)) != 0U) {
					ides->link_ready[i] = 1;
					des_link_ready |= ((uint32_t)0x1U << (uint32_t)i);
					if (gcfg->init_in_seq != 0u)
						break;
				}
			}
			cam_dbg("init deserial %d link ready 0x%x\n",
				deserial_index,  des_link_ready);
			continue;
		}
		/* wait for camera attach to vin */
		if (vin_attached_done != cam_attached_ok) {
			for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
				if (ides->vin_attached[i] != 0) {
					vin_attached_done |= ((uint32_t)0x1U << (uint32_t)i);
					if (ides->vin_attached[i] > 0)
						vin_attached_ok |= ((uint32_t)0x1U << (uint32_t)i);
				}
			}
			if (vin_attached_done == cam_attached_ok) {
				if (vin_attached_done != vin_attached_ok) {
					if (vin_attached_ok == 0U) {
						cam_err("init deserial %d no cam vin attached\n",
							deserial_index);
						ides->des_hdl_ready = -1;
						ret = -HBN_STATUS_CAM_NOT_BINDED;
					}
					cam_warn("init deserial %d want 0x%x but 0x%x vin attached\n",
							deserial_index, vin_attached_done, vin_attached_ok);
				} else{
					cam_dbg("init deserial %d all 0x%x to vin done\n",
						deserial_index,  vin_attached_done);
				}
				break;
			}
			if (vin_attached_done == des_link_ready) {
				/* trigger next vin attach */
				for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
					if ((cam_attached_ok & ((uint32_t)0x1U << (uint32_t)i)) != 0U) {
						if ((des_link_ready & ((uint32_t)0x1U << (uint32_t)i)) != 0U)
							continue;
						ides->link_ready[i] = 1;
						des_link_ready |= ((uint32_t)0x1U << (uint32_t)i);
						break;
					}
				}
				cam_dbg("init deserial %d link ready 0x%x\n",
					deserial_index,  des_link_ready);
			}
		}
		camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
	}
	th->thread_created = 0;
	use_us = camera_sys_gettime_us() - start_us;
	cam_info("thread %s exit %s %lu.%03lums\n", tname,
		(ret == 0) ? "done" : "wrong",
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	if (ret == 0)
		camera_debug_hcall_rto(hdes, "init");

	th->ret = ret;
	return NULL;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera init one txser for multi thread
 *
 * @param[in] arg: the init txser info struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void *camera_config_init_txs_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	camera_init_txs_info_t *itxs = (camera_init_txs_info_t *)arg;
	camera_init_th_info_t *th;
	txser_config_t *txs_cfg;
	camera_json_bypass_t *byp;
	txser_handle_st *htxs;
	int32_t i, ret, txser_index;
	uint32_t txs_csi_exist = 0U;
	uint32_t cam_attached_done = 0U;
	uint32_t vin_attached_done = 0U;
	uint64_t start_us, use_us;
	char tname[32];

	if (itxs == NULL)
		return NULL;
	th = &itxs->th;
	if ((itxs->th.valid == 0) || (itxs->txs_cfg == NULL) ||
		(itxs->gcfg == NULL) || (itxs->byp == NULL)) {
		th->ret = -HBN_STATUS_CAM_INVALID_NULL_PTR;
		return NULL;
	}
	txser_index = itxs->txser_index;
	txs_cfg = itxs->txs_cfg;
	byp = itxs->byp;

	(void)snprintf(tname, sizeof(tname), "init:txs%d", txser_index);
	camera_prctl_setname(tname);

	start_us = camera_sys_gettime_us();
	cam_info("thread %s work\n", tname);
	/* create handle */
	ret = hbn_txser_create(txs_cfg, &itxs->txs_hdl);
	if (ret < 0) {
		cam_err("init create txser %d %s error %d\n",
			txser_index, txs_cfg->name, ret);
		th->ret = ret;
		return NULL;
	}
	/* NOTE: handle not destroy here if error for debug show dump */
	/* SEE: camera_config_init_mul error handle */

	htxs = txser_handle_st_by_fd(itxs->txs_hdl, __func__);
	camera_debug_hcall_rti(htxs, "init");

	/* get vin  handle */
	for (i = 0; i < (int32_t)CAMERA_TXS_CSIMAX; i++) {
		if (byp->csi_from[i] < 0)
			continue;
		txs_csi_exist |= ((uint32_t)0x1U << (uint32_t)i);
		itxs->vtx_hdl[i] = camera_vpf_get_vin_fd(byp->csi_from[i]);
		if (itxs->vtx_hdl[i] <= 0L) {
			cam_err("init txser %d csi %d get port %d vin fd error\n",
				txser_index, i, byp->csi_from[i]);
			th->ret = -HBN_STATUS_CAM_FLOW_UNEXIST;
			return NULL;
		}
	}

	/* do attach for all txser */
	while (th->thread_created <= 1) {
		/* loop for all csi port */
		for (i = 0; i < (int32_t)CAMERA_TXS_CSIMAX; i++) {
			if (itxs->vtx_hdl[i] <= 0L)
				continue;
			if ((cam_attached_done & ((uint32_t)0x1U << (uint32_t)i)) == 0U) {
				/* wait camera if need */
				if (itxs->cam_vin_attached[i] == NULL) {
					cam_attached_done |= ((uint32_t)0x1U << (uint32_t)i);
				} else if (*itxs->cam_vin_attached[i] < 0) {
					if (itxs->gcfg->partial_enable != 0U) {
						cam_warn("init attach txser %d for csi %d camera partial bad\n", txser_index, i);
					} else {
						cam_err("init attach txser %d for csi %d camera error\n",
							txser_index, i);
						while (i > 0) {
							i--;
							if (itxs->vtx_hdl[i] > 0L)
								//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
								hbn_txser_detach_from_vin(itxs->txs_hdl, i);
						}
						ret = -HBN_STATUS_CAM_NOT_BINDED;
						break;
					}
				} else if (*(itxs->cam_vin_attached[i]) > 0) {
					cam_dbg("init attach txser %d for csi %d camera ready\n",
						txser_index, i);
					cam_attached_done |= ((uint32_t)0x1U << (uint32_t)i);
				} else {
					continue;
				}
				/* do attach if ready */
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
				ret = hbn_txser_attach_to_vin(itxs->txs_hdl, i, itxs->vtx_hdl[i]);
				if (ret < 0) {
					cam_err("json attach txser %d csi %d to vin error %d\n",
						txser_index, i, ret);
					while (i > 0) {
						i--;
						if (itxs->vtx_hdl[i] > 0L)
							//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
							hbn_txser_detach_from_vin(itxs->txs_hdl, i);
					}
					break;
				} else {
					vin_attached_done |= ((uint32_t)0x1U << (uint32_t)i);
					itxs->vin_attached = 1;
				}
			}
		}
		if ((ret < 0) || (vin_attached_done == txs_csi_exist))
			break;
		camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
	}
	th->thread_created = 0;
	use_us = camera_sys_gettime_us() - start_us;
	cam_info("thread %s exit %s %lu.%03lums\n", tname,
		(ret == 0) ? "done" : "wrong",
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	if (ret == 0)
		camera_debug_hcall_rto(htxs, "init");

	th->ret = ret;
	return NULL;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera init with json config stuct in multi thread
 *
 * @param[in] jcfg: json file config struct to init
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t camera_config_init_mul(camera_json_cfg_t *jcfg)
{
	int32_t ret = RET_OK;
	int32_t ret_error = HBN_STATUS_CAM_ERR_UNKNOW;
	int32_t i, j, ncam = 0, ndes = 0, ntxs = 0;
	int32_t ncam_err = 0, ndes_err = 0, ntxs_err = 0;
	camera_init_cam_info_t init_cam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	camera_init_des_info_t init_des[CAM_CONFIG_DESERIAL_MAX] = { 0 };
	camera_init_txs_info_t init_txs[CAM_CONFIG_TXSER_MAX] = { 0 };
	camera_init_cam_info_t *icam;
	camera_init_des_info_t *ides;
	camera_init_txs_info_t *itxs;
	camera_init_th_info_t *th;
	deserial_config_t **cdes = jcfg->deserial;
	camera_config_t **csen = jcfg->sensor;
	txser_config_t **ctxs = jcfg->txser;
	camera_json_attach_t *att = jcfg->attach;
	camera_json_bypass_t *byp = jcfg->bypass;
	camera_global_config_t *gcfg = &jcfg->gconfig;
	int32_t deserial_index;
	uint32_t deserial_link;
	uint32_t bad_mask = 0U, good_mask = 0U;

	/* scan all camera */
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (csen[i] == NULL)
			continue;
		icam = &init_cam[i];
		icam->camera_index = i;
		icam->cam_cfg = csen[i];
		icam->gcfg = gcfg;
		deserial_index = att[i].deserial_index;
		if (deserial_index >= 0) {
			deserial_link = (uint32_t)att[i].deserial_link;
			icam->deserial_link = (int32_t)deserial_link;
			ides = &init_des[deserial_index];
			ides->link_exist[deserial_link] = 1;
			icam->des_hdl_ready = &ides->des_hdl_ready;
			icam->des_link_ready = &ides->link_ready[deserial_link];
			icam->des_cam_attached = &ides->cam_attached[deserial_link];
			icam->des_vin_attached = &ides->vin_attached[deserial_link];
			icam->p_des_hdl = &ides->des_hdl;
		}

		th = &icam->th;
		th->valid = 1;
		ret = camera_pthread_create(&th->thread_id, NULL,
				camera_config_init_cam_func, icam);
		if (ret < 0) {
			cam_err("json multi camera %d %s create thread %d\n",
				i, csen[i]->name, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_camthread;
		}
		th->thread_created = 1;
	}
	/* scan all deserial */
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		if (cdes[i] == NULL)
			continue;
		ides = &init_des[i];
		ides->deserial_index = i;
		ides->des_cfg = cdes[i];
		ides->gcfg = gcfg;

		th = &ides->th;
		th->valid = 1;
		ret = camera_pthread_create(&th->thread_id, NULL,
				camera_config_init_des_func, ides);
		if (ret < 0) {
			cam_err("json multi deserial %d %s create thread %d\n",
				i, cdes[i]->name, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_desthread;
		}
		th->thread_created = 1;
	}
	/* scan all txser */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ctxs[i] == NULL)
			continue;
		itxs = &init_txs[i];
		itxs->txser_index = i;
		itxs->txs_cfg = ctxs[i];
		itxs->gcfg = gcfg;
		itxs->byp = &byp[i];
		/* prepare camera depended if no mipi config here */
		if (itxs->txs_cfg->mipi_cfg == NULL) {
			for (j = 0; j < (int32_t)CAMERA_TXS_CSIMAX; j++) {
				if ((itxs->byp->csi_from[j] >= 0) && (itxs->byp->csi_from[j] < (int32_t)CAM_CONFIG_CAMERA_MAX)) {
					icam = &init_cam[itxs->byp->csi_from[j]];
					if (icam->th.valid)
						itxs->cam_vin_attached[j] = &icam->vin_attached;
				}
			}
		}

		th = &itxs->th;
		th->valid = 1;
		ret = camera_pthread_create(&th->thread_id, NULL,
				camera_config_init_txs_func, itxs);
		if (ret < 0) {
			cam_err("json multi txser %d %s create thread %d\n",
				i, ctxs[i]->name, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_config_init_txsthread;
		}
		th->thread_created = 1;
	}

	/* wait all init thread done */
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		icam = &init_cam[i];
		th = &icam->th;
		if (th->valid != 0) {
			camera_pthread_join(th->thread_id, NULL);
			th->thread_created = 0;
			ncam++;
			if (th->ret < 0) {
				if (icam->partial_bad != 0)
					bad_mask |= ((uint32_t)0x1U << (uint32_t)i);
				else
					ncam_err++;
				ret_error = th->ret;
			} else if (icam->vin_attached >= 0) {
				good_mask |= ((uint32_t)0x1U << (uint32_t)i);
			} else {
				ncam_err++;
			}
		}
	}
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		ides = &init_des[i];
		th = &ides->th;
		if (th->valid != 0) {
			camera_pthread_join(th->thread_id, NULL);
			th->thread_created = 0;
			ndes++;
			if (th->ret < 0) {
				ret_error = th->ret;
				if (bad_mask == 0u)
					ndes_err++;
			}
		}
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		itxs = &init_txs[i];
		th = &itxs->th;
		if (th->valid != 0) {
			camera_pthread_join(th->thread_id, NULL);
			th->thread_created = 0;
			ntxs++;
			if (th->ret < 0) {
				ret_error = th->ret;
				ntxs_err++;
			} else {
				if (itxs->vin_attached <= 0) {
					ntxs_err++;
				}
			}
		}
	}

	/* collect result of init thread */
	if ((ncam_err + ndes_err + ntxs_err) != 0) {
		ret = ret_error;
		cam_err("json init camera %d deserial %d txser %d error\n", ncam_err, ndes_err, ntxs_err);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err_config_init_txsthread;
	}
	/* partial good ? */
	if (bad_mask != 0U) {
		if (good_mask == 0U) {
			ret = ret_error;
			cam_err("json init attach camera all 0x%x error %d\n", bad_mask, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
			goto err_config_init_txsthread;
		}
		cam_dbg("json init %d camera(0x%x good) %d deserial %d txser done\n", ncam, good_mask, ndes, ntxs);
		ret = (int32_t)good_mask;
	} else {
		cam_dbg("json init %d camera %d deserial %d txser done\n", ncam, ndes, ntxs);
	}

	return ret;

err_config_init_txsthread:
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		itxs = &init_txs[i];
		th = &itxs->th;
		if (th->thread_created == 1) {
			th->thread_created = 2;
			camera_pthread_join(th->thread_id, NULL);
		}
		if ((th->valid != 0) && (itxs->txs_hdl != 0L)) {
			for (j = 0; j < (int32_t)CAMERA_TXS_CSIMAX; j++) {
				if (itxs->vtx_hdl[j] > 0L)
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
					hbn_txser_detach_from_vin(itxs->txs_hdl, j);
			}
			th->valid = 0;
		}
	}
err_config_init_desthread:
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		ides = &init_des[i];
		th = &ides->th;
		if (th->thread_created == 1) {
			th->thread_created = 2;
			camera_pthread_join(th->thread_id, NULL);
		}
		th->valid = 0;
	}
err_config_init_camthread:
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		icam = &init_cam[i];
		th = &icam->th;
		if (th->thread_created == 1) {
			th->thread_created = 2;
			camera_pthread_join(th->thread_id, NULL);
		}
		if ((th->valid != 0) && (icam->cam_hdl != 0L)) {
			if ((icam->p_des_hdl != NULL) && (*icam->p_des_hdl != 0L)) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				hbn_deserial_detach_from_vin(*icam->p_des_hdl, icam->deserial_link);
				hbn_camera_detach_from_deserial(icam->cam_hdl);
			} else {
				hbn_camera_detach_from_vin(icam->cam_hdl);
			}
			th->valid = 0;
		}
	}
	/* debug show before destroy */
	camera_debug_show();
	camera_debug_dump_err(NULL);
	/* destroy handles */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		itxs = &init_txs[i];
		if (itxs->txs_hdl != 0L) {
			hbn_txser_destroy(itxs->txs_hdl);
			itxs->txs_hdl = 0L;
			th->valid = 0;
		}
	}
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		ides = &init_des[i];
		if (ides->des_hdl != 0L) {
			hbn_deserial_destroy(ides->des_hdl);
			ides->des_hdl = 0L;
			th->valid = 0;
		}
	}
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		icam = &init_cam[i];
		if (icam->cam_hdl != 0L) {
			hbn_camera_destroy(icam->cam_hdl);
			icam->cam_hdl = 0L;
			th->valid = 0;
		}
	}
	return ret;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera deinit all handles in seq
 *
 * @param[in] tcam: camera handle array
 * @param[in] att: camera attach config array
 * @param[in] tdes: deserial handle array
 * @param[in] ttxs: txser handle array
 * @param[in] byp: txser bypass config array
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void camera_config_deinit_seq(camera_handle_t *tcam, camera_json_attach_t *att,
		deserial_handle_t *tdes, txser_handle_t *ttxs, camera_json_bypass_t *byp,
		camera_global_config_t *gcfg)
{
	uint32_t i, j;

	/* detach them */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ttxs[i] == 0L)
			continue;
		for (j = 0u; j < (uint32_t)CAMERA_TXS_CSIMAX; j++) {
			if (byp[i].csi_from[j] != 0)
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
				hbn_txser_detach_from_vin(ttxs[i], j);
		}
	}
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] == 0L)
			continue;
		if (att[i].deserial_index >= 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			hbn_deserial_detach_from_vin(tdes[att[i].deserial_index], att[i].deserial_link);
		} else {
			hbn_camera_detach_from_vin(tcam[i]);
		}
	}
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] == 0L)
			continue;
		hbn_camera_detach_from_deserial(tcam[i]);
	}
	/* destroy them */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0u; i < (uint32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ttxs[i] != 0L)
			hbn_txser_destroy(ttxs[i]);
	}
	for (i = 0u; i < (uint32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		if (tdes[i] != 0L)
			hbn_deserial_destroy(tdes[i]);
	}
	for (i = 0u; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] != 0L)
			hbn_camera_destroy(tcam[i]);
	}
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera deinit one camera for multi thread
 *
 * @param[in] arg: the init sensor info struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void *camera_config_deinit_cam_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	camera_init_cam_info_t *icam = (camera_init_cam_info_t *)arg;
	camera_init_th_info_t *th;
	int32_t camera_index;
	uint64_t start_us, use_us;
	char tname[32];

	if ((icam == NULL) || (icam->th.valid == 0) || (icam->cam_hdl == 0L))
		return NULL;
	th = &icam->th;
	camera_index = icam->camera_index;

	(void)snprintf(tname, sizeof(tname), "deinit:sen%d", camera_index);
	camera_prctl_setname(tname);

	start_us = camera_sys_gettime_us();
	cam_dbg("thread %s work\n", tname);

	/* do detach without deserial */
	if (icam->p_des_hdl == NULL) {
		(void)hbn_camera_detach_from_vin(icam->cam_hdl);
		(void)hbn_camera_destroy(icam->cam_hdl);
		use_us = camera_sys_gettime_us() - start_us;
		cam_dbg("thread %s exit done %lu.%03lums\n", tname,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
		return NULL;
	}

	/* do attach with deserial */
	if ((icam->des_link_ready == NULL) || (icam->des_cam_attached == NULL) || (icam->des_vin_attached == NULL)) {
		cam_err("deinit camera %d with des invalid\n", camera_index);
		(void)hbn_camera_destroy(icam->cam_hdl);
		icam->cam_hdl = 0L;
		return NULL;
	}
	while (th->thread_created <= 1) {
		/* wait deserial handle valid and ready */
		if ((*icam->p_des_hdl != 0L) && (*icam->des_link_ready != 0)) {
			/* do attach from vin */
			cam_dbg("deinit detach camera %d as deserial 0x%llx link %d from vin\n",
					camera_index, *icam->p_des_hdl, icam->deserial_link);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			(void)hbn_deserial_detach_from_vin(*icam->p_des_hdl, icam->deserial_link);
			*icam->des_vin_attached = 1;
			/* this cam detach from deserial link */
			cam_dbg("deinit detach camera %d from deserial 0x%llx link %d\n",
					camera_index, *icam->p_des_hdl, icam->deserial_link);
			(void)hbn_camera_detach_from_deserial(icam->cam_hdl);
			*icam->des_cam_attached = 1;
			break;
		}
		camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
	}
	(void)hbn_camera_destroy(icam->cam_hdl);
	icam->cam_hdl = 0L;
	th->thread_created = 0;
	use_us = camera_sys_gettime_us() - start_us;
	cam_dbg("thread %s exit done %lu.%03lums\n", tname,
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));

	return NULL;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera deinit one deserial for multi thread
 *
 * @param[in] arg: the init deserial info struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void *camera_config_deinit_des_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	camera_init_des_info_t *ides = (camera_init_des_info_t *)arg;
	camera_init_th_info_t *th;
	camera_global_config_t *gcfg;
	int32_t i, deserial_index;
	uint32_t des_link_exist = 0U, des_link_ready = 0U;
	uint32_t cam_detached_done = 0U, vin_detached_done = 0U;
	uint64_t start_us, use_us;
	char tname[32];

	if ((ides == NULL) || (ides->th.valid == 0) || (ides->des_hdl == 0L) || (ides->gcfg == NULL))
		return NULL;
	th = &ides->th;
	deserial_index = ides->deserial_index;
	gcfg = ides->gcfg;

	(void)snprintf(tname, sizeof(tname), "deinit:des%d", deserial_index);
	camera_prctl_setname(tname);

	start_us = camera_sys_gettime_us();
	cam_dbg("thread %s work\n", tname);
	/* get link mask */
	for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
		if (ides->link_exist[i] != 0)
			des_link_exist |= ((uint32_t)0x1U << (uint32_t)i);
	}
	if (des_link_exist == 0U) {
		cam_err("deinit deserial %d no valid link\n", deserial_index);
		return NULL;
	}

	/* do detach for all link camera */
	while (th->thread_created <= 1) {
		/* wait for camera detach from vin */
		if (vin_detached_done != des_link_exist) {
			for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
				if (ides->vin_attached[i] != 0)
					vin_detached_done |= ((uint32_t)0x1U << (uint32_t)i);
			}
			if (vin_detached_done == des_link_exist)
				cam_dbg("deinit deserial %d all 0x%x detach vin",
					deserial_index,  vin_detached_done);
		}
		/* wait for camera detach from vin */
		if (cam_detached_done != des_link_exist) {
			for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
				if (ides->cam_attached[i] != 0)
					cam_detached_done |= ((uint32_t)0x1U << (uint32_t)i);
			}
			if (cam_detached_done == des_link_exist)
				cam_dbg("deinit deserial %d all 0x%x detach cam",
					deserial_index,  vin_detached_done);
		}
		if ((vin_detached_done == des_link_exist) && (cam_detached_done == des_link_exist))
			break;
		/* trigger vin detach */
		if (vin_detached_done == des_link_ready) {
			if (des_link_exist != des_link_ready) {
				for (i = 0; i < (int32_t)CAMERA_DES_LINKMAX; i++) {
					if (((des_link_exist & ((uint32_t)0x1U << (uint32_t)i)) != 0U) &&
						((des_link_ready & ((uint32_t)0x1U << (uint32_t)i)) == 0U)) {
						ides->link_ready[i] = 1;
						des_link_ready |= ((uint32_t)0x1U << (uint32_t)i);
						if (gcfg->init_in_seq != 0u)
							break;
					}
				}
				cam_dbg("deinit deserial %d link ready 0x%x\n",
					deserial_index,  des_link_ready);
			}
		}
		camera_sys_msleep(CAMERA_INIT_THREAD_SLEEP_MS);
	}
	(void)hbn_deserial_destroy(ides->des_hdl);
	ides->des_hdl = 0L;
	th->thread_created = 0;
	use_us = camera_sys_gettime_us() - start_us;
	cam_dbg("thread %s exit done %lu.%03lums\n", tname,
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));

	return NULL;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera deinit one txser for multi thread
 *
 * @param[in] arg: the init txser info struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *camera_config_deinit_txs_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	camera_init_txs_info_t *itxs = (camera_init_txs_info_t *)arg;
	camera_init_th_info_t *th;
	camera_json_bypass_t *byp;
	int32_t i, txser_index;
	uint64_t start_us, use_us;
	char tname[32];

	if ((itxs == NULL) || (itxs->th.valid == 0) || (itxs->txs_hdl == 0L) ||
		(itxs->gcfg == NULL) || (itxs->byp == NULL))
		return NULL;
	th = &itxs->th;
	txser_index = itxs->txser_index;
	byp = itxs->byp;

	(void)snprintf(tname, sizeof(tname), "deinit:txs%d", txser_index);
	camera_prctl_setname(tname);

	start_us = camera_sys_gettime_us();
	cam_dbg("thread %s work\n", tname);

	/*dtatch and destroy */
	for (i = 0; i < (int32_t)CAMERA_TXS_CSIMAX; i++) {
		if (byp->csi_from[i] != 0)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			(void)hbn_txser_detach_from_vin(itxs->txs_hdl, i);
	}
	(void)hbn_txser_destroy(itxs->txs_hdl);
	itxs->txs_hdl = 0L;
	th->thread_created = 0;
	use_us = camera_sys_gettime_us() - start_us;
	cam_dbg("thread %s exit done %lu.%03lums\n", tname,
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));

	return NULL;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera deinit all handles in multi thread
 *
 * @param[in] tcam: camera handle array
 * @param[in] att: camera attach config array
 * @param[in] tdes: deserial handle array
 * @param[in] ttxs: txser handle array
 * @param[in] byp: txser bypass config array
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static void camera_config_deinit_mul(camera_handle_t *tcam, camera_json_attach_t *att,
		deserial_handle_t *tdes, txser_handle_t *ttxs, camera_json_bypass_t *byp,
		camera_global_config_t *gcfg)
{
	int32_t i, ret, creat_failed = 0;
	camera_init_cam_info_t init_cam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	camera_init_des_info_t init_des[CAM_CONFIG_DESERIAL_MAX] = { 0 };
	camera_init_txs_info_t init_txs[CAM_CONFIG_TXSER_MAX] = { 0 };
	camera_init_cam_info_t *icam;
	camera_init_des_info_t *ides;
	camera_init_txs_info_t *itxs;
	camera_init_th_info_t *th;
	int32_t deserial_index;
	uint32_t deserial_link;

	/* scan all camera */
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		if (tcam[i] == 0L)
			continue;
		icam = &init_cam[i];
		icam->camera_index = i;
		icam->cam_hdl = tcam[i];
		icam->gcfg = gcfg;
		deserial_index = att[i].deserial_index;
		if (deserial_index >= 0) {
			deserial_link = (uint32_t)att[i].deserial_link;
			icam->deserial_link = (int32_t)deserial_link;
			ides = &init_des[deserial_index];
			ides->link_exist[deserial_link] = 1;
			icam->des_link_ready = &ides->link_ready[deserial_link];
			icam->des_cam_attached = &ides->cam_attached[deserial_link];
			icam->des_vin_attached = &ides->vin_attached[deserial_link];
			icam->p_des_hdl = &ides->des_hdl;
		}

		th = &icam->th;
		th->valid = 1;
		ret = camera_pthread_create(&th->thread_id, NULL,
				camera_config_deinit_cam_func, icam);
		if (ret < 0) {
			th->valid = 0;
			creat_failed++;
		} else {
			tcam[i] = 0L;
			th->thread_created = 1;
		}
	}
	/* scan all deserial */
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		if (tdes[i] == 0L)
			continue;
		ides = &init_des[i];
		ides->deserial_index = i;
		ides->des_hdl = tdes[i];
		ides->gcfg = gcfg;

		th = &ides->th;
		th->valid = 1;
		ret = camera_pthread_create(&th->thread_id, NULL,
				camera_config_deinit_des_func, ides);
		if (ret < 0) {
			th->valid = 0;
			creat_failed++;
		} else {
			tdes[i] = 0L;
			th->thread_created = 1;
		}
	}
	/* scan all txser */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		if (ttxs[i] == 0L)
			continue;
		itxs = &init_txs[i];
		itxs->txser_index = i;
		itxs->txs_hdl = ttxs[i];
		itxs->gcfg = gcfg;
		itxs->byp = &byp[i];

		th = &itxs->th;
		th->valid = 1;
		ret = camera_pthread_create(&th->thread_id, NULL,
				camera_config_deinit_txs_func, itxs);
		if (ret < 0) {
			th->valid = 0;
			creat_failed++;
		} else {
			ttxs[i] = 0L;
			th->thread_created = 1;
		}
	}

	/* wait all deinit thread done */
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		icam = &init_cam[i];
		th = &icam->th;
		if (th->valid != 0) {
			camera_pthread_join(th->thread_id, NULL);
			th->thread_created = 0;
		}
	}
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		ides = &init_des[i];
		th = &ides->th;
		if (th->valid != 0) {
			camera_pthread_join(th->thread_id, NULL);
			th->thread_created = 0;
		}
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		itxs = &init_txs[i];
		th = &itxs->th;
		if (th->valid != 0) {
			camera_pthread_join(th->thread_id, NULL);
			th->thread_created = 0;
		}
	}

	/* deinit in seq others if create failed */
	if (creat_failed != 0)
		camera_config_deinit_seq(tcam, att, tdes, ttxs, byp, gcfg);

	return;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera deinit all handles
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t camera_config_deinit(void)
{
	int32_t ret;
	int32_t i, j, ncam = 0, ndes = 0, ntxs = 0;
	camera_handle_t tcam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	camera_json_attach_t att[CAM_CONFIG_CAMERA_MAX] = { 0 };
	deserial_handle_t tdes[CAM_CONFIG_DESERIAL_MAX] = { 0 };
	txser_handle_t ttxs[CAM_CONFIG_TXSER_MAX] = { 0 };
	camera_json_bypass_t byp[CAM_CONFIG_TXSER_MAX] = { 0 };
	camera_handle_st *hcam;
	deserial_handle_st *hdes;
	txser_handle_st *htxs;
	camera_global_config_t *gcfg = camera_g_cfg();
	camera_partial_t partial;

	/* collect all handles */
	for (i = 0; i < (int32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		hcam = NULL;
		ret = camera_run_cam_get(i, NULL, &hcam, NULL, NULL);
		if ((ret < 0) || (hcam == NULL)) {
			/* if partial port ? */
			memset(&partial, 0, sizeof(camera_partial_t));
			ret = camera_run_cam_partial_get_hcam_by_port(i, 0L, &hcam);
			if ((ret < 0) || (hcam == NULL))
				continue;
		}
		tcam[i] = hcam->head.fd;
		if (hcam->des_handle != NULL) {
			att[i].deserial_index = hcam->des_handle->deserial_index;
			att[i].deserial_link = hcam->deserial_link;
		} else {
			att[i].deserial_index = -1;
		}
		ncam++;
	}
	for (i = 0; i < (int32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		hdes = NULL;
		ret = camera_run_des_get(i, NULL, &hdes, NULL, NULL);
		if ((ret < 0) || (hdes == NULL))
			continue;
		tdes[i] = hdes->head.fd;
		ndes++;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	for (i = 0; i < (int32_t)CAM_CONFIG_TXSER_MAX; i++) {
		htxs = NULL;
		ret = camera_run_txs_get(i, NULL, &htxs, NULL);
		if ((ret < 0) || (htxs == NULL))
			continue;
		ttxs[i] = htxs->head.fd;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (j = 0; j < CAMERA_TXS_CSIMAX; j++) {
			if (htxs->vin_handle[j] != 0L)
				byp[i].csi_from[j] = 1;
		}
		ntxs++;
	}
	if ((ncam + ndes + ntxs) == 0)
		return -HBN_STATUS_CAM_NOT_INITIALIZED;

	/* detach them */
	if (gcfg->init_in_seq == 1u)
		camera_config_deinit_seq(tcam, att, tdes, ttxs, byp, gcfg);
	else
		camera_config_deinit_mul(tcam, att, tdes, ttxs, byp, gcfg);

	cam_dbg("camera deinit %d cam %d des %d txs done\n", ncam, ndes, ntxs);
	return RET_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hbn_camera_init_cfg(const char *cfg_file)
{
	int32_t ret;
	camera_json_file_t jfile;
	camera_json_cfg_t jcfg;
	camera_global_config_t *gcfg = &jcfg.gconfig;
	uint64_t start_us, use_us;

	start_us = camera_sys_gettime_us();
	if ((cfg_file == NULL) || (strlen(cfg_file) == 0u)) {
		ret = camera_config_deinit();
		use_us = camera_sys_gettime_us() - start_us;
		if (ret < 0) {
			cam_err("init cfg_file NULL error %lu.%03lums\n",
				CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
			return ret;
		}
		cam_info("camera deinit done %lu.%03lums\n",
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
		return ret;
	}
	cam_info("camera init %s\n", cfg_file);

	/* json file pre: file to cJSON */
	ret = camera_json_file_pre(cfg_file, &jfile);
	if (ret < 0) {
		use_us = camera_sys_gettime_us() - start_us;
		cam_err("json file %s pre error %d %lu.%03lums\n", cfg_file, ret,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
		return ret;
	}

	/* json parse: cJSON to configs */
	ret = camera_json_file_parse(&jfile, &jcfg);
	if (ret < 0) {
		use_us = camera_sys_gettime_us() - start_us;
		cam_err("json file %s parse error %d %lu.%03lums\n", cfg_file, ret,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
		camera_json_file_post(&jfile);
		return ret;
	}

	/* init: configs run APIs */
	if (gcfg->end_flag != 0U) {
		ret = hbn_camera_init_global_config(gcfg);
		if (ret < 0) {
			camera_json_file_pfree(&jcfg);
			camera_json_file_post(&jfile);
			use_us = camera_sys_gettime_us() - start_us;
			cam_err("json file %s global config init error %d %lu.%03lums\n", cfg_file, ret,
				CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
			return ret;
		}
	}
	if (gcfg->init_in_seq == 1U)
		ret = camera_config_init_seq(&jcfg);
	else
		ret = camera_config_init_mul(&jcfg);
	if (ret < 0) {
		camera_json_file_pfree(&jcfg);
		camera_json_file_post(&jfile);
		use_us = camera_sys_gettime_us() - start_us;
		cam_err("json file %s init error %d %lu.%03lums\n", cfg_file, ret,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
		return ret;
	}

	camera_debug_done(NULL, 0);

	/* free configs */
	camera_json_file_pfree(&jcfg);

	/* json file post: free files */
	camera_json_file_post(&jfile);

	camera_runtime_init_done();

	use_us = camera_sys_gettime_us() - start_us;
	if (ret == 0)
		cam_info("camera init %s done %lu.%03lums\n", cfg_file,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	else
		cam_info("camera init %s partial 0x%x done %lu.%03lums\n", cfg_file, ret,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	return ret;
}

