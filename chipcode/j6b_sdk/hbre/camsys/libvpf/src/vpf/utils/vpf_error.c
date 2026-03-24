//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: vpf_error.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "vpf_error.h"
#include "vpf_inter_data_info.h"
#include "vpf_log.h"
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ERR_TAG(tag) tag, #tag
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
osal_static const char *const g_vnode_name[] = {
		"CAM", // CAMERA
		"VIN_V0", // XJ3
		"ISP_V0", // XJ3
		"IPU_V0", // XJ3
		"PYM_V0", // XJ3
		"GDC", // XJ3/J5/J6
		"VIN_V1", // J5
		"ISP_V1", // J5
		"PYM_V1", // J5
		"STITCH", // J5/J6
		"LKOF", // J5
		"VIN", // J6
		"ISP", // J6
		"YNR", // J6
		"PYM", // J6
		"IDU", // XJ3/J5/J6
		"VPU", // XJ3/J5/J6
		"JPU", // XJ3/J5/J6
		"CODEC", // XJ3/J5/J6
		"VIN_RB", // X5
		"ISP_RB", // X5
		"VSE", // X5
		"invalid module"
};

/**
 * Purpose: A string that describes the error code, similar to strerror
 * Value: see below
 * Range: see below
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
osal_static const struct error_entry g_error_entries[] = {
	//common error string
	{ ERR_TAG(HBN_STATUS_INVALID_NODE), "invalid driver device node" },
	{ ERR_TAG(HBN_STATUS_INVALID_NODETYPE), "invalid vnode type" },
	{ ERR_TAG(HBN_STATUS_INVALID_HWID), "invalid hw id" },
	{ ERR_TAG(HBN_STATUS_INVALID_CTXID), "invalid context id" },
	{ ERR_TAG(HBN_STATUS_INVALID_OCHNID), "invalid output channel id " },
	{ ERR_TAG(HBN_STATUS_INVALID_ICHNID), "invalid input channel id" },
	{ ERR_TAG(HBN_STATUS_INVALID_FORMAT), "invalid format" },
	{ ERR_TAG(HBN_STATUS_INVALID_NULL_PTR), "null pointer" },
	{ ERR_TAG(HBN_STATUS_INVALID_PARAMETER), "invalid parameter" },
	{ ERR_TAG(HBN_STATUS_ILLEGAL_ATTR), "illegal attribute" },
	{ ERR_TAG(HBN_STATUS_INVALID_FLOW), "invalid flow" },
	{ ERR_TAG(HBN_STATUS_FLOW_EXIST), "flow already exist" },
	{ ERR_TAG(HBN_STATUS_FLOW_UNEXIST), "flow unexist" },
	{ ERR_TAG(HBN_STATUS_NODE_EXIST), "node already exist" },
	{ ERR_TAG(HBN_STATUS_NODE_UNEXIST), "node unexist" },
	{ ERR_TAG(HBN_STATUS_NOT_CONFIG), "not config" },
	{ ERR_TAG(HBN_STATUS_CHN_NOT_ENABLED), "channel not enable" },
	{ ERR_TAG(HBN_STATUS_CHN_ALREADY_ENABLED), "channel already enabled" },
	{ ERR_TAG(HBN_STATUS_ALREADY_BINDED), "already binded" },
	{ ERR_TAG(HBN_STATUS_NOT_BINDED), "not bind" },
	{ ERR_TAG(HBN_STATUS_TIMEOUT), "timeout" },
	{ ERR_TAG(HBN_STATUS_NOT_INITIALIZED), "not initialized" },
	{ ERR_TAG(HBN_STATUS_NOT_SUPPORT), "not support" },
	{ ERR_TAG(HBN_STATUS_NOT_PERM), "not permission" },
	{ ERR_TAG(HBN_STATUS_NOMEM), "no memory" },
	{ ERR_TAG(HBN_STATUS_INVALID_VNODE_FD), "invalid vnode fd" },
	{ ERR_TAG(HBN_STATUS_INVALID_ICHNID_FD), "invalid input channel fd" },
	{ ERR_TAG(HBN_STATUS_INVALID_OCHNID_FD), "invalid output channel fd" },
	{ ERR_TAG(HBN_STATUS_OPEN_OCHN_FAIL), "open output channel fail" },
	{ ERR_TAG(HBN_STATUS_OPEN_ICHN_FAIL), "open input channel fail" },
	{ ERR_TAG(HBN_STATUS_JSON_PARSE_FAIL), "parse json file fail" },
	{ ERR_TAG(HBN_STATUS_REQ_BUF_FAIL), "request buffer fail" },
	{ ERR_TAG(HBN_STATUS_QUERY_BUF_FAIL), "query buffer fail" },
	{ ERR_TAG(HBN_STATUS_SET_CONTROL_FAIL), "set control fail" },
	{ ERR_TAG(HBN_STATUS_GET_CONTROL_FAIL), "get control fail" },
	{ ERR_TAG(HBN_STATUS_NODE_START_FAIL), "start node fail" },
	{ ERR_TAG(HBN_STATUS_NODE_STOP_FAIL), "stop node fail" },
	{ ERR_TAG(HBN_STATUS_NODE_POLL_ERROR), "poll error" },
	{ ERR_TAG(HBN_STATUS_NODE_POLL_TIMEOUT), "poll timeout" },
	{ ERR_TAG(HBN_STATUS_NODE_POLL_FRAME_DROP), "poll frame drop occur" },
	{ ERR_TAG(HBN_STATUS_NODE_POLL_HUP), "poll hup" },
	{ ERR_TAG(HBN_STATUS_NODE_ILLEGAL_EVENT), "illegal event" },
	{ ERR_TAG(HBN_STATUS_NODE_DEQUE_ERROR), "dequeue buffer error" },
	{ ERR_TAG(HBN_STATUS_ILLEGAL_BUF_INDEX), "invalid buffer index" },
	{ ERR_TAG(HBN_STATUS_NODE_QUE_ERROR), "queue buffer error" },
	{ ERR_TAG(HBN_STATUS_FLUSH_FRAME_ERROR), "flush frame error" },
	{ ERR_TAG(HBN_STATUS_INIT_BIND_ERROR), "init bind error" },
	{ ERR_TAG(HBN_STATUS_ADD_NODE_FAIL), "add node fail" },
	{ ERR_TAG(HBN_STATUS_WRONG_CONFIG_ID), "wrong config id" },
	{ ERR_TAG(HBN_STATUS_BIND_NODE_FAIL), "bind node fail" },
	{ ERR_TAG(HBN_STATUS_INVALID_VERSION), "check version fail" },
	{ ERR_TAG(HBN_STATUS_GET_VERSION_ERROR), "get version fail" },
	{ ERR_TAG(HBN_STATUS_MEM_INIT_FAIL), "memory init fail" },
	{ ERR_TAG(HBN_STATUS_MEM_IMPORT_FAIL), "memory import fail" },
	{ ERR_TAG(HBN_STATUS_MEM_FREE_FAIL), "memory free fail" },
	{ ERR_TAG(HBN_STATUS_SYSFS_OPEN_FAIL), "system file open fail" },
	//module special error string
	{ ERR_TAG(HBN_STATUS_GDC_GEN_CFG_FAIL), "gdc generate config bin fail" },

};

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get error infomation string;
 *
 * @param[in] err_num: error code
 *
 * @retval string point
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
const char *vpf_strerror(int32_t err_num)
{
	uint32_t i;
	const struct error_entry *entry = NULL;
	for (i = 0; i < (sizeof(g_error_entries) / sizeof(g_error_entries[0])); i++) {
		if (err_num == g_error_entries[i].num) {
			entry = &g_error_entries[i];
			break;
		}
	}
	if (entry != NULL) {
		return entry->str;
	}
	return NULL;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Transfer error code to string;
 *
 * @param[in] error_code: error code
 *
 * @retval string pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
const char *vpf_err_info(int32_t error_code)
{
	const char *err_string;
	int32_t tmp_error_code;
	int32_t tmp_error_code_low;

	if (error_code >= 0) {
		vpf_err("vpf invalid error code");
		return NULL;
	}

	tmp_error_code = VPF_UTIL_UNERR(error_code);
	uint32_t uint_error_code_low = (uint32_t)tmp_error_code & HBN_VPF_ERROR_MASK;
	tmp_error_code_low = (int32_t)uint_error_code_low;

	if (tmp_error_code_low <= HBN_VPF_MAX_COMMON_ERROR) {
		tmp_error_code = tmp_error_code_low;
	}
	err_string = vpf_strerror(tmp_error_code);
	return err_string;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Transfer error code to string;
 *
 * @param[in] error_code: error code
 *
 * @retval string pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
const char *vpf_err_type(int32_t error_code)
{
	const char *err_string;
	int32_t tmp_error_code;
	int32_t module_id;

	if (error_code >= 0) {
		vpf_err("vpf invalid error code");
		return NULL;
	}

	tmp_error_code = VPF_UTIL_UNERR(error_code);
	uint32_t uint_module_id = (uint32_t)tmp_error_code >> HBN_VPF_ERROR_SHIFT;
	module_id = (int32_t)uint_module_id;

	if (module_id >= 1 && module_id < (int32_t)HB_VNODE_TYPE_MAX) {
		err_string = g_vnode_name[module_id - 1];
	} else if (module_id == 0) {
		err_string = "COMMON";
	} else {
		vpf_err("vpf invalid node type for make error code");
		return NULL;
	}
	return err_string;
}
