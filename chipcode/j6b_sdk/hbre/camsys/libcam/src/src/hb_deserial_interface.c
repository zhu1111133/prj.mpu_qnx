//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/


/**
 * @file hbn_deserial_interface.c
 *
 * @NO{S10E02C02}
 * @ASIL{B}
 */

#define pr_mod	"deserial_if"

#include <string.h>

#include "hb_deserial_interface.h"
#include "hb_camera_error.h"

#include "camera_env.h"
#include "camera_log.h"

#include "cam_runtime.h"
#include "cam_deserial_lib.h"
#include "cam_poc_lib.h"
#include "cam_debug.h"

/**
 * @var g_deserial_attach_state_names
 * global name string of deserial attach state
 */
static const char *g_deserial_attach_state_names[] = CAMERA_ATTACH_STATE_NAMES;

/**
 * @NO{S10E02C02}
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
 * @NO{S10E02C02}
 * @ASIL{B}
 * @brief check deserial config struct if full with end_flag
 *
 * @param[in] des_config: the deserial config struct to check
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
static int32_t deserial_config_full_check(deserial_config_t *des_config)
{
	int32_t ret;

	if (des_config->end_flag != DESERIAL_CONFIG_END_FLAG) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("des_config end_flag 0x%x not match error\n",
				des_config->end_flag);
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		} else {
			if (des_config->end_flag != 0U) {
				cam_warn("des_config end_flag 0x%x not match\n",
					des_config->end_flag);
			}
		}
	}

	ret = mipi_config_full_check(des_config->mipi_cfg);

	return ret;
}

/**
 * @NO{S10E02C02}
 * @ASIL{B}
 * @brief check poc config struct if full with end_flag
 *
 * @param[in] poc_config: the poc config struct to check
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
static int32_t poc_config_full_check(poc_config_t *poc_config)
{
	if (poc_config->end_flag != POC_CONFIG_END_FLAG) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("poc_config end_flag 0x%x not match error\n",
				poc_config->end_flag);
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		} else {
			if (poc_config->end_flag != 0U) {
				cam_warn("poc_config end_flag 0x%x not match\n",
					poc_config->end_flag);
			}
		}
	}

	return RET_OK;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_deserial_create(deserial_config_t *des_config, deserial_handle_t *des_fd)
{
	int32_t ret = RET_OK;
	camera_handle_head_t *head;
	deserial_handle_st *hdes;
	const char *dname, *pname = NULL;
	poc_config_t *poc_config = NULL;

	/* params check */
	if ((des_config == NULL) || (des_fd == NULL)) {
		ret = -HBN_STATUS_CAM_INVALID_NULL_PTR;
		cam_err("des_config %p des_fd %p invalid error %d\n", des_config, des_fd, ret);
		return ret;
	}
	dname = des_config->name;
	cam_dbg("create deserial %s\n", dname);

	/* config check */
	ret = deserial_config_full_check(des_config);
	if (ret < 0) {
		cam_err("create %s des_config full check error %d\n", dname, ret);
		return ret;
	}
	poc_config = des_config->poc_cfg;
	if (poc_config != NULL) {
		ret = poc_config_full_check(poc_config);
		if (ret < 0) {
			cam_err("create %s poc_cfg full check error %d\n", dname, ret);
			return ret;
		}
	}
	/* hdes malloc */
	head = camera_handle_malloc(CAM_HANDLE_DESERIAL, des_config->deserial_param);
	if (head == NULL) {
		ret = -HBN_STATUS_CAM_NOMEM;
		cam_err("create %s handle malloc error %d\n", dname, ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	hdes = (DESERIAL_HANDLE_ST(head));
	camera_debug_init(hdes);
	camera_debug_hcall_rti(hdes, "create");
	/* deserial lib pre process */
	ret = camera_module_lib_pre(dname, CAM_MODULE_DESERIAL, &hdes->deserial_lib);
	if (ret < 0) {
		camera_debug_deinit(hdes);
		camera_handle_free(head);
		cam_err("create %s lib pre error %d\n", dname, ret);
		return ret;
	}
	if (poc_config != NULL) {
		if (poc_config->name[0] != '\0') {
			/* poc lib pre process */
			pname = poc_config->name;
			ret = camera_module_lib_pre(pname, CAM_MODULE_POC, &hdes->poc_lib);
			if (ret < 0) {
				camera_module_lib_post(&hdes->deserial_lib);
				camera_debug_deinit(hdes);
				camera_handle_free(head);
				cam_err("create %s poc %s lib pre error %d\n",
					dname, pname, ret);
				return ret;
			}
		} else {
			cam_dbg("create %s with poc %s\n", dname, CAM_POC_INSIDE_NAME);
		}
	}
	/* deserial config check */
	ret = camera_deserial_config_check(&hdes->deserial_lib, des_config);
	if (ret < 0) {
		cam_err("create %s check %s error %d\n", dname, hdes->deserial_lib.so_name, ret);
		camera_module_lib_post(&hdes->deserial_lib);
		if (poc_config != NULL)
			camera_module_lib_post(&hdes->poc_lib);
		camera_debug_deinit(hdes);
		camera_handle_free(head);
		return ret;
	}
	if (poc_config != NULL) {
		/* poc config check */
		ret = camera_poc_config_check(&hdes->poc_lib, poc_config);
		if (ret < 0) {
			cam_err("create %s poc check %s error %d\n", dname, hdes->poc_lib.so_name, ret);
			camera_module_lib_post(&hdes->deserial_lib);
			camera_module_lib_post(&hdes->poc_lib);
			camera_debug_deinit(hdes);
			camera_handle_free(head);
			return ret;
		}
	}
	/* deserial config store */
	memcpy(&hdes->des_config, des_config, sizeof(deserial_config_t));
	if (des_config->poc_cfg != NULL) {
		/* copy poc_cfg if need */
		memcpy(&hdes->poc_config, des_config->poc_cfg, sizeof(poc_config_t));
		hdes->des_config.poc_cfg = &hdes->poc_config;
	}
	if (des_config->mipi_cfg != NULL) {
		/* copy mipi_cfg if need */
		memcpy(&hdes->mipi_config, des_config->mipi_cfg, sizeof(mipi_config_t));
		hdes->des_config.mipi_cfg = &hdes->mipi_config;
		if (des_config->mipi_cfg->bypass != NULL) {
			/* copy mipi bypass config if need */
			memcpy(&hdes->mipi_bypass, des_config->mipi_cfg->bypass, sizeof(mipi_bypass_t));
			hdes->des_config.mipi_cfg->bypass = &hdes->mipi_bypass;
		}
	}
	if (des_config->deserial_param != NULL)
		hdes->des_config.deserial_param = hdes->head.param_buffer;
	/* create as invalid index */
	hdes->deserial_index = CAM_HANDLE_INDEX_INVALID;
	/* done */
	*des_fd = (DESERIAL_HANDLE_T(hdes));
	cam_info("create %d: deserial %s %s fd 0x%llx\n", head->id, dname,
		(pname != NULL) ? pname : "as", head->fd);

	camera_debug_hcall_rto(hdes, "create");
	return ret;
}

int32_t hbn_deserial_destroy(deserial_handle_t des_fd)
{
	deserial_handle_st *hdes = deserial_handle_st_by_fd(des_fd, __func__);
	uint32_t i;

	if (hdes == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((DESERIAL_HANDLE_TCHECK(des_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(hdes, "destroy");

	/* auto detach */
	if (hdes->attach_state != CAM_ATTACH_DEFAULT) {
		for (i = 0u; i < (uint32_t)CAMERA_DES_LINKMAX; i++)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			(void)hbn_deserial_detach_from_vin(des_fd, i);
	}
	/* sensor lib post process */
	camera_module_lib_post(&hdes->deserial_lib);
	/* poc lib post process if need */
	if (hdes->des_config.poc_cfg != NULL)
		camera_module_lib_post(&hdes->poc_lib);
	/* show done */
	cam_dbg("destroy %d: %s\n", hdes->head.id, hdes->des_config.name);
	camera_debug_hcall_rto(hdes, "destroy");
	/* hadle free */
	camera_debug_deinit(hdes);
	camera_handle_free(&hdes->head);

	return RET_OK;
}

//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int32_t hbn_deserial_attach_to_vin(deserial_handle_t des_fd, camera_des_link_t link, vpf_handle_t vin_fd)
{
	deserial_handle_st *hdes = deserial_handle_st_by_fd(des_fd, __func__);
	const char *des_name, *attach_name;
	int32_t des_index, attach_state;
	int32_t ret;
#ifdef CAM_CONFIG_DEBUG_EN
	const char *des_tag[CAMERA_DES_LINKMAX] = {
		"attach_link0",  "attach_link1", "attach_link2", "attach_link3" };
#endif

	if (hdes == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((DESERIAL_HANDLE_TCHECK(des_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (link >= CAMERA_DES_LINKMAX)
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	if (vin_fd == 0L)
		return -HBN_STATUS_CAM_INVALID_FLOW;
	camera_debug_hcall_rti(hdes, des_tag[link]);

	des_name = (const char *)(hdes->des_config.name);
	des_index = hdes->deserial_index;
	attach_name = g_deserial_attach_state_names[hdes->attach_state];
	switch (hdes->attach_state) {
	case CAM_ATTACH_DEFAULT:
	case CAM_ATTACH_VIN:
		cam_dbg("deserial %s link %d attach to vin 0x%llx\n",
			des_name, link, vin_fd);
		ret = camera_attach_deserial_to_vin(hdes, link, vin_fd);
		des_index = hdes->deserial_index;
		attach_name = g_deserial_attach_state_names[hdes->attach_state];
		if (ret < 0)
			cam_err("deserial %s link %d attach to vin 0x%llx error %d\n",
				des_name, link, vin_fd, ret);
		else
			cam_info("deserial%d %s link %d attached to vin 0x%llx as %s done\n",
				des_index, des_name, link, vin_fd, attach_name);
		break;
	case CAM_ATTACH_DESERIAL:
	case CAM_ATTACH_DES_VIN:
	case CAM_ATTACH_INVALID:
	default:
		attach_state = (hdes->attach_state > CAM_ATTACH_INVALID) ? (int32_t)CAM_ATTACH_INVALID : (int32_t)(hdes->attach_state);
		attach_name = g_deserial_attach_state_names[attach_state];
		cam_err("deserial%d %s link %d attach state %s error\n",
			des_index, des_name, link, attach_name);
		ret = -HBN_STATUS_CAM_NOT_PERM;
		break;
	}

	camera_debug_hcall_rto(hdes, des_tag[link]);
	return ret;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hbn_deserial_detach_from_vin(deserial_handle_t des_fd, camera_des_link_t link)
{
	deserial_handle_st *hdes = deserial_handle_st_by_fd(des_fd, __func__);
	const char *des_name, *attach_name;
	int32_t des_index, attach_state;
	int32_t ret = RET_OK, ignore_err = 0;
#ifdef CAM_CONFIG_DEBUG_EN
	const char *des_tag[CAMERA_DES_LINKMAX] = {
		"detach_link0",  "detach_link1", "detach_link2", "detach_link3" };
#endif

	if (hdes == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((DESERIAL_HANDLE_TCHECK(des_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (link >= CAMERA_DES_LINKMAX)
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_rti(hdes, des_tag[link]);

	des_name = (const char *)(hdes->des_config.name);
	des_index = hdes->deserial_index;
	attach_name = g_deserial_attach_state_names[hdes->attach_state];
	switch (hdes->attach_state) {
	case CAM_ATTACH_DEFAULT:
		cam_warn("deserial%d %s not attched ignore\n", des_index, des_name);
		break;
	case CAM_ATTACH_VIN:
		cam_dbg("deserial%d %s link %d detach from vin\n", des_index, des_name, link);
		ret = camera_detach_deserial_from_vin(hdes, link);
		if (ret < 0)
			cam_err("deserial%d %s link %d detach error %d\n", des_index, des_name, link, ret);
		else
			cam_info("deserial%d %s link %d detach from vin done\n", des_index, des_name, link);
		break;
	case CAM_ATTACH_DESERIAL:
		/* do partial detach if need */
		ret = camera_detach_deserial_from_vin_partial(hdes, link);
		if (ret == 0)
			ignore_err = 1;
		do {} while (0);  /* fallthrough */
	case CAM_ATTACH_DES_VIN:
	case CAM_ATTACH_INVALID:
	default:
		attach_state = (hdes->attach_state > CAM_ATTACH_INVALID) ? (int32_t)CAM_ATTACH_INVALID : (int32_t)(hdes->attach_state);
		attach_name = g_deserial_attach_state_names[attach_state];
		if (ignore_err == 0)
			cam_err("deserial%d %s attach state %s error\n",
				des_index, des_name, attach_name);
		else
			cam_info("deserial%d %s link %d detach ignore partial\n",
				des_index, des_name, link);
		ret = -HBN_STATUS_CAM_NOT_PERM;
		break;
	}

	camera_debug_hcall_rto(hdes, des_tag[link]);
	return ret;
}

