//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_module.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_mod"

#include <stdio.h>
#include <string.h>
#include <dlfcn.h>

#include "hb_camera_error.h"

#include "camera_mod_sensor.h"
#include "camera_mod_deserial.h"
#include "camera_mod_poc.h"
#include "camera_mod_txser.h"
#include "camera_mod_calib.h"

#include "camera_log.h"
#include "camera_env.h"

/**
 * var g_camera_module_type_names
 * camera module type name string list
 */
static const char *g_camera_module_type_names[] = CAMERA_MODULE_TYPE_NAMES;

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera module check if valid?
 *
 * @param[in] module: module struct pointer
 * @param[in] type: module type to check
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t camera_module_full_check(const camera_module_t *module_ptr, camera_module_type_t type)
{
	uint16_t module_size, info_size;
	bool_t check;

	if (module_ptr == NULL) {
		cam_err("module NULL error\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	switch (type) {
	case CAM_MODULE_SENSOR:
		module_size = (uint16_t)sizeof(sensor_module_t);
		info_size = (uint16_t)sizeof(sensor_info_t);
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		check = CAMERA_MODULE_CHECK(module_ptr, type, sensor_module_t, sensor_info_t);
		break;
	case CAM_MODULE_CALIB:
		module_size = (uint16_t)sizeof(calib_module_t);
		info_size = (uint16_t)sizeof(int32_t);
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		check = CAMERA_MODULE_CHECK(module_ptr, type, calib_module_t, int32_t);
		break;
	case CAM_MODULE_DESERIAL:
		module_size = (uint16_t)sizeof(deserial_module_t);
		info_size = (uint16_t)sizeof(deserial_info_t);
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		check = CAMERA_MODULE_CHECK(module_ptr, type, deserial_module_t, deserial_info_t);
		break;
	case CAM_MODULE_POC:
		module_size = (uint16_t)sizeof(poc_module_t);
		info_size = (uint16_t)sizeof(poc_info_t);
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		check = CAMERA_MODULE_CHECK(module_ptr, type, poc_module_t, poc_info_t);
		break;
	case CAM_MODULE_TXSER:
		module_size = (uint16_t)sizeof(txser_module_t);
		info_size = (uint16_t)sizeof(txser_info_t);
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		check = CAMERA_MODULE_CHECK(module_ptr, type, txser_module_t, txser_info_t);
		break;
	case CAM_MODULE_INVALID:
	case CAM_MODULE_UNSUPPORTED:
	default:
		cam_err("not support type %d error\n", type);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	if (check != false)
		return RET_OK;

	if (module_ptr->magic != CAM_MODULE_MAGIC_CODE)
		cam_err("module %s not a standard module\n", module_ptr->name);
	else if ((CAM_MODULE_GET_VER_MAJOR(module_ptr->version)) != CAM_MODULE_VERSION_MAJOR)
		cam_err("module %s version 0x%x not match camera 0x%x\n", module_ptr->name,
			module_ptr->version, CAM_MODULE_VERSION);
	else if (module_ptr->module_type != (uint16_t)type)
		cam_err("module %s is %s not %s error\n", module_ptr->name,
			g_camera_module_type_names[module_ptr->module_type],
			g_camera_module_type_names[type]);
	else if (module_ptr->module_size != module_size)
		cam_err("%s %s module_size %d != %d error\n",
			g_camera_module_type_names[module_ptr->module_type],
			module_ptr->name, module_ptr->module_size, module_size);
	else if (module_ptr->info_size != info_size)
		cam_err("%s %s info_size %d != %d error\n",
			g_camera_module_type_names[module_ptr->module_type],
			module_ptr->name, module_ptr->info_size, info_size);
	else
		cam_err("%s %s check error\n",
			g_camera_module_type_names[module_ptr->module_type],
			module_ptr->name);

	return -HBN_STATUS_CAM_ILLEGAL_ATTR;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera module solib preprocess show the path info
 *
 * @param[in] so_name: the module so_name to process
 * @param[in] type: the module type to process
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_module_lib_pre_show(const char *so_name, camera_module_type_t type)
{
	const char *ld_paths, *s_path, *sep;
	char so_path[CAM_MODULE_SOLIB_LEN * 4];
	const char *so_use = NULL;
	size_t n;

	if (so_name == NULL)
		return;
	if (strchr(so_name, (int32_t)'/') != NULL) {
		cam_dbg("load %s: %s\n", g_camera_module_type_names[type], so_name);
	}

	ld_paths = camera_env_get(CAMENV_LD_LIBRARY_PATH, "");
	s_path = ld_paths;
	while ((s_path != NULL) && (*s_path != '\0')) {
		sep = strchr(s_path, (int32_t)':');
		if (sep == s_path) {
			/* empty :: */
			s_path++;
		} else {
			if (sep != NULL) {
				/* valid path string */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				n = (size_t)sep - (size_t)s_path;
				strncpy(so_path, s_path, n);
				so_path[n] = '\0';
				s_path = &sep[1];
			} else {
				/* the last path string */
				strncpy(so_path, s_path, sizeof(so_path) - 1U);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
				n = strlen(so_path);
				s_path = NULL;
			}
			if (so_path[n] != '/')
				strcat(so_path, "/");

			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
			strcat(so_path, so_name);
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			if (access(so_path, F_OK) == 0) {
				so_use = (const char *)so_path;
				break;
			}
		}
	}

	/* calib lib path show as info */
	if (type == CAM_MODULE_CALIB) {
		if (so_use == NULL)
			cam_info("load %s unkown: %s\n", g_camera_module_type_names[type], so_name);
		else
			cam_info("load %s maybe: %s\n", g_camera_module_type_names[type], so_use);
	} else {
		if (so_use == NULL)
			cam_dbg("load %s unkown: %s\n", g_camera_module_type_names[type], so_name);
		else
			cam_dbg("load %s maybe: %s\n", g_camera_module_type_names[type], so_use);
	}
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera module solib preprocess: dlopen, dlsym and check
 *
 * @param[in] name: the module name to process
 * @param[in] type: the module type to check
 * @param[out] lib: the module lib so process struct to store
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t camera_module_lib_pre(const char *name, camera_module_type_t type, camera_module_lib_t *lib)
{
	void *so_fd = NULL, *body = NULL;
	char so_name[CAM_MODULE_SOLIB_LEN];
	common_module_t *common;
	const camera_module_t *module_ptr = NULL;
	int32_t type_show = (type > CAM_MODULE_UNSUPPORTED) ? (int32_t)CAM_MODULE_UNSUPPORTED : (int32_t)type;
	int32_t calib_legacy = 0, name_haspath = 0, name_islib = 0;
	const char *sym_name = (type == CAM_MODULE_CALIB) ? CALIB_MODULE_NAME : name;

	if ((name == NULL) || (name[0] == '\0') || (lib == NULL)) {
		cam_err("name %p or lib %p invalid error\n", name, lib);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	/* get so name */
	if (strchr(name, (int32_t)'/') != NULL)
		name_haspath = 1;
	if ((name_haspath != 0) ||
		(strncmp(name, CAM_MODULE_SOLIB_PRE, strlen(CAM_MODULE_SOLIB_PRE)) == 0))
		name_islib = 1;
	if (name_islib != 0)
		strncpy(so_name, name, sizeof(so_name) - (size_t)1);
	else
		(void)snprintf(so_name, sizeof(so_name), CAM_MODULE_SOLIB_NAME, name);

	/* dlopen so */
	so_fd =  dlopen((const char *)so_name, RTLD_LAZY);
	if (so_fd == NULL) {
		cam_err("%s\n", dlerror());
		if (name_haspath == 0)
			cam_err("dlopen %s failed, please check %s: %s\n", so_name,
				CAMENV_LD_LIBRARY_PATH, camera_env_get(CAMENV_LD_LIBRARY_PATH, "NULL"));
		return -HBN_STATUS_CAM_MOD_DLOPEN_ERROR;
	}
	/* dlsym get pointer */
	body = dlsym(so_fd, sym_name);
	if ((body == NULL) && (type == CAM_MODULE_CALIB)) {
		/* compatibility for legacy calib so format, try again */
		sym_name = CALIB_MODULE_LEGACY_NAME;
		body = dlsym(so_fd, sym_name);
		calib_legacy = 1;
	}
	if (body == NULL) {
		cam_err("dlsym %s:%s failed\n", so_name, sym_name);
		dlclose(so_fd);
		return -HBN_STATUS_CAM_MOD_CHECK_ERROR;
	}
	if (calib_legacy == 0) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		common = (common_module_t *)body;
//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		if ((int32_t)camera_env_get_bool(CAMENV_MODULE_NOCHECK, (int32_t)FALSE) == (int32_t)FALSE) {
			module_ptr = common->module_st;
			if (camera_module_full_check(module_ptr, type) != 0) {
				cam_err("module %s check error\n", so_name);
				dlclose(so_fd);
				return -HBN_STATUS_CAM_MOD_CHECK_ERROR;
			}
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		} else if (CAMERA_MODULE_CHECK_VALID(common->module)) {
			module_ptr = common->module_st;
		} else {
			cam_warn("module %s magic not match\n", so_name);
			module_ptr = NULL;
		}
	}

	memset(lib, 0, sizeof(camera_module_lib_t));
	//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
	(void)snprintf(lib->so_name, sizeof(lib->so_name), "%s", so_name);
	lib->so_fd = so_fd;
	lib->module = module_ptr;
	lib->body = body;

	//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
	camera_module_lib_pre_show(so_name, type);

	if (name_islib != 0)
		cam_dbg("%s: %s pre sucess\n", g_camera_module_type_names[type_show], so_name);
	else
		cam_dbg("%s %s: %s pre sucess\n", g_camera_module_type_names[type_show], name, so_name);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera module solib postprocess: dlclose and clear
 *
 * @param[in] lib: the module lib so process struct to release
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
void camera_module_lib_post(camera_module_lib_t *lib)
{
	if (lib == NULL)
		return;

	if (lib->so_fd != NULL)
		dlclose(lib->so_fd);
	cam_dbg("module: %s post release\n", lib->so_name);
	memset(lib, 0, sizeof(camera_module_lib_t));

	return;
}
