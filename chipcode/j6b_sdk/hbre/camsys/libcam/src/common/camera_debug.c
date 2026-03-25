//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_debug.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_dbg"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>

#include "camera_env.h"
#include "camera_log.h"
#include "camera_sys.h"

#include "cam_config.h"
#include "cam_debug.h"
#include "cam_runtime.h"

#ifdef CAM_CONFIG_DEBUG_EN
static camera_debug_t g_cam_dbg;
static const char *g_cam_dbg_tag_states[] = CAMERA_DEBUG_TAG_STATE_NAMES;

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug node store pointer get by handle head
 *
 * @param[in] handle_head: the handle head struct
 *
 * @return !NULL:get valid store pointer, NULL:Failure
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static camera_debug_node_t** camera_debug_pnode_get(camera_handle_head_t *handle_head)
{
	camera_handle_st *hcam = (camera_handle_st *)handle_head;
	deserial_handle_st *hdes = (deserial_handle_st *)handle_head;
	txser_handle_st *htxs = (txser_handle_st *)handle_head;
	camera_debug_node_t **node = NULL;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (CAM_HANDLE_HEAD_CHECK(handle_head, CAM_HANDLE_CAMERA)) {
		node = (camera_debug_node_t**)&hcam->debug;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	} else if (CAM_HANDLE_HEAD_CHECK(handle_head, CAM_HANDLE_DESERIAL)) {
		node = (camera_debug_node_t**)&hdes->debug;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	} else if (CAM_HANDLE_HEAD_CHECK(handle_head, CAM_HANDLE_TXSER)) {
		node = (camera_debug_node_t**)&htxs->debug;
	} else {
		return node;
	}

	return node;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug node pointer get by type and l_index
 *
 * @param[in] type: the handle type
 * @param[in] l_index: the handle l_index
 *
 * @return !NULL:get valid pointer, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static camera_debug_node_t* camera_debug_node_get(camera_handle_type_t type, uint32_t l_index)
{
	camera_debug_node_t **list = NULL;
	camera_debug_node_t *node = NULL;
	int32_t num = 0;

	switch (type) {
	case CAM_HANDLE_CAMERA:
		list = g_cam_dbg.cam_dbg;
		num = CAM_CONFIG_CAMERA_MAX;
		break;
	case CAM_HANDLE_DESERIAL:
		list = g_cam_dbg.des_dbg;
		num = CAM_CONFIG_DESERIAL_MAX;
		break;
	case CAM_HANDLE_TXSER:
		list = g_cam_dbg.txs_dbg;
		num = CAM_CONFIG_TXSER_MAX;
		break;
	default:
		list = NULL;
		break;
	}

	if ((list != NULL) && (l_index < (uint32_t)num))
		node = list[l_index];

	return node;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info get by handle head as camera handle
 *
 * @param[in] handle_head: the handle head struct
 * @param[out] l_index: the handle l_index
 * @param[out] i2c_info: the i2c info parsed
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t camera_debug_info_get_as_cam(camera_handle_head_t *handle_head,
		int32_t *l_index, camera_debug_i2c_info_t *i2c_info)
{
	camera_handle_st *hcam = (camera_handle_st *)handle_head;
	camera_vin_attr_t *vin;
	vcon_attr_t *vcon;
	camera_config_t *ccfg;
	uint8_t dnum = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!CAM_HANDLE_HEAD_CHECK(handle_head, CAM_HANDLE_CAMERA))
		return -HBN_STATUS_CAM_INVALID_NODETYPE;

	ccfg = &hcam->cam_config;
	vin = &hcam->vin_attr;
	vcon = &vin->vcon_attr;

	*l_index = (int32_t)VIN_ATTR_TO_CAMERA_INDEX(vin);
	if ((ccfg->bus_select == 0U) && (((uint32_t)vcon->attr_valid & (uint32_t)VCON_ATTR_V_BUS_MAIN) != 0U))
		i2c_info->bus = (uint8_t)vcon->bus_main;
	else if ((ccfg->bus_select != 0u) && (((uint32_t)vcon->attr_valid & (uint32_t)VCON_ATTR_V_BUS_SEC) != 0U))
		i2c_info->bus = (uint8_t)vcon->bus_second;
	else {
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) &&
			(ccfg->addr > 0U) && (ccfg->addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)ccfg->addr;
		dnum++;
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) &&
			(ccfg->serial_addr > 0U) && (ccfg->serial_addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)ccfg->serial_addr;
		dnum++;
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) &&
			(ccfg->eeprom_addr > 0U) && (ccfg->eeprom_addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)ccfg->eeprom_addr;
		dnum++;
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) &&
			(ccfg->isp_addr > 0U) && (ccfg->isp_addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)ccfg->isp_addr;
		dnum++;
	}
	i2c_info->dnum = dnum;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info get by handle head as deserial handle
 *
 * @param[in] handle_head: the handle head struct
 * @param[out] l_index: the handle l_index
 * @param[out] i2c_info: the i2c info parsed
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
static int32_t camera_debug_info_get_as_des(camera_handle_head_t *handle_head,
		int32_t *l_index, camera_debug_i2c_info_t *i2c_info)
{
	deserial_handle_st *hdes = (deserial_handle_st *)handle_head;
	camera_vin_attr_t *vin;
	vcon_attr_t *vcon;
	deserial_config_t *dcfg;
	uint8_t dnum = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!CAM_HANDLE_HEAD_CHECK(handle_head, CAM_HANDLE_DESERIAL))
		return -HBN_STATUS_CAM_INVALID_NODETYPE;

	dcfg = &hdes->des_config;
	vin = &hdes->vin_attr;
	vcon = &vin->vcon_attr;

	*l_index = VIN_ATTR_TO_DESERIAL_INDEX(vin);
	if ((dcfg->bus_select == 0U) && (((uint32_t)vcon->attr_valid & (uint32_t)VCON_ATTR_V_BUS_MAIN) != 0U))
		i2c_info->bus = (uint8_t)vcon->bus_main;
	else if ((dcfg->bus_select != 0U) && (((uint32_t)vcon->attr_valid & (uint32_t)VCON_ATTR_V_BUS_SEC) != 0U))
		i2c_info->bus = (uint8_t)vcon->bus_second;
	else {
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) &&
		(dcfg->addr > 0U) && (dcfg->addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)dcfg->addr;
		dnum++;
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) && (dcfg->poc_cfg != NULL) &&
		(dcfg->poc_cfg->addr > 0U) && (dcfg->poc_cfg->addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)dcfg->poc_cfg->addr;
		dnum++;
	}
	i2c_info->dnum = dnum;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info get by handle head as txser handle
 *
 * @param[in] handle_head: the handle head struct
 * @param[out] l_index: the handle l_index
 * @param[out] i2c_info: the i2c info parsed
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t camera_debug_info_get_as_txs(camera_handle_head_t *handle_head,
		int32_t *l_index, camera_debug_i2c_info_t *i2c_info)
{

	txser_handle_st *htxs = (txser_handle_st *)handle_head;
	camera_vin_attr_t *vin;
	vcon_attr_t *vcon;
	txser_config_t *tcfg;
	uint8_t dnum = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!CAM_HANDLE_HEAD_CHECK(handle_head, CAM_HANDLE_TXSER))
		return -HBN_STATUS_CAM_INVALID_NODETYPE;

	tcfg = &htxs->txs_config;
	vin = &htxs->vin_attr;
	vcon = &vin->vcon_attr;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	*l_index = (int32_t)VIN_ATTR_TO_TXSER_INDEX(vin, tcfg->bus_select);
	if ((tcfg->bus_select == 0U) && (((uint32_t)vcon->attr_valid & (uint32_t)VCON_ATTR_V_BUS_MAIN) != 0U))
		i2c_info->bus = (uint8_t)vcon->bus_main;
	else if ((tcfg->bus_select != 0U) && (((uint32_t)vcon->attr_valid & (uint32_t)VCON_ATTR_V_BUS_SEC) != 0U))
		i2c_info->bus = (uint8_t)vcon->bus_second;
	else {
	}
	if ((dnum < CAMERA_DEBUG_I2C_DEV_MAX) &&
			(tcfg->addr > 0U) && (tcfg->addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		i2c_info->addr[dnum] = (uint8_t)tcfg->addr;
		dnum++;
	}
	i2c_info->dnum = dnum;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info get by handle head
 *
 * @param[in] handle_head: the handle head struct
 * @param[out] l_index: the handle l_index
 * @param[out] i2c_info: the i2c info parsed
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
static int32_t camera_debug_info_get(camera_handle_head_t *handle_head,
		int32_t *l_index, camera_debug_i2c_info_t *i2c_info)
{
	if ((l_index == NULL) || (i2c_info == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if ((camera_debug_info_get_as_cam(handle_head, l_index, i2c_info) != 0) &&
		(camera_debug_info_get_as_des(handle_head, l_index, i2c_info) != 0) &&
		(camera_debug_info_get_as_txs(handle_head, l_index, i2c_info) != 0))
		return -HBN_STATUS_CAM_INVALID_NODETYPE;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug set tag state for node
 *
 * @param[in] node: the debug node to record
 * @param[in] tag_name: the tag name to record
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_debug_call_tag_state(camera_debug_node_t *node, const char *tag_name)
{
	uint8_t i;

	if ((node == NULL) || (tag_name == NULL))
		return;

	for (i = 0U; i < ARRAY_SIZE(g_cam_dbg_tag_states); i++) {
		if (strcmp(g_cam_dbg_tag_states[i], tag_name) == 0) {
			node->tag_state = i;
			break;
		}
	}
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug check tag state for type node
 *
 * @param[in] type: the debug node type to check
 * @param[in] tag_state: the tag state to check
 *
 * @return 0:Success,all state match, <0:Failure,no match node, >0:Partial node mask
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_debug_call_tag_state_check(uint8_t type, uint8_t tag_state)
{
	camera_debug_node_t *node;
	uint8_t i, num = 0U;
	uint32_t y_mask = 0U, n_mask = 0U;

	switch (type) {
	case (uint8_t)CAM_HANDLE_CAMERA:
		num = CAM_CONFIG_CAMERA_MAX;
		break;
	case (uint8_t)CAM_HANDLE_DESERIAL:
		num = CAM_CONFIG_DESERIAL_MAX;
		break;
	case (uint8_t)CAM_HANDLE_TXSER:
		num = CAM_CONFIG_TXSER_MAX;
		break;
	default:
		num = 0U;
		break;
	}
	for (i = 0U; i < num; i++) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		node = camera_debug_node_get(type, i);
		if (node == NULL)
			continue;
		if (node->tag_state == tag_state)
			y_mask |= (uint32_t)(0x1U) << i;
		else
			n_mask |= (uint32_t)(0x1U) << i;
	}

	return ((y_mask == 0U) ? (-1) : ((n_mask == 0U) ? 0 : (int32_t)(y_mask)));
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief malloc and init debug node for handle
 *
 * @param[in] handle_head: the handle head struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_handle_init(camera_handle_head_t *handle_head)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node;

	if (pnode == NULL)
		return;
	if (*pnode == NULL) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		node = (camera_debug_node_t*)malloc(sizeof(camera_debug_node_t));
		*pnode = node;
	} else {
		node = *pnode;
	}
	if (node == NULL)
		return;

	memset(node, 0, sizeof(camera_debug_node_t));
	node->type = (uint8_t)handle_head->type;
	node->index = 0U;
	node->base_us = camera_sys_gettime_us();
	switch (node->type) {
	case (uint8_t)CAM_HANDLE_CAMERA:
		node->type_flag = 'C';
		break;
	case (uint8_t)CAM_HANDLE_DESERIAL:
		node->type_flag = 'D';
		break;
	case (uint8_t)CAM_HANDLE_TXSER:
		node->type_flag = 'T';
		break;
	default:
		node->type_flag = 'X';
		break;
	}

	/* default set */
	node->level = camera_env_get_ulong(CAMENV_DEBUG_LEVEL, CAMERA_DEBUG_LEVEL_DEFAULT);
	if (node->level != CAMERA_DEBUG_LEVEL_DISABLE)
		node->enable = 1U;

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deinit and free debug node for handle
 *
 * @param[in] handle_head: the handle head struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_handle_deinit(camera_handle_head_t *handle_head)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node, **list = NULL;
	camera_debug_i2c_info_t *i2c_info;
	int32_t num = 0;
	uint32_t i;
	uint32_t addr;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;
	i2c_info = &node->record.i2c.info;

	/* delete node from global */
	switch (node->type) {
	case (uint8_t)CAM_HANDLE_CAMERA:
		list = g_cam_dbg.cam_dbg;
		num = CAM_CONFIG_CAMERA_MAX;
		break;
	case (uint8_t)CAM_HANDLE_DESERIAL:
		list = g_cam_dbg.des_dbg;
		num = CAM_CONFIG_DESERIAL_MAX;
		break;
	case (uint8_t)CAM_HANDLE_TXSER:
		list = g_cam_dbg.txs_dbg;
		num = CAM_CONFIG_TXSER_MAX;
		break;
	default:
		list = NULL;
		break;
	}
	if (list != NULL) {
		for (i = 0; i < (uint32_t)num; i++) {
			if (list[i] == node)
				list[i] = NULL;
		}
	}
	/* delete i2c from global */
	if (i2c_info->bus < CAM_CONFIG_I2C_BUS_MAX) {
		for (i = 0U; i < i2c_info->dnum; i++) {
			addr = i2c_info->addr[i];
			if (addr < CAMERA_DEBUG_I2C_ADDR_MAX)
				g_cam_dbg.i2c_dbg[i2c_info->bus][addr] = NULL;
		}
	}
	/* free node */
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(node);
	*pnode = NULL;

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug attach to global with hw info
 *
 * @param[in] handle_head: the handle head struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_handle_attach(camera_handle_head_t *handle_head)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node, **list = NULL;
	camera_debug_i2c_info_t i2c_info = { 0 };
	int32_t l_index = 0, ret;
	uint32_t num = 0u;
	uint32_t i;
	uint32_t addr;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;
	ret = camera_debug_info_get(handle_head, &l_index, &i2c_info);
	if (ret < 0)
		return;
	memcpy(&node->record.i2c.info, &i2c_info, sizeof(camera_debug_i2c_info_t));
	node->record.i2c.info.base_us = node->base_us;

	/* node to global */
	switch (node->type) {
	case (uint8_t)CAM_HANDLE_CAMERA:
		list = g_cam_dbg.cam_dbg;
		num = CAM_CONFIG_CAMERA_MAX;
		break;
	case (uint8_t)CAM_HANDLE_DESERIAL:
		list = g_cam_dbg.des_dbg;
		num = CAM_CONFIG_DESERIAL_MAX;
		break;
	case (uint8_t)CAM_HANDLE_TXSER:
		list = g_cam_dbg.txs_dbg;
		num = CAM_CONFIG_TXSER_MAX;
		break;
	default:
		list = NULL;
		break;
	}
	if ((list == NULL) || (l_index >= (int32_t)num))
		return;
	node->index = (uint32_t)l_index;
	list[l_index] = node;
	/* i2c map */
	if (i2c_info.bus < CAM_CONFIG_I2C_BUS_MAX) {
		for (i = 0U; i < i2c_info.dnum; i++) {
			addr = i2c_info.addr[i];
			if (addr < CAMERA_DEBUG_I2C_ADDR_MAX)
				g_cam_dbg.i2c_dbg[i2c_info.bus][addr] = &node->record.i2c;
		}
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug detach from global
 *
 * @param[in] handle_head: the handle head struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_handle_detach(camera_handle_head_t *handle_head)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node, **list = NULL;
	camera_debug_i2c_info_t *i2c_info;
	int32_t num = 0;
	uint32_t i;
	uint32_t addr;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;
	i2c_info = &node->record.i2c.info;

	/* node from global */
	switch (node->type) {
	case (uint8_t)CAM_HANDLE_CAMERA:
		list = g_cam_dbg.cam_dbg;
		num = CAM_CONFIG_CAMERA_MAX;
		break;
	case (uint8_t)CAM_HANDLE_DESERIAL:
		list = g_cam_dbg.des_dbg;
		num = CAM_CONFIG_DESERIAL_MAX;
		break;
	case (uint8_t)CAM_HANDLE_TXSER:
		list = g_cam_dbg.txs_dbg;
		num = CAM_CONFIG_TXSER_MAX;
		break;
	default:
		list = NULL;
		break;
	}
	if (list == NULL)
		return;
	if ((node->index < (uint32_t)num) && (list[node->index] == node))
		list[node->index] = NULL;
	/* i2c ummap */
	if (i2c_info->bus < CAM_CONFIG_I2C_BUS_MAX) {
		for (i = 0U; i < i2c_info->dnum; i++) {
			addr = i2c_info->addr[i];
			if ((addr < CAMERA_DEBUG_I2C_ADDR_MAX) &&
				(g_cam_dbg.i2c_dbg[i2c_info->bus][addr] == &node->record.i2c))
				g_cam_dbg.i2c_dbg[i2c_info->bus][addr] = NULL;
		}
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug add dev to global with hw info
 *
 * @param[in] handle_head: the handle head struct
 * @param[in] addr: the dev addr to add to handle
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
void camera_debug_handle_devadd(camera_handle_head_t *handle_head, uint8_t bus, uint8_t addr)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;
	if (node->record.i2c.info.base_us == 0UL)
		return;

	/* i2c map add */
	if ((bus < CAM_CONFIG_I2C_BUS_MAX) && (addr < CAMERA_DEBUG_I2C_ADDR_MAX)) {
		if (g_cam_dbg.i2c_dbg[bus][addr] != NULL)
			cam_warn("camera debug %d@0x%02x duplication\n", bus, addr);
		else
			cam_dbg("camera debug %d@0x%02x add\n", bus, addr);
		g_cam_dbg.i2c_dbg[bus][addr] = &node->record.i2c;
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug set enable for handle
 *
 * @param[in] handle_head: the handle head struct
 * @param[in] enable: the enable value to set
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
void camera_debug_handle_enable(camera_handle_head_t *handle_head, uint32_t enable)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;

	node->enable = enable;

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug set level for handle
 *
 * @param[in] handle_head: the handle head struct
 * @param[in] level: the level value to set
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
void camera_debug_handle_level(camera_handle_head_t *handle_head,  uint32_t level)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;

	node->level = level;

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func call record as node
 *
 * @param[in] node: the debug node to record
 * @param[in] index_func: the func l_index
 * @param[in] func: the func struct
 * @param[in] line: the func line
 * @param[in] tag_name: the tag name to record
 * @param[in] step: the exec step to record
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
static void camera_debug_call_tag(camera_debug_node_t *node,
	uint32_t index_func, camera_debug_func_t *func,
	uint32_t line, const char *tag_name, uint32_t step)
{
	camera_debug_call_t *call;
	camera_debug_tag_t *tag = NULL;
	uint32_t i, us, bdiff_us;

	if ((node == NULL) || (node->enable == 0U) ||
		(func == NULL) || (tag_name == NULL))
		return;
	call = &node->record.call;
	i = call->count_tag;
	while (i > 0U) {
		i--;
		if (i >= CAMERA_DEBUG_TAG_MAX)
			continue;
		if ((call->tags[i].name != NULL) &&
			(strcmp(call->tags[i].name, tag_name) == 0)) {
			tag = &call->tags[i];
			/* update tag_state if done */
			camera_debug_call_tag_state(node, tag_name);
			break;
		}
	}
	if (tag != NULL) {
		if (tag->func != func)
			tag->func = func;
	} else if (call->count_tag < CAMERA_DEBUG_TAG_MAX) {
		tag = &call->tags[call->count_tag];
		call->count_tag++;
		/* record this tag */
		tag->name = tag_name;
		tag->index_func = index_func;
		tag->func = func;
	} else {
		call->tag_over++;
	}

	/* print call time for tag call */
	if (step != 0U) {
		if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_TAG_SHOW)) {
			us = func->time_us[CAMERA_DEBUG_FUNC_STEP_MAX - 1U] - func->time_us[0];
			bdiff_us = func->time_us[CAMERA_DEBUG_FUNC_STEP_MAX - 1U];
			if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_AS_INFO))
				cam_info("[-- %c%d %d.%03d| <%s> %d %s(%d-%d) cost %d.%03dms --]\n",
					node->type_flag, node->index,
					CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
					tag_name, call->count_func, func->name, func->line[0], line,
					CAMERA_USE_MS(us), CAMERA_USE_RUS(us));
			else
				cam_dbg("[-- %c%d %d.%03d| <%s> %d %s(%d-%d) cost %d.%03dms --]\n",
					node->type_flag, node->index,
					CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
					tag_name, call->count_func, func->name, func->line[0], line,
					CAMERA_USE_MS(us), CAMERA_USE_RUS(us));
		}
	}
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func call record as node
 *
 * @param[in] node: the debug node to record
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] tag_name: the tag name to record
 * @param[in] step: the exec step to record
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
static void camera_debug_call(camera_debug_node_t *node, const char *func_name,
	uint32_t line, const char *tag_name, uint32_t step)
{
	camera_debug_call_t *call;
	camera_debug_func_t *func = NULL;
	uint32_t i, index_func, us, bdiff_us, end = 0U;
	camera_pthread_t tid;


	if ((node == NULL) || (node->enable == 0U) || (func_name == NULL))
		return;
	call = &node->record.call;
	tid = camera_sys_gettid();

	/* func call record */
	if (step == 0U) {
		/* new func call in */
		if (call->count_func >= CAMERA_DEBUG_FUNC_RUN_MAX) {
			call->func_over++;
#if CAMERA_DEBUG_FUNC_REUSE_NUM
			/* reuse the last n node */
			call->index_func = CAMERA_DEBUG_FUNC_ONCE_NUM +
				(call->count_func - CAMERA_DEBUG_FUNC_ONCE_NUM) % CAMERA_DEBUG_FUNC_REUSE_NUM;
#else
			return;
#endif
		} else {
			call->index_func = call->count_func;
		}
		index_func = call->index_func;
		func = &call->funcs[index_func];
		call->count_func++;
		/* record this func call */
		func->name = func_name;
		func->tid = tid;
		func->line[step] = line;
		func->time_us[step] = (uint32_t)camera_sys_gettime_us() - (uint32_t)node->base_us;
	} else  {
		/* last func call out */
		i = call->index_func;
		while ((i < CAMERA_DEBUG_FUNC_RUN_MAX) && (i >= end)) {
			if ((call->funcs[i].name != NULL) && (call->funcs[i].tid == tid) &&
				(strcmp(call->funcs[i].name, func_name) == 0)) {
				func = &call->funcs[i];
				index_func = i;
				if (step >= CAMERA_DEBUG_FUNC_STEP_MAX)
					step = CAMERA_DEBUG_FUNC_STEP_MAX - 1U;
				if (func->line[step] != 0U) {
					func->step_over++;
				}
				func->line[step] = line;
				func->time_us[step] = (uint32_t)camera_sys_gettime_us() - (uint32_t)node->base_us;

				if (((tag_name == NULL) || (!CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_TAG_SHOW))) &&
					CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_CALL_SHOW)) {
					us = func->time_us[step] - func->time_us[0];
					bdiff_us = func->time_us[step];
					if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_AS_INFO))
						cam_info("[-- %c%d %d.%03d| %d T%lx %s(%d-%d) cost %d.%03dms --]\n",
							node->type_flag, node->index,
							CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
							call->count_func, (uint64_t)func->tid, func->name, func->line[0], line,
							CAMERA_USE_MS(us), CAMERA_USE_RUS(us));
					else
						cam_dbg("[-- %c%d %d.%03d| %d T%lx %s(%d-%d) cost %d.%03dms --]\n",
							node->type_flag, node->index,
							CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
							call->count_func, (uint64_t)func->tid, func->name, func->line[0], line,
							CAMERA_USE_MS(us), CAMERA_USE_RUS(us));
				}
				break;
			}
			i--;
#if CAMERA_DEBUG_FUNC_REUSE_NUM
			/* rescan the last n node */
			if (call->count_func > CAMERA_DEBUG_FUNC_RUN_MAX) {
				if (i < CAMERA_DEBUG_FUNC_ONCE_NUM) {
					i = CAMERA_DEBUG_FUNC_RUN_MAX - 1U;
					end = call->index_func + 1U;
				}
			}
#endif
		}
	}
	/* tag record */
	camera_debug_call_tag(node, index_func, func, line, tag_name, step);

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func call record as handle
 *
 * @param[in] handle_head: the handle head struct
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] tag_name: the tag name to record
 * @param[in] step: the exec step to record
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_handle_call_record(camera_handle_head_t *handle_head, const char *func_name,
	uint32_t line, const char *tag_name, uint32_t step)
{
	camera_debug_node_t **pnode = camera_debug_pnode_get(handle_head);
	camera_debug_node_t *node;

	if ((pnode == NULL) || (*pnode == NULL))
		return;
	node = *pnode;
	camera_debug_call(node, func_name, line, tag_name, step);
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func call record as type/l_index
 *
 * @param[in] type: the handle type
 * @param[in] l_index: the handle l_index
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] tag_name: the tag name to record
 * @param[in] step: the exec step to record
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_call_record(camera_handle_type_t type, uint32_t l_index,
	const char *func_name, uint32_t line, const char *tag_name, uint32_t step)
{
	camera_debug_node_t *node = camera_debug_node_get(type, l_index);

	if (node == NULL)
		return;
	camera_debug_call(node, func_name, line, tag_name, step);
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func loop call in record as node
 *
 * @param[in] lcall: the debug loop call to record
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] loop: the loop l_index to record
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
static void camera_debug_loop_in(camera_debug_node_t *node, const char *func_name,
		uint32_t line, uint32_t loop)
{
	camera_debug_lcall_t *lcall;
	camera_debug_func_t *func;
	camera_debug_time_t *t_in;
	uint32_t diff_us = 0U, bdiff_us;
	uint32_t cur_us;
	const char *pre = "", *alias = "", *post = "";
	camera_pthread_t tid;

	lcall = &node->record.loop.lcall[loop];
	if (lcall->alias != NULL) {
		pre = "<";
		alias = lcall->alias;
		post = "> ";
	}
	func = &lcall->func;
	t_in = &lcall->t_in;
	cur_us = (uint32_t)camera_sys_gettime_us();
	tid = camera_sys_gettid();

	lcall->count_call++;
	if (func->time_us[0] != 0UL) {
		diff_us = cur_us - (uint32_t)func->time_us[0];
		if ((t_in->min_us == 0U) || (t_in->min_us > diff_us))
			t_in->min_us = diff_us;
		if ((t_in->max_us == 0U) || (t_in->max_us < diff_us))
			t_in->max_us = diff_us;
		if (t_in->avg_us == 0U)
			t_in->avg_us = diff_us;
		else if (lcall->count_call > 0U)
			t_in->avg_us = (uint32_t)(((((uint64_t)t_in->avg_us) *
							(lcall->count_call - 1UL)) + diff_us) / lcall->count_call);
		else {
		}
	}
	/* record this func call */
	func->name = func_name;
	func->tid = tid;
	func->line[0] = line;
	func->time_us[0] = (uint32_t)cur_us - (uint32_t)node->base_us;

	if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_LOOP_SHOW)) {
		bdiff_us = (uint32_t)cur_us - (uint32_t)node->base_us;
		if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_AS_INFO))
			cam_info("[-- %c%d %d.%03d| T%lx %s%s%s%d %s(%d-%d) loop %d.%03dms --]\n",
				node->type_flag, node->index,
				CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
				(uint64_t)tid, pre, alias, post, loop, func->name, func->line[0], line,
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us));
		else
			cam_dbg("[-- %c%d %d.%03d| T%lx %s%s%s%d %s(%d-%d) loop %d.%03dms --]\n",
				node->type_flag, node->index,
				CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
				(uint64_t)tid, pre, alias, post, loop, func->name, func->line[0], line,
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us));
	}
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func loop call out record as node
 *
 * @param[in] lcall: the debug loop call to record
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] loop: the loop l_index to record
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
static void camera_debug_loop_out(camera_debug_node_t *node, const char *func_name,
		uint32_t line, uint32_t loop)
{
	camera_debug_lcall_t *lcall;
	camera_debug_func_t *func;
	camera_debug_time_t *t_use;
	uint32_t diff_us = 0U, bdiff_us;
	uint64_t cur_us;
	const char *pre = "", *alias = "", *post = "";
	camera_pthread_t tid;

	lcall = &node->record.loop.lcall[loop];

	if (lcall->alias != NULL) {
		pre = "<";
		alias = lcall->alias;
		post = "> ";
	}
	func = &lcall->func;
	t_use = &lcall->t_use;
	cur_us = camera_sys_gettime_us();
	tid = camera_sys_gettid();


	if (func->time_us[0] != 0UL) {
		diff_us = (uint32_t)cur_us - (uint32_t)node->base_us - (uint32_t)func->time_us[0];
		if ((t_use->min_us == 0U) || (t_use->min_us > diff_us))
			t_use->min_us = diff_us;
		if ((t_use->max_us == 0U) || (t_use->max_us < diff_us))
			t_use->max_us = diff_us;
		if (t_use->avg_us == 0U)
			t_use->avg_us = diff_us;
		else if (lcall->count_call > 0U)
			t_use->avg_us = (uint32_t)(((((uint64_t)t_use->avg_us) *
							(lcall->count_call - 1UL)) + diff_us) / lcall->count_call);
		else {
		}
	}
	/* record this func call */
	func->name = func_name;
	func->tid = tid;
	func->line[1] = line;
	func->time_us[1] = (uint32_t)cur_us - (uint32_t)node->base_us;

	if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_LOOP_SHOW)) {
		bdiff_us = (uint32_t)cur_us - (uint32_t)node->base_us;
		if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_AS_INFO))
			cam_info("[-- %c%d %d.%03d| T%lx %s%s%s%d %s(%d-%d) cost %d.%03dms --]\n",
				node->type_flag, node->index,
				CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
				(uint64_t)tid, pre, alias, post, loop, func->name, func->line[0], line,
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us));
		else
			cam_dbg("[-- %c%d %d.%03d| T%lx %s%s%s%d %s(%d-%d) cost %d.%03dms --]\n",
				node->type_flag, node->index,
				CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
				(uint64_t)tid, pre, alias, post, loop, func->name, func->line[0], line,
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us));
	}
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func loop call record as node
 *
 * @param[in] node: the debug node to record
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] loop: the loop l_index to record
 * @param[in] alias: the loop func alias name
 * @param[in] step: the func call step
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
static void camera_debug_loop(camera_debug_node_t *node, const char *func_name,
	uint32_t line, uint32_t loop, const char *alias_name, uint32_t step)
{
	camera_debug_lcall_t *lcall;
	camera_debug_func_t *func;

	if ((node == NULL) || (loop >= CAMERA_DEBUG_LOOP_MAX) || (node->enable == 0U))
		return;
	lcall = &node->record.loop.lcall[loop];
	if ((lcall->alias == NULL) && (alias_name != NULL))
		lcall->alias = alias_name;
	func = &lcall->func;
	if (func->name == NULL)
		node->record.loop.count_loop++;

	/* func loop call record */
	if (step == 0U) {
		/* loop func call in */
		camera_debug_loop_in(node, func_name, line, loop);
	} else  {
		/* loop func call out */
		camera_debug_loop_out(node, func_name, line, loop);
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug func loop call record as type/l_index
 *
 * @param[in] type: the handle type
 * @param[in] l_index: the handle l_index
 * @param[in] func_name: the func name string
 * @param[in] line: the func line
 * @param[in] loop: the loop l_index to record
 * @param[in] step: the func call step
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void camera_debug_loop_record(camera_handle_type_t type, uint32_t l_index,
	const char *func_name, uint32_t line, uint32_t loop, const char *alias_name, uint32_t step)
{
	camera_debug_node_t *node = camera_debug_node_get(type, l_index);

	if (node == NULL)
		return;
	camera_debug_loop(node, func_name, line, loop, alias_name, step);
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug i2c operation record
 *
 * @param[in] bus: the i2c bus number
 * @param[in] addr: the i2c device address
 * @param[in] op: the operation type
 * @param[in] alen: the length of reg address
 * @param[in] dlen: the length of data
 * @param[in] reg: the reg address
 * @param[in] value: the reg value
 * @param[in] ret: the operation return value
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
void camera_debug_i2c_record(uint8_t bus, uint8_t addr, uint8_t op,
	uint8_t alen, uint8_t dlen, uint32_t reg, uint32_t value, int32_t ret)
{
	camera_debug_node_t *node;
	camera_debug_record_t *record;
	camera_debug_i2c_t *i2c;
	camera_debug_i2c_op_t *ops;
	uint32_t bdiff_us, diff_us = 0U;
	uint32_t l_index_last;
	uint32_t addr_map;

	if ((bus >= CAM_CONFIG_I2C_BUS_MAX) || (addr >= CAMERA_DEBUG_I2C_ADDR_MAX))
		return;
	i2c = g_cam_dbg.i2c_dbg[bus][addr];
	if (i2c == NULL) {
		/* serial remap if need? */
		addr_map = (value >> 1U);
		if ((reg == 0x0U) && ((value & 0x1U) == 0U) && (((uint32_t)addr & (uint32_t)0xF0U) == (addr_map & 0xF0U)) &&
			(addr_map < CAMERA_DEBUG_I2C_ADDR_MAX)) {
			i2c = g_cam_dbg.i2c_dbg[bus][addr_map];
		}
		if (i2c == NULL)
			return;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	record = container_of(i2c, camera_debug_record_t, i2c);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	node = container_of(record, camera_debug_node_t, record);
	if (node->enable == 0U)
		return;
	if (i2c->size_op == 0U)
		i2c->size_op = CAMERA_DEBUG_I2C_OPS_MAX;
	if (i2c->count_op >= CAMERA_DEBUG_I2C_OPS_MAX) {
		i2c->op_over++;
#if CAMERA_DEBUG_FUNC_REUSE_NUM
		/* reuse the last n node */
		i2c->index_op = CAMERA_DEBUG_I2C_ONCE_NUM +
			(i2c->count_op - CAMERA_DEBUG_I2C_ONCE_NUM) % CAMERA_DEBUG_I2C_REUSE_NUM;
		l_index_last = (i2c->index_op == CAMERA_DEBUG_I2C_ONCE_NUM) ?
			(CAMERA_DEBUG_I2C_OPS_MAX - 1U) : (i2c->index_op - 1U);
#else
		return;
#endif
	} else {
		i2c->index_op = i2c->count_op;
		l_index_last = (i2c->index_op == 0U) ? 0U : (i2c->index_op - 1U);
	}
	ops = &i2c->ops[i2c->index_op];
	i2c->count_op++;

	/* record i2c op */
	ops->ret = (int8_t)ret;
	ops->addr_op = (uint8_t)(((uint32_t)addr << 1U) | (uint32_t)((op == 0U) ? 0x0 : 0x1));
	ops->alen = alen;
	ops->dlen = dlen;
	ops->reg = reg;
	ops->value = value;
	ops->time_us = (uint32_t)camera_sys_gettime_us() - (uint32_t)node->base_us;

	/* gpio op record */
	if ((alen == 0U) && (dlen == 0U))
		ops->addr_op = 0U;

	if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_I2C_SHOW)) {
		diff_us = ops->time_us - i2c->ops[l_index_last].time_us;
		bdiff_us = ops->time_us;

		if (ops->addr_op == 0U) {
			/* gpio op record */
			if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_AS_INFO))
				cam_info("[-- %c%d %d.%03d| +%d.%03dms %d/%d %s gpio%d: %d%s --]\n",
					node->type_flag, node->index,
					CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
					CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
					i2c->count_op, i2c->index_op,
					(value == 0U) ? ">L" : ">H", reg, value,
					(ret == 0) ? "" : "failed");
			else
				cam_dbg("[-- %c%d %d.%03d| +%d.%03dms %d/%d %s gpio%d: %d%s --]\n",
					node->type_flag, node->index,
					CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
					CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
					i2c->count_op, i2c->index_op,
					(value == 0U) ? ">L" : ">H", reg, value,
					(ret == 0) ? "" : "failed");
			return;
		}

		/* i2c op record */
		if (CAMERA_DEBUG_LEVEL_EN(node->level, CAMERA_DEBUG_LEVEL_AS_INFO))
			cam_info("[-- %c%d %d.%03d| +%d.%03dms %d/%d %s r%dd%d %d@0x%02x: 0x%0*x = 0x%0*x%s --]\n",
				node->type_flag, node->index,
				CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				i2c->count_op, i2c->index_op,
				(op == 0U) ? ">W" : "<R", alen, dlen, bus, addr,
				alen / 4U, reg, dlen / 4U, value,
				(ret == 0) ? "" : "failed");
		else
			cam_dbg("[-- %c%d %d.%03d| +%d.%03dms %d/%d %s r%dd%d %d@0x%02x: 0x%0*x = 0x%0*x%s --]\n",
				node->type_flag, node->index,
				CAMERA_USE_MS(bdiff_us), CAMERA_USE_RUS(bdiff_us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				i2c->count_op, i2c->index_op,
				(op == 0U) ? ">W" : "<R", alen, dlen, bus, addr,
				alen / 4U, reg, dlen / 4U, value,
				(ret == 0) ? "" : "failed");
	}

	return;
}

/* camera debug show pr macro */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_debug_do_pr(fp, do_pr, fmt, ...) do { \
		if (fp != NULL) \
			(void)fprintf(fp, fmt, ##__VA_ARGS__); \
		else \
			do_pr(fmt, ##__VA_ARGS__); \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_debug_pr(fp, fmt, ...) \
		camera_debug_do_pr((fp), cam_info, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_debug_pe(fp, fmt, ...) \
		camera_debug_do_pr((fp), cam_err, fmt, ##__VA_ARGS__)

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug node record info show: tag
 *
 * @param[in] node: the debug node struct
 * @param[in] fp: the output file (null as log out)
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
static void camera_debug_show_tags(camera_debug_node_t *node, FILE *fp)
{
	camera_debug_call_t *call;
	camera_debug_tag_t *tag;
	camera_debug_func_t *func;
	uint32_t i, j, lend = 0U;
	uint32_t in_us, out_us, use_us, diff_us, in_last = 0U;

	if (node == NULL)
		return;
	call = &node->record.call;
	if (call->count_tag == 0U)
		return;
	camera_debug_pr(fp, "%c%d %d tag %d over %s: base %ld.%lds\n",
		node->type_flag, node->index, call->count_tag, call->tag_over, g_cam_dbg_tag_states[node->tag_state],
		node->base_us / CAMERA_TIME_CAL_UNIT_S2US, node->base_us % CAMERA_TIME_CAL_UNIT_S2US);
	for (i = 0U; (i < call->count_tag) && (i < CAMERA_DEBUG_TAG_MAX); i++) {
		tag = &call->tags[i];
		func = tag->func;
		if ((tag->name == NULL) || (func == NULL))
			continue;
		in_us = func->time_us[0];
		if (in_last == 0U)
			in_last = in_us;
		out_us = 0U;
		for (j = 1U; j < CAMERA_DEBUG_FUNC_STEP_MAX; j++) {
			if (func->time_us[j] != 0UL) {
				out_us = func->time_us[j];
				lend = func->line[j];
			}
		}
		if (out_us == 0UL) {
			/* only in */
			diff_us = in_us - in_last;
			camera_debug_pe(fp, "* %2d(%2d): T%lx %-12s %3d.%03d +%3d.%03d %4d-    \t-\t%s\n",
				i, tag->index_func, (uint64_t)func->tid, tag->name,
				CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				func->line[0], func->name);
		} else {
			/* in - out */
			use_us = out_us  - in_us;
			diff_us = in_us - in_last;
			camera_debug_pr(fp, "  %2d(%2d): T%lx %-12s %3d.%03d +%3d.%03d %4d-%-4d %3d.%03dms\t%s\n",
				i, tag->index_func, (uint64_t)func->tid, tag->name,
				CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				func->line[0], lend,
				CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us),
				func->name);
		}
		in_last = in_us;
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug node record info show: call
 *
 * @param[in] node: the debug node struct
 * @param[in] fp: the output file (null as log out)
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
static void camera_debug_show_call(camera_debug_node_t *node, FILE *fp)
{
	camera_debug_call_t *call;
	camera_debug_func_t *func;
	uint32_t i, j, lend = 0U, l_index;
	uint32_t in_us, out_us, use_us, diff_us, in_last = 0U;
	char desp;

	if (node == NULL)
		return;
	call = &node->record.call;
	if (call->count_func == 0U)
		return;
	camera_debug_pr(fp, "%c%d %d func %d over call: base %ld.%lds\n",
		node->type_flag, node->index, call->count_func, call->func_over,
		node->base_us / CAMERA_TIME_CAL_UNIT_S2US, node->base_us % CAMERA_TIME_CAL_UNIT_S2US);
	for (i = 0U; i < call->count_func; i++) {
		if ((call->count_func > CAMERA_DEBUG_FUNC_RUN_MAX) &&
			(i >= CAMERA_DEBUG_FUNC_ONCE_NUM)) {
			if (i < (call->count_func - CAMERA_DEBUG_FUNC_REUSE_NUM))
				continue;
			l_index = CAMERA_DEBUG_FUNC_ONCE_NUM +
				(i - CAMERA_DEBUG_FUNC_ONCE_NUM) % CAMERA_DEBUG_FUNC_REUSE_NUM;
			desp =  '#';
		} else {
			l_index = i;
			desp = ' ';
		}

		func = &call->funcs[l_index];
		in_us = func->time_us[0];
		if (in_last == 0U)
			in_last = in_us;
		out_us = 0U;
		for (j = 1U; j < CAMERA_DEBUG_FUNC_STEP_MAX; j++) {
			if (func->time_us[j] != 0UL) {
				out_us = func->time_us[j];
				lend = func->line[j];
			}
		}
		if (out_us == 0UL) {
			/* only in */
			diff_us = in_us - in_last;
			camera_debug_pe(fp, "*%c%2d(%2d): T%lx %3d.%03d +%3d.%03d %4d-    \t-\t%s\n",
				desp, i, l_index, (uint64_t)func->tid,
				CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				func->line[0], func->name);
		} else {
			/* in - out */
			use_us = out_us  - in_us;
			diff_us = in_us - in_last;
			camera_debug_pr(fp, " %c%2d(%2d): T%lx %3d.%03d +%3d.%03d %4d-%-4d %3d.%03dms\t%s\n",
				desp, i, l_index, (uint64_t)func->tid,
				CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				func->line[0], lend,
				CAMERA_USE_MS(use_us), CAMERA_USE_RUS(use_us),
				func->name);
		}
		in_last = in_us;
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug node record info show: loop
 *
 * @param[in] node: the debug node struct
 * @param[in] fp: the output file (null as log out)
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
static void camera_debug_show_loop(camera_debug_node_t *node, FILE *fp)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
	camera_debug_loop_t *loop;
	camera_debug_lcall_t *lcall;
	camera_debug_func_t *func;
	uint32_t i, in_us, out_us;

	if (node == NULL)
		return;
	loop = &node->record.loop;
	if (loop->count_loop == 0U)
		return;
	camera_debug_pr(fp, "%c%d %d loop call: base %ld.%lds\n",
		node->type_flag, node->index, loop->count_loop,
		node->base_us / CAMERA_TIME_CAL_UNIT_S2US, node->base_us % CAMERA_TIME_CAL_UNIT_S2US);
	for (i = 0U; i < CAMERA_DEBUG_LOOP_MAX; i++) {
		lcall = &loop->lcall[i];
		func = &lcall->func;
		if (func->name == NULL)
			continue;
		in_us = func->time_us[0];
		out_us = func->time_us[1];

		if (out_us == 0UL) {
			/* only in */
			if (lcall->count_call <= 1U) {
				/* first in */
				camera_debug_pr(fp, "  %2d(%4d): T%lx %-20s %3d.%03d in %4d-\t%s\n",
					i, lcall->count_call, (uint64_t)func->tid,
					(lcall->alias != NULL) ? lcall->alias : "",
					CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
					func->line[0],
					func->name);
			} else {
				/* loop in */
				camera_debug_pr(fp, "  %2d(%4d): T%lx %-20s %3d.%03d in %3d.%03d %3d.%03d %3d.%03d"
					" %4d-\t%s\n",
					i, lcall->count_call, (uint64_t)func->tid,
					(lcall->alias != NULL) ? lcall->alias : "",
					CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
					CAMERA_USE_MS(lcall->t_in.avg_us), CAMERA_USE_RUS(lcall->t_in.avg_us),
					CAMERA_USE_MS(lcall->t_in.min_us), CAMERA_USE_RUS(lcall->t_in.min_us),
					CAMERA_USE_MS(lcall->t_in.max_us), CAMERA_USE_RUS(lcall->t_in.max_us),
					func->line[0],
					func->name);
			}
		} else {
			/* in - out */
			camera_debug_pr(fp, "  %2d(%4d): T%lx %-20s %3d.%03d in %3d.%03d %3d.%03d %3d.%03d"
				" use %3d.%03d %3d.%03d %3d.%03d %4d-%-4d\t%s\n",
				i, lcall->count_call, (uint64_t)func->tid,
				(lcall->alias != NULL) ? lcall->alias : "",
				CAMERA_USE_MS(in_us), CAMERA_USE_RUS(in_us),
				CAMERA_USE_MS(lcall->t_in.avg_us), CAMERA_USE_RUS(lcall->t_in.avg_us),
				CAMERA_USE_MS(lcall->t_in.min_us), CAMERA_USE_RUS(lcall->t_in.min_us),
				CAMERA_USE_MS(lcall->t_in.max_us), CAMERA_USE_RUS(lcall->t_in.max_us),
				CAMERA_USE_MS(lcall->t_use.avg_us), CAMERA_USE_RUS(lcall->t_use.avg_us),
				CAMERA_USE_MS(lcall->t_use.min_us), CAMERA_USE_RUS(lcall->t_use.min_us),
				CAMERA_USE_MS(lcall->t_use.max_us), CAMERA_USE_RUS(lcall->t_use.max_us),
				func->line[0], func->line[1],
				func->name);
		}
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug node record info show: i2c
 *
 * @param[in] node: the debug node struct
 * @param[in] fp: the output file (null as log out)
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
static void camera_debug_show_i2cs(camera_debug_node_t *node, FILE *fp)
{
	camera_debug_i2c_t *i2c;
	camera_debug_i2c_info_t *i2c_info;
	camera_debug_i2c_op_t *op;
	uint32_t i, l_index, us, diff_us = 0U;
	char desp, status;
	uint8_t addr, i2c_op;
	uint32_t last_us = 0U;

	if (node == NULL)
		return;
	i2c = &node->record.i2c;
	i2c_info = &i2c->info;
	if (i2c->count_op == 0U)
		return;
	camera_debug_pr(fp, "%c%d %d i2c %d over op: base %ld.%lds\n",
		node->type_flag, node->index, i2c->count_op, i2c->op_over,
		node->base_us / CAMERA_TIME_CAL_UNIT_S2US, node->base_us % CAMERA_TIME_CAL_UNIT_S2US);
	for (i = 0U; i < i2c->count_op; i++) {
		if ((i2c->count_op > CAMERA_DEBUG_I2C_OPS_MAX) &&
			(i >= CAMERA_DEBUG_I2C_ONCE_NUM)) {
			if (i < (i2c->count_op - CAMERA_DEBUG_I2C_REUSE_NUM))
				continue;
			l_index = CAMERA_DEBUG_I2C_ONCE_NUM +
				(i - CAMERA_DEBUG_I2C_ONCE_NUM) % CAMERA_DEBUG_I2C_REUSE_NUM;
			desp =  '#';
		} else {
			l_index = i;
			desp = ' ';
		}

		op = &i2c->ops[l_index];
		status = (op->ret == 0) ? ' ' : '*';
		us = op->time_us;
		addr = (op->addr_op >> 1U);
		i2c_op = (op->addr_op & 0x1U);
		if (last_us != 0UL)
			diff_us = op->time_us - last_us;
		last_us = op->time_us;
		if (op->addr_op == 0U)
			/* gpio op record */
			camera_debug_pr(fp, "%c%c%4d(%4d): %3d.%03d +%3d.%03d %s gpio%d: %d%s\n",
				status, desp, i, l_index,
				CAMERA_USE_MS(us), CAMERA_USE_RUS(us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				(op->value == 0U) ? ">L" : ">H", op->reg, op->value,
				(op->ret == 0) ? "" : " failed");
		else
			/* i2c op record */
			camera_debug_pr(fp, "%c%c%4d(%4d): %3d.%03d +%3d.%03d %s r%dd%d %d@0x%02x: 0x%0*x = 0x%0*x%s\n",
				status, desp, i, l_index,
				CAMERA_USE_MS(us), CAMERA_USE_RUS(us),
				CAMERA_USE_MS(diff_us), CAMERA_USE_RUS(diff_us),
				(i2c_op == 0U) ? ">W" : "<R",
				op->alen, op->dlen, i2c_info->bus, addr,
				op->alen / 4U, op->reg, op->dlen / 4U, op->value,
				(op->ret == 0) ? "" : " failed");
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info show as type/l_index
 *
 * @param[in] type: the handle type
 * @param[in] l_index: the handle l_index
 * @param[in] info: the info bus_select to show
 * @param[in] fp: the output file (null as log out)
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_debug_show_node_pr(camera_debug_node_t *node, uint32_t info, FILE *fp)
{
	if (node == NULL)
		return;
	if (CAMERA_DEBUG_INFO_EN(info, CAMERA_DEBUG_INFO_TAG))
		camera_debug_show_tags(node, fp);
	if (CAMERA_DEBUG_INFO_EN(info, CAMERA_DEBUG_INFO_CALL))
		camera_debug_show_call(node, fp);
	if (CAMERA_DEBUG_INFO_EN(info, CAMERA_DEBUG_INFO_LOOP))
		camera_debug_show_loop(node, fp);
	if (CAMERA_DEBUG_INFO_EN(info, CAMERA_DEBUG_INFO_I2C))
		camera_debug_show_i2cs(node, fp);
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info show as type/l_index
 *
 * @param[in] type: the handle type
 * @param[in] l_index: the handle l_index
 * @param[in] info: the info bus_select to show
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
void camera_debug_show_node(camera_handle_type_t type, uint32_t l_index, uint32_t info)
{
	camera_debug_node_t *node = camera_debug_node_get(type, l_index);

	camera_debug_show_node_pr(node, info, NULL);

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug get proc pid and name
 *
 * @param[in] pid: the pid to store
 * @param[in] name: the name to store
 * @param[in] size: the name buffer size
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_debug_get_proc_info(int32_t *pid, char *name, uint32_t size)
{
	char proc_file_path[CAMERA_DEBUG_DUMP_PATH_MAX];
	char line[CAMERA_DEBUG_DUMP_PATH_MAX];
	FILE* fp;
	int32_t npid;
	char *pname = NULL;

	npid = camera_sys_getpid();
	if (pid != NULL)
		*pid = npid;
	if ((name == NULL) || (size == 0U))
		return;
#if defined __linux__
	sprintf(proc_file_path, "/proc/%d/status", npid);
	fp = fopen(proc_file_path, "r");
	if (fp == NULL)
		return;

	while (fgets(line, (int32_t)sizeof(line), fp) != NULL) {
		if (strncmp(line, "Name:", 5) == 0) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			pname = strchr(line, (int32_t)'\t') + 1;
			break;
		}
	}
#elif defined __QNX__
	(void)sprintf(proc_file_path, "/proc/%d/exefile", npid);
	fp = fopen(proc_file_path, "r");
	if (fp == NULL)
		return;

	if (fgets(line, (int32_t)sizeof(line), fp) != NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pname = strrchr(line, (int32_t)'/') + 1;
	}
#endif
	if (pname != NULL) {
		pname[strcspn(pname, "\n")] = '\0'; // remove the trailing newline
		strncpy(name, pname, ((uint64_t)size - (uint64_t)1U));
	}
	(void)fclose(fp);

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info show all
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_show(void)
{
	int32_t id, start = 0;
	FILE *fp = NULL;
	camera_handle_head_t* head;
	camera_debug_node_t** pnode;
	uint32_t level;
#ifdef CAM_CONFIG_DEBUG_DUMP_PATH
	int32_t pid;
	char file_name[CAMERA_DEBUG_DUMP_PATH_MAX];
	char p_name[CAMERA_DEBUG_DUMP_PROC_LEN] = "unknown";
	uint64_t cur_us;
#endif

	level = camera_env_get_ulong(CAMENV_DEBUG_LEVEL, CAMERA_DEBUG_LEVEL_DEFAULT);
	if (!CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_SHOW_TOLOG)) {
#ifndef CAM_CONFIG_DEBUG_DUMP_PATH
		cam_warn("camera debug dump path not set and ignore\n");
		reutrn;
#else
		snprintf(file_name, sizeof(file_name), "%s/camshow-last.log",
			CAM_CONFIG_DEBUG_DUMP_PATH);
		fp = fopen(file_name, "w+");
		if (fp == NULL) {
			cam_warn("camera debug show cannot open %s\n", file_name);
			return;
		}
		cur_us = camera_sys_gettime_us();
		camera_debug_get_proc_info(&pid, p_name, (uint32_t)sizeof(p_name));
		camera_debug_pr(fp, "# %ld.%06lds: camera debug show for %s PID=%d\n\n",
				cur_us / CAMERA_TIME_CAL_UNIT_S2US, cur_us % CAMERA_TIME_CAL_UNIT_S2US, p_name, pid);
#endif
	}

	for (id = 0; id < CAM_HANDLE_NUM_MAX; id++) {
		head = camera_handle_mgr_by_id(id);
		if (head == NULL)
			continue;
		pnode = camera_debug_pnode_get(head);
		if ((pnode == NULL) || (*pnode == NULL) || ((*pnode)->enable == 0U))
			continue;
		if (start == 0) {
			camera_debug_pr(fp, "-------------------- camera debug show start --------------------\n");
			start = 1;
		}
		camera_debug_show_node_pr(*pnode, CAMERA_DEBUG_INFO_ALL, fp);
	}
	if (start != 0)
		camera_debug_pr(fp, "--------------------- camera debug show end ---------------------\n");

#ifdef CAM_CONFIG_DEBUG_DUMP_PATH
	if (fp != NULL) {
		cam_info("camera debug show to %s\n", file_name);
		fclose(fp);
	}
#endif

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info print to file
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
void camera_debug_dump_i2c(const char *file_path)
{
	int32_t id, fd;
	uint32_t ret, size = (uint32_t)sizeof(camera_debug_i2c_t);
	camera_handle_head_t* head;
	camera_debug_node_t** pnode;
	camera_debug_node_t *node;

	if (file_path == NULL)
		return;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	fd = open(file_path, O_CREAT | O_WRONLY, 0644);
	if (fd < 0) {
		cam_warn("camera debug dump i2c cannot open %s, reason %s\n", file_path,strerror(errno));
		return;
	}

	for (id = 0; id < CAM_HANDLE_NUM_MAX; id++) {
		head = camera_handle_mgr_by_id(id);
		if (head == NULL)
			continue;
		pnode = camera_debug_pnode_get(head);
		if ((pnode == NULL) || *pnode == NULL)
			continue;
		node = *pnode;
		ret = (uint32_t)write(fd, &node->record.i2c, size);
		if (ret < size) {
			cam_warn("camera debug dump i2c write %s ret %d\n", file_path, ret);
			close(fd);
			return;
		}
	}
	close(fd);

	cam_dbg("camera debug dump i2c to %s\n", file_path);
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info print to file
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
void camera_debug_exec_i2c(const char *file_path)
{
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info print to file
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
void camera_debug_dump(const char *file_ptr)
{
	int32_t id, pid = 0;
	FILE *fp = NULL;
	char file_name[CAMERA_DEBUG_DUMP_PATH_MAX];
	char p_name[CAMERA_DEBUG_DUMP_PROC_LEN] = "unknown";
	camera_handle_head_t* head;
	camera_debug_node_t** pnode;
	uint64_t cur_us;
	uint32_t level;
	const char *desp = "";

	camera_debug_get_proc_info(&pid, p_name, (uint32_t)sizeof(p_name));
	cur_us = camera_sys_gettime_us();

#ifndef CAM_CONFIG_DEBUG_DUMP_PATH
	if (file_ptr == NULL) {
		cam_warn("camera debug dump path not set and ignore\n");
		reutrn;
	} else {
		/* this file */
		strncpy(file_name, file_ptr, sizeof(file_name) - 1);
	}
#else
	if (file_ptr == NULL) {
		/* auto gen dump file name */
		(void)snprintf(file_name, sizeof(file_name), "%s/camdump-%s-%d-%ld.log",
			CAM_CONFIG_DEBUG_DUMP_PATH, p_name, pid, cur_us);
	} else if ((file_ptr[0] == '.') || (file_ptr[0] == '/')) {
		/* this file */
		strncpy(file_name, file_ptr, sizeof(file_name) - 1U);
	} else {
		/* path add file */
		(void)snprintf(file_name, sizeof(file_name), "%s/%s",
			CAM_CONFIG_DEBUG_DUMP_PATH, file_ptr);
	}
#endif

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	fp = fopen(file_name, "w+");
	if (fp == NULL) {
		cam_warn("camera debug dump cannot open %s\n", file_name);
		return;
	}
	camera_debug_pr(fp, "# %ld.%06lds: camera debug dump for %s PID=%d\n\n",
		cur_us / CAMERA_TIME_CAL_UNIT_S2US, cur_us % CAMERA_TIME_CAL_UNIT_S2US, p_name, pid);

	for (id = 0; id < CAM_HANDLE_NUM_MAX; id++) {
		head = camera_handle_mgr_by_id(id);
		if (head == NULL)
			continue;
		pnode = camera_debug_pnode_get(head);
		if ((pnode == NULL) || *pnode == NULL)
			continue;
		camera_debug_show_node_pr(*pnode, CAMERA_DEBUG_INFO_ALL, fp);
	}
	fclose(fp);

	level = camera_env_get_ulong(CAMENV_DEBUG_LEVEL, CAMERA_DEBUG_LEVEL_DEFAULT);
	if (CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_DUMP_I2C)) {
		id = (int32_t)strlen(file_name);
		strcat(file_name, ".i2c");
		camera_debug_dump_i2c(file_name);
		desp = " record i2c";
		file_name[id] = '\0';
	}

	cam_info("camera debug dump to %s%s\n", file_name, desp);

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug info print to file if dump_err level enable
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_dump_err(const char *file_ptr)
{
	uint32_t level;

	level = camera_env_get_ulong(CAMENV_DEBUG_LEVEL, CAMERA_DEBUG_LEVEL_DEFAULT);
	if (CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_DUMP_ERR)) {
		camera_debug_dump(file_ptr);
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera debug init done to show or dump if level enable
 *
 * @param[in] file_ptr: the file path to dump show, NULL as default
 * @param[in] state: 0-init done, 1-start done, 2-always done
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_debug_done(const char *file_ptr, int32_t state)
{
	uint32_t level;

	level = camera_env_get_ulong(CAMENV_DEBUG_LEVEL, CAMERA_DEBUG_LEVEL_DEFAULT);

	if (state == 0) {
		if (camera_debug_call_tag_state_check((uint8_t)CAM_HANDLE_CAMERA, CAMERA_DEBUG_TAG_STATE_INIT) == 0) {
			if (CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_IDONE_SHOW)) {
				camera_debug_show();
			}
			if (CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_IDONE_DUMP)) {
				camera_debug_dump(file_ptr);
			}
		}
	} else if (state == 1) {
		if (camera_debug_call_tag_state_check((uint8_t)CAM_HANDLE_CAMERA, CAMERA_DEBUG_TAG_STATE_START) == 0) {
			if (CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_SDONE_SHOW)) {
				camera_debug_show();
			}
			if (CAMERA_DEBUG_LEVEL_EN(level, CAMERA_DEBUG_LEVEL_SDONE_DUMP)) {
				camera_debug_dump(file_ptr);
			}
		}
	} else if (state == 2) {
		camera_debug_show();
		camera_debug_dump(file_ptr);
	} else {
		/* do nothing */
		;
	}

	return;
}

#endif /* CAM_CONFIG_DEBUG_EN */
