//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file hbn_txser_interface.c
 *
 * @NO{S10E02C03}
 * @ASIL{B}
 */

#define pr_mod	"txser_if"

#include <string.h>

#include "hb_txser_interface.h"
#include "hb_camera_error.h"

#include "camera_env.h"
#include "camera_log.h"

#include "cam_runtime.h"
#include "cam_txser_lib.h"
#include "cam_debug.h"

/**
 * @var g_txser_attach_state_names
 * global name string of txser attach state
 */
static const char *g_txser_attach_state_names[] = CAMERA_ATTACH_STATE_NAMES;

/**
 * @NO{S10E02C03}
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
 * @NO{S10E02C03}
 * @ASIL{B}
 * @brief check txser config struct if full with end_flag
 *
 * @param[in] txs_config: the txser config struct to check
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
static int32_t txser_config_full_check(txser_config_t *txs_config)
{
	int32_t ret;

	if (txs_config->end_flag != TXSER_CONFIG_END_FLAG) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("txs_config end_flag 0x%x not match error\n",
				txs_config->end_flag);
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		} else {
			if (txs_config->end_flag != 0U) {
				cam_warn("txs_config end_flag 0x%x not match\n",
					txs_config->end_flag);
			}
		}
	}

	ret = mipi_config_full_check(txs_config->mipi_cfg);

	return ret;
}

int32_t hbn_txser_create(txser_config_t *txs_config, txser_handle_t *txs_fd)
{
	int32_t ret = RET_OK;
	camera_handle_head_t *head;
	txser_handle_st *htxs;
	const char *tname;

	/* params check */
	if ((txs_config == NULL) || (txs_fd == NULL)) {
		ret = -HBN_STATUS_CAM_INVALID_NULL_PTR;
		cam_err("txs_config %p txs_fd %p invalid error %d\n", txs_config, txs_fd, ret);
		return ret;
	}
	tname = txs_config->name;
	cam_dbg("create txser %s\n", tname);

	/* config check */
	ret = txser_config_full_check(txs_config);
	if (ret < 0) {
		cam_err("create %s txs_config full check error %d\n", tname, ret);
		return ret;
	}
	/* htxs malloc */
	head = camera_handle_malloc(CAM_HANDLE_TXSER, txs_config->txser_param);
	if (head == NULL) {
		ret = -HBN_STATUS_CAM_NOMEM;
		cam_err("create %s handle malloc error %d\n", tname, ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	htxs = TXSER_HANDLE_ST(head);
	camera_debug_init(htxs);
	camera_debug_hcall_rti(htxs, "create");
	/* txser lib pre process */
	ret = camera_module_lib_pre(tname, CAM_MODULE_TXSER, &htxs->txser_lib);
	if (ret < 0) {
		camera_debug_deinit(htxs);
		camera_handle_free(head);
		cam_err("create %s lib pre error %d\n", tname, ret);
		return ret;
	}
	/* txser config check */
	ret = camera_txser_config_check(&htxs->txser_lib, txs_config);
	if (ret < 0) {
		cam_err("create %s check %s error %d\n", tname, htxs->txser_lib.so_name, ret);
		camera_module_lib_post(&htxs->txser_lib);
		camera_debug_deinit(htxs);
		camera_handle_free(head);
		return ret;
	}
	/* txser config store */
	memcpy(&htxs->txs_config, txs_config, sizeof(txser_config_t));
	if (txs_config->mipi_cfg != NULL) {
		/* copy mipi_cfg if need */
		memcpy(&htxs->mipi_config, txs_config->mipi_cfg, sizeof(mipi_config_t));
		htxs->txs_config.mipi_cfg = &htxs->mipi_config;
		if (txs_config->mipi_cfg->bypass != NULL) {
			/* copy mipi bypass config if need */
			memcpy(&htxs->mipi_bypass, txs_config->mipi_cfg->bypass, sizeof(mipi_bypass_t));
			htxs->txs_config.mipi_cfg->bypass = &htxs->mipi_bypass;
		}
	}
	if (txs_config->txser_param != NULL)
		htxs->txs_config.txser_param = htxs->head.param_buffer;
	/* create as invalid index */
	htxs->txser_index = CAM_HANDLE_INDEX_INVALID;
	/* done */
	*txs_fd = TXSER_HANDLE_T(htxs);
	cam_info("create %d: txser %s as fd 0x%llx\n", head->id, tname, head->fd);

	camera_debug_hcall_rto(htxs, "create");
	return ret;
}

int32_t hbn_txser_destroy(txser_handle_t txs_fd)
{
	int32_t i;
	txser_handle_st *htxs = txser_handle_st_by_fd(txs_fd, __func__);

	if (htxs == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((TXSER_HANDLE_TCHECK(txs_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(htxs, "destroy");

	/* auto detach */
	if (htxs->attach_state != CAM_ATTACH_DEFAULT) {
		for (i = 0; i < CAM_TXSER_CSI_MAX; i++) {
			if (htxs->vin_handle[i] !=0L)
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				(void)hbn_txser_detach_from_vin(txs_fd, i);
		}
	}
	/* sensor lib post process */
	camera_module_lib_post(&htxs->txser_lib);
	/* show done */
	cam_dbg("destroy %d: %s\n", htxs->head.id, htxs->txs_config.name);
	camera_debug_hcall_rto(htxs, "destroy");
	/* hadle free */
	camera_debug_deinit(htxs);
	camera_handle_free(&htxs->head);

	return RET_OK;
}

int32_t hbn_txser_attach_to_vin(txser_handle_t txs_fd, camera_txs_csi_t csi, vpf_handle_t vin_fd)
{
	txser_handle_st *htxs = txser_handle_st_by_fd(txs_fd, __func__);
	const char *txs_name, *attach_name;
	int32_t txs_index, attach_state;
	int32_t ret;

	if (htxs == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((TXSER_HANDLE_TCHECK(txs_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	if (vin_fd == 0L)
		return -HBN_STATUS_CAM_INVALID_FLOW;
	camera_debug_hcall_rti(htxs, "attach_vin");

	txs_name = (const char *)(htxs->txs_config.name);
	txs_index = htxs->txser_index;
	attach_name = g_txser_attach_state_names[htxs->attach_state];
	switch (htxs->attach_state) {
	case CAM_ATTACH_DEFAULT:
	case CAM_ATTACH_VIN:
		cam_dbg("txser %s csi %d attach to vin 0x%llx\n",
			txs_name, csi, vin_fd);
		ret = camera_attach_txser_to_vin(htxs, csi, vin_fd);
		txs_index = htxs->txser_index;
		attach_name = g_txser_attach_state_names[htxs->attach_state];
		if (ret < 0)
			cam_err("txser %s csi %d attach to vin 0x%llx error %d\n",
				txs_name, csi, vin_fd, ret);
		else
			cam_info("txser%d %s csi %d attached to vin 0x%llx as %s done\n",
				txs_index, txs_name, csi, vin_fd, attach_name);
		break;
	case CAM_ATTACH_DESERIAL:
	case CAM_ATTACH_DES_VIN:
	case CAM_ATTACH_INVALID:
	default:
		attach_state = (htxs->attach_state > CAM_ATTACH_INVALID) ? (int32_t)CAM_ATTACH_INVALID : (int32_t)(htxs->attach_state);
		attach_name = g_txser_attach_state_names[attach_state];
		cam_err("txser%d %s attach state %s error\n",
			txs_index, txs_name, attach_name);
		ret = -HBN_STATUS_CAM_NOT_PERM;
		break;
	}

	camera_debug_hcall_rto(htxs, "attach_vin");
	return ret;
}

int32_t hbn_txser_detach_from_vin(txser_handle_t txs_fd, camera_txs_csi_t csi)
{
	txser_handle_st *htxs = txser_handle_st_by_fd(txs_fd, __func__);
	const char *txs_name, *attach_name;
	int32_t txs_index, attach_state;
	int32_t ret = RET_OK;

	if (htxs == NULL)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		return ((TXSER_HANDLE_TCHECK(txs_fd)) ? (-HBN_STATUS_CAM_NODE_UNEXIST) : (-HBN_STATUS_CAM_INVALID_NODE));
	camera_debug_hcall_rti(htxs, "detach_vin");

	txs_name = (const char *)(htxs->txs_config.name);
	txs_index = htxs->txser_index;
	attach_name = g_txser_attach_state_names[htxs->attach_state];
	switch (htxs->attach_state) {
	case CAM_ATTACH_DEFAULT:
		cam_warn("txser%d %s not attched ignore\n", txs_index, txs_name);
		break;
	case CAM_ATTACH_VIN:
		cam_dbg("txser%d %s csi %d detach from vin\n", txs_index, txs_name, csi);
		ret = camera_detach_txser_from_vin(htxs, csi);
		if (ret < 0)
			cam_err("txser%d %s csi %d detach error %d\n", txs_index, txs_name, csi, ret);
		else
			cam_info("txser%d %s csi %d detach from vin done\n", txs_index, txs_name, csi);
		break;
	case CAM_ATTACH_DESERIAL:
	case CAM_ATTACH_DES_VIN:
	case CAM_ATTACH_INVALID:
	default:
		attach_state = (htxs->attach_state > CAM_ATTACH_INVALID) ? (int32_t)CAM_ATTACH_INVALID : (int32_t)(htxs->attach_state);
		attach_name = g_txser_attach_state_names[attach_state];
		cam_err("txser%d %s attach state %s error\n",
			txs_index, txs_name, attach_name);
		ret = -HBN_STATUS_CAM_NOT_PERM;
		break;
	}

	camera_debug_hcall_rto(htxs, "detach_vin");
	return ret;
}

