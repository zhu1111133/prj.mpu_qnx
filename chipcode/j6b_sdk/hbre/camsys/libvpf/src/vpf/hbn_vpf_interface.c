//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: hbn_vpf_interface.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include <errno.h>
#include <string.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "hbn_vpf_interface.h"
#include "vpf_inter_interface.h"
#include "chip_module_interface.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
#include "vpf_buf_mgr.h"
#include "vpf_cfg_parse.h"
#include "vpf_error.h"
#include "hb_camsys_osal.h"

osal_static hbn_version_t g_vpf_version = { 1, 2 };

#define VIO_MAX_FRAMES 16u

#define INPUT_HW_ID_MASK 0xF0000000
#define INPUT_HW_ID_SHIFT 28u
#define OUTPUT_MODULE_MASK 0x0F000000u
#define OUTPUT_MODULE_SHIFT 24u
#define OUTPUT_HW_ID_MASK 0x00F00000u
#define OUTPUT_HW_ID_SHIFT 20u
#define OUTPUT_CH_MASK 0x000F0000u
#define OUTPUT_CH_SHIFT 16u
#define OUTPUT_CTXID_MASK 0x0000F000u
#define OUTPUT_CTXID_SHIFT 12u
#define INPUT_MODULE_MASK 0x00000F00u
#define INPUT_MODULE_SHIFT 8u
#define INPUT_CH_MASK 0x000000F0u
#define INPUT_CH_SHIFT 4u
#define INPUT_CTXID_MASK 0x0000000Fu
#define INPUT_CTXID_SHIFT 0u

#define FLOW_FD_MAGIC 0x4321u
#define FLOW_FD_TRANS_MAGIC(fd) (fd << 16 | FLOW_FD_MAGIC)
#define VNODE_FD_MAGIC 0x8765u
#define PIPELINE_MAGIC_NUM 0x5050u
#define FLOW_MAGIC_MASK 0xffffu

#define TIME_UNIT_1000 1000UL
#define TIME_UNIT_1000000 1000000UL

#define VNODE_FD_MAXIMUM 512u
#define ERR_INFO_SIZE 1024u

osal_static vflow_entity_t *g_vflow[HBN_VFLOW_PIPELINE_MAX] = { 0 }; //global vflow entity handle for vflow control
osal_static vnode_entity_t *g_vnode[VNODE_FD_MAXIMUM] = { 0 }; //gloabl vflow vnode entity handle, for vnode control
osal_static hbn_vflow_handle_t g_vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 }; //global vflow fd for backup;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
osal_static int32_t g_vnode_index = 0; //for find vnode
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static pthread_mutex_t vpf_mlock = PTHREAD_MUTEX_INITIALIZER;
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief transfer magic fd to vflow entity handle
 *
 * @param[in] uint32_t val:magic fd
 * @param[out] None
 *
 * @retval NO NULL: handle of vflow entity
 * @retval NULL: Fail
 *
 * @data_read g_vflow
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

vflow_entity_t *magic_fd_trans_vflow(uint32_t val)
{
	if ((val & FLOW_MAGIC_MASK) == FLOW_FD_MAGIC && (val >> 16) < HBN_VFLOW_PIPELINE_MAX)
		return g_vflow[val >> 16];

	return NULL;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief transfer magic fd to vnode entity handle
 *
 * @param[in] val: magic fd
 * @param[out] None
 *
 * @retval NO NULL: handle of vnode entity
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
vnode_entity_t *magic_fd_trans_vnode(int64_t val)
{
	if (((uint64_t)val & FLOW_MAGIC_MASK) == VNODE_FD_MAGIC && ((uint64_t)val >> 16u) < VNODE_FD_MAXIMUM)
		return g_vnode[(uint64_t)val >> 16];

	return NULL;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Add atomic refrence count of vnode
 *
 * @param[in] val: magic fd
 * @param[out] None
 *
 * @retval refrence count value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static uint32_t vnode_atomic_add_refcnt(vnode_entity_t *vnode)
{
	uint32_t ref_cnt;

	pthread_mutex_lock(&vnode->lock);
	vnode->ref_cnt++;
	ref_cnt = vnode->ref_cnt;
	pthread_mutex_unlock(&vnode->lock);

	return ref_cnt;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Decrease atomic refrence count of vnode
 *
 * @param[in] val: magic fd
 * @param[out] None
 *
 * @retval refrence count value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static uint32_t vnode_atomic_dec_refcnt(vnode_entity_t *vnode)
{
	uint32_t ref_cnt;

	pthread_mutex_lock(&vnode->lock);
	vnode->ref_cnt--;
	ref_cnt = vnode->ref_cnt;
	pthread_mutex_unlock(&vnode->lock);

	return ref_cnt;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode mode
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] mode: mode to be set
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status vnode_set_mode(hbn_vnode_handle_t vnode_fd, uint32_t mode)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	vnode->mode = mode;

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode mode
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval mode: vnode mode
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
int32_t vnode_get_mode(hbn_vnode_handle_t vnode_fd)
{
	vnode_entity_t *vnode;
	int32_t ret = 0;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	return (int32_t)vnode->mode;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief alloc magic fd for vnode entity
 *
 * @param[in] *vnode: vnode entity handle
 * @param[out] None
 *
 * @retval vnode handle: Success
 * @retval -1: Fail
 *
 * @data_read g_vnode, g_vnode_index
 * @data_updated g_vnode, g_vnode_index
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static hbn_vnode_handle_t vnode_alloc_magic_fd(vnode_entity_t *vnode)
{
	int64_t ret;
	int32_t i;
	int32_t cur_index;

	pthread_mutex_lock(&vpf_mlock);
	for (i = 0; i < (int32_t)VNODE_FD_MAXIMUM; i++) {
		cur_index = (i + g_vnode_index) % (int32_t)VNODE_FD_MAXIMUM;
		if (g_vnode[cur_index] == NULL) {
			uint64_t cur_magic_id = (uint64_t)cur_index << 16u | VNODE_FD_MAGIC;
			ret = (int64_t)cur_magic_id;
			g_vnode_index = cur_index;
			g_vnode[cur_index] = vnode;
			vnode->magic_id = ret;
			break;
		}
	}
	if (i == (int32_t)VNODE_FD_MAXIMUM) {
		vpf_err("alloc fd failed\n");
		ret = -1;
	}
	pthread_mutex_unlock(&vpf_mlock);

	vpf_log("cur_index %d\n", cur_index);

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief free magic fd for vnode entity
 *
 * @param[in] *vnode: vnode entity handle
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static void vnode_free_magic_fd(vnode_entity_t *vnode)
{
	g_vnode[(uint64_t)vnode->magic_id >> 16] = NULL;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief open vnode
 *
 * @param[in] vnode_type: vnode type
 * @param[in] hw_id: vpm module hw id
 * @param[in] ctx_id: vpm module context id
 * @param[in] *vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_open(hb_vnode_type vnode_type, uint32_t hw_id, int32_t ctx_id, hbn_vnode_handle_t *vnode_fd)
{
	int32_t ret = 0;
	hbn_vnode_handle_t magic_fd;
	vnode_entity_t *vnode;
	vnode_module_t *vnode_module;

	if (vnode_fd == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("vnode_fd is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_module = vnode_find_module(vnode_type);
	if (vnode_module == NULL || vnode_module->vnode_open == NULL) {
		ret = -HBN_STATUS_INVALID_NODETYPE;
		vpf_err("find module failed %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	vnode = (vnode_entity_t *)osal_malloc(sizeof(vnode_entity_t));
	if (vnode == NULL) {
		ret = -HBN_STATUS_NOMEM;
		vpf_err("vnode create failed %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	memset(vnode, 0, sizeof(vnode_entity_t));
	vnode->hw_id = hw_id;
	vnode->ctx_id = ctx_id;
	vnode->vnode_type = vnode_type;
	clock_gettime(CLOCK_MONOTONIC_RAW, &vnode->init_timestamps);
	(void)pthread_mutex_init(&vnode->lock, NULL);
	vnode->ref_cnt = 0;
	magic_fd = vnode_alloc_magic_fd(vnode);
	if (magic_fd < 0) {
		ret = -HBN_STATUS_INVALID_VNODE_FD;
		vpf_err("alloc magic fd failed %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	vpf_log("vnode create done.\n");

	ret = vnode_module->vnode_open(vnode);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	*vnode_fd = magic_fd;
	vnode->vnode_attr_check = vnode_module->vnode_attr_check;
	vpf_log("%s ctx %d vnode open\n", vnode->name, vnode->ctx_id);

	return ret;
err2:
	vnode_free_magic_fd(vnode);
err1:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(vnode);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief close vnode
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
hobot_status hbn_vnode_close(hbn_vnode_handle_t vnode_fd)
{
	int32_t ret = 0;
	uint32_t i;
	vnode_entity_t *vnode;
	vnode_module_t *vnode_module;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_NODE_UNEXIST;
	}

	vnode_module = vnode_find_module(vnode->vnode_type);
	if (vnode_module == NULL || vnode_module->vnode_close == NULL) {
		vpf_err("%s find module failed\n", vnode->name);
		return -HBN_STATUS_INVALID_NODETYPE;
	}

	pthread_mutex_lock(&vnode->lock);
	if (vnode->vnode_status == VNODE_DEINIT) {
		vpf_warn("vnode already close, please check.");
		pthread_mutex_unlock(&vnode->lock);
		return ret;
	}
	vnode->vnode_status = VNODE_DEINIT;
	pthread_mutex_unlock(&vnode->lock);

	ret = vnode_module->vnode_close(vnode);

	for (i = 0; i < MAX_CHN; i++) {
		if ((vnode->ichn_active & 1u << i) != 0u)
			vpf_node_close(vnode->ichn_fd[i]);
		if ((vnode->ochn_active & 1u << i) != 0u)
			vpf_node_close(vnode->ochn_fd[i]);
		if (vnode->out_buf_mgr[i] != NULL)
			vnode_buf_mgr_destroy(vnode->out_buf_mgr[i]);
	}

	if (vnode->cb_run == 1u) {
		vnode->cb_run = 0;
		pthread_join(vnode->cb_thread, NULL);
	}
	vnode_free_magic_fd(vnode);
	pthread_mutex_destroy(&vnode->lock);

	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(vnode);

	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode attribute
 *
 * @param[in] void *attr: vnode attribute
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_set_attr_s(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	int32_t ret = 0;
	uint32_t i;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_attr_check != NULL) {
		ret = vnode->vnode_attr_check(attr, SET_ATTR);
		if (ret < 0) {
			vpf_err("attr check fail %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	for (i = 0; i < MAX_CHN; i++) {
		if ((vnode->ochn_active & 1u << i) != 0u) {
			ret = vpf_ioc_set_attr(vnode->ochn_fd[i], attr, size);
			if (ret < 0) {
				ret = -HBN_STATUS_ILLEGAL_ATTR;
				vpf_err("%s ctx%d: vpf_ioc_set_attr failed %s %s\n", vnode->name, vnode->ctx_id,
					vpf_err_type(ret), vpf_err_info(ret));
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}
		}
		if ((vnode->ichn_active & 1u << i) != 0u) {
			ret = vpf_ioc_set_attr(vnode->ichn_fd[i], attr, size);
			if (ret < 0) {
				ret = -HBN_STATUS_ILLEGAL_ATTR;
				vpf_err("%s ctx%d: vpf_ioc_set_attr failed %s %s\n", vnode->name, vnode->ctx_id,
					vpf_err_type(ret), vpf_err_info(ret));
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}
		}
	}

	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode attribute
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_get_attr_s(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	int32_t ret;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->ichn_fd[0] <= 0) {
		ret = -HBN_STATUS_INVALID_ICHNID_FD;
		vpf_err("%s ctx %d vnode src fd error;%s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_get_attr(vnode->ichn_fd[0], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_get_attr failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vpf_dbg("%s ctx%d done\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode extra attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_attr_ex_s(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	int32_t ret;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->ichn_fd[0] <= 0) {
		ret = -HBN_STATUS_INVALID_ICHNID_FD;
		vpf_err("%s ctx %d vnode src fd error;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_attr_check != NULL) {
		ret = vnode->vnode_attr_check(attr, SET_ATTR_EX);
		if (ret < 0) {
			vpf_err("attr check fail %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	ret = vpf_ioc_set_attr_ex(vnode->ichn_fd[0], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_attr_ex failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_set_attr_ex(vnode->ochn_fd[0], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_attr_ex failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vpf_dbg("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);

err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get extra vnode attribute
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_get_attr_ex_s(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	int32_t ret;
	vnode_entity_t *vnode;

	vpf_log("start\n");
	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->ichn_fd[0] <= 0) {
		ret = -HBN_STATUS_INVALID_ICHNID_FD;
		vpf_err("%s ctx %d vnode src fd error;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_get_attr_ex(vnode->ichn_fd[0], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_get_attr_ex failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode output buffer attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_set_ochn_buf_attr(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id,
					 hbn_buf_alloc_attr_t *alloc_attr)
{
	int32_t ret;
	uint32_t i;
	struct vbuf_group_info vbuf_group;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	vnode_entity_t *vnode;

	if (alloc_attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id,
			ochn_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_reqbufs(vnode->ochn_fd[ochn_id], alloc_attr, sizeof(*alloc_attr));
	if (ret < 0) {
		ret = -HBN_STATUS_REQ_BUF_FAIL;
		vpf_err("%s ctx %d vpf_ioc_reqbufs failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->out_buf_mgr[ochn_id] == NULL) {
		buf_mgr = vnode_buf_mgr_create(alloc_attr->buffers_num, vnode->image_group);
		if (buf_mgr == NULL) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		vnode->out_buf_mgr[ochn_id] = buf_mgr;
	} else {
		buf_mgr = vnode->out_buf_mgr[ochn_id];
	}

	for (i = 0; i < alloc_attr->buffers_num; i++) {
		memset(&vbuf_group, 0, sizeof(struct vbuf_group_info));
		vbuf_group.index = i;
		ret = vpf_ioc_querybuf(vnode->ochn_fd[ochn_id], &vbuf_group, sizeof(vbuf_group));
		if (ret < 0) {
			ret = -HBN_STATUS_QUERY_BUF_FAIL;
			vpf_err("%s ctx %d vpf_ioc_querybuf failed %s %s\n", vnode->name, vnode->ctx_id,
				vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}

		if (vnode->image_group == 1)
			ret = buffer_mgr_image_group_map(&buf_mgr->image_group[i], &vbuf_group);
		else
			ret = buffer_mgr_image_map(&buf_mgr->image[i], &vbuf_group);
	}

	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_set_ochn_attr_s(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_attr_check != NULL) {
		ret = vnode->vnode_attr_check(attr, SET_OCHN_ATTR);
		if (ret < 0) {
			vpf_err("attr check fail %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	ret = vpf_ioc_set_och_attr(vnode->ochn_fd[ochn_id], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_attr failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vnode->ochn_init_state |= 1u << ochn_id;

	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_ochn_attr_ex_s(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_attr_check != NULL) {
		ret = vnode->vnode_attr_check(attr, SET_OCHN_ATTR_EX);
		if (ret < 0) {
			vpf_err("attr check fail %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	ret = vpf_ioc_set_och_attr_ex(vnode->ochn_fd[ochn_id], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_och_attr_ex failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode output channel attribute
 *
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] void *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_get_ochn_attr_s(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_get_ochn_attr(vnode->ochn_fd[ochn_id], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_get_ochn_attr failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Enable input channel of vnode;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ichn_id: input channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_enable_ichn(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id)
{
	vpf_log("not support.\n");
	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Disable input channel of vnode;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ichn_id: input channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_disable_ichn(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id)
{
	vpf_log("not support.\n");
	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Enable output channel of vnode;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ochn_id: output channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_enable_ochn(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id)
{
	vpf_log("not support.\n");
	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Disable output channel of vnode;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ochn_id: output channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_disable_ochn(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id)
{
	vpf_log("not support.\n");
	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get output channel fd array of vnode
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ochn_id: output channel id
 * @param[out] *fd: fd array
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_get_fd(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, int32_t *fd)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (fd == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("fd is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	*fd = vnode->ochn_fd[ochn_id];
	vpf_log("%s ctx%d vnode ochn%d done\n", vnode->name, vnode->ctx_id, ochn_id);
err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode input channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: input channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_set_ichn_attr_s(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & (1u << ichn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ichn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_attr_check != NULL) {
		ret = vnode->vnode_attr_check(attr, SET_ICHN_ATTR);
		if (ret < 0) {
			vpf_err("attr check fail %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	ret = vpf_ioc_set_ich_attr(vnode->ichn_fd[ichn_id], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_ich_attr failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode->ichn_init_state |= 1u << ichn_id;
	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode input channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: input channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_ichn_attr_ex_s(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & (1u << ichn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ichn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_attr_check != NULL) {
		ret = vnode->vnode_attr_check(attr, SET_ICHN_ATTR_EX);
		if (ret < 0) {
			vpf_err("attr check fail %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	ret = vpf_ioc_set_ich_attr_ex(vnode->ichn_fd[ichn_id], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_ich_attr_ex failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode input channel attribute
 *
 * @param[in] ochn_id: input channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_get_ichn_attr_s(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & (1u << ichn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ichn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_get_ich_attr(vnode->ichn_fd[ichn_id], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_get_ich_attr failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Set internal attribute to driver;
 *
 * @param[in] vnode: vnode_entity_t instance
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vnode_set_inter_attr(vnode_entity_t *vnode, void *attr, size_t size)
{
	int32_t ret = 0;

	if ((vnode->ichn_active & 0x1u) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn0 %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_set_inter_attr(vnode->ichn_fd[0], attr, size);
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_inter_attr failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Set internal attribute to driver;
 *
 * @param[in] vnode_fd:vnode fd
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_set_inter_attr_s(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	int32_t ret = 0;
	uint32_t i;
	int32_t module_id;
	vnode_entity_t *vnode;
	vflow_entity_t *vflow;

	if (attr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vnode_set_inter_attr(vnode, attr, size);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);

	vflow = vnode->vflow;
	if (vflow != NULL) {
		module_id = vnode_type_cov_module_id(HB_ISP);
		for (i = 0; i < HBN_MAX_VNODE_CONFIG; i++) {
			vnode = vflow->vnode[module_id][i];
			if (vnode != NULL) {
				ret = vnode_set_inter_attr(vnode, attr, size);
				if (ret < 0) {
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
	}

err:
	return ret;
}
#if defined __QNX__
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Set attribute to driver by useing share mem buferr;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ext_ctrl: ctrl command pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static hobot_status vnode_set_ctrl(vnode_entity_t *vnode, vpf_ext_ctrl_t *ext_ctrl)
{
	int32_t ret = 0;
	ret = vpf_node_get_shm_buffer(vnode->ichn_fd[0], &ext_ctrl->shm_buf, (uint32_t)ext_ctrl->data_size);
	if(ret != 0 ) {
		vpf_err("%s ctx %d hbn_vnode_get_shm_buffer error, %d\n", vnode->name, vnode->ctx_id, ret);
		return -HBN_STATUS_NOMEM;
	}
	if (ext_ctrl->data_size > 0)
		memcpy((void *)ext_ctrl->shm_buf.buf, ext_ctrl->arg, (size_t)ext_ctrl->data_size);

	ret = vpf_ioc_set_ctrl(vnode->ichn_fd[0], ext_ctrl, sizeof(*ext_ctrl));
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_ctrl failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (ext_ctrl->need_return) {
		memcpy(ext_ctrl->arg, (void *)ext_ctrl->shm_buf.buf, (size_t)ext_ctrl->data_size);
	}
err:
	vpf_node_put_shm_buffer(&ext_ctrl->shm_buf);
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get attribute from driver by useing share mem buferr;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ext_ctrl: ctrl command pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static hobot_status vnode_get_ctrl(vnode_entity_t *vnode, vpf_ext_ctrl_t *ext_ctrl)
{
	int32_t ret = 0;
	ret = vpf_node_get_shm_buffer(vnode->ichn_fd[0], &ext_ctrl->shm_buf, (uint32_t)ext_ctrl->data_size);
	if(ret != 0 ) {
		ret = -HBN_STATUS_NOMEM;
		vpf_err("%s ctx %d hbn_vnode_get_shm_buffer error, %d\n", vnode->name, vnode->ctx_id, ret);
		return ret;
	}
	if (ext_ctrl->data_size > 0)
		memcpy((void *)ext_ctrl->shm_buf.buf, ext_ctrl->arg, (size_t)ext_ctrl->data_size);

	ret = vpf_ioc_get_ctrl(vnode->ichn_fd[0], ext_ctrl, sizeof(*ext_ctrl));
	if (ret < 0) {
		ret = -HBN_STATUS_GET_CONTROL_FAIL;
		vpf_err("%s ctx %d vpf_ioc_get_ctrl failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (ext_ctrl->data_size > 0)
		memcpy(ext_ctrl->arg, (void *)ext_ctrl->shm_buf.buf, (size_t)ext_ctrl->data_size);
err:
	vpf_node_put_shm_buffer(&ext_ctrl->shm_buf);
	return ret;
}
#endif
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Set ctrl attribute to driver;
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ext_ctrl: ctrl command pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_set_ctrl(hbn_vnode_handle_t vnode_fd, vpf_ext_ctrl_t *ext_ctrl)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (ext_ctrl == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("ext ctrl is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & 0x1u) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn0 %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

#if defined __linux__
	ret = vpf_ioc_set_ctrl(vnode->ichn_fd[0], ext_ctrl, sizeof(vpf_ext_ctrl_t));
#elif defined __QNX__
	ret = vnode_set_ctrl(vnode, ext_ctrl);
#endif
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s ctx %d vpf_ioc_set_ctrl failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get ctrl attribute from driver
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] ext_ctrl: ctrl command pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vnode_get_ctrl(hbn_vnode_handle_t vnode_fd, vpf_ext_ctrl_t *ext_ctrl)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	if (ext_ctrl == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("ext ctrl is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & 0x1u) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn0 %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
#if defined __linux__
	ret = vpf_ioc_get_ctrl(vnode->ichn_fd[0], ext_ctrl, sizeof(vpf_ext_ctrl_t));
#elif defined __QNX__
	ret = vnode_get_ctrl(vnode, ext_ctrl);
#endif
	if (ret < 0) {
		ret = -HBN_STATUS_GET_CONTROL_FAIL;
		vpf_err("%s ctx %d vpf_ioc_get_ctrl failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief start vnode stream
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

static int64_t timespec_diff_in_ms(struct timespec *start, struct timespec *end) {
	return (end->tv_sec - start->tv_sec) * (int64_t)TIME_UNIT_1000 +
			(end->tv_nsec - start->tv_nsec) / (int64_t)TIME_UNIT_1000000;

}


//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_start(hbn_vnode_handle_t vnode_fd)
{
	int32_t ret = 0;
	uint32_t i;
	vnode_entity_t *vnode;
	struct timespec time_now;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_start != NULL) {
		ret = vnode->vnode_start(vnode);
		if (ret < 0) {
			ret = -HBN_STATUS_NODE_START_FAIL;
			vpf_err("%s: vnode start failed %s %s\n", vnode->name, vpf_err_type(ret),
				vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	} else {
		//cap node start first;
		for (i = 0; i < MAX_CHN; i++) {
			if ((vnode->ochn_active & 1u << i) != 0u && (vnode->ochn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_start(vnode->ochn_fd[i]);
				if (ret < 0) {
					ret = -HBN_STATUS_NODE_START_FAIL;
					vpf_err("%s ctx %d vpf_ioc_start out channel failed %s %s\n",
						vnode->name, vnode->ctx_id,
						vpf_err_type(ret), vpf_err_info(ret));
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
		for (i = 0; i < MAX_CHN; i++) {
			if ((vnode->ichn_active & 1u << i) != 0u && (vnode->ichn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_start(vnode->ichn_fd[i]);
				if (ret < 0) {
					ret = -HBN_STATUS_NODE_START_FAIL;
					vpf_err("%s ctx %d vpf_ioc_start input chanenl failed %s %s\n",
						vnode->name, vnode->ctx_id,
						vpf_err_type(ret), vpf_err_info(ret));
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
	}

	if (vnode->vnode_ex_start != NULL) {
		ret = vnode->vnode_ex_start(vnode_fd);
		if (ret < 0) {
			ret = -HBN_STATUS_NODE_START_FAIL;
			vpf_err("%s ctx %d vnode_ex_start failed %s %s\n",
				vnode->name, vnode->ctx_id,
				vpf_err_type(ret), vpf_err_info(ret));
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	clock_gettime(CLOCK_MONOTONIC_RAW, &time_now);
	vpf_log("%s ctx%d vnode done. cost_time = %lld ms\n", vnode->name, vnode->ctx_id,
			timespec_diff_in_ms(&vnode->init_timestamps, &time_now));
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Reset IP
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_reset(hbn_vnode_handle_t vnode_fd)
{
	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief stop vnode stream
 *
 * @param[in] vnode_fd: vnode fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_stop(hbn_vnode_handle_t vnode_fd)
{
	int32_t ret = 0;
	uint32_t i;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->vnode_stop != NULL) {
		ret = vnode->vnode_stop(vnode);
		if (ret < 0) {
			ret = -HBN_STATUS_NODE_START_FAIL;
			vpf_err("%s: vnode stop failed %s %s\n", vnode->name, vpf_err_type(ret),
				vpf_err_info(ret));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	} else {
		//src node stop first;
		for (i = 0; i < MAX_CHN; i++) {
			if ((vnode->ichn_active & 1u << i) != 0u && (vnode->ichn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_stop(vnode->ichn_fd[i]);
				if (ret < 0) {
					ret = -HBN_STATUS_NODE_STOP_FAIL;
					vpf_err("%s ctx %d vpf_ioc_stop failed %s %s\n", vnode->name, vnode->ctx_id,
						vpf_err_type(ret), vpf_err_info(ret));
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}

		for (i = 0; i < MAX_CHN; i++) {
			if ((vnode->ochn_active & 1u << i) != 0u && (vnode->ochn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_stop(vnode->ochn_fd[i]);
				if (ret < 0) {
					ret = -HBN_STATUS_NODE_STOP_FAIL;
					vpf_err("%s ctx %d vpf_ioc_stop failed %s %s\n", vnode->name, vnode->ctx_id,
						vpf_err_type(ret), vpf_err_info(ret));
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
	}
	vpf_log("%s ctx%d vnode done.\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static void frame_desc_cov_info(hbn_frame_info_t *info, frame_desc_t *frame_desc)
{
	info->frame_id = frame_desc->frameid.frame_id;
	info->timestamps = frame_desc->frameid.timestamps;
	info->tv.tv_sec = (int64_t)frame_desc->frameid.tv_sec;
	info->trig_tv.tv_sec = (int64_t)frame_desc->frameid.trig_tv_sec;
#if defined(__linux__)
	info->tv.tv_usec = (int64_t)frame_desc->frameid.tv_usec;
	info->trig_tv.tv_usec = (int64_t)frame_desc->frameid.trig_tv_usec;
#elif __QNX__
	info->tv.tv_usec = (signed)frame_desc->frameid.tv_usec;
	info->trig_tv.tv_usec = (signed)frame_desc->frameid.trig_tv_usec;
#endif
	info->frame_done = frame_desc->frame_done;
	info->bufferindex = frame_desc->bufferindex;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get frame from vnode
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id: output channel id
 * @param[in] millisecondTimeout: timeout
 * @param[out] *out_img: frame buffer image
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_getframe(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, uint32_t millisecondTimeout,
				hbn_vnode_image_t *out_img)
{
	int32_t ret = 0;
	hbn_vnode_image_t *vnode_image;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc;
	vnode_buffer_mgr_t *buf_mgr;

	if (out_img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("out_img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group != 0) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	buf_mgr = vnode->out_buf_mgr[ochn_id];
	if (buf_mgr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("%s ctx %d buf_mgr is NULL;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vio_dev_node_dqbuf_poll(vnode->ochn_fd[ochn_id], &frame_desc, (int32_t)millisecondTimeout);
	if ((ret < 0) || (frame_desc.bufferindex >= (int32_t)buf_mgr->num_buffers)) {
		if (ret != -HBN_STATUS_NODE_POLL_HUP) {
			ret = -HBN_STATUS_NODE_DEQUE_ERROR;
			vpf_err("%s ctx %d dqbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
				vpf_err_info(ret));
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_image = &buf_mgr->image[frame_desc.bufferindex];
	memcpy(&buf_mgr->frame_desc[frame_desc.bufferindex], &frame_desc, sizeof(frame_desc_t));
	frame_desc_cov_info(&vnode_image->info, &frame_desc);
	memcpy(out_img, vnode_image, sizeof(hbn_vnode_image_t));

	vpf_dbg("%s ctx%d frame_id %d bufferindex %d done\n", vnode->name, vnode->ctx_id,
		frame_desc.frameid.frame_id, frame_desc.bufferindex);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get frame from vnode with condition time;
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id: output channel id
 * @param[in] millisecondTimeout: timeout
 * @param[in] cond_time: condition time
 * @param[out] *out_img: frame buffer image
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_getframe_cond(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, uint32_t millisecondTimeout,
				     int32_t cond_time, hbn_vnode_image_t *out_img)
{
	int32_t ret = 0;
	int64_t time_comp_ms;
	int64_t time_start_ms;
	int64_t time_update_ms;
	int64_t frame_timestamp_ms;
	struct timespec time_now;
	struct timespec time_update;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (cond_time == 0) {
		ret = hbn_vnode_flushframe(vnode_fd, ochn_id);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}

		ret = hbn_vnode_getframe(vnode_fd, ochn_id, millisecondTimeout, out_img);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	} else {
		clock_gettime(CLOCK_MONOTONIC_RAW, &time_now);
		time_start_ms = (time_now.tv_sec * (int64_t)TIME_UNIT_1000) + (time_now.tv_nsec / (int64_t)TIME_UNIT_1000000);
		time_comp_ms = time_start_ms - cond_time;
		if (cond_time < 0) {
			ret = hbn_vnode_flushframe(vnode_fd, ochn_id);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}
		}
		while (1) {
			clock_gettime(CLOCK_MONOTONIC_RAW, &time_update);
			time_update_ms =
				(time_update.tv_sec * (int64_t)TIME_UNIT_1000) + (time_update.tv_nsec / (int64_t)TIME_UNIT_1000000);
			if ((time_update_ms - time_start_ms) >= (int64_t)millisecondTimeout) {
				ret = -HBN_STATUS_TIMEOUT;
				vpf_err("%s ctx%d timeout. beg %ld end %ld timeout %d %s %s\n", vnode->name,
					vnode->ctx_id, time_start_ms, time_update_ms, millisecondTimeout,
					vpf_err_type(ret), vpf_err_info(ret));
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}

			ret = hbn_vnode_getframe(vnode_fd, ochn_id, millisecondTimeout, out_img);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}

			frame_timestamp_ms = (int64_t)(out_img->info.timestamps) / (int64_t)(TIME_UNIT_1000000);
			if (time_comp_ms <= frame_timestamp_ms)
				break;
		}
	}
	vpf_dbg("%s ctx%d frame_id %d bufferindex %d done\n", vnode->name, vnode->ctx_id,
		out_img->info.frame_id, out_img->info.bufferindex);
err:
	return ret;
}


static void handle_expand_layer(vnode_entity_t *vnode, hbn_vnode_image_group_t *out_img, int32_t ion_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint32_t i;
	hbn_vnode_image_t *img = NULL;
	vnode_buffer_mgr_t *buf_mgr;

	if (vnode->expand_layer_en == 0u || vnode->prev_buf_mgr == NULL) {
		vpf_dbg("expand_layer_en  = %d, vnode->prev_buf_mgr = %p\n", vnode->expand_layer_en, vnode->prev_buf_mgr);
		return;
	}

	buf_mgr = vnode->prev_buf_mgr;
	for(i = 0; i< buf_mgr->num_buffers; i++) {
		vpf_dbg("ion_id  %d %d\n", buf_mgr->image[i].buffer.share_id[0], ion_id);
		if (buf_mgr->image[i].buffer.share_id[0] == ion_id) {
			img = &buf_mgr->image[i];
			break;
		}
	}

	if (img != NULL) {
		memcpy(&out_img->buf_group.graph_group[HBN_LAYER_MAXIMUM - 1u], &img->buffer, sizeof(hb_mem_graphic_buf_t));
		out_img->buf_group.bit_map |= (1u << (HBN_LAYER_MAXIMUM - 1u));
		vpf_dbg("%s ctx%d  ion_id = %d, phys_addr = %llx done\n", vnode->name, vnode->ctx_id, ion_id, img->buffer.phys_addr[0]);
	}
#endif
}


/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get group frame from vnode
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id: output channel id
 * @param[in] millisecondTimeout: timeout
 * @param[out] *out_img: group image
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_getframe_group(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, uint32_t millisecondTimeout,
				      hbn_vnode_image_group_t *out_img)
{
	int32_t ret = 0;
	hbn_vnode_image_group_t *image_group;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc;
	vnode_buffer_mgr_t *buf_mgr;

	if (out_img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("out_img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group != 1) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image group;%s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	buf_mgr = vnode->out_buf_mgr[ochn_id];
	if (buf_mgr == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("%s ctx %d buf_mgr is NULL;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vio_dev_node_dqbuf_poll(vnode->ochn_fd[ochn_id], &frame_desc, (int32_t)millisecondTimeout);
	if ((ret < 0) || (frame_desc.bufferindex >= (int32_t)buf_mgr->num_buffers)) {
		if (ret != -HBN_STATUS_NODE_POLL_HUP) {
			ret = -HBN_STATUS_NODE_DEQUE_ERROR;
			vpf_err("%s ctx %d dqbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
				vpf_err_info(ret));
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	image_group = &buf_mgr->image_group[frame_desc.bufferindex];
	frame_desc_cov_info(&image_group->info, &frame_desc);
	memcpy(out_img, image_group, sizeof(hbn_vnode_image_group_t));
	memcpy(&buf_mgr->frame_desc[frame_desc.bufferindex], &frame_desc, sizeof(frame_desc_t));
	handle_expand_layer(vnode,out_img, frame_desc.ion_id[HBN_LAYER_MAXIMUM - 1u][0]);

	vpf_dbg("%s ctx%d frame_id %d bufferindex %d done\n", vnode->name, vnode->ctx_id,
		frame_desc.frameid.frame_id, frame_desc.bufferindex);
err:
	return ret;
}



/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get group frame condition interface;
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id: output channel id
 * @param[in] millisecondTimeout: timeout value
 * @param[in] cond_time: condition time value
 * @param[out] *out_img: group image
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_getframe_group_cond(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, uint32_t millisecondTimeout,
					   int32_t cond_time, hbn_vnode_image_group_t *out_img)
{
	int32_t ret = 0;
	int64_t time_comp_ms;
	int64_t time_start_ms;
	int64_t time_update_ms;
	int64_t frame_timestamp_ms = 0;
	struct timespec time_now;
	struct timespec time_update;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	if (out_img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("out_img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (cond_time == 0) {
		ret = hbn_vnode_flushframe(vnode_fd, ochn_id);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}

		ret = hbn_vnode_getframe_group(vnode_fd, ochn_id, millisecondTimeout, out_img);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	} else {
		clock_gettime(CLOCK_MONOTONIC_RAW, &time_now);
		time_start_ms = (time_now.tv_sec * (int64_t)TIME_UNIT_1000) + (time_now.tv_nsec / (int64_t)TIME_UNIT_1000000);
		time_comp_ms = time_start_ms - cond_time;
		vpf_dbg("time_comp_ms=%lld,time_start_ms=%lld, cond_time=%d\n", time_comp_ms, time_start_ms, cond_time);
		if (cond_time < 0) {
			ret = hbn_vnode_flushframe(vnode_fd, ochn_id);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}
		}
		while (1) {
			clock_gettime(CLOCK_MONOTONIC_RAW, &time_update);
			time_update_ms =
				(time_update.tv_sec * (int64_t)TIME_UNIT_1000) + (time_update.tv_nsec / (int64_t)TIME_UNIT_1000000);
			if ((time_update_ms - time_start_ms) >= (int64_t)millisecondTimeout) {
				ret = -HBN_STATUS_TIMEOUT;
				vpf_err("%s ctx%d timeout. beg %ld end %ld timeout %d %s %s\n", vnode->name,
					vnode->ctx_id, time_start_ms, time_update_ms, millisecondTimeout,
					vpf_err_type(ret), vpf_err_info(ret));
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}

			ret = hbn_vnode_getframe_group(vnode_fd, ochn_id, millisecondTimeout, out_img);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}

			frame_timestamp_ms = (int64_t)(out_img->info.timestamps) / (int64_t)(TIME_UNIT_1000000);
			vpf_dbg("frame_timestamp_ms=%lld,comp_ms=%lld,cond_time=%d\n", frame_timestamp_ms, time_comp_ms,
				cond_time);

			if (time_comp_ms <= frame_timestamp_ms) {
				break;
			} else {
				ret = hbn_vnode_releaseframe_group(vnode_fd, ochn_id, out_img);
				if (ret < 0) {
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
	}

	vpf_dbg("%s ctx%d done\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Convert vnode image information to frame_desc_t instance
 *
 * @param[in] *img: hbn_vnode_image_t instance
 * @param[in] *frame_desc: frame_desc_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static void vnode_image_cov_desc(hbn_vnode_image_t *img, frame_desc_t *frame_desc)
{
	int32_t i;

	(void)memset(frame_desc, 0, sizeof(*frame_desc));

	//copy frame info
	frame_desc->frameid.frame_id = img->info.frame_id;
	frame_desc->frameid.timestamps = img->info.timestamps;
	frame_desc->frameid.tv_sec = (uint64_t)img->info.tv.tv_sec;
	frame_desc->frameid.tv_usec = (uint64_t)img->info.tv.tv_usec;
	frame_desc->frame_done = img->info.frame_done;
	frame_desc->bufferindex = img->info.bufferindex;
	//copy ion buffer info
	frame_desc->is_contig = (uint32_t)img->buffer.is_contig;
	frame_desc->num_planes = (uint32_t)img->buffer.plane_cnt;
	frame_desc->bit_map = 0x1;
	memcpy(frame_desc->ion_id[0], img->buffer.share_id, sizeof(img->buffer.share_id));
	for (i = 0; i < MAX_GRAPHIC_BUF_COMP; i++)
		frame_desc->addr_offset[0][i] = (uint32_t)img->buffer.offset[i];

	vpf_dbg("bufferindex %d ion id %d\n", frame_desc->bufferindex, frame_desc->ion_id[0][0]);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Convert vnode image group information to frame_desc_t instance
 *
 * @param[in] *img_group: hbn_vnode_image_group_t instance
 * @param[in] *frame_desc: frame_desc_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static void vnode_image_group_cov_desc(hbn_vnode_image_group_t *img_group, frame_desc_t *frame_desc)
{
	uint32_t i;
	int32_t j;

	//copy frame info
	frame_desc->frameid.frame_id = img_group->info.frame_id;
	frame_desc->frameid.timestamps = img_group->info.timestamps;
	frame_desc->frameid.tv_sec = (uint64_t)img_group->info.tv.tv_sec;
	frame_desc->frameid.tv_usec = (uint64_t)img_group->info.tv.tv_usec;
	frame_desc->frame_done = img_group->info.frame_done;
	frame_desc->bufferindex = img_group->info.bufferindex;
	//copy ion buffer info
	frame_desc->bit_map = img_group->buf_group.bit_map;
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((img_group->buf_group.bit_map & (uint32_t)1 << i) == 0u)
			continue;
		frame_desc->is_contig = (uint32_t)img_group->buf_group.graph_group[i].is_contig;
		frame_desc->num_planes = (uint32_t)img_group->buf_group.graph_group[i].plane_cnt;
		memcpy(frame_desc->ion_id[i], img_group->buf_group.graph_group[i].share_id,
			sizeof(img_group->buf_group.graph_group[i].share_id));

		for (j = 0; j < MAX_GRAPHIC_BUF_COMP; j++)
			frame_desc->addr_offset[i][j] = (uint32_t)img_group->buf_group.graph_group[i].offset[j];
	}
	vpf_dbg("bufferindex %d ion id %d\n", frame_desc->bufferindex, frame_desc->ion_id[0][0]);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief send frame group to vnode to process frame
 *
 * @param[in] hbn_vnode_handle_t vnode_fd: vnode magic fd
 * @param[in] uint32_t ichn_id:input channel id
 * @param[in] hbn_vnode_image_group_t *img:frame group buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_sendframe_group(hbn_vnode_handle_t vnode_fd,
	uint32_t ichn_id, hbn_vnode_image_group_t *img_group)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc = {0};

	if (img_group == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & (1u << ichn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ichn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group == 0) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image_group;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_image_group_cov_desc(img_group, &frame_desc);
	ret = vpf_ioc_qbuf(vnode->ichn_fd[ichn_id], &frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx %d vpf_ioc_qbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);
err:
	return ret;
}


/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set frame to vnode to process frame
 *
 * @param[in] hbn_vnode_handle_t vnode_fd: vnode magic fd
 * @param[in] uint32_t ichn_id:input channel id
 * @param[in] hbn_vnode_image_t *img:frame buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_sendframe(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, hbn_vnode_image_t *img)
{
	int32_t ret = 0;
	frame_desc_t frame_desc;
	vnode_entity_t *vnode;

	if (img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & (1u << ichn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ichn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (img->info.bufferindex >= (int32_t)VIO_MAX_FRAMES) {
		ret = -HBN_STATUS_ILLEGAL_BUF_INDEX;
		vpf_err("%s ctx %d vnode wrong bufferindex %d from user;%s %s\n", vnode->name, vnode->ctx_id,
			img->info.bufferindex, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_image_cov_desc(img, &frame_desc);
	ret = vpf_ioc_qbuf(vnode->ichn_fd[ichn_id], &frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx %d bufferindex %d qbuf failed %s %s\n", vnode->name, vnode->ctx_id,
			frame_desc.bufferindex, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vio_dev_node_dqbuf_poll(vnode->ichn_fd[ichn_id], &frame_desc, (int32_t)vnode->time_out);
	if (ret < 0) {
		if (ret != -HBN_STATUS_NODE_POLL_HUP) {
			ret = -HBN_STATUS_NODE_DEQUE_ERROR;
			vpf_err("%s ctx %d dqbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
				vpf_err_info(ret));
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set frame to vnode to process frame asyncly
 *
 * @param[in] hbn_vnode_handle_t vnode_fd: vnode magic fd
 * @param[in] uint32_t ichn_id:input channel id
 * @param[in] hbn_vnode_image_t *img:frame buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_sendframe_async(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, hbn_vnode_image_t *img)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc;

	if (img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ichn_active & (1u << ichn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ichn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_image_cov_desc(img, &frame_desc);
	ret = vpf_ioc_qbuf(vnode->ichn_fd[ichn_id], &frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx %d vpf_ioc_qbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);
err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set frame to vnode to process frame
 *
 * @param[in] hbn_vnode_handle_t vnode_fd: vnode magic fd
 * @param[in] uint32_t ichn_id:input channel id
 * @param[in] hbn_vnode_image_t *img:frame buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_output_frame(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, hbn_vnode_image_t *img)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc;

	if (img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group != 0) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->out_buf_mgr[ochn_id] != NULL) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ext image after calling set ochn buf attr;%s %s\n",
			vnode->name, vnode->ctx_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_image_cov_desc(img, &frame_desc);
	ret = vpf_ioc_qbuf(vnode->ochn_fd[ochn_id], &frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx %d vpf_ioc_qbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get frame from output channel
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id:output channel id
 * @param[out] *img: hbn_vnode_image_t instance
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_get_output_frame(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, hbn_vnode_image_t *img)
{
	int32_t ret = 0;
	uint32_t millisecondTimeout = HBN_GETFRAME_TIMEOUT;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc;

	if (img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group != 0) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image_group;%s %s\n",
			vnode->name, vnode->ctx_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->out_buf_mgr[ochn_id] != NULL) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ext image after calling set ochn buf attr;%s %s\n",
			vnode->name, vnode->ctx_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vio_dev_node_dqbuf_poll(vnode->ochn_fd[ochn_id], &frame_desc, (int32_t)millisecondTimeout);
	if (ret < 0) {
		if (ret != -HBN_STATUS_NODE_POLL_HUP) {
			ret = -HBN_STATUS_NODE_DEQUE_ERROR;
			vpf_err("%s ctx %d dqbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
				vpf_err_info(ret));
		}
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	frame_desc_cov_info(&img->info, &frame_desc);
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);

err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set frame to output channel to process frame
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ichn_id:input channel id
 * @param[in] *img_group: hbn_vnode_image_group_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_output_groupframe(hbn_vnode_handle_t vnode_fd,
	uint32_t ochn_id, hbn_vnode_image_group_t *img_group)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc = {0};

	if (img_group == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group == 0) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image_group;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->out_buf_mgr[ochn_id] != NULL) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ext image after calling set ochn buf attr;%s %s\n",
			vnode->name, vnode->ctx_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode_image_group_cov_desc(img_group, &frame_desc);
	ret = vpf_ioc_qbuf(vnode->ochn_fd[ochn_id], &frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx %d vpf_ioc_qbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get group frame from output channel
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id:output channel id
 * @param[out] *img_group: hbn_vnode_image_group_t instance
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_get_output_groupframe(hbn_vnode_handle_t vnode_fd,
	uint32_t ochn_id, hbn_vnode_image_group_t *img_group)
{
	int32_t ret = 0;
	uint32_t millisecondTimeout = HBN_GETFRAME_TIMEOUT;
	vnode_entity_t *vnode;
	frame_desc_t frame_desc;

	if (img_group == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vio_dev_node_dqbuf_poll(vnode->ochn_fd[ochn_id], &frame_desc, (int32_t)millisecondTimeout);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_DEQUE_ERROR;
		vpf_err("%s ctx %d dqbuf sync failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	frame_desc_cov_info(&img_group->info, &frame_desc);
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, frame_desc.bufferindex);

err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief release frame to vnode
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id:output channel id
 * @param[in] *img: hbn_vnode_image_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_releaseframe(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, hbn_vnode_image_t *img)
{
	int32_t ret = 0;
	int32_t bufferindex;
	vnode_entity_t *vnode;
	frame_desc_t *frame_desc;

	if (img == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group != 0) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image;%s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	bufferindex = img->info.bufferindex;
	if (bufferindex >= (int32_t)vnode->out_buf_mgr[ochn_id]->num_buffers) {
		ret = -HBN_STATUS_ILLEGAL_BUF_INDEX;
		vpf_err("%s ctx %d vnode wrong bufferindex %d from user;%s %s\n", vnode->name, vnode->ctx_id,
			img->info.bufferindex, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	frame_desc = &vnode->out_buf_mgr[ochn_id]->frame_desc[bufferindex];
	ret = vpf_ioc_qbuf(vnode->ochn_fd[ochn_id], frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx %d vpf_ioc_qbuf failed %s %s\n", vnode->name, vnode->ctx_id, vpf_err_type(ret),
			vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, img->info.bufferindex);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief release frame to vnode
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id: output channel id
 * @param[in] *img_group: hbn_vnode_image_group_t pointer;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_releaseframe_group(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id,
					  hbn_vnode_image_group_t *img_group)
{
	int32_t ret = 0;
	int32_t bufferindex;
	vnode_entity_t *vnode;
	frame_desc_t *frame_desc;

	if (img_group == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("img is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (vnode->image_group != 1) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support image group;%s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name, vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	bufferindex = img_group->info.bufferindex;
	if (bufferindex >= (int32_t)vnode->out_buf_mgr[ochn_id]->num_buffers) {
		ret = -HBN_STATUS_ILLEGAL_BUF_INDEX;
		vpf_err("%s ctx %d vnode wrong bufferindex %d from user %s %s\n", vnode->name, vnode->ctx_id,
			bufferindex, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	frame_desc = &vnode->out_buf_mgr[ochn_id]->frame_desc[bufferindex];
	ret = vpf_ioc_qbuf(vnode->ochn_fd[ochn_id], frame_desc);
	if (ret < 0) {
		ret = -HBN_STATUS_NODE_QUE_ERROR;
		vpf_err("%s ctx%d vpf_ioc_qbuf failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d bufferindex %d done\n", vnode->name, vnode->ctx_id, bufferindex);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief flush frame to vnode
 *
 * @param[in] vnode_fd: vnode magic fd
 * @param[in] ochn_id: output channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vnode_flushframe(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if ((vnode->ochn_active & (1u << ochn_id)) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ochn_id %d;%s %s\n", vnode->name,
			vnode->ctx_id, ochn_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	ret = vpf_ioc_flush_frame(vnode->ochn_fd[ochn_id]);
	if (ret < 0) {
		ret = -HBN_STATUS_FLUSH_FRAME_ERROR;
		vpf_err("%s ctx %d vpf_ioc_flush_frame failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_dbg("%s ctx%d done\n", vnode->name, vnode->ctx_id);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Check whether driver version and hal verison are match or not;
 *
 * @param[in] fd: fd handle
 * @param[in] version: Hal version pointer;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
hobot_status hbn_check_version(int32_t fd, hbn_version_t *version)
{
	int32_t ret = 0;
	hbn_version_t ko_version;

	if (fd < 0 || version == NULL) {
		if (version == NULL) {
			ret = -HBN_STATUS_INVALID_NULL_PTR;
			vpf_err("input paramters are wrong, fd(%d) and version(0x%p)\n", fd, version);
			return ret;
		}
		ret = -HBN_STATUS_INVALID_PARAMETER;
		vpf_err("input paramters are wrong, fd(%d) and version(0x%p)\n", fd, version);
		return ret;
	}

	ret = vpf_ioc_get_version(fd, &ko_version);
	if (ret < 0) {
		ret = -HBN_STATUS_GET_VERSION_ERROR;
		vpf_err("vpf_ioc_get_version failed\n");
		return ret;
	}

	if ((ko_version.major != version->major) || (ko_version.minor > version->minor)) {
		ret = -HBN_STATUS_INVALID_VERSION;
		vpf_err("check version failed, ko version(%d.%d) and lib version(%d.%d)\n", ko_version.major,
			ko_version.minor, version->major, version->minor);
		return ret;
	}

	return ret;
}

static void *hbn_vpf_event_cb_thread(void *arg)
{
	int32_t ret;
	vnode_entity_t *vnode;
	struct hbn_vevent vevent;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	vnode = (vnode_entity_t *) arg;
	while (vnode->cb_run) {
		vevent.pipe_id = vnode->evt_fliter.flow_id;
		ret = vpf_ioc_event_callback(vnode->ichn_fd[0], &vevent, sizeof(vevent));
		if (ret < 0) {
			usleep(200 * 1000);
			continue;
		}
		vnode->event_callback(&vevent);
	}

	return NULL;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_event_callback(hbn_vnode_handle_t vnode_fd,
    void (*event_callback)(void *event_info))
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if ((vnode->ichn_active & 0x1u) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn 0;%s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if (event_callback != NULL) {
		if (vnode->cb_run == 1u) {
			ret = -HBN_STATUS_INVALID_NODE;
			vpf_err("%s ctx %d vnode already run callback thread;%s %s\n", vnode->name, vnode->ctx_id,
				vpf_err_type(ret), vpf_err_info(ret));
			return ret;
		}
		vnode->event_callback = event_callback;
		vnode->cb_run = 1;
		ret = pthread_create(&vnode->cb_thread, NULL, hbn_vpf_event_cb_thread,
							(void *)(vnode));
	} else {
		if (vnode->cb_run == 1u) {
			vnode->cb_run = 0;
			pthread_join(vnode->cb_thread, NULL);
		}
		memset(&vnode->evt_fliter, 0, sizeof(vnode_event_fliter_t));
	}
	vpf_log("%s ctx%d done\n", vnode->name, vnode->ctx_id);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vnode_set_event_filter(hbn_vnode_handle_t vnode_fd, vnode_event_fliter_t *evt_filter)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if (vnode->evt_fliter.event_fliter != 0u &&
		vnode->evt_fliter.event_fliter != evt_filter->event_fliter) {
		ret = -HBN_STATUS_INVALID_PARAMETER;
		vpf_err("%s ctx %d vnode already set evt filter;%s %s\n", vnode->name, vnode->ctx_id,
				vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	ret = vpf_ioc_set_event_filter(vnode->ichn_fd[0], evt_filter->event_fliter);
	if (ret < 0) {
		ret = -HBN_STATUS_WRONG_CONFIG_ID;
		vpf_err("vpf_ioc_set_event_filter failed\n");
		return ret;
	}
	memcpy(&vnode->evt_fliter, evt_filter, sizeof(vnode_event_fliter_t));

	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Save vflow_entity_t pointer into global array;
 *
 * @param[in] vflow: vflow_entity_t instance;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vflow_register_vflow_entity(vflow_entity_t *vflow)
{
	if (g_vflow[vflow->flow_id] != NULL) {
		vpf_err("flow%d entity already register\n", vflow->flow_id);
		return -HBN_STATUS_INVALID_FLOW;
	}
	g_vflow[vflow->flow_id] = vflow;

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Save vflow_entity_t pointer from global array;
 *
 * @param[in] vflow: vflow_entity_t instance;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static void vflow_unregister_vflow_entity(vflow_entity_t *vflow)
{
	g_vflow[vflow->flow_id] = NULL;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief create vflow
 *
 * @param[in] None
 * @param[out] *vflow_fd: vflow fd array
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vflow_create(hbn_vflow_handle_t *vflow_fd)
{
	int32_t ret;
	char name[60];
	vflow_entity_t *vflow;

	if (vflow_fd == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("%s vflow_fd is null\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	vflow = (vflow_entity_t *)osal_malloc(sizeof(vflow_entity_t));
	if (vflow == NULL) {
		ret = -HBN_STATUS_NOMEM;
		vpf_err("vflow create failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	memset(vflow, 0, sizeof(vflow_entity_t));
	clock_gettime(CLOCK_MONOTONIC_RAW, &vflow->init_timestamps);
	(void)pthread_mutex_init(&vflow->lock, NULL);

	(void)snprintf(name, sizeof(name), "/dev/flow");
	vflow->fd = vpf_node_open(name);
	if (vflow->fd < 0) {
		ret = -HBN_STATUS_FLOW_UNEXIST;
		vpf_err("vflow open failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	ret = hbn_check_version(vflow->fd, &g_vpf_version);
	if (ret < 0) {
		vpf_err("check version failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	ret = vpf_init_ip_version(vflow->fd);
	if (ret < 0) {
		vpf_err("check ip version failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	vflow->flow_id = (uint32_t)(*vflow_fd); //for vapi to set pipeline ID;
	ret = vpf_ioc_bind_flow(vflow->fd, &vflow->flow_id);
	if (ret < 0) {
		ret = -HBN_STATUS_NOT_BINDED;
		vpf_err("vpf_ioc_bind_flow failed %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	ret = vflow_register_vflow_entity(vflow);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	vflow->magic_id = (hbn_vflow_handle_t)FLOW_FD_TRANS_MAGIC((vflow->flow_id));
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	*vflow_fd = (hbn_vflow_handle_t)FLOW_FD_TRANS_MAGIC((vflow->flow_id));

	vpf_log("flowid %d done\n", vflow->flow_id);

	return ret;
err2:
	vpf_node_close(vflow->fd);
err1:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(vflow);
err:
	return ret;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief create vflow, establish contact with pipeline id
 *
 * @param[in] id: pipeline id
 * @param[out] *vflow_fd: vflow fd array
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_create_pipeline(hbn_vflow_handle_t *vflow_fd, uint32_t id)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	*vflow_fd = (hbn_vflow_handle_t)(PIPELINE_MAGIC_NUM << 8 | id);
	ret = hbn_vflow_create(vflow_fd);
	if (ret < 0) {
		vpf_err("hbn_vflow_create failed %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	ret = vflow_register_vflow_fd(*vflow_fd, (uint8_t)id);
	if (ret < 0) {
		hbn_vflow_destroy(*vflow_fd);
		return ret;
	}
	vpf_log("flow%d done\n", id);

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief destroy vflow
 *
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

hobot_status hbn_vflow_destroy(hbn_vflow_handle_t vflow_fd)
{
	uint32_t i, j;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("vflow = NUL, wrong vflow_fd 0x%llx\n", vflow_fd);
		return -HBN_STATUS_FLOW_UNEXIST;
	}

	for (i = 0; i < MAX_MODULE_NUM; i++) {
		for (j = 0; j < HBN_MAX_VNODE_CONFIG; j++) {
			vnode = vflow->vnode[i][j];
			if (vnode != NULL && vnode_atomic_dec_refcnt(vnode) == 0u)
				hbn_vnode_close(vnode->magic_id);
		}
	}
	if (vflow->fd > 0)
		vpf_node_close(vflow->fd);

	vpf_log("flow%d done\n", vflow->flow_id);

	vflow_unregister_vflow_fd(vflow_fd, vflow->config_id);
	vflow_unregister_vflow_entity(vflow);
	pthread_mutex_destroy(&vflow->lock);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(vflow);

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief create vflow use json config
 *
 * @param[in] const char *cfg_file:json file name and path
 * @param[out] hbn_vflow_handle_t *vflow_fd: vflow fd
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_create_cfg(const char *cfg_file, hbn_vflow_handle_t *vflow_fd)
{
	int32_t ret = 0;

	if (cfg_file == NULL || vflow_fd == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("cfg_file or cfg_file is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	ret = vflow_create_json_cfg(cfg_file, vflow_fd);

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get flow id from vflow;
 *
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval bigger than zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_get_id(hbn_vflow_handle_t vflow_fd)
{
	int32_t ret = 0;
	vflow_entity_t *vflow;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		ret = -HBN_STATUS_FLOW_UNEXIST;
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	return (int32_t)vflow->flow_id;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief add vnode to vflow
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vflow_add_vnode(hbn_vflow_handle_t vflow_fd, hbn_vnode_handle_t vnode_fd)
{
	int32_t ret = 0;
	uint32_t module_id, config_id;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	vnode = magic_fd_trans_vnode(vnode_fd);

	if (vflow == NULL) {
		ret = -HBN_STATUS_FLOW_UNEXIST;
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	config_id = (uint32_t)vnode->config_id;
	if (config_id >= HBN_MAX_VNODE_CONFIG) {
		ret = -HBN_STATUS_WRONG_CONFIG_ID;
		vpf_err("%s ctx %d wrong config id %d %s %s\n", vnode->name, vnode->ctx_id, vnode->config_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if ((vnode->ichn_active & 0x1u) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn 0;%s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	ret = vpf_ioc_add_node(vnode->ichn_fd[0], vflow->flow_id);
	if (ret < 0) {
		ret = -HBN_STATUS_ADD_NODE_FAIL;
		vpf_err("%s ctx %d vpf_ioc_add_node failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	vnode_atomic_add_refcnt(vnode);
	vnode->vflow = vflow;
	module_id = (uint32_t)vnode_type_cov_module_id(vnode->vnode_type);
	vflow->vnode[module_id][config_id] = vnode;

	vpf_log("[S%d] vflow[%d][%d] %s done\n", vflow->flow_id, module_id, config_id, vnode->name);

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Del vnode from vflow
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status hbn_vflow_del_vnode(hbn_vflow_handle_t vflow_fd, hbn_vnode_handle_t vnode_fd)
{
	int32_t ret = 0;
	uint32_t module_id, config_id;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	vnode = magic_fd_trans_vnode(vnode_fd);

	if (vflow == NULL) {
		ret = -HBN_STATUS_FLOW_UNEXIST;
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	config_id = (uint32_t)vnode->config_id;
	if (config_id >= HBN_MAX_VNODE_CONFIG) {
		ret = -HBN_STATUS_WRONG_CONFIG_ID;
		vpf_err("%s ctx %d wrong config id %d %s %s\n", vnode->name, vnode->ctx_id, vnode->config_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	if ((vnode->ichn_active & 0x1u) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can not support ichn 0;%s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	ret = vpf_ioc_del_node(vnode->ichn_fd[0], vflow->flow_id);
	if (ret < 0) {
		ret = -HBN_STATUS_ADD_NODE_FAIL;
		vpf_err("%s ctx %d vpf_ioc_del_node failed %s %s\n", vnode->name, vnode->ctx_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	vnode_atomic_dec_refcnt(vnode);
	vnode->vflow = NULL;
	module_id = (uint32_t)vnode_type_cov_module_id(vnode->vnode_type);
	vflow->vnode[module_id][config_id] = NULL;

	vpf_log("[S%d] vflow[%d][%d] %s done\n", vflow->flow_id, module_id, config_id, vnode->name);

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Start all vnode in vflow
 *
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_start(hbn_vflow_handle_t vflow_fd)
{
	int32_t ret = 0;
	int32_t i, j;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;
	struct timespec time_now;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_FLOW;
		return ret;
	}

	for (i = (int32_t)MAX_MODULE_NUM - 1; i >= 0; i--) {
		for (j = 0; j < (int32_t)HBN_MAX_VNODE_CONFIG; j++) {
			vnode = vflow->vnode[i][j];
			if (vnode != NULL) {
				ret = hbn_vnode_start(vnode->magic_id);
				if (ret < 0) {
					vpf_err("hbn_vnode_start fail ret %d\n", ret);
					return ret;
				}
			}
		}
	}
	clock_gettime(CLOCK_MONOTONIC_RAW, &time_now);
	vpf_log("flow %d done, cost_time = %lld ms\n", vflow->flow_id,
			timespec_diff_in_ms(&vflow->init_timestamps, &time_now));

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Stop all vnode in vflow
 *
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_stop(hbn_vflow_handle_t vflow_fd)
{
	int32_t ret = 0;
	uint32_t i, j;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_FLOW;
		return ret;
	}
	for (i = 0; i < MAX_MODULE_NUM; i++) {
		for (j = 0; j < HBN_MAX_VNODE_CONFIG; j++) {
			vnode = vflow->vnode[i][j];
			if (vnode != NULL) {
				ret = hbn_vnode_stop(vnode->magic_id);
				if (ret < 0)
					return ret;
			}
		}
	}
	vpf_log("flow %d done\n", vflow->flow_id);

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief vflow pause
 *
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_pause(hbn_vflow_handle_t vflow_fd)
{
	int32_t ret = 0;
	int32_t module_id;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;
	vpf_ext_ctrl_t ext_ctrl = { 0 };
	uint32_t vflow_pause = 1;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_FLOW;
		return ret;
	}

	module_id = vnode_type_cov_module_id(HB_VIN);
	vnode = vflow->vnode[module_id][0];
	if (vnode == NULL) {
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		return ret;
	}

	ext_ctrl.id = 0;
	ext_ctrl.arg = (void *)&vflow_pause;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(vflow_pause);
#endif
	ret = hbn_vnode_set_ctrl(vnode->magic_id, &ext_ctrl);

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief vflow resume
 *
 * @param[in] vflow_fd: vflow fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_resume(hbn_vflow_handle_t vflow_fd)
{
	int32_t ret = 0;
	int32_t module_id;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;
	vpf_ext_ctrl_t ext_ctrl = { 0 };
	uint32_t vflow_pause = 0;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_FLOW;
		return ret;
	}

	module_id = vnode_type_cov_module_id(HB_VIN);
	vnode = vflow->vnode[module_id][0];
	if (vnode == NULL) {
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		return ret;
	}

	ext_ctrl.id = 0;
	ext_ctrl.arg = (void *)&vflow_pause;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(vflow_pause);
#endif
	ret = hbn_vnode_set_ctrl(vnode->magic_id, &ext_ctrl);

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief vflow bind vnode
 *
 * @param[in] vflow_fd: vflow fd
 * @param[in] src_vnode_fd: source vnode fd
 * @param[in] out_chn: output channel id
 * @param[in] dst_vnode_fd: destnation vnode fd
 * @param[in] in_chn: input channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hobot_status hbn_vflow_bind_vnode(hbn_vflow_handle_t vflow_fd, hbn_vnode_handle_t src_vnode_fd, uint32_t out_chn,
				  hbn_vnode_handle_t dst_vnode_fd, uint32_t in_chn)
{
	int32_t ret = 0;
	int32_t src_vnode_id, dts_vnode_id;
	uint32_t bind_flag;
	vflow_entity_t *vflow;
	vnode_entity_t *src_vnode, *dst_vnode;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	src_vnode = magic_fd_trans_vnode(src_vnode_fd);
	dst_vnode = magic_fd_trans_vnode(dst_vnode_fd);
	if (vflow == NULL || src_vnode == NULL || dst_vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("null point occur: vflow = 0x%p, src_vnode = 0x%p, dst_vnode = 0x%p %s %s\n", vflow, src_vnode,
			dst_vnode, vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	if (out_chn != OTF_CHN && (out_chn >= MAX_CHN || (src_vnode->ochn_active & 0x1u << out_chn) == 0u)) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can't support ochn_id %d %s %s\n", src_vnode->name, src_vnode->ctx_id, out_chn,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	if (in_chn >= MAX_CHN || (dst_vnode->ichn_active & 0x1u << in_chn) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can't support ichn_id %d %s %s", dst_vnode->name, dst_vnode->ctx_id, in_chn,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	dst_vnode->prev_buf_mgr = src_vnode->out_buf_mgr[out_chn];
	src_vnode_id = vnode_type_cov_module_id(src_vnode->vnode_type);
	dts_vnode_id = vnode_type_cov_module_id(dst_vnode->vnode_type);

	bind_flag = (((uint32_t)src_vnode_id << OUTPUT_MODULE_SHIFT) & OUTPUT_MODULE_MASK) |
		    ((src_vnode->hw_id << OUTPUT_HW_ID_SHIFT) & OUTPUT_HW_ID_MASK) |
		    ((out_chn << OUTPUT_CH_SHIFT) & OUTPUT_CH_MASK) |
		    (((uint32_t)src_vnode->ctx_id << OUTPUT_CTXID_SHIFT) & OUTPUT_CTXID_MASK) |
		    (((uint32_t)dts_vnode_id << INPUT_MODULE_SHIFT) & INPUT_MODULE_MASK) |
		    ((dst_vnode->hw_id << INPUT_HW_ID_SHIFT) & INPUT_HW_ID_MASK) |
		    ((in_chn << INPUT_CH_SHIFT) & INPUT_CH_MASK) |
		    (((uint32_t)dst_vnode->ctx_id << INPUT_CTXID_SHIFT) & INPUT_CTXID_MASK);

	vpf_log("%s C%d ochn%d bind %s C%d ichn%d\n", src_vnode->name, src_vnode->ctx_id, out_chn, dst_vnode->name,
		dst_vnode->ctx_id, in_chn);

	ret = vpf_ioc_bind_node(vflow->fd, bind_flag);
	if (ret < 0) {
		ret = -HBN_STATUS_BIND_NODE_FAIL;
		vpf_err("[S%d] vpf_ioc_bind_node failed %s %s\n", vflow->flow_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (out_chn == OTF_CHN) {
		src_vnode->mode |= 1u << (uint32_t)BIND_OTF_OUTPUT;
		dst_vnode->mode |= 1u << (uint32_t)BIND_OTF_INPUT;
	} else {
		src_vnode->mode |= 1u << (uint32_t)BIND_M2M_OUTPUT;
		dst_vnode->mode |= 1u << (uint32_t)BIND_M2M_INPUT;
	}
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief vflow unbind vnode
 *
 * @param[in] vflow_fd: vflow fd
 * @param[in] src_vnode_fd: source vnode fd
 * @param[in] out_chn: output channel id
 * @param[in] dst_vnode_fd: destnation vnode fd
 * @param[in] in_chn: input channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_unbind_vnode(hbn_vflow_handle_t vflow_fd, hbn_vnode_handle_t src_vnode_fd, uint32_t out_chn,
				    hbn_vnode_handle_t dst_vnode_fd, uint32_t in_chn)
{
	int32_t ret = 0;
	int32_t src_vnode_id, dts_vnode_id;
	uint32_t bind_flag;
	vflow_entity_t *vflow;
	vnode_entity_t *src_vnode, *dst_vnode;

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	src_vnode = magic_fd_trans_vnode(src_vnode_fd);
	dst_vnode = magic_fd_trans_vnode(dst_vnode_fd);
	if (vflow == NULL || src_vnode == NULL || dst_vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("null point occur: vflow = 0x%p, src_vnode = 0x%p, dst_vnode = 0x%p %s %s\n", vflow, src_vnode,
			dst_vnode, vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	if (out_chn != OTF_CHN && (out_chn >= MAX_CHN || (src_vnode->ochn_active & 0x1u << out_chn) == 0u)) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can't support ochn_id %d %s %s\n", src_vnode->name, src_vnode->ctx_id, out_chn,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	if (in_chn >= MAX_CHN || (dst_vnode->ichn_active & 0x1u << in_chn) == 0u) {
		ret = -HBN_STATUS_NOT_SUPPORT;
		vpf_err("%s ctx %d vnode can't support ichn_id %d %s %s", dst_vnode->name, dst_vnode->ctx_id, in_chn,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	src_vnode_id = vnode_type_cov_module_id(src_vnode->vnode_type);
	dts_vnode_id = vnode_type_cov_module_id(dst_vnode->vnode_type);

	bind_flag = (((uint32_t)src_vnode_id << OUTPUT_MODULE_SHIFT) & OUTPUT_MODULE_MASK) |
		    ((src_vnode->hw_id << OUTPUT_HW_ID_SHIFT) & OUTPUT_HW_ID_MASK) |
		    ((out_chn << OUTPUT_CH_SHIFT) & OUTPUT_CH_MASK) |
		    (((uint32_t)src_vnode->ctx_id << OUTPUT_CTXID_SHIFT) & OUTPUT_CTXID_MASK) |
		    (((uint32_t)dts_vnode_id << INPUT_MODULE_SHIFT) & INPUT_MODULE_MASK) |
		    ((dst_vnode->hw_id << INPUT_HW_ID_SHIFT) & INPUT_HW_ID_MASK) |
		    ((in_chn << INPUT_CH_SHIFT) & INPUT_CH_MASK) |
		    (((uint32_t)dst_vnode->ctx_id << INPUT_CTXID_SHIFT) & INPUT_CTXID_MASK);

	vpf_log("%s C%d ochn%d bind %s C%d ichn%d\n", src_vnode->name, src_vnode->ctx_id, out_chn, dst_vnode->name,
		dst_vnode->ctx_id, in_chn);

	ret = vpf_ioc_unbind_node(vflow->fd, bind_flag);
	if (ret < 0) {
		ret = -HBN_STATUS_BIND_NODE_FAIL;
		vpf_err("[S%d] vpf_ioc_bind_node failed %s %s\n", vflow->flow_id, vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	src_vnode->mode = 0;
	dst_vnode->mode = 0;

err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode handle magic fd
 *
 * @param[in] vnode_id: vnode fd
 * @param[in] vflow_fd: vflow fd
 * @param[in] vnode_config_index: vnode config index
 * @param[out] None
 *
 * @retval vnode magic id
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
hbn_vnode_handle_t hbn_vflow_get_vnode_handle(hbn_vflow_handle_t vflow_fd,
	hb_vnode_type vnode_type, uint32_t vnode_config_index)
{
	int32_t module_id;
	vflow_entity_t *vflow;
	vnode_entity_t *vnode;
	int32_t ret = 0;

	module_id = vnode_type_cov_module_id(vnode_type);
	if (module_id < 0 || vnode_config_index >= HBN_MAX_VNODE_CONFIG) {
		ret = -HBN_STATUS_NODE_UNEXIST;
		vpf_err("vnode id invalid or index invalid %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("vflow is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		ret = -HBN_STATUS_INVALID_FLOW;
		return ret;
	}

	vnode = vflow->vnode[module_id][vnode_config_index];
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_warn("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}
	return vnode->magic_id;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vpf version
 *
 * @param[in] None
 * @param[out] *version: version pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_get_version(hbn_version_t *version)
{
	int32_t ret = HBN_STATUS_SUCESS;

	if (version == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("version is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	memcpy(version, &g_vpf_version, sizeof(hbn_version_t));
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get vflow fd array;
 *
 * @param[in] None
 * @param[out] vflow_fd: vflow fd pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_vflow_get_fd(hbn_vflow_handle_t *vflow_fd)
{
	int32_t ret = 0;

	if (vflow_fd == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("vflow_fd is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	memcpy(vflow_fd, g_vflow_fd, sizeof(hbn_vflow_handle_t) * HBN_VFLOW_PIPELINE_MAX);
	vpf_log("done\n");
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get ip version
 *
 * @param[in] None
 * @param[out] *version: version pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
uint32_t hbn_get_ip_version(hb_vnode_type vnode_type, uint32_t hw_id)
{
	return vpf_get_ip_version(vnode_type, hw_id);
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Save vflow fd into global array
 *
 * @param[in] vflow_fd: vflow fd
 * @param[in] config_id: config index
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vflow_register_vflow_fd(hbn_vflow_handle_t vflow_fd, uint8_t config_id)
{
	int32_t ret = 0;
	vflow_entity_t *vflow;

	if (g_vflow_fd[config_id] != 0) {
		ret = -HBN_STATUS_FLOW_EXIST;
		vpf_err("Pipeline%d already used, same pipeline ID can't used in one process %s %s\n", config_id,
			vpf_err_type(ret), vpf_err_info(ret));
		return ret;
	}

	vflow = magic_fd_trans_vflow((uint32_t)vflow_fd);
	if (vflow == NULL) {
		vpf_err("wrong fd 0x%llx\n", vflow_fd);
		return -HBN_STATUS_FLOW_EXIST;
	}

	g_vflow_fd[config_id] = vflow_fd;
	vflow->config_id = config_id;
	vpf_log("done\n");

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Delete vflow fd from global array
 *
 * @param[in] vflow_fd: vflow fd
 * @param[in] config_id: config index
 * @param[out] None
 *
 * @retval None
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
void vflow_unregister_vflow_fd(hbn_vflow_handle_t vflow_fd, uint8_t config_id)
{
	g_vflow_fd[config_id] = 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get codec vnode channel_idx
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd
 * @param[in] int32_t encoder: 1 encoder or 0 decoder
 * @param[out] int32_t *channel_idx : codec_node.channel_idx
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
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
hobot_status hbn_get_codec_channel_idx(hbn_vnode_handle_t vnode_fd, int32_t encoder, int32_t *channel_idx)
{
	return codec_vnode_get_channel_idx_jx(vnode_fd, encoder, channel_idx);
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode buffer info
 *
 * @param[in] vnode_buffer_mgr_t buf_mgr pointer
 * @param[in] hbn_buf_info_t buf_info pointer
 *
 * @retval None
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
void hbn_get_buf_info(vnode_buffer_mgr_t *buf_mgr, hbn_buf_info_t *buf_info)
{
	uint32_t i;

	if (buf_mgr != NULL) {
		buf_info->buf_num = (int32_t)buf_mgr->num_buffers;
		for (i = 0; i < buf_mgr->num_buffers; i++) {
			if (buf_mgr->image != NULL) {
				buf_info->buf_type = (uint32_t)HB_MEM_BUFFER_TYPE_GRAPHIC;
				memcpy(&buf_info->buf[i], &buf_mgr->image[i].buffer,  sizeof(hb_mem_graphic_buf_t));
			} else if (buf_mgr->image_group != NULL) {
				buf_info->buf_type = (uint32_t)HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP;
				memcpy(&buf_info->group_buf[i], &buf_mgr->image_group[i].buf_group, sizeof(hb_mem_graphic_buf_group_t));
			} else {
				vpf_log("buf_mgr image and image_group all NULL, nothing todo\n");
			}
		}
		vpf_log("done, buf_info->buf_type = %d\n", buf_info->buf_type);
	}
}
#endif
