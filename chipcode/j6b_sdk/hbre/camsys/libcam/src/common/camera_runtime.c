//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_runtime.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_run"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>

#include "camera_env.h"
#include "camera_log.h"
#include "camera_gpio.h"

#include "cam_config.h"
#include "cam_runtime.h"
#include "cam_sensor_lib.h"
#include "cam_deserial_lib.h"
#include "cam_txser_lib.h"
#include "cam_vpf.h"
#include "cam_debug.h"


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get camera global runtime struct pointer
 *
 * @return !NULL-camera global runtime struct pointer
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
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
camera_global_runtime_t *camera_global_runtime(void)
{
/**
 * @var g_mgr_mutex
 * global mutex for camera runtime mgr
 */
	static camera_mutex_t g_mgr_mutex = CAMERA_MUTEX_INITIALIZER;
/**
 * @var g_camera
 * global var of camera runtime struct
 */
	static camera_global_runtime_t g_camera = {
		.mgr = {
			.mutex = &g_mgr_mutex,
		}
	};
	return &g_camera;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief init camera global config before attach anything
 *
 * @param[in] gconfig: the global config struct to init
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t camera_global_config_init(camera_global_config_t *gconfig)
{
	camera_global_config_t *cfg = camera_g_cfg();
#ifdef CAM_DIAG
	const char *diag_desp = "";
#else
	const char *diag_desp = " (ignore)";
#endif
#ifdef CAM_RECOV
	const char *recov_desp = "";
#else
	const char *recov_desp = " (ignore)";
#endif

	if (gconfig == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_03
	if (camera_run_txs_get_good_mask() != 0U &&
		(camera_run_cam_get_good_mask() | camera_run_des_get_good_mask()) == 0) {
		cam_info("camera txser already init global config\n");
		return RET_OK;
	}

	if (camera_run_cam_get_good_mask() | camera_run_des_get_good_mask()) {
		cam_err("camera is runing can not init global config\n");
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	if (gconfig->end_flag != GLOBAL_CONFIG_END_FLAG) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == FALSE) {
			cam_err("global_config end_flag 0x%x not match error\n",
				gconfig->end_flag);
			return -HBN_STATUS_CAM_NOT_CONFIG;
		} else if (gconfig->end_flag != 0U) {
			cam_warn("mipi_config end_flag 0x%x not match\n",
				gconfig->end_flag);
		} else {
			//No action required
		}
	}
	memcpy(cfg, gconfig, sizeof(camera_global_config_t));
	/* debug show them if valid */
	if (cfg->init_in_seq != 0U)
		cam_dbg("config init_in_seq = %u\n", cfg->init_in_seq);
	if (cfg->diag_disable != 0U)
		cam_dbg("config diag_disable = %u%s\n", cfg->diag_disable, diag_desp);
	if (cfg->diag_polling_ms != 0U)
		cam_dbg("config diag_polling_ms = %d%s\n", cfg->diag_polling_ms, diag_desp);
	if (cfg->disable_link_timeout != 0U)
		cam_dbg("config disable_link_timeout = %d%s\n", cfg->disable_link_timeout, diag_desp);
	if (cfg->partial_enable != 0U)
		cam_dbg("config partial_enable = %u\n", cfg->partial_enable);
	if (cfg->recov_enable != 0U)
		cam_dbg("config recov_enable = %u%s\n", cfg->recov_enable, recov_desp);
	if (cfg->recov_timeout != 0)
		cam_dbg("config recov_timeout = %d%s\n", cfg->recov_timeout, recov_desp);
	if (cfg->recov_retry != 0)
		cam_dbg("config recov_retry = %d%s\n", cfg->recov_retry, recov_desp);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief init all cam/des/txs runtime struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_runtime_init(void)
{
	camera_runtime_t *cam = camera_g_cam();
	deserial_runtime_t *des = camera_g_des();
	txser_runtime_t *txs = camera_g_txs();

	memset(cam, 0, sizeof(camera_runtime_t));
	camera_mutex_init(&cam->handle_mutex, NULL);
	memset(des, 0, sizeof(deserial_runtime_t));
	camera_mutex_init(&des->handle_mutex, NULL);
	memset(txs, 0, sizeof(txser_runtime_t));
	camera_mutex_init(&txs->handle_mutex, NULL);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deinit all cam/des/txs runtime struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_runtime_deinit(void)
{
	camera_runtime_t *cam = camera_g_cam();
	deserial_runtime_t *des = camera_g_des();
	txser_runtime_t *txs = camera_g_txs();

	camera_mutex_destroy(&cam->handle_mutex);
	camera_mutex_destroy(&des->handle_mutex);
	camera_mutex_destroy(&txs->handle_mutex);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief runtime addition function pre: diag recov
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_addition_pre(void)
{
	camera_global_config_t *cfg = camera_g_cfg();

	camera_gpio_init();
#ifdef CAM_DIAG
	if (cfg->diag_disable == 0U)
		cfg->diag_disable = camera_env_get_ulong(CAMENV_DIAG_DISABLE, 0U);
	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		cam_diag_create();
	else
		cam_dbg("camera diag disabled\n");
#else
	cam_dbg("CAM_DIAG not enable\n");
	cfg->diag_disable = CAMERA_DIAG_DISABLE;
#endif
#ifdef CAM_RECOV
	camera_mutex_init(&(camera_g_recov()->lock), NULL);
#endif
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief runtime addition function post: diag recov
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_addition_post(void)
{
#ifdef CAM_DIAG
	camera_global_config_t *cfg = camera_g_cfg();

	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		cam_diag_destroy();
#endif
	camera_gpio_deinit();
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief runtime addition function init: diag recov
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @return 0:Success, <0:Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_addition_init(void)
{
	int32_t ret = 0;
#if defined CAM_DIAG || defined CAM_RECOV
	camera_global_config_t *cfg = camera_g_cfg();
#endif

#ifdef CAM_DIAG
	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U) {
		ret = cam_diag_init();
		if (ret < 0) {
			cam_err("cam_diag_init error %d\n", ret);
			return ret;
		}
	}
#endif

#ifdef CAM_RECOV
	if (cfg->recov_enable != 0U) {
		ret = cam_recov_init();
		if (ret < 0) {
			cam_err("cam_recov_init error %d\n", ret);
#ifdef CAM_DIAG
			if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
				cam_diag_deinit();
#endif

			return ret;
		}
	}
#endif
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief runtime addition function deinit: diag recov
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_addition_deinit(void)
{
#if defined CAM_DIAG || defined CAM_RECOV
	camera_global_config_t *cfg = camera_g_cfg();
#endif

#ifdef CAM_RECOV
	if (cfg->recov_enable != 0U)
		cam_recov_deinit();
#endif
#ifdef CAM_DIAG
	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		cam_diag_deinit();
#endif
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief runtime addition function start: diag recov
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @param[in] camera_index: camera index
 *
 * @return 0:Success, <0:Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_addition_start(int32_t camera_index)
{
	int32_t ret = RET_OK;

#ifdef CAM_RECOV
	(void)cam_recov_enable(camera_index);
#endif
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief runtime addition function stop: diag recov
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @param[in] camera_index: camera index
 *
 * @return 0:Success, <0:Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_addition_stop(int32_t camera_index)
{
	int32_t ret = RET_OK;

#ifdef CAM_RECOV
	(void)cam_recov_disable(camera_index);
#endif
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief init th global handle mgr struct, call before get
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
static int32_t camera_handle_mgr_init(void)
{
	camera_handle_mgr_t *mgr = camera_g_mgr();

	camera_mutex_lock(mgr->mutex);
	if (mgr->inited == 0) {
		mgr->inited = 1;
		mgr->index = 0;
		mgr->count = 0;
		memset(mgr->heads, 0, sizeof(mgr->heads));
		camera_runtime_init();
		camera_addition_pre();
	}
	camera_mutex_unlock(mgr->mutex);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deinit the global handle mgr struct, call after put
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_handle_mgr_deinit(void)
{
	camera_handle_mgr_t *mgr = camera_g_mgr();

	camera_mutex_lock(mgr->mutex);
	if (mgr->inited != 0) {
		if (mgr->count == 0) {
			mgr->inited = 0;
			camera_addition_post();
			camera_runtime_deinit();
		}
	}
	camera_mutex_unlock(mgr->mutex);

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get a valid free id to used as handle id
 *
 * @return >=0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_handle_mgr_get_id(void)
{
	int32_t id = CAM_HANDLE_INDEX_INVALID;
	int32_t i = CAM_HANDLE_NUM_MAX;
	camera_handle_mgr_t *mgr = camera_g_mgr();

	camera_handle_mgr_init();

	camera_mutex_lock(mgr->mutex);
	if (mgr->count < CAM_HANDLE_NUM_MAX) {
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		while ((mgr->heads[mgr->index] != NULL) && (i > 0)) {
			i --;
			mgr->index ++;
			if (mgr->index >= CAM_HANDLE_NUM_MAX)
				mgr->index = 0;
		}
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		if (mgr->heads[mgr->index] == NULL) {
			id = mgr->index;
			mgr->index ++;
		}
	}
	cam_dbg("get id %d count %d\n", id, mgr->count);
	camera_mutex_unlock(mgr->mutex);
	return id;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set a id handle to mgr
 *
 * @param[in] id: the handle id to set
 * @param[in] handle: the handle head pointer to set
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
int32_t camera_handle_mgr_set_id(int32_t id, camera_handle_head_t *head)
{
	int32_t ret = RET_OK;
	camera_handle_mgr_t *mgr = camera_g_mgr();
/**
 * @var g_camera_handle_type_names
 * global name string of camera handle type
 */
	static const char *g_camera_handle_type_names[] = CAMERA_HANDLE_TYPE_NAMES;

	if ((id < 0) || (id >= CAM_HANDLE_NUM_MAX) || (head == NULL))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;

	camera_mutex_lock(mgr->mutex);
	if (mgr->heads[id] != NULL) {
		if (mgr->heads[id] != head) {
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			cam_err("set id %d %s duplication fd 0x%llx error\n",
				id, g_camera_handle_type_names[mgr->heads[id]->type], mgr->heads[id]->fd);
			ret = -HBN_STATUS_CAM_NODE_EXIST;
		} else {
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			cam_warn("set id %d %s duplication\n",
				 id, g_camera_handle_type_names[head->type]);
		}
	} else {
		mgr->heads[id] = head;
		mgr->count ++;
	}
	if (ret == RET_OK) {
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		cam_dbg("set id %d %s fd 0x%llx count %d\n",
			id, g_camera_handle_type_names[head->type], head->fd, mgr->count);
	}
	camera_mutex_unlock(mgr->mutex);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get a handle head by id
 *
 * @param[in] id: the handle id to get head
 *
 * @return !NULL:Success-the matched head pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
camera_handle_head_t* camera_handle_mgr_by_id(int32_t id)
{
	camera_handle_head_t *head = NULL;
	camera_handle_mgr_t *mgr = camera_g_mgr();

	if (id >= CAM_HANDLE_NUM_MAX)
		return NULL;

	camera_mutex_lock(mgr->mutex);
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	head = mgr->heads[id];
	camera_mutex_unlock(mgr->mutex);

	return head;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief put a handle id to free
 *
 * @param[in] id: the handle id to put back
 *
 * @return >=0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_handle_mgr_put_id(int32_t id)
{
	int32_t ret = RET_OK;
	camera_handle_mgr_t *mgr = camera_g_mgr();

	camera_mutex_lock(mgr->mutex);
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	if (mgr->heads[id] != NULL) {
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		mgr->heads[id] = NULL;
		mgr->count--;
		cam_dbg("put id %d count %d\n", id, mgr->count);
	}
	camera_mutex_unlock(mgr->mutex);

	camera_handle_mgr_deinit();
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle as partial in runtime
 *
 * @param[in] camera_index: camera index in runtime
 * @param[in] hcam: the camera handle struct
 * @param[in] hdes: the deserial handle struct
 * @param[in] link: the deserial link to attach
 * @param[in] vin_fd: the vin_fd to attach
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
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int32_t camera_run_cam_partial_in(int32_t camera_index, camera_handle_st *hcam,
			deserial_handle_st *hdes, int32_t link, vpf_handle_t vin_fd)
{
	camera_runtime_t *cam = camera_g_cam();
	camera_partial_t *par;

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera %s partial in as %d over %d error\n",
			hcam->cam_config.name, camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_debug_hcall_ri(hcam);
	camera_mutex_lock(&cam->handle_mutex);
	if ((cam->handle_mask & BIT(camera_index)) != 0U) {
		cam_err("camera%d has run in as %s\n", camera_index,
			(cam->handles[camera_index] != NULL) ?
			cam->handles[camera_index]->cam_config.name : "unknown");
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_ALREADY_BINDED;
	}
	if ((cam->partial_mask & BIT(camera_index)) != 0U) {
		cam_dbg("camera%d %s has in partial\n", camera_index,
			hcam->cam_config.name);
		camera_mutex_unlock(&cam->handle_mutex);
		camera_debug_hcall_ro(hcam);
		return RET_OK;
	}
	cam_info("camera%d %s in partial %u\n", camera_index, hcam->cam_config.name,
		cam->partial_cnt);
	cam->partial_mask |= BIT(camera_index);
	cam->partial_cnt++;
	par = &cam->partial[camera_index];
	par->cam_handle = hcam;
	par->des_handle = hdes;
	par->des_link = link;
	par->camera_index = camera_index;
	par->vin_handle = vin_fd;
	camera_mutex_unlock(&cam->handle_mutex);

	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle as partial out runtime
 *
 * @param[in] camera_index: camera index in runtime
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
static int32_t camera_run_cam_partial_out(int32_t camera_index)
{
	camera_runtime_t *cam = camera_g_cam();
	camera_partial_t *par;

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera out partial as %d over %d error\n",
			camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	if ((cam->partial_mask & BIT(camera_index)) == 0U) {
		camera_mutex_unlock(&cam->handle_mutex);
		return RET_OK;
	}
	camera_debug_call_cami((uint32_t)camera_index);
	cam->partial_mask &= ~BIT(camera_index);
	cam->partial_cnt--;
	par = &cam->partial[camera_index];
	cam_info("camera%d %s out partial %u\n", camera_index, (par->cam_handle != NULL) ?
		par->cam_handle->cam_config.name : "unknown", cam->partial_cnt);
	memset(par, 0, sizeof(camera_partial_t));
	camera_mutex_unlock(&cam->handle_mutex);

	camera_debug_call_camo((uint32_t)camera_index);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get camera partial info by camera index
 *
 * @param[in] camera_index: camera index in runtime
 * @param[out] partial: the partial struct to store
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_run_cam_partial_get(int32_t camera_index, camera_partial_t *partial)
{
	camera_runtime_t *cam = camera_g_cam();

	if (partial == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera partial get as %d over %d error\n",
			camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	if ((cam->partial_mask & BIT(camera_index)) == 0U) {
		cam_err("camera%d not in partial\n", camera_index);
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	memcpy(partial, &cam->partial[camera_index], sizeof(camera_partial_t));
	camera_mutex_unlock(&cam->handle_mutex);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get camera handle as partial by vin_fd or camera port
 *
 * @param[in] camera_port: camera port index
 * @param[in] vin_fd: the vin_fd of camera
 * @param[out] phcam: the handle struct to store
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
int32_t camera_run_cam_partial_get_hcam_by_port(int32_t camera_port, vpf_handle_t vin_fd, camera_handle_st **phcam)
{
	int32_t camera_index;
	camera_handle_st *hcam = NULL;
	camera_runtime_t *cam = camera_g_cam();

	if (phcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if ((vin_fd == 0L) && ((camera_port < 0) || (camera_port >= CAM_CONFIG_CAMERA_MAX))) {
		cam_err("camera partial get port %d over %d error\n",
			camera_port, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	if (vin_fd != 0L) {
		for (camera_index = 0; camera_index < CAM_CONFIG_CAMERA_MAX; camera_index++) {
			if (((cam->partial_mask & BIT(camera_index)) != 0U) &&
				(cam->partial[camera_index].vin_handle == vin_fd)) {
				hcam = cam->partial[camera_index].cam_handle;
				break;
			}
		}
	} else {
		for (camera_index = 0; camera_index < CAM_CONFIG_CAMERA_MAX; camera_index++) {
			if (((cam->partial_mask & BIT(camera_index)) != 0U) &&
				(cam->ports[camera_index] == camera_port)) {
				hcam = cam->partial[camera_index].cam_handle;
				break;
			}
		}
	}
	camera_mutex_unlock(&cam->handle_mutex);

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_PARAMETER;

	*phcam = hcam;
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle as partial out runtime
 *
 * @param[in] camera_index: camera index in runtime
 * @param[out] partial: the partial struct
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
static int32_t camera_run_cam_partial_get_by_handle(camera_handle_st *hcam, camera_partial_t *partial)
{
	camera_runtime_t *cam = camera_g_cam();
	int32_t camera_index;
	camera_partial_t *par;

	if ((hcam == NULL) || (partial == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	camera_mutex_lock(&cam->handle_mutex);
	for (camera_index = 0; camera_index < CAM_CONFIG_CAMERA_MAX; camera_index++) {
		if ((cam->partial_mask & BIT(camera_index)) == 0U)
			continue;
		par=&cam->partial[camera_index];
		if (hcam == par->cam_handle)
			break;
	}
	if (camera_index >= CAM_CONFIG_CAMERA_MAX) {
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	memcpy(partial, &cam->partial[camera_index], sizeof(camera_partial_t));
	camera_mutex_unlock(&cam->handle_mutex);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle plug in the runtime
 *
 * @param[in] camera_index: camera index in runtime
 * @param[in] hcam: the camera handle struct
 * @param[out] p_sen_if: the sensor_info_t struct pointer to be used
 * @param[out] p_cal_if: the calib_info_t struct pointer to be used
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
static int32_t camera_run_cam_in(int32_t camera_index, camera_handle_st *hcam,
			sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	camera_runtime_t *cam = camera_g_cam();

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);
	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera %s in as %d over %d error\n",
			hcam->cam_config.name, camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	if ((cam->handle_mask & BIT(camera_index)) != 0U) {
		cam_err("camera%d has run in as %s\n", camera_index,
			(cam->handles[camera_index] != NULL) ?
			cam->handles[camera_index]->cam_config.name : "unknown");
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_ALREADY_BINDED;
	}
	cam->handle_mask |= BIT(camera_index);
	cam->handle_cnt++;
	cam->good_mask &= ~BIT(camera_index);
	/* port default as camera_index, can modify see: camera_run_cam_port_bind */
	cam->ports[camera_index] = camera_index;
	cam->handles[camera_index] = hcam;
	if (p_sen_if != NULL)
		*p_sen_if = &cam->sensor_info[camera_index];
	if ((p_cal_if != NULL) &&
	    (camera_sensorl_config_has_calib(cam->handles[camera_index]) != 0))
		*p_cal_if = &cam->calib_info[camera_index];
	camera_mutex_unlock(&cam->handle_mutex);

	camera_debug_attach(hcam);
	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle plug in and mark as good
 *
 * @param[in] camera_index: camera index in runtime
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
static int32_t camera_run_cam_good(int32_t camera_index)
{
	camera_runtime_t *cam = camera_g_cam();
	camera_handle_st *hcam;
	int32_t ret, camera_index_back;

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera good as %d over %d error\n",
			camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	hcam = cam->handles[camera_index];
	if (hcam == NULL) {
		cam_err("camera%d good before in error\n", camera_index);
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	camera_debug_hcall_ri(hcam);
	if ((cam->good_mask & BIT(camera_index)) != 0U) {
		cam_warn("camera%d good again by %s\n", camera_index,
			(cam->handles[camera_index] != NULL) ?
			cam->handles[camera_index]->cam_config.name : "unknown");
		camera_mutex_unlock(&cam->handle_mutex);
		return RET_OK;
	}
	cam->good_mask |= BIT(camera_index);
	/* handle has valid index only after run good */
	camera_index_back = hcam->camera_index;
	hcam->camera_index = camera_index;
	camera_mutex_unlock(&cam->handle_mutex);

	ret = camera_addition_init();
	if (ret < 0) {
		cam_err("camera%d addition init error not good\n", camera_index);
		camera_mutex_lock(&cam->handle_mutex);
		cam->good_mask &= ~BIT(camera_index);
		hcam->camera_index = camera_index_back;
		camera_mutex_unlock(&cam->handle_mutex);
		return ret;
	}

	(void)camera_run_cam_partial_out(camera_index);

	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle plug out from runtime
 *
 * @param[in] camera_index: camera index in runtime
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
static int32_t camera_run_cam_out(int32_t camera_index)
{
	camera_runtime_t *cam = camera_g_cam();
	camera_handle_st *hcam;

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera out as %d over %d error\n",
			camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	hcam = cam->handles[camera_index];
	if (hcam == NULL) {
		cam_err("camera%d out before in error\n", camera_index);
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	camera_debug_hcall_ri(hcam);
	if ((cam->handle_mask & BIT(camera_index)) == 0U) {
		cam_warn("camera%d has run out and again\n", camera_index);
		camera_mutex_unlock(&cam->handle_mutex);
		return RET_OK;
	}
	cam->handle_mask &= ~BIT(camera_index);
	cam->good_mask &= ~BIT(camera_index);
	cam->handle_cnt--;
	cam->handles[camera_index] = NULL;
	camera_mutex_unlock(&cam->handle_mutex);

	camera_addition_deinit();

	camera_debug_detach(hcam);
	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor_info and calib_info without mutex lock
 *
 * @param[in] camera_index: camera index in runtime
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hcam: the camera handle struct pointer
 * @param[out] p_sen_if: the sensor_info_t struct pointer
 * @param[out] p_cal_if: the calib_info_t struct pointer if valid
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
static int32_t camera_run_cam_get_raw(int32_t camera_index, int32_t *p_good, camera_handle_st **p_hcam,
				sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	camera_runtime_t *cam = camera_g_cam();

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	if (p_good != NULL)
		*p_good = ((cam->good_mask & BIT(camera_index)) != 0U) ? 1 : 0;
	if (p_hcam != NULL)
		*p_hcam = cam->handles[camera_index];
	if (p_sen_if != NULL)
		*p_sen_if = &cam->sensor_info[camera_index];
	if ((p_cal_if != NULL) &&
	    (camera_sensorl_config_has_calib(cam->handles[camera_index]) != 0))
		*p_cal_if = &cam->calib_info[camera_index];

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle plug in the runtime
 *
 * @param[in] camera_index: camera index in runtime
 * @param[in] hcam: the camera handle struct
 * @param[out] p_sen_if: the sensor_info_t struct pointer to be used
 * @param[out] p_cal_if: the calib_info_t struct pointer to be used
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
int32_t camera_run_cam_port_bind(int32_t camera_port, camera_handle_st *hcam)
{
	int32_t camera_index;
	camera_runtime_t *cam = camera_g_cam();

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);
	if ((camera_port < 0) || (camera_port >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera %s bind %d port %d over %d error\n",
			hcam->cam_config.name, hcam->camera_index, camera_port, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	camera_index = hcam->camera_index;
	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera port%d not inited\n", camera_port);
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	if (((cam->handle_mask & BIT(camera_index)) == 0U) &&
		((cam->partial_mask & BIT(camera_index)) == 0U)) {
		cam_err("camera%d not run as port%d\n", camera_index, camera_port);
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	cam->ports[camera_index] = camera_port;
	camera_mutex_unlock(&cam->handle_mutex);

	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor_info and calib_info
 *
 * @param[in] camera_index: camera index in runtime
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hcam: the camera handle struct pointer if in
 * @param[out] p_sen_if: the sensor_info_t struct pointer if in
 * @param[out] p_cal_if: the calib_info_t struct pointer if in and valid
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
int32_t camera_run_cam_get(int32_t camera_index, int32_t *p_good, camera_handle_st **p_hcam,
			sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	int32_t ret;
	camera_runtime_t *cam = camera_g_cam();

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera get as %d over %d error\n",
			camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	if ((cam->handle_mask & BIT(camera_index)) == 0U) {
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get_raw(camera_index, p_good, p_hcam, p_sen_if, p_cal_if);
	camera_mutex_unlock(&cam->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor_info and calib_info by vin_fd
 *
 * @param[in] vin_fd: vpf handle fd of vin
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hcam: the camera handle struct pointer if in
 * @param[out] p_sen_if: the sensor_info_t struct pointer if in
 * @param[out] p_cal_if: the calib_info_t struct pointer if in and valid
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
int32_t camera_run_cam_get_by_vin(vpf_handle_t vin_fd, int32_t *p_good, camera_handle_st **p_hcam,
			sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	int32_t ret;
	int32_t camera_index = 0;
	camera_runtime_t *cam = camera_g_cam();
	camera_handle_st *hcam;

	camera_mutex_lock(&cam->handle_mutex);
	for (camera_index = 0; camera_index < CAM_CONFIG_CAMERA_MAX; camera_index++) {
		if ((cam->handle_mask & BIT(camera_index)) == 0U)
			continue;
		hcam = cam->handles[camera_index];
		if ((hcam != NULL) && (hcam->vin_handle == vin_fd))
			break;
	}
	if (camera_index >= CAM_CONFIG_CAMERA_MAX) {
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get_raw(camera_index, p_good, p_hcam, p_sen_if, p_cal_if);
	camera_mutex_unlock(&cam->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor_info and calib_info by port
 *
 * @param[in] camera_port: camera port index
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hcam: the camera handle struct pointer if in
 * @param[out] p_sen_if: the sensor_info_t struct pointer if in
 * @param[out] p_cal_if: the calib_info_t struct pointer if in and valid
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
int32_t camera_run_cam_get_by_port(int32_t camera_port, int32_t *p_good, camera_handle_st **p_hcam,
			sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	int32_t ret;
	int32_t camera_index;
	camera_runtime_t *cam = camera_g_cam();

	if ((camera_port < 0) || (camera_port >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera get port %d over %d error\n",
			camera_port, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	for (camera_index = 0; camera_index < CAM_CONFIG_CAMERA_MAX; camera_index++) {
		if (((cam->handle_mask & BIT(camera_index)) != 0U) &&
			(cam->ports[camera_index] == camera_port))
			break;
	}
	if (camera_index >= CAM_CONFIG_CAMERA_MAX) {
		camera_mutex_unlock(&cam->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_cam_get_raw(camera_index, p_good, p_hcam, p_sen_if, p_cal_if);
	camera_mutex_unlock(&cam->handle_mutex);

	return ret;
}

#if 0
/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor_info and calib_info all by camera_index
 *
 * @param[in] camera_index: camera index in runtime
 * @param[out] p_in: the in status: 0-not in, 1-in
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hcam: the camera handle struct pointer
 * @param[out] p_sen_if: the sensor_info_t struct pointer
 * @param[out] p_cal_if: the calib_info_t struct pointer and valid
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
int32_t camera_run_cam_get_all(int32_t camera_index, int32_t *p_in, int32_t *p_good,
			camera_handle_st **p_hcam, sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	int32_t ret;
	camera_runtime_t *cam = camera_g_cam();

	camera_mutex_lock(&cam->handle_mutex);
	if (p_in != NULL)
		*p_in = ((cam->handle_mask & BIT(camera_index)) != 0U) ? 1 : 0;
	ret = camera_run_cam_get_raw(camera_index, p_good, p_hcam, p_sen_if, p_cal_if);
	camera_mutex_unlock(&cam->handle_mutex);

	return ret;
}
#endif

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor_info and calib_info pre by camera_index
 *
 * @param[in] camera_index: camera index pre in runtime
 * @param[in] hcam: the camera handle struct pre
 * @param[out] p_sen_if: the sensor_info_t struct pointer
 * @param[out] p_cal_if: the calib_info_t struct pointer and valid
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_run_cam_get_pre(int32_t camera_index, camera_handle_st *hcam,
			sensor_info_t **p_sen_if, calib_info_t **p_cal_if)
{
	int32_t ret;
	camera_runtime_t *cam = camera_g_cam();
	camera_handle_st *hcam_back;

	if ((camera_index < 0) || (camera_index >= CAM_CONFIG_CAMERA_MAX)) {
		cam_err("camera get as %d over %d error\n",
			camera_index, CAM_CONFIG_CAMERA_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&cam->handle_mutex);
	hcam_back = cam->handles[camera_index];
	if (hcam_back == NULL)
		cam->handles[camera_index] = hcam;
	ret = camera_run_cam_get_raw(camera_index, NULL, NULL, p_sen_if, p_cal_if);
	cam->handles[camera_index] = hcam_back;
	camera_mutex_unlock(&cam->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera handle get sensor good mask
 *
 * @return >0:bit mask of good sensor index, 0:no good
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t camera_run_cam_get_good_mask(void)
{
	uint32_t ret;
	camera_runtime_t *cam = camera_g_cam();

	camera_mutex_lock(&cam->handle_mutex);
	ret = cam->good_mask;
	camera_mutex_unlock(&cam->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle plug in the runtime
 *
 * @param[in] deserial_index: deserial index in runtime
 * @param[in] hdes: the deserial handle struct
 * @param[out] p_deserial_info: the deserial_info_t struct pointer to be used
 * @param[out] p_poc_info: the poc_info_t struct pointer to be used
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
static int32_t camera_run_des_in(int32_t deserial_index, deserial_handle_st *hdes,
			deserial_info_t **p_deserial_info, poc_info_t **p_poc_info)
{
	deserial_runtime_t *des = camera_g_des();

	if (hdes == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if ((deserial_index < 0) || (deserial_index >= CAM_CONFIG_DESERIAL_MAX)) {
		cam_err("deserial %s in as %d over %d error\n",
			hdes->des_config.name, deserial_index, CAM_CONFIG_DESERIAL_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}
	camera_debug_hcall_ri(hdes);

	camera_mutex_lock(&des->handle_mutex);
	if ((des->handle_mask & BIT(deserial_index)) != 0U) {
		cam_err("deserial%d has run in as %s\n", deserial_index,
			(des->handles[deserial_index] != NULL) ?
			des->handles[deserial_index]->des_config.name : "unknown");
		camera_mutex_unlock(&des->handle_mutex);
		return -HBN_STATUS_CAM_ALREADY_BINDED;
	}
	des->handle_mask |= BIT(deserial_index);
	des->handle_cnt++;
	des->good_mask &= ~BIT(deserial_index);
	des->handles[deserial_index] = hdes;
	if (p_deserial_info != NULL)
		*p_deserial_info = &des->deserial_info[deserial_index];
	if ((p_poc_info != NULL) &&
	    (camera_deserial_config_has_poc(des->handles[deserial_index]) != 0))
		*p_poc_info = &des->poc_info[deserial_index];
	camera_mutex_unlock(&des->handle_mutex);

	camera_debug_attach(hdes);
	camera_debug_hcall_ro(hdes);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle plug in and mark as good
 *
 * @param[in] deserial_index: deserial index in runtime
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
static int32_t camera_run_des_good(int32_t deserial_index)
{
	deserial_runtime_t *des = camera_g_des();
	deserial_handle_st *hdes;
	int32_t ret, deserial_index_back;

	if ((deserial_index < 0) || (deserial_index >= CAM_CONFIG_DESERIAL_MAX)) {
		cam_err("deserial good as %d over %d error\n",
			deserial_index, CAM_CONFIG_DESERIAL_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&des->handle_mutex);
	hdes = des->handles[deserial_index];
	if (hdes == NULL) {
		cam_err("deserial%d good before in error\n", deserial_index);
		camera_mutex_unlock(&des->handle_mutex);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	camera_debug_hcall_ri(hdes);
	if ((des->good_mask & BIT(deserial_index)) != 0U) {
		cam_warn("deserial%d good again by %s\n", deserial_index,
			(des->handles[deserial_index] != NULL) ?
			des->handles[deserial_index]->des_config.name : "unknown");
		camera_mutex_unlock(&des->handle_mutex);
		return RET_OK;
	}
	des->good_mask |= BIT(deserial_index);
	/* handle has valid index only after run good */
	deserial_index_back = hdes->deserial_index;
	hdes->deserial_index = deserial_index;
	camera_mutex_unlock(&des->handle_mutex);

	ret = camera_addition_init();
	if (ret < 0) {
		cam_err("deserial%d addition init error not good\n", deserial_index);
		camera_mutex_lock(&des->handle_mutex);
		des->good_mask &= ~BIT(deserial_index);
		hdes->deserial_index = deserial_index_back;
		camera_mutex_unlock(&des->handle_mutex);
		return ret;
	}

	camera_debug_hcall_ro(hdes);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle plug out from runtime
 *
 * @param[in] deserial_index: deserial index in runtime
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
static int32_t camera_run_des_out(int32_t deserial_index)
{
	deserial_runtime_t *des = camera_g_des();
	deserial_handle_st *hdes;

	if ((deserial_index < 0) || (deserial_index >= CAM_CONFIG_DESERIAL_MAX)) {
		cam_err("deserial out as %d over %d error\n",
			deserial_index, CAM_CONFIG_DESERIAL_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&des->handle_mutex);
	hdes = des->handles[deserial_index];
	if (hdes == NULL) {
		cam_err("deserial%d out before in error\n", deserial_index);
		camera_mutex_unlock(&des->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	camera_debug_hcall_ri(hdes);
	if ((des->handle_mask & BIT(deserial_index)) == 0U) {
		cam_warn("deserial%d has run out and again\n", deserial_index);
		camera_mutex_unlock(&des->handle_mutex);
		return RET_OK;
	}
	des->handle_mask &= ~BIT(deserial_index);
	des->good_mask &= ~BIT(deserial_index);
	des->handle_cnt--;
	des->handles[deserial_index] = NULL;
	camera_mutex_unlock(&des->handle_mutex);

	camera_addition_deinit();

	camera_debug_detach(hdes);
	camera_debug_hcall_ro(hdes);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle get deserial_info and poc_info without mutex lock
 *
 * @param[in] deserial_index: deserial index in runtime
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hdes: the deserial handle struct pointer
 * @param[out] p_deserial_info: the deserial_info_t struct pointer
 * @param[out] p_poc_info: the poc_info_t struct pointer if valid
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
static int32_t camera_run_des_get_raw(int32_t deserial_index, int32_t *p_good, deserial_handle_st ** p_hdes,
			deserial_info_t **p_deserial_info, poc_info_t **p_poc_info)
{
	deserial_runtime_t *des = camera_g_des();

	if ((deserial_index < 0) || (deserial_index >= CAM_CONFIG_DESERIAL_MAX)) {
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	if (p_good != NULL)
		*p_good = ((des->good_mask & BIT(deserial_index)) != 0U) ? 1 : 0;
	if (p_hdes != NULL)
		*p_hdes = des->handles[deserial_index];
	if (p_deserial_info != NULL)
		*p_deserial_info = &des->deserial_info[deserial_index];
	if ((p_poc_info != NULL) &&
	    (camera_deserial_config_has_poc(des->handles[deserial_index]) != 0))
		*p_poc_info = &des->poc_info[deserial_index];

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle get deserial_info and poc_info
 *
 * @param[in] deserial_index: deserial index in runtime
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hdes: the deserial handle struct pointer if in
 * @param[out] p_deserial_info: the deserial_info_t struct pointer if in
 * @param[out] p_poc_info: the poc_info_t struct pointer if in and valid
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
int32_t camera_run_des_get(int32_t deserial_index, int32_t *p_good, deserial_handle_st ** p_hdes,
			deserial_info_t **p_deserial_info, poc_info_t **p_poc_info)
{
	int32_t ret;
	deserial_runtime_t *des = camera_g_des();

	if ((deserial_index < 0) || (deserial_index >= CAM_CONFIG_DESERIAL_MAX)) {
		cam_err("deserial get as %d over %d error\n",
			deserial_index, CAM_CONFIG_DESERIAL_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&des->handle_mutex);
	if ((des->handle_mask & BIT(deserial_index)) == 0U) {
		camera_mutex_unlock(&des->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_des_get_raw(deserial_index, p_good, p_hdes, p_deserial_info, p_poc_info);
	camera_mutex_unlock(&des->handle_mutex);

	return ret;
}

#if 0
/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle get deserial_info and poc_info all by deserial_index
 *
 * @param[in] deserial_index: deserial index in runtime
 * @param[out] p_in: the in status: 0-not in, 1-in
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_hdes: the deserial handle struct pointer
 * @param[out] p_deserial_info: the deserial_info_t struct pointer
 * @param[out] p_poc_info: the poc_info_t struct pointer if valid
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
int32_t camera_run_des_get_all(int32_t deserial_index, int32_t *p_in, int32_t *p_good,
			deserial_handle_st ** p_hdes, deserial_info_t **p_deserial_info, poc_info_t **p_poc_info)
{
	int32_t ret;
	deserial_runtime_t *des = camera_g_des();

	if ((deserial_index < 0) || (deserial_index >= CAM_CONFIG_DESERIAL_MAX)) {
		cam_err("deserial get as %d over %d error\n",
			deserial_index, CAM_CONFIG_DESERIAL_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&des->handle_mutex);
	if (p_in != NULL)
		*p_in = ((des->handle_mask & BIT(deserial_index)) != 0U) ? 1 : 0;
	ret = camera_run_des_get_raw(deserial_index, p_good, p_hdes, p_deserial_info, p_poc_info);
	camera_mutex_unlock(&des->handle_mutex);

	return ret;
}
#endif

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial handle get deserial good mask
 *
 * @return >0:bit mask of good deserial index, 0:no good
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t camera_run_des_get_good_mask(void)
{
	uint32_t ret;
	deserial_runtime_t *des = camera_g_des();

	camera_mutex_lock(&des->handle_mutex);
	ret = des->good_mask;
	camera_mutex_unlock(&des->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle plug in the runtime
 *
 * @param[in] txser_index: txser index in runtime
 * @param[in] htxs: the txser handle struct
 * @param[out] p_txser_info: the txser_info_t struct pointer to be used
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @txsign
 */
static int32_t camera_run_txs_in(int32_t txser_index, txser_handle_st *htxs, txser_info_t **p_txser_info)
{
	txser_runtime_t *txs = camera_g_txs();

	if (htxs == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(htxs);
	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TXSER_MAX)) {
		cam_err("txser %s in as %d over %d error\n",
			htxs->txs_config.name, txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	if ((txs->handle_mask & BIT(txser_index)) != 0U) {
		cam_err("txser%d has run in as %s\n", txser_index,
			(txs->handles[txser_index] != NULL) ?
			txs->handles[txser_index]->txs_config.name : "unknown");
		camera_mutex_unlock(&txs->handle_mutex);
		return -HBN_STATUS_CAM_ALREADY_BINDED;
	}
	txs->handle_mask |= BIT(txser_index);
	txs->handle_cnt++;
	txs->good_mask &= ~BIT(txser_index);
	txs->handles[txser_index] = htxs;
	if (p_txser_info != NULL)
		*p_txser_info = &txs->txser_info[txser_index];
	camera_mutex_unlock(&txs->handle_mutex);

	camera_debug_attach(htxs);
	camera_debug_hcall_ro(htxs);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle plug in and mark as good
 *
 * @param[in] txser_index: txser index in runtime
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @txsign
 */
static int32_t camera_run_txs_good(int32_t txser_index)
{
	txser_runtime_t *txs = camera_g_txs();
	txser_handle_st *htxs;
	int32_t ret, txser_index_back;

	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TXSER_MAX)) {
		cam_err("txser good as %d over %d error\n",
			txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	htxs = txs->handles[txser_index];
	if (htxs == NULL) {
		cam_err("txser%d good before in error\n", txser_index);
		camera_mutex_unlock(&txs->handle_mutex);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	camera_debug_hcall_ri(htxs);
	if ((txs->good_mask & BIT(txser_index)) != 0U) {
		cam_warn("txser%d good again by %s\n", txser_index,
			(txs->handles[txser_index] != NULL) ?
			txs->handles[txser_index]->txs_config.name : "unknown");
		camera_mutex_unlock(&txs->handle_mutex);
		return RET_OK;
	}
	txs->good_mask |= BIT(txser_index);
	/* handle has valid index only after run good */
	txser_index_back = htxs->txser_index;
	htxs->txser_index = txser_index;
	camera_mutex_unlock(&txs->handle_mutex);

	ret = camera_addition_init();
	if (ret < 0) {
		cam_err("txser%d addition init error not good\n", txser_index);
		camera_mutex_lock(&txs->handle_mutex);
		txs->good_mask &= ~BIT(txser_index);
		htxs->txser_index = txser_index_back;
		camera_mutex_unlock(&txs->handle_mutex);
		return ret;
	}

	camera_debug_hcall_ro(htxs);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle plug out from runtime
 *
 * @param[in] txser_index: txser index in runtime
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @txsign
 */
static int32_t camera_run_txs_out(int32_t txser_index)
{
	txser_runtime_t *txs = camera_g_txs();
	txser_handle_st *htxs;

	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TXSER_MAX)) {
		cam_err("txser out as %d over %d error\n",
			txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	htxs = txs->handles[txser_index];
	if (htxs == NULL) {
		cam_err("txser%d out before in error\n", txser_index);
		camera_mutex_unlock(&txs->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	camera_debug_hcall_ri(htxs);
	if ((txs->handle_mask & BIT(txser_index)) == 0U) {
		cam_warn("txser%d has run out and again\n", txser_index);
		camera_mutex_unlock(&txs->handle_mutex);
		return RET_OK;
	}
	txs->handle_mask &= ~BIT(txser_index);
	txs->good_mask &= ~BIT(txser_index);
	txs->handle_cnt--;
	txs->handles[txser_index] = NULL;
	camera_mutex_unlock(&txs->handle_mutex);

	camera_addition_deinit();

	camera_debug_detach(htxs);
	camera_debug_hcall_ro(htxs);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle get txser_info
 *
 * @param[in] txser_index: txser index in runtime without mutex lock
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_htxs: the txser handle struct pointer
 * @param[out] p_txser_info: the txser_info_t struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @txsign
 */
static int32_t camera_run_txs_get_raw(int32_t txser_index, int32_t *p_good,
			txser_handle_st **p_htxs, txser_info_t **p_txser_info)
{
	txser_runtime_t *txs = camera_g_txs();

	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TXSER_MAX)) {
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	if (p_good != NULL)
		*p_good = ((txs->good_mask & BIT(txser_index)) != 0U) ? 1 : 0;
	if (p_htxs != NULL)
		*p_htxs = txs->handles[txser_index];
	if (p_txser_info != NULL)
		*p_txser_info = &txs->txser_info[txser_index];

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle get txser_info
 *
 * @param[in] txser_index: txser index in runtime
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_htxs: the txser handle struct pointer if in
 * @param[out] p_txser_info: the txser_info_t struct pointer if in
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @txsign
 */
int32_t camera_run_txs_get(int32_t txser_index, int32_t *p_good,
			txser_handle_st **p_htxs, txser_info_t **p_txser_info)
{
	int32_t ret;
	txser_runtime_t *txs = camera_g_txs();


	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TXSER_MAX)) {
		cam_err("txser get as %d over %d error\n",
			txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	if ((txs->handle_mask & BIT(txser_index)) == 0U) {
		camera_mutex_unlock(&txs->handle_mutex);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}
	ret = camera_run_txs_get_raw(txser_index, p_good, p_htxs, p_txser_info);
	camera_mutex_unlock(&txs->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle get txser good mask
 *
 * @return >0:bit mask of good txser index, 0:no good
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t camera_run_txs_get_good_mask(void)
{
	uint32_t ret;
	txser_runtime_t *txs = camera_g_txs();

	camera_mutex_lock(&txs->handle_mutex);
	ret = txs->good_mask;
	camera_mutex_unlock(&txs->handle_mutex);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get mipi config by vin handle fd
 *
 * @param[in] vin_fd: vin handle fd
 *
 * @return !NULL:Success-the mipi config struct pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static mipi_config_t *camera_run_mipi_config_by_vin_fd(vpf_handle_t vin_fd)
{
	int32_t ret, good = 0;
	camera_handle_st *hcam = NULL;

	ret = camera_run_cam_get_by_vin(vin_fd, &good, &hcam, NULL, NULL);
	if ((ret < 0) || (good == 0) || (hcam == NULL))
		return NULL;
	if (hcam->des_handle == NULL)
		return &hcam->mipi_to;
	return &hcam->des_handle->mipi_to;
}

#if 0
/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief txser handle get txser_info all by txser_index
 *
 * @param[in] txser_index: txser index in runtime
 * @param[out] p_in: the in status: 0-not in, 1-in
 * @param[out] p_good: the good status: 0-bad, 1-good
 * @param[out] p_htxs: the txser handle struct pointer if in
 * @param[out] p_txser_info: the txser_info_t struct pointer if in
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @txsign
 */
int32_t camera_run_txs_get_all(int32_t txser_index, int32_t *p_in, int32_t *p_good,
			txser_handle_st **p_htxs, txser_info_t **p_txser_info)
{
	int32_t ret;
	txser_runtime_t *txs = camera_g_txs();


	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TXSER_MAX)) {
		cam_err("txser get as %d over %d error\n",
			txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	if (p_in)
		*p_in = ((txs->handle_mask & BIT(txser_index)) != 0U) ? 1 : 0;
	ret = camera_run_txs_get_raw(txser_index, p_good, p_htxs, p_txser_info);
	camera_mutex_unlock(&txs->handle_mutex);

	return ret;
}
#endif

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera set event callback func
 *
 * @param[in] hcam: camera handle struct
 * @param[in] event_callback: camera event callback func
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
int32_t camera_run_set_event_callback(camera_handle_st *hcam, void (*event_callback)(cam_event_t* fault_info))
{
	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if ((hcam->event_callback != event_callback) && (hcam->event_callback != NULL)) {
		cam_info("camera%d %s event_callback overwrite\n",
			hcam->camera_index, hcam->cam_config.name);
	} else {
		cam_dbg("camera%d %s event_callback %s\n",
			hcam->camera_index, hcam->cam_config.name,
			(event_callback != NULL) ? "set" : "clear");
	}
	hcam->event_callback = event_callback;

	return RET_OK;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera send event by callback func
 *
 * @param[in] hcam: camera handle struct
 * @param[in] event_type: the event type, see CAM_EVENT_TYPE_S
 * @param[in] module_id: the module_id for diag event
 * @param[in] event_id: the event_id for diag event
 * @param[in] status: the event status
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_run_send_event(int32_t camera_index, uint32_t event_type, uint32_t module_id,
			uint32_t event_id, uint32_t status)
{
	camera_handle_st *hcam = NULL;
	void (*event_callback)(cam_event_t* fault_info);
	cam_event_t event_info = { 0 };

	camera_run_cam_get_raw(camera_index, NULL, &hcam, NULL, NULL);
	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);

	event_callback = hcam->event_callback;
	if (event_callback != NULL) {
		event_info.port = (uint32_t)camera_index;
		event_info.status = status;
		event_info.event_id = event_id;
		event_info.module_id = module_id;
		event_info.event_type = event_type;
		event_callback(&event_info);
	}

	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do camera reset cold with attach operation
 *
 * @param[in] hcam: camera handle struct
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
static int32_t camera_run_reset_cold(camera_handle_st *hcam)
{
	int32_t ret = RET_OK, do_attach_des = 0;
	camera_partial_t partial = { 0 };

	ret = camera_run_cam_partial_get_by_handle(hcam, &partial);
	if (ret < 0) {
		cam_err("camera %s get partial reset error\n", hcam->cam_config.name);
		return ret;
	}
	camera_debug_hcall_ri(hcam);

	if (partial.des_handle == NULL) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = camera_attach_to_vin(partial.cam_handle, partial.vin_handle);
		if (ret < 0) {
			cam_err("camera %s attach vin 0x%llx reset error\n",
				hcam->cam_config.name, partial.vin_handle);
			return ret;
		}
	} else {
		if (hcam->attach_state == CAM_ATTACH_DEFAULT) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = camera_attach_to_deserial(partial.cam_handle,
				partial.des_handle, partial.des_link);
			if (ret < 0) {
				cam_err("camera %s attach des %s link %d reset error\n",
					hcam->cam_config.name, partial.des_handle->des_config.name,
					partial.des_link);
				return ret;
			}
			do_attach_des = 1;
		}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = camera_attach_deserial_to_vin(partial.des_handle,
			partial.des_link, partial.vin_handle);
		if (ret < 0) {
			cam_err("camera %s attach deserial %s link %d vin 0x%llx reset error\n",
				hcam->cam_config.name, partial.des_handle->des_config.name,
				partial.des_link, partial.vin_handle);
			if (do_attach_des != 0)
				camera_detach_from_deserial(partial.cam_handle);
			return ret;
		}
	}

	camera_debug_hcall_ro(hcam);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do camera hot reset with sensor operation
 *
 * @param[in] hcam: camera handle struct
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
static int32_t camera_run_reset_hot(camera_handle_st *hcam)
{
	int32_t ret = RET_OK, do_stop = 0;
	sensor_info_t *sen_if = NULL;

#ifdef CAM_RECOV
	uint32_t recoving = 0U;
	if ((cam_recov_status(hcam->camera_index, NULL, &recoving) != 0) || (recoving == 0U))
#endif
	{
		do_stop = 1;
	}
	ret = camera_run_cam_get(hcam->camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s get sen_if reset error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	camera_debug_hcall_ri(hcam);

	camera_handle_lock(hcam);
	ret = camera_sensor_reset(sen_if, do_stop);
	if (ret < 0) {
		cam_err("camera%d %s do hot reset error\n",
			hcam->camera_index, hcam->cam_config.name);
	}
	camera_handle_unlock(hcam);

	camera_debug_hcall_ro(hcam);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do camera reset
 *
 * @param[in] hcam: camera handle struct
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
int32_t camera_run_reset(camera_handle_st *hcam)
{
	int32_t ret = RET_OK;
	char *name;

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);
	name = hcam->cam_config.name;

	if (hcam->camera_index < 0) {
		/* cold reset if not attach */
		ret = camera_run_reset_cold(hcam);
		if (ret < 0)
			cam_err("camera %s cold reset error %d\n",
				name, ret);
	} else {
		/* hot reset if attach done */
		ret = camera_run_reset_hot(hcam);
		if (ret < 0)
			cam_err("camera%d %s hot reset error %d\n",
				hcam->camera_index, name, ret);
	}

	camera_debug_hcall_ro(hcam);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do camera reset by index
 *
 * @param[in] camera_index: camera port index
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_run_reset_by_index(int32_t camera_index)
{
	int32_t ret = RET_OK;
	int32_t good = 0;
	camera_handle_st *hcam = NULL;
	camera_partial_t partial = { 0 };

	camera_debug_call_cami((uint32_t)camera_index);
	ret = camera_run_cam_get(camera_index, &good, &hcam, NULL, NULL);
	if ((ret == 0) && (good != 0) && (hcam != NULL)) {
		ret = camera_run_reset_hot(hcam);
		if (ret < 0)
			cam_err("camera%d %s hot reset error %d\n",
				camera_index, hcam->cam_config.name, ret);
		return ret;
	} else {
		ret = camera_run_cam_partial_get(camera_index, &partial);
		hcam = partial.cam_handle;
		if ((ret == 0) && (hcam != NULL)) {
			ret = camera_run_reset_cold(hcam);
			if (ret < 0)
				cam_err("camera%d %s cold reset error %d\n",
					camera_index, hcam->cam_config.name, ret);
			return ret;
		}
	}

	cam_err("camera%d reset status error\n", camera_index);
	camera_debug_call_camo((uint32_t)camera_index);
	return -HBN_STATUS_CAM_NOT_INITIALIZED;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do camera mipi ipi reset for this port
 *
 * @param[in] hcam: camera handle struct
 * @param[in] ipi_enable: 0-disable,1-enable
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
static int32_t camera_run_reset_ipi(camera_handle_st *hcam, uint32_t ipi_enable)
{
	int32_t ret;
	uint32_t i, vc, ipi_index = 0U;
	struct mipi_host_cfg_s *rx_attr;

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);
	if (hcam->des_handle != NULL) {
		rx_attr = &hcam->des_handle->mipi_to.rx_attr;
		vc = DES_LINK_MAP_VC(hcam->des_handle->des_config.link_map, hcam->deserial_link);
		for (i = 0U; i < rx_attr->channel_num; i++) {
			if (rx_attr->channel_sel[i] == vc) {
				ipi_index = i;
				break;
			}
		}
	}

	ret = camera_vpf_mipi_ipi_reset(hcam->vin_handle, ipi_index, ipi_enable);

	camera_debug_hcall_ro(hcam);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do camera reset by index
 *
 * @param[in] camera_index: camera port index
 * @param[in] ipi_enable: 0-disable,1-enable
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_run_reset_ipi_by_index(int32_t camera_index, uint32_t ipi_enable)
{
	int32_t ret = RET_OK;
	int32_t good = 0;
	camera_handle_st *hcam = NULL;

	camera_debug_call_cami((uint32_t)camera_index);
	ret = camera_run_cam_get(camera_index, &good, &hcam, NULL, NULL);
	if ((ret < 0) && (good == 0) && (hcam == NULL)) {
		cam_err("camera%d reset status error\n", camera_index);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	ret = camera_run_reset_ipi(hcam, ipi_enable);
	if (ret < 0)
		cam_err("camera%d %s ipi reset %u error %d\n",
			camera_index, hcam->cam_config.name, ipi_enable, ret);

	camera_debug_call_camo((uint32_t)camera_index);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do attach camera to vin by handle struct
 *
 * @param[in] hcam: camera handle struct
 * @param[in] vin_fd: vin handle fd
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
int32_t camera_attach_to_vin(camera_handle_st *hcam, vpf_handle_t vin_fd)
{
	int32_t ret = RET_OK;
	sensor_info_t *sen_if = NULL;
	calib_info_t *cal_if = NULL;
	int32_t camera_index;
	char *name;
	uint64_t start_us, use_us;

	if ((hcam == NULL) || (vin_fd == 0L))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_ri(hcam);
	name = hcam->cam_config.name;
	start_us = camera_sys_gettime_us();

	camera_handle_lock(hcam);
	// cam_dbg("camera %s attach to vin 0x%llx\n", name, vin_fd);

	/* if attached ? */
	if (hcam->camera_index >= 0) {
		cam_err("camera %s has attached as camera%d error\n",
			hcam->cam_config.name, hcam->camera_index);
		ret = -HBN_STATUS_CAM_ALREADY_BINDED;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_unlock;
	}

	/* get vin attr for flow/rx/bus info */
	ret = camera_vpf_get_vin_attr(vin_fd, &hcam->vin_attr);
	if (ret < 0) {
		cam_err("vin 0x%llx get attr error %d\n", vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_unlock;
	}
	camera_index = (int32_t)VIN_ATTR_TO_CAMERA_INDEX(&hcam->vin_attr);

	/* prepare plug in runtime get sensor_info to run */
	ret = camera_run_cam_in(camera_index, hcam, &sen_if, &cal_if);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera %s attach as camera%d error %d\n",
			name, camera_index, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_unlock;
	}

	/* sensor_info ops bind for sensor lib call */
	ret = camera_sensor_ops_bind(hcam, sen_if, cal_if, NULL, 0);
	if (ret < 0) {
		cam_err("camera%d %s ops bind error %d\n",
			camera_index, name, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_out;
	}

	/* parse sensor_info for sensor lib call */
	ret = camera_sensor_config_parse(hcam, sen_if);
	if (ret < 0) {
		cam_err("camera%d %s config parse error %d\n",
			camera_index, name, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_out;
	}

	/* call sensor lib to run init hw really */
	ret = camera_sensor_init(sen_if);
	if (ret < 0) {
		cam_err("camera%d %s init error %d\n",
			camera_index, name, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_out;
	}

	/* set sensor param to driver if need */
	ret = camera_sensor_set_sensor_info_to_driver(sen_if);
	if (ret < 0) {
		cam_err("camera%d %s set_sensor info to driver error %d\n",
			camera_index, name, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_deinit;
	}

	ret = camera_sensor_csi_attr_parse(hcam, sen_if, &hcam->mipi_to, &hcam->bypass_to);
	if (ret < 0) {
		cam_err("camera%d %s csi attr parse error %d\n",
			camera_index, name, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_deinit;
	}

	/* attach to vin: call mipi run init hw really */
	ret = camera_vpf_vin_attach_camera(vin_fd, camera_index, &hcam->mipi_to);
	if (ret < 0) {
		cam_err("camera%d %s attach vin 0x%llx error %d\n",
			camera_index, name, vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_deinit;
	}

	/* plug in runtime as good ? */
	ret = camera_run_cam_good(camera_index);
	if (ret < 0) {
		cam_err("camera%d %s good error %d\n",
			camera_index, name, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_vin_detach;
	}

	/* attach done */
	hcam->vin_handle = vin_fd;
	hcam->attach_state = CAM_ATTACH_VIN;
	use_us = camera_sys_gettime_us() - start_us;
	cam_dbg("camera%d %s attach to vin 0x%llx done %lu.%03lums\n", camera_index, name, vin_fd,
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	camera_handle_unlock(hcam);
	camera_debug_hcall_ro(hcam);
	return ret;

err_attach_vin_detach:
	camera_vpf_vin_detach_camera(vin_fd, camera_index, &hcam->mipi_to);
err_attach_vin_deinit:
	camera_sensor_deinit(sen_if);
err_attach_vin_out:
	camera_run_cam_out(camera_index);
	if (camera_g_cfg()->partial_enable)
		camera_run_cam_partial_in(camera_index, hcam, NULL, 0, vin_fd);
err_attach_vin_unlock:
	camera_handle_unlock(hcam);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach camera from vin
 *
 * @param[in] hcam: camera handle struct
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
int32_t camera_detach_from_vin(camera_handle_st *hcam)
{
	int32_t ret = RET_OK;
	sensor_info_t *sen_if = NULL;
	int32_t camera_index;
	vpf_handle_t vin_fd;
	char *name;

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);
	camera_index = hcam->camera_index;
	name = hcam->cam_config.name;

	camera_handle_lock(hcam);
	vin_fd = hcam->vin_handle;
	// cam_dbg("camera%d %s detach from vin 0x%llx\n", camera_index, name, vin_fd);

	ret = camera_vpf_vin_detach_camera(vin_fd, camera_index, &hcam->mipi_to);
	if (ret < 0)
		cam_err("camera%d %s attach vin 0x%llx error %d\n",
			camera_index, name, vin_fd, ret);

	ret = camera_run_cam_get(camera_index, NULL, NULL, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s get sensor_info error %d\n",
			camera_index, name, ret);
	} else {
#ifdef CAM_DIAG
		ret = cam_diag_camnode_unregister_with_busnum(camera_index, 0, sen_if->bus_num);
		if (ret < 0) {
			cam_err("camera%d in diag node unregister fail\n", camera_index);
		}
#endif
		ret = camera_sensor_deinit(sen_if);
		if (ret < 0)
			cam_err("camera%d %s deinit error %d\n",
				camera_index, name, ret);
	}

	ret = camera_run_cam_out(camera_index);
	if (ret < 0)
		cam_err("camera%d %s out error %d\n",
			camera_index, name, ret);

	hcam->attach_state = CAM_ATTACH_DEFAULT;
	hcam->vin_handle = (int64_t)0UL;

	// cam_dbg("camera%d %s detach from vin 0x%llx done\n", camera_index, name, vin_fd);
	camera_handle_unlock(hcam);

	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do attach deserial by handle struct and link to vin
 *
 * @param[in] hdes: deserial handle struct
 * @param[in] link: the link port to attach
 * @param[in] vin_fd: vin handle fd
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
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_CALLS:SUPPRESS], ## violation reason SYSSW_V_HIS_CALLS_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t camera_attach_deserial_to_vin(deserial_handle_st *hdes, camera_des_link_t link, vpf_handle_t vin_fd)
{
	int32_t ret = RET_OK;
	int32_t partial_flag = 0;
	int32_t link_only = 0, des_first = 0;
	camera_handle_st *hcam;
	deserial_info_t *des_if = NULL;
	poc_info_t *poc_if = NULL;
	sensor_info_t *sen_if = NULL;
	calib_info_t *cal_if = NULL;
	char *cname, *dname;
	int32_t camera_index, deserial_index;
	uint64_t start_us, use_us;

	if ((hdes == NULL) || (link >= CAMERA_DES_LINKMAX) || (vin_fd == (vpf_handle_t)0UL))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_ri(hdes);
	dname = hdes->des_config.name;
	start_us = camera_sys_gettime_us();

	camera_handle_lock(hdes);
	// cam_dbg("deserial %s link %d attach to vin 0x%llx\n", dname, link, vin_fd);
	if (hdes->vin_handle[link] == (vpf_handle_t)0UL) {
		hdes->vin_handle[link] = vin_fd;
	} else if (hdes->vin_handle[link] != vin_fd) {
		cam_err("deserial %s link %d attached 0x%llx error\n",
			dname, link, hdes->vin_handle[link]);
		camera_handle_unlock(hdes);
		return -HBN_STATUS_CAM_FLOW_EXIST;
	} else {
		//No action required
	}

	if (hdes->cam_handle[link] == NULL) {
		/* attached vin, but no camera, do nothing this time */
		cam_dbg("deserial %s link %d attach 0x%llx without camera\n",
			dname, link, vin_fd);
		camera_handle_unlock(hdes);
		camera_debug_hcall_ro(hdes);
		return RET_OK;
	}
	/* do realy hw init here des&cam&vin */
	hcam = hdes->cam_handle[link];
	cname = hcam->cam_config.name;
	/* prepare to attach vin : as masked for link_only judge */
	hdes->attach_vin_mask |= ((uint32_t)0x1U << (uint32_t)link);

	/* if attached ? */
	deserial_index = hdes->deserial_index;
	if (deserial_index >= 0) {
		ret = camera_run_des_get(deserial_index, NULL, NULL, &des_if, &poc_if);
		if ((ret < 0) || (des_if == NULL)) {
			deserial_index = -1;
		}
	}
	/* first time attach ? */
	if (deserial_index < 0) {
		/* get vin attr for flow/rx/bus info */
		ret = camera_vpf_get_vin_attr(vin_fd, &hdes->vin_attr);
		if (ret < 0) {
			cam_err("vin 0x%llx get attr error %d\n", vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_unlock;
		}
		deserial_index = VIN_ATTR_TO_DESERIAL_INDEX(&hdes->vin_attr);
		/* prepare plug in runtime get sensor_info to run */
		ret = camera_run_des_in(deserial_index, hdes, &des_if, &poc_if);
		if ((ret < 0) || (des_if == NULL)) {
			cam_err("deserial %s attach as deserial%d error %d\n",
				dname, deserial_index, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_unlock;
		}
		des_first = 1;

		/* copy vin attr for flow/rx/bus info */
		memcpy(&hcam->vin_attr, &hdes->vin_attr, sizeof(camera_vin_attr_t));
		/* sensor bind ops here when first time */
		camera_index = (int32_t)VIN_ATTR_TO_CAMERA_INDEX(&hdes->vin_attr);
		camera_run_cam_get_pre(camera_index, hcam, &sen_if, &cal_if);
		ret = camera_sensor_ops_bind(hcam, sen_if, cal_if, des_if, (int32_t)link);
		if (ret < 0) {
			cam_err("camera%d %s bind ops error %d\n",
				camera_index, cname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_out;
		}

		/* bind ops for deserial lib call */
		ret = camera_deserial_ops_bind(hdes, des_if, poc_if);
		if (ret < 0) {
			cam_err("deserial%d %s bind ops error %d\n",
				deserial_index, dname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_out;
		}

		/* parse deserial_info for deserial lib call */
		ret = camera_deserial_config_parse(hdes, des_if);
		if (ret < 0) {
			cam_err("deserial%d %s config parse error %d\n",
				deserial_index, dname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_out;
		}

		/* call deserial lib to run init hw really */
		ret = camera_deserial_init(des_if);
		if (ret < 0) {
			cam_err("deserial%d %s init error %d\n",
				deserial_index, dname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_out;
		}

		/* run as good */
		ret = camera_run_des_good(deserial_index);
		if (ret < 0) {
			cam_err("deserial%d %s good error %d\n",
				deserial_index, dname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_deinit;
		}
		use_us = camera_sys_gettime_us() - start_us;
		cam_dbg("deserial%d %s real init done %lu.%03lums\n", deserial_index, dname,
			CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	}
	camera_handle_unlock(hdes);

	start_us = camera_sys_gettime_us();
	camera_debug_hcall_rti(hcam, "attach_vin");
	camera_handle_lock(hcam);
	cam_dbg("deserial%d %s link %d camera %s attach to vin 0x%llx\n",
		deserial_index, dname, link, cname, vin_fd);
	/* if attached ? */
	if (hcam->camera_index >= 0) {
		cam_err("camera %s has attached as camera%d error\n",
			hcam->cam_config.name, hcam->camera_index);
		ret = -HBN_STATUS_CAM_ALREADY_BINDED;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_cunlock;
	}

	/* get vin attr for flow/rx/bus info */
	if (des_first == 0) {
		ret = camera_vpf_get_vin_attr(vin_fd, &hcam->vin_attr);
		if (ret < 0) {
			cam_err("vin 0x%llx get attr error %d\n", vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_cunlock;
		}
	}
	camera_index = (int32_t)VIN_ATTR_TO_CAMERA_INDEX(&hcam->vin_attr);

	/* prepare plug in runtime get sensor_info to run */
	ret = camera_run_cam_in(camera_index, hcam, &sen_if, &cal_if);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera %s attach as camera%d error %d\n",
			cname, camera_index, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_cunlock;
	}

	if (des_first == 0) {
		/* sensor_info ops bind for sensor lib call */
		ret = camera_sensor_ops_bind(hcam, sen_if, cal_if, des_if, (int32_t)link);
		if (ret < 0) {
			cam_err("camera%d %s ops bind %s link %d error %d\n",
				camera_index, cname, dname, link, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_cout;
		}
	}

	/* parse sensor_info for sensor lib call */
	ret = camera_sensor_config_parse(hcam, sen_if);
	if (ret < 0) {
		cam_err("camera%d %s config parse error %d\n",
			camera_index, cname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_cout;
	}

	/* call sensor lib to run init hw really */
	ret = camera_sensor_init(sen_if);
	if (ret < 0) {
		cam_err("camera%d %s init error %d\n",
			camera_index, cname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_cout;
	}

	/* set sensor param to driver if need */
	ret = camera_sensor_set_sensor_info_to_driver(sen_if);
	if (ret < 0) {
		cam_err("camera%d %s set_sensor info to driver error %d\n",
			camera_index, cname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_cdeinit;
	}

	/* get csi attr if need */
	camera_handle_lock(hdes);
	if (hdes->mipi_to.rx_enable == 0) {
		ret = camera_deserial_csi_attr_parse(hdes, des_if, &hdes->mipi_to, &hdes->bypass_to);
		if (ret < 0) {
			cam_err("deserial%d %s csi attr parse error %d\n",
				deserial_index, dname, ret);
			camera_handle_unlock(hdes);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_des_vin_cdeinit;
		}
	}
	camera_handle_unlock(hdes);

	/* attach to vin: call mipi run init hw really */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_vpf_vin_attach_deserial(vin_fd, deserial_index, link, camera_index, &hdes->mipi_to);
	if (ret < 0) {
		cam_err("deserial%d %s link %d camera%d %s attach vin 0x%llx error %d\n",
			deserial_index, dname, link, camera_index, cname, vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_cdeinit;
	}

	/* plug in runtime as good? */
	ret = camera_run_cam_good(camera_index);
	if (ret < 0) {
		cam_err("camera%d %s good error %d\n",
			camera_index, cname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_des_vin_detach;
	}

	/* attach done: camera state has pre set as DES_VIN done */
	hcam->vin_handle = vin_fd;
	use_us = camera_sys_gettime_us() - start_us;
	cam_dbg("deserial%d %s link %d camera%d %s attach to vin 0x%llx done %lu.%03lums\n",
		deserial_index, dname, link, camera_index, cname, vin_fd,
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	camera_handle_unlock(hcam);
	camera_debug_hcall_rto(hcam, "attach_vin");

	hdes->attach_state = CAM_ATTACH_VIN;
	// cam_dbg("deserial%d %s link %d attach to vin 0x%llx done\n", deserial_index, dname, link, vin_fd);
	camera_debug_hcall_ro(hdes);
	return ret;

err_attach_des_vin_detach:
	camera_vpf_vin_detach_deserial(vin_fd, deserial_index, (int32_t)link, camera_index, &hdes->mipi_to);
err_attach_des_vin_cdeinit:
#ifdef CAM_DIAG
	cam_diag_camnode_unregister_with_busnum(hcam->camera_index, hdes->deserial_index, sen_if->bus_num);
#endif
	camera_sensor_deinit(sen_if);
err_attach_des_vin_cout:
	camera_run_cam_out(camera_index);
	if (camera_g_cfg()->partial_enable) {
		camera_run_cam_partial_in(camera_index, hcam, hdes, (int32_t)link, vin_fd);
		partial_flag = 1;
	}
err_attach_des_vin_cunlock:
	camera_handle_unlock(hcam);
	/* out des if need(this is the only link) */
	camera_handle_lock(hdes);
	des_first = 0;
	link_only = ((hdes->attach_vin_mask & ~((uint32_t)0x1U << (uint32_t)link)) == 0U) ? 1 : 0;
err_attach_des_vin_deinit:
	if (((link_only != 0) || (des_first != 0)) && (partial_flag == 0)) {
#ifdef CAM_DIAG
		cam_diag_desnode_unregister_with_busnum(hdes->deserial_index, des_if->bus_num);
#endif
		camera_deserial_deinit(des_if);
	}
err_attach_des_vin_out:
	if (((link_only != 0) || (des_first != 0)) && (partial_flag == 0))
		camera_run_des_out(deserial_index);
err_attach_des_vin_unlock:
	hdes->vin_handle[link] = (int64_t)0UL;
	hdes->attach_vin_mask &= ~((uint32_t)0x1U << (uint32_t)link);
	camera_handle_unlock(hdes);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach deserial link from vin
 *
 * @param[in] hdes: deserial handle struct
 * @param[in] link: the link to detach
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
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t camera_detach_deserial_from_vin(deserial_handle_st *hdes, camera_des_link_t link)
{
	int32_t ret = RET_OK;
	int32_t link_only = 1;
	char *cname, *dname;
	vpf_handle_t vin_fd;
	int32_t deserial_index, camera_index;
	camera_handle_st *hcam;
	deserial_info_t *des_if = NULL;
	sensor_info_t *sen_if = NULL;
	calib_info_t *cal_if = NULL;

	if ((hdes == NULL) || (link >= CAMERA_DES_LINKMAX))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_ri(hdes);
	deserial_index = hdes->deserial_index;
	dname = hdes->des_config.name;

	camera_handle_lock(hdes);
	if (hdes->vin_handle[link] == (vpf_handle_t)0UL) {
		cam_dbg("deserial %s link %d has detached\n",
			dname, link);
		camera_handle_unlock(hdes);
		return RET_OK;
	}
	vin_fd = hdes->vin_handle[link];
	// cam_dbg("deserial%d %s link %d detach from vin 0x%llx\n", deserial_index, dname, link, vin_fd);

	if (hdes->cam_handle[link] == NULL) {
		cam_dbg("deserial %s link %d detach 0x%llx without camera\n",
			dname, link, vin_fd);
		camera_handle_unlock(hdes);
		return RET_OK;
	}
	hcam = hdes->cam_handle[link];
	camera_index = hcam->camera_index;
	cname = hcam->cam_config.name;

	ret = camera_vpf_vin_detach_deserial(vin_fd, deserial_index, (int32_t)link, camera_index, &hdes->mipi_to);
	if (ret < 0)
		cam_err("deserial%d %s link %d camera%d %s detach vin 0x%llx error %d\n",
			deserial_index, dname, link, camera_index, cname, vin_fd, ret);
	camera_handle_unlock(hdes);

	camera_debug_hcall_rti(hcam, "detach_vin");
	camera_handle_lock(hcam);
	cam_dbg("deserial%d %s link %d camera%d %s detach from vin 0x%llx\n",
		deserial_index, dname, link, camera_index, cname, vin_fd);
	ret = camera_run_cam_get(camera_index, NULL, NULL, &sen_if, &cal_if);
	if ((ret < 0) || (sen_if == NULL)) {
		cam_err("camera%d %s get sensor_info error %d\n",
			camera_index, cname, ret);
	} else {
#ifdef CAM_DIAG
		ret = cam_diag_camnode_unregister_with_busnum(hcam->camera_index, hdes->deserial_index, sen_if->bus_num);
		if (ret < 0) {
			cam_err("camera%d in rx%d diag node unregister fail\n", hcam->camera_index, hdes->deserial_index);
		}
#endif
		ret = camera_sensor_deinit(sen_if);
		if (ret < 0)
			cam_err("camera%d %s deinit error %d\n",
				camera_index, cname, ret);
	}

	ret = camera_run_cam_out(camera_index);
	if (ret < 0)
		cam_err("camera%d %s out error %d\n",
			camera_index, cname, ret);

	hcam->vin_handle = (int64_t)0UL;
	hcam->attach_state = CAM_ATTACH_DESERIAL;
	cam_dbg("deserial%d %s link %d camera%d %s detach from vin 0x%llx done\n",
		deserial_index, dname, link, camera_index, cname, vin_fd);
	camera_handle_unlock(hcam);
	camera_debug_hcall_rto(hcam, "detach_vin");

	camera_handle_lock(hdes);
	link_only = ((hdes->attach_vin_mask & ~((uint32_t)0x1U << (uint32_t)link)) == 0U) ? 1 : 0;
	if (link_only != 0) {
		ret = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);
		if ((ret < 0) || (des_if == NULL)) {
			cam_warn("deserial%d %s get deserial_info ret %d\n",
				deserial_index, dname, ret);
		} else {
#ifdef CAM_DIAG
			ret = cam_diag_desnode_unregister_with_busnum(hdes->deserial_index, des_if->bus_num);
			if (ret < 0) {
				cam_err("deserial%d diag node unregister fail\n", hdes->deserial_index);
			}
#endif
			ret = camera_deserial_deinit(des_if);
			if (ret < 0)
				cam_warn("deserial%d %s deinit ret %d\n",
					deserial_index, dname, ret);

			ret = camera_run_des_out(deserial_index);
			if (ret < 0)
				cam_warn("deserial%d %s out ret %d\n",
						deserial_index, dname, ret);
		}
		hdes->attach_state = CAM_ATTACH_DEFAULT;
	}
	hdes->vin_handle[link] = (int64_t)0UL;
	hdes->attach_vin_mask &= ~((uint32_t)0x1U << (uint32_t)link);
	// cam_dbg("deserial%d %s link %d detach from vin 0x%llx done\n", deserial_index, dname, link, vin_fd);
	camera_handle_unlock(hdes);

	camera_debug_hcall_ro(hdes);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach deserial link from vin for partial
 * @param[in] link: the link to detach
 *
 * @param[in] hdes: deserial handle struct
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
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int32_t camera_detach_deserial_from_vin_partial(deserial_handle_st *hdes, camera_des_link_t link)
{
	int32_t ret = RET_OK;
	uint32_t l;
	int32_t link_only = 1;
	char *dname;
	int32_t deserial_index, camera_index;
	camera_handle_st *hcam;
	deserial_info_t *des_if = NULL;
	camera_partial_t partial = { 0 };

	if ((hdes == NULL) || (link >= CAMERA_DES_LINKMAX))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	deserial_index = hdes->deserial_index;
	dname = hdes->des_config.name;

	camera_handle_lock(hdes);

	if (hdes->cam_handle[link] == NULL) {
		cam_dbg("deserial%d %s link %d detach partial without camera\n",
			deserial_index, dname, link);
		camera_handle_unlock(hdes);
		return RET_OK;
	}
	hcam = hdes->cam_handle[link];
	ret = camera_run_cam_partial_get_by_handle(hcam, &partial);
	if (ret < 0) {
		cam_dbg("deserial%d %s link %d detach not partial ignore\n",
			deserial_index, dname, link);
		camera_handle_unlock(hdes);
		return RET_OK;
	}
	camera_debug_hcall_ri(hdes);

	camera_index = partial.camera_index;
	(void)camera_run_cam_partial_out(camera_index);

	if (hdes->attach_vin_mask == 0U) {
		/* if has other partial ? */
		for (l = (uint32_t)0; l < (uint32_t)CAMERA_DES_LINKMAX; l++) {
			if (l != (uint32_t)link) {
				hcam = hdes->cam_handle[l];
				ret = camera_run_cam_partial_get_by_handle(hcam, &partial);
				if (ret == 0) {
					link_only = 0;
					break;
				}
			}
		}
	} else {
		link_only = 0;
	}

	if (link_only != 0) {
		ret = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);
		if ((ret < 0) || (des_if == NULL)) {
			cam_warn("deserial%d %s get deserial_info ret %d\n",
				deserial_index, dname, ret);
		} else {
#ifdef CAM_DIAG
			ret = cam_diag_desnode_unregister_with_busnum(hdes->deserial_index, des_if->bus_num);
			if (ret < 0) {
				cam_err("deserial%d diag node unregister fail\n", hdes->deserial_index);
			}
#endif
			ret = camera_deserial_deinit(des_if);
			if (ret < 0)
				cam_warn("deserial%d %s deinit ret %d\n",
					deserial_index, dname, ret);

			ret = camera_run_des_out(deserial_index);
			if (ret < 0)
				cam_warn("deserial%d %s out ret %d\n",
						deserial_index, dname, ret);
		}
		hdes->attach_state = CAM_ATTACH_DEFAULT;
	}
	camera_handle_unlock(hdes);

	camera_debug_hcall_ro(hdes);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do attach camera to deserial by handle struct
 *
 * @param[in] hcam: camera handle struct
 * @param[in] hdes: deserial handle struct
 * @param[in] link: the link port to attach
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
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t camera_attach_to_deserial(camera_handle_st *hcam, deserial_handle_st *hdes, camera_des_link_t link)
{
	int32_t ret = RET_OK;
	char *cname, *dname;
	camera_handle_st *hcamx;
	vpf_handle_t vin_fd;

	if ((hcam == NULL) || (hdes == NULL) || (link >= CAMERA_DES_LINKMAX))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_ri(hcam);
	cname = hcam->cam_config.name;
	dname = hdes->des_config.name;

	camera_handle_lock(hdes);
	// cam_dbg("camera %s attach to deserial %s link %d\n", cname, dname, link);
	if (hdes->cam_handle[link] != NULL) {
		hcamx = hdes->cam_handle[link];
		cam_err("camera %s attach deserial %s link %d duplicated by camera%d %s error\n",
			cname, dname, link, hcamx->camera_index, hcamx->cam_config.name);
		camera_handle_unlock(hdes);
		return -HBN_STATUS_CAM_ALREADY_BINDED;
	}

	hdes->cam_handle[link] = hcam;
	/* auto fill link_desp here prepare for init */
	if (hdes->des_config.link_desp[link][0] == '\0') {
		ret = camera_sensor_get_link_desp(hcam, hdes->des_config.link_desp[link], CAMERA_DES_PORTDESP_LEN);
		if (ret == RET_OK)
			cam_info("deserial %s link[%d]: %s\n",
				dname, link, hdes->des_config.link_desp[link]);
	}
	camera_handle_lock(hcam);
	hcam->deserial_link = (int32_t)link;
	hcam->attach_state = CAM_ATTACH_DESERIAL;
	hcam->des_handle = hdes;
	camera_handle_unlock(hcam);

	vin_fd = hdes->vin_handle[link];
	camera_handle_unlock(hdes);
	if (vin_fd != (vpf_handle_t)0UL) {
		/* if des attached to vin, attach camera this time */
		ret = camera_attach_deserial_to_vin(hdes, link, vin_fd);
		if (ret < 0) {
			cam_err("camera %s attach deserial %s link %d to vin 0x%llx error %d\n",
				cname, dname, link, vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_cam_detach;
		}
		camera_handle_lock(hcam);
		hcam->attach_state = CAM_ATTACH_DES_VIN;
		camera_handle_unlock(hcam);
		cam_dbg("camera %s attach deserial %s link %d to vin 0x%llx\n",
			cname, dname, link, vin_fd);
	} else {
		cam_dbg("camera %s attach deserial %s link %d without vin\n",
			cname, dname, link);
	}

	// cam_dbg("camera %s attach to deserial %s link %d done\n", cname, dname, link);
	camera_debug_hcall_ro(hcam);
	return RET_OK;

err_attach_cam_detach:
	hdes->cam_handle[link] = NULL;
	camera_handle_lock(hcam);
	hcam->deserial_link = -1;
	hcam->attach_state = CAM_ATTACH_DEFAULT;
	hcam->des_handle = NULL;
	camera_handle_unlock(hcam);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach camera from deserial
 *
 * @param[in] hcam: camera handle struct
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
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int32_t camera_detach_from_deserial(camera_handle_st *hcam)
{
	int32_t ret = RET_OK;
	int32_t l_link;
	char *cname, *dname;
	deserial_handle_st *hdes;
	camera_attach_state_t state;
	camera_partial_t partial = { 0 };

	if (hcam == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hcam);
	cname = hcam->cam_config.name;

	camera_handle_lock(hcam);
	state = hcam->attach_state;
	l_link = hcam->deserial_link;
	hdes = hcam->des_handle;
	camera_handle_unlock(hcam);

	// cam_dbg("camera %s deattach from deserial %s link %d\n", hcam->cam_config.name, hdes->des_config.name, link);
	if ((state == CAM_ATTACH_DES_VIN) && (hdes != NULL)) {
		dname = hdes->des_config.name;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = camera_detach_deserial_from_vin(hdes, l_link);
		if (ret < 0) {
			cam_err("camera %s detach deserial %s link %d from vin error %d\n",
				cname, dname, l_link, ret);
		} else {
			cam_dbg("camera %s detach deserial %s link %d from vin\n",
				cname, dname, l_link);
		}
		camera_handle_lock(hcam);
		hcam->attach_state = CAM_ATTACH_DESERIAL;
		state = hcam->attach_state;
		camera_handle_unlock(hcam);
	} else {
		/* detach partial if need */
		ret = camera_run_cam_partial_get_by_handle(hcam, &partial);
		if (ret == 0) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)camera_detach_deserial_from_vin_partial(partial.des_handle, partial.des_link);
		}
	}

	if (state == CAM_ATTACH_DESERIAL) {
		camera_handle_lock(hcam);
		hcam->deserial_link = -1;
		hcam->attach_state = CAM_ATTACH_DEFAULT;
		hcam->des_handle = NULL;
		camera_handle_unlock(hcam);
		if (hdes != NULL) {
			dname = hdes->des_config.name;
			camera_handle_lock(hdes);
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			hdes->cam_handle[l_link] = NULL;
			camera_handle_unlock(hdes);
			cam_dbg("camera %s detach deserial %s link %d\n",
				cname, dname, l_link);
		} else {
			cam_warn("camera %s detach deserial unknown link %d\n",
				cname, l_link);
		}
	}
	// cam_dbg("camera %s deattach from deserial %s link %d done\n", hcam->cam_config.name, hdes->des_config.name, link);

	camera_debug_hcall_ro(hcam);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief do attach txser by handle struct and link to vin
 *
 * @param[in] htxs: txser handle struct
 * @param[in] csi: the csi port to attach
 * @param[in] vin_fd: vin handle fd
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
int32_t camera_attach_txser_to_vin(txser_handle_st *htxs, camera_txs_csi_t csi, vpf_handle_t vin_fd)
{
	int32_t ret = RET_OK;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t link_map;
	uint32_t i, csi_only = 1, txs_first = 0;
	txser_info_t *txs_if = NULL;
	mipi_config_t *mipi_from_rx;
	char *tname;
	int32_t txser_index, tx_index = -1;
	uint64_t start_us, use_us;

	if ((htxs == NULL) || (csi >= CAMERA_TXS_CSIMAX) || (vin_fd == (vpf_handle_t)0UL))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_ri(htxs);
	tname = htxs->txs_config.name;
	start_us = camera_sys_gettime_us();

	camera_handle_lock(htxs);
	// cam_dbg("txser %s link %d attach to vin 0x%llx\n", tname, link, vin_fd);

	link_map = htxs->txs_config.link_map;
	if (!TXS_LINK_MAP_CSI_VALID(link_map, csi)) {
		cam_err("txser %s csi %d invalid by link_map 0x%x to attach 0x%llx error\n",
			tname, csi, link_map, vin_fd);
		camera_handle_unlock(htxs);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	for (i = 0; i < (uint32_t)CAMERA_TXS_CSIMAX; i++) {
		if ((i != (uint32_t)csi) && (htxs->vin_handle[i] != (vpf_handle_t)0UL))
			csi_only = 0;
	}

	if (htxs->vin_handle[csi] == (int64_t)0UL) {
		htxs->vin_handle[csi] = vin_fd;
	} else if (htxs->vin_handle[csi] != vin_fd) {
		cam_err("txser %s csi %d attached 0x%llx error\n",
			tname, csi, htxs->vin_handle[csi]);
		camera_handle_unlock(htxs);
		return -HBN_STATUS_CAM_FLOW_EXIST;
	} else {
		//No action required
	}

	/* if attached ? */
	txser_index = htxs->txser_index;
	if (txser_index >= 0) {
		ret = camera_run_txs_get(txser_index, NULL, NULL, &txs_if);
		if ((ret < 0) || (txs_if == NULL)) {
			txser_index = -1;
		}
	}
	/* first time attach ? */
	if (txser_index < 0) {
		/* manual set tx_index if mipi bypass config */
		if ((htxs->txs_config.mipi_cfg != NULL) && (htxs->txs_config.mipi_cfg->bypass != NULL))
			tx_index = htxs->txs_config.mipi_cfg->bypass->tx_index;
		/* bus_select: 0-main bus should tx bypass, !0-second bus maybe des bypass:1-first,2-second */
		if ((tx_index >= 0) || (htxs->txs_config.bus_select == 0U)) {
			/* get vin attr for flow/rx/bus info */
			ret = camera_vpf_get_vin_attr_tx(vin_fd, tx_index, &htxs->vin_attr);
			if (ret < 0) {
				cam_err("vin 0x%llx get attr tx error %d\n", vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_attach_txs_vin_unlock;
			}
		} else {
			/* get vin attr for flow/rx/bus info */
			ret = camera_vpf_get_vin_attr(vin_fd, &htxs->vin_attr);
			if (ret < 0) {
				cam_err("vin 0x%llx get attr rx error %d\n", vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_attach_txs_vin_unlock;
			}
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
		txser_index = (int32_t)VIN_ATTR_TO_TXSER_INDEX(&htxs->vin_attr, htxs->txs_config.bus_select);
		/* prepare plug in runtime get sensor_info to run */
		ret = camera_run_txs_in(txser_index, htxs, &txs_if);
		if ((ret < 0) || (txs_if == NULL)) {
			cam_err("txser %s attach as txser%d error %d\n",
				tname, txser_index, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_txs_vin_unlock;
		}

		/* bind ops for txser lib call */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ret = camera_txser_ops_bind(htxs, txs_if);
		if (ret < 0) {
			cam_err("txser%d %s bind ops error %d\n",
				txser_index, tname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_txs_vin_out;
		}

		/* parse txser_info for txser lib call */
		ret = camera_txser_config_parse(htxs, txs_if);
		if (ret < 0) {
			cam_err("txser%d %s config parse error %d\n",
				txser_index, tname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_txs_vin_out;
		}

		/* call txser lib to run init hw really */
		ret = camera_txser_init(txs_if);
		if (ret < 0) {
			cam_err("txser%d %s init error %d\n",
				txser_index, tname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_txs_vin_out;
		}
		txs_first = 1;
	}

	if (txs_first != (uint32_t)0) {
		mipi_from_rx = camera_run_mipi_config_by_vin_fd(vin_fd);
		ret = camera_txser_csi_attr_parse(htxs, txs_if, mipi_from_rx, &htxs->mipi_to, &htxs->bypass_to);
		if (ret < 0) {
			cam_err("txser%d %s csi attr parse error %d\n",
				txser_index, tname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_txs_vin_cdeinit;
		}
	}

	/* attach to vin: call mipi run init hw really */
	ret = camera_vpf_vin_attach_txser(vin_fd, txser_index, &htxs->mipi_to);
	if (ret < 0) {
		cam_err("txser%d %s csi %d attach vin 0x%llx error %d\n",
			txser_index, tname, csi, vin_fd, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_attach_txs_vin_cdeinit;
	}

	if (txs_first != (uint32_t)0) {
		ret = camera_run_txs_good(txser_index);
		if (ret < 0) {
			cam_err("txser%d %s good error %d\n",
				txser_index, tname, ret);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_attach_txs_vin_detach;
		}
	}

	/* attach done */
	htxs->attach_state = CAM_ATTACH_VIN;
	use_us = camera_sys_gettime_us() - start_us;
	cam_dbg("txser%d %s attach to vin 0x%llx done %lu.%03lums\n",
		txser_index, tname, vin_fd,
		CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us));
	camera_handle_unlock(htxs);
	camera_debug_hcall_ro(htxs);
	return ret;

err_attach_txs_vin_detach:
	camera_vpf_vin_detach_txser(vin_fd, txser_index, &htxs->mipi_to);
err_attach_txs_vin_cdeinit:
	if (txs_first != (uint32_t)0) {
#ifdef CAM_DIAG
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_diag_txsnode_unregister_with_busnum(txs_if->index, txs_if->bus_num);
#endif
		camera_txser_deinit(txs_if);
	}
err_attach_txs_vin_out:
	if ((csi_only != (uint32_t)0) || (txs_first != (uint32_t)0))
		camera_run_txs_out(txser_index);
err_attach_txs_vin_unlock:
	htxs->vin_handle[csi] = (int64_t)0;
	camera_handle_unlock(htxs);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach txser link from vin
 *
 * @param[in] htxs: txser handle struct
 * @param[in] csi: the csi port to detach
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
int32_t camera_detach_txser_from_vin(txser_handle_st *htxs, camera_txs_csi_t csi)
{
	int32_t ret = RET_OK;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t link_map;
	uint32_t i, csi_only = 1;
	char *tname;
	vpf_handle_t vin_fd;
	int32_t txser_index;
	txser_info_t *txs_if = NULL;

	if ((htxs == NULL) || (csi >= CAMERA_TXS_CSIMAX))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	camera_debug_hcall_ri(htxs);
	txser_index = htxs->txser_index;
	tname = htxs->txs_config.name;

	camera_handle_lock(htxs);
	link_map = htxs->txs_config.link_map;
	if (!TXS_LINK_MAP_CSI_VALID(link_map, csi)) {
		cam_dbg("txser %s csi%d invalid by link_map 0x%x to detach ignore\n",
			tname, csi, link_map);
		camera_handle_unlock(htxs);
		return RET_OK;
	}
	for (i = (uint32_t)0; i < (uint32_t)CAMERA_TXS_CSIMAX; i++) {
		if ((i != (uint32_t)csi) && (htxs->vin_handle[i] != (int64_t)0UL))
			csi_only = 0;
	}

	if (htxs->vin_handle[csi] == (int64_t)0UL) {
		cam_dbg("txser %s csi %d has detached\n", tname, csi);
		camera_handle_unlock(htxs);
		camera_debug_hcall_ro(htxs);
		return RET_OK;
	}
	vin_fd = htxs->vin_handle[csi];
	// cam_dbg("txser%d %s link %d detach from vin 0x%llx\n", txser_index, tname, link, vin_fd);

	ret = camera_vpf_vin_detach_txser(vin_fd, txser_index, &htxs->mipi_to);
	if (ret < 0)
		cam_err("txser%d %s csi %d detach vin 0x%llx error %d\n",
			txser_index, tname, csi, vin_fd, ret);

	if (csi_only) {
		ret = camera_run_txs_get(txser_index, NULL, NULL, &txs_if);
		if ((ret < 0) || (txs_if == NULL)) {
			cam_err("txser%d %s get txser_info error %d\n",
				txser_index, tname, ret);
		} else {
#ifdef CAM_DIAG
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			cam_diag_txsnode_unregister_with_busnum(txs_if->index, txs_if->bus_num);
#endif
			ret = camera_txser_deinit(txs_if);
			if (ret < 0)
				cam_err("txser%d %s deinit error %d\n",
					txser_index, tname, ret);
		}

		ret = camera_run_txs_out(txser_index);
		if (ret < 0)
			cam_err("txser%d %s out error %d\n",
				txser_index, tname, ret);
		htxs->attach_state = CAM_ATTACH_DEFAULT;
	}
	htxs->vin_handle[csi] = (int64_t)0UL;
	// cam_dbg("txser%d %s link %d detach from vin 0x%llx done\n", txser_index, tname, link, vin_fd);
	camera_handle_unlock(htxs);

	camera_debug_hcall_ro(htxs);
	return ret;
}

void camera_runtime_init_done(void)
{
#ifdef CAM_DIAG
	set_diag_thread_status((int32_t)DIAG_JUDGE_CAM_INIT_DONE);
#endif
}


int32_t camera_run_state_clear(int32_t camera_index)
{
	int32_t ret;
	camera_handle_st *hcam = NULL;
	sensor_info_t *sen_if = NULL;
	deserial_info_t *des_if = NULL;


	ret = camera_run_cam_get(camera_index, NULL, &hcam, &sen_if, NULL);
	if ((ret < 0) || (sen_if == NULL) || (hcam == NULL)) {
		cam_err("camera%d runtime clear error\n",
			camera_index);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	des_if = (deserial_info_t *)(sen_if->deserial_info);
	if (des_if == NULL) {
		cam_err("camera%d %s deserial info error\n",
			hcam->camera_index, hcam->cam_config.name);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_state_clear(des_if, sen_if->deserial_port);
	if (ret < 0)
		cam_err("camera%d %s start clear error %d\n",
			hcam->camera_index, hcam->cam_config.name, ret);

	return ret;
}