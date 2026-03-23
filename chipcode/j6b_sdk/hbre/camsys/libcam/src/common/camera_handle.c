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

#define pr_mod	"camera_hdl"

#include <string.h>

#include "camera_env.h"
#include "camera_log.h"

#include "cam_config.h"
#include "cam_runtime.h"
#include "cam_handle.h"

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief malloc a camera handle struct for type
 * 0
 *
 * @param[in] type: camera handle type, see: camera_handle_type_t
 * @param[in] param: handle self-cust param string to save
 *
 * @return !NULL-camera handle head pointer malloc get
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
camera_handle_head_t* camera_handle_malloc(camera_handle_type_t type, char *param)
{
	int32_t ret, size, param_size;
	camera_handle_head_t *head;
	char *param_buffer = NULL;
	int32_t id = camera_handle_mgr_get_id();
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	camera_handle_head_t head_init = CAM_HANDLE_HEAD_INIT(type, id);

	if (id < 0) {
		cam_err("get id error cannot over %d handler\n", CAM_HANDLE_NUM_MAX);
		return NULL;
	}

	/* get type size and malloc */
	switch (type) {
	case CAM_HANDLE_CAMERA:
		size = (int32_t)sizeof(camera_handle_st);
		break;
	case CAM_HANDLE_DESERIAL:
		size = (int32_t)sizeof(deserial_handle_st);
		break;
	case CAM_HANDLE_TXSER:
		size = (int32_t)sizeof(txser_handle_st);
		break;
	case CAM_HANDLE_INVALID:
	case CAM_HANDLE_UNSUPPORTED:
	default:
		size = 0;
		break;
	}
	if (size < (int32_t)sizeof(camera_handle_head_t)) {
		cam_err("handle type %d size %d error\n", type, size);
		camera_handle_mgr_put_id(id);
		return NULL;
	}
	/* malloc handle memory */
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	head = (camera_handle_head_t *)malloc((size_t)size);
	if (head == NULL) {
		cam_err("handle malloc for type %d error\n", type);
		camera_handle_mgr_put_id(id);
		return NULL;
	}
	if (param != NULL) {
		/* malloc buffer for param if need */
		param_size = (int32_t)strlen(param) + (int32_t)1;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		param_buffer = (char *)malloc((size_t)param_size);
		if (param_buffer == NULL) {
			cam_err("handle param malloc for type %d error\n", type);
			camera_handle_mgr_put_id(id);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(head);
			return NULL;
		}
		strcpy(param_buffer, param);
	}
	/* init and fill head info */
	memset((void*)head, 0, (size_t)size);
	memcpy(head, &head_init, sizeof(camera_handle_head_t));
	/* set this id as valid */
	ret = camera_handle_mgr_set_id(id, head);
	if (ret < 0) {
		cam_err("handle set id %d for type %d error\n", id, type);
		camera_handle_mgr_put_id(id);
		if (param_buffer != NULL)
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(param_buffer);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(head);
		return NULL;
	}
	/* init the head realy */
	head->param_buffer = param_buffer;
	camera_mutex_init(&head->mutex, NULL);
	cam_dbg("malloc id %d fd 0x%llx%s\n", id, head->fd, (param != NULL) ? " with param" : "");

	return head;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief free the handle pointer
 *
 * @param[in] handle: the handle head pointer to free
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
int32_t camera_handle_free(camera_handle_head_t *head)
{
	int32_t id;

	if (head == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	id = head->id;
	/* reset head: mark as bad */
	if (head->param_buffer != NULL)
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(head->param_buffer);
	camera_mutex_destroy(&head->mutex);
	memset(head, 0, sizeof(camera_handle_head_t));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(head);
	camera_handle_mgr_put_id(id);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get the handle pointer by fd
 *
 * @param[in] fd: the handle fd
 *
 * @return !NULL:Success-the handle head pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static camera_handle_head_t *camera_handle_by_fd(camera_handle_fd_t fd)
{
	uint32_t id = CAM_HANDLE_FD_TO_ID(fd);

	if ((int32_t)id < 0) {
		cam_err("fd 0x%llx not match\n", fd);
		return NULL;
	}
	return camera_handle_mgr_by_id((int32_t)id);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get the camera index by fd
 *
 * @param[in] cam_fd: the camera handle fd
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t camera_index_by_fd(camera_handle_t cam_fd)
{
	camera_handle_head_t *head;

	if (!CAMERA_HANDLE_TCHECK(cam_fd)) {
		return -RET_ERROR;
	}
	head = camera_handle_by_fd(cam_fd);
	if (head == NULL) {
		return -RET_ERROR;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	return (CAMERA_HANDLE_ST(head))->camera_index;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get the camera handle struct point by fd
 *
 * @param[in] cam_fd: the camera handle fd
 * @param[in] func: the call func name for error info show
 *
 * @return !NULL:Success-the camera_handle_st pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
camera_handle_st* camera_handle_st_by_fd(camera_handle_t cam_fd, const char *func)
{
	camera_handle_head_t *head;
	const char *desp = (func != NULL) ? func : "check";

	if (!CAMERA_HANDLE_TCHECK(cam_fd)) {
		cam_info("%s cam_fd 0x%llx not open\n", desp, cam_fd);
		return NULL;
	}
	head = camera_handle_by_fd(cam_fd);
	if (head == NULL) {
		cam_err("%s cam_fd 0x%llx not match error\n", desp, cam_fd);
		return NULL;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	return CAMERA_HANDLE_ST(head);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get the deserial handle struct point by fd
 *
 * @param[in] cam_fd: the deserial handle fd
 * @param[in] func: the call func name for error info show
 *
 * @return !NULL:Success-the deserial_handle_st pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
deserial_handle_st* deserial_handle_st_by_fd(deserial_handle_t des_fd, const char *func)
{
	camera_handle_head_t *head;
	const char *desp = (func != NULL) ? func : "check";

	if (!DESERIAL_HANDLE_TCHECK(des_fd)) {
		cam_err("%s des_fd 0x%llx not valid error\n", desp, des_fd);
		return NULL;
	}
	head = camera_handle_by_fd(des_fd);
	if (head == NULL) {
		cam_err("%s des_fd 0x%llx not match error\n", desp, des_fd);
		return NULL;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	return DESERIAL_HANDLE_ST(head);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get the deserial handle struct point by fd
 *
 * @param[in] cam_fd: the deserial handle fd
 * @param[in] func: the call func name for error info show
 *
 * @return !NULL:Success-the txser_handle_st pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
txser_handle_st* txser_handle_st_by_fd(txser_handle_t txs_fd, const char *func)
{
	camera_handle_head_t *head;
	const char *desp = (func != NULL) ? func : "check";

	if (!TXSER_HANDLE_TCHECK(txs_fd)) {
		cam_err("%s txs_fd 0x%llx not valid error\n", desp, txs_fd);
		return NULL;
	}
	head = camera_handle_by_fd(txs_fd);
	if (head == NULL) {
		cam_err("%s txs_fd 0x%llx not match error\n", desp, txs_fd);
		return NULL;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	return TXSER_HANDLE_ST(head);
}
