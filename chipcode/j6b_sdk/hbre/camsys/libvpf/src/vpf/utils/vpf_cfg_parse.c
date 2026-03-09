//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: vpf_cfg_parse.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include "vpf_cfg_parse.h"
#include "vpf_inter_interface.h"
#include "chip_module_interface.h"
#include "vpf_log.h"

osal_static  char g_json_dir[JSON_DIR_SIZE] = { 0 };//global json directory

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Store json cfg directory as json file name;
 *
 * @param[in] json_file: json file name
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
osal_static  void vpf_store_cfg_directory(const char *json_file)
{
	size_t length;
	char *last_slash;

	memset(g_json_dir, 0, JSON_DIR_SIZE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	last_slash = strrchr(json_file, '/');
	if (last_slash != NULL) {
		length = strlen(json_file) - strlen(last_slash) + (size_t)1u;
		if (length < (size_t)((uint64_t)JSON_DIR_SIZE - 1u)) {
			memcpy(g_json_dir, json_file, length);
			g_json_dir[length] = '\0';
			vpf_dbg("cfg dir %s\n", g_json_dir);
		} else {
			vpf_warn("json file name strings are too long > %d\n", JSON_DIR_SIZE);
		}
	}
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Conbine json name
 *
 * @param[in] src_name: source file name
 * @param[in] dst_name: destination file name
 *
 * @retval string
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
char *vpf_combine_json_name(char *dst_name, char *src_name)
{
	char *name;

	if (src_name[0] != '/') {
		memcpy(dst_name, g_json_dir, JSON_DIR_SIZE-1u);
		dst_name[JSON_DIR_SIZE-1u] = '\0';
		strncat(dst_name, src_name, JSON_DIR_SIZE - strlen(dst_name));

		name = dst_name;
	} else {
		name = src_name;
	}

	return name;
}
/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief get json value
 *
 * @param[in] *node: json node
 * @param[in] *json_string: json string
 * @param[out] None
 *
 * @retval int valueint:json value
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
int32_t vpf_get_json_value(const cJSON *node, const char *json_string)
{
	cJSON *p_node;
	int32_t ret;
	if ((node == NULL) || (json_string == NULL)) {
		vpf_log("node or string is null\n");
		return 0;
	}
	p_node = cJSON_GetObjectItem(node, json_string);
	if (p_node == NULL) {
		/*! <explain> node has empty json value*/
		vpf_warn("%s has empty json value\n", json_string);
		return 0;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (p_node->type == cJSON_String) {
		if ((p_node->valuestring == NULL) || (p_node->valuestring[0] != '0')) {
			vpf_warn("json %s value not valid error\n", json_string);
			return 0;
		}
		errno = 0;
		ret = (int32_t)strtol(p_node->valuestring, NULL, 0);
		if (errno != 0) {
			vpf_warn("strtol fail, errno: %d\n", errno);
		}
	} else {
		ret = p_node->valueint;
	}
	return ret;
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief get json value
 *
 * @param[in] *node: json node
 * @param[in] *json_string: json string
 * @param[in] default_val: default value
 * @param[out] None
 *
 * @retval int valueint:json value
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
int32_t vpf_get_json_value_default(const cJSON *node, const char *json_string, int32_t default_val)
{
	cJSON *p_node;
	int32_t ret;
	if ((node == NULL) || (json_string == NULL)) {
		vpf_log("node or string is null\n");
		return 0;
	}
	p_node = cJSON_GetObjectItem(node, json_string);
	if (p_node == NULL) {
		/*! <explain> node has empty json value*/
		vpf_warn("%s has empty json value, use default %d \n", json_string, default_val);
		return default_val;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (p_node->type == cJSON_String) {
		if ((p_node->valuestring == NULL) || (p_node->valuestring[0] != '0')) {
			vpf_warn("json %s value not valid error,use default %d\n", json_string, default_val);
			return default_val;
		}
		errno = 0;
		ret = (int32_t)strtol(p_node->valuestring, NULL, 0);
		if (errno != 0) {
			vpf_warn("strtol fail, errno: %d\n", errno);
		}
	} else {
		ret = p_node->valueint;
	}
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief parse vnode root in pipeline
 *
 * @param[in] vflow_json: point to vflow_json_t instance;
 * @param[in] root: pipeline root
 * @param[in] config_id: vnode config index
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
osal_static  void vpf_parse_node_root(vflow_json_t *vflow_json, cJSON *root, uint32_t config_id)
{
	uint32_t i;
	uint32_t size, module_id;
	char name[32];
	hb_vnode_type *support_list;
	vnode_module_t *vnode_module;

	size = vpf_get_support_list(&support_list);
	for (i = 0; i < size; i++) {
		vnode_module = vnode_find_module(support_list[i]);
		if (vnode_module == NULL)
			continue;
		module_id = (uint32_t)vnode_type_cov_module_id(support_list[i]);
		(void)snprintf(name, sizeof(name), "%s%u", vnode_module->node_name, config_id);
		vflow_json->vnode_json[module_id].vnode_root[config_id] = cJSON_GetObjectItem(root, name);
	}
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief parse pipeline json
 *
 * @param[in] const char *cfg_file:json file name and path
 * @param[out] vflow_pipeline_json_t *vflow_pipeline_json:parsed pipeline json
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
int32_t vflow_pipeline_json_parse(const char *cfg_file, vflow_pipeline_json_t *vflow_pipeline_json)
{
	int32_t ret = 0;
	FILE *vio_fp;
	cJSON *node;
	int32_t fread_ret;
	struct stat statbuf;
	char *filebuf;
	char name[32];
	uint32_t i, j;
	int32_t pipeline_parse = 0;
	uint32_t cfg_len = 0;

	cfg_len = (uint32_t)strlen(cfg_file);
	vpf_log("vflow cfg: %s, len = %d\n", cfg_file, cfg_len);
	if (cfg_len > 256u) {
		vpf_err("error! cfg file path too large\n");
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vio_fp = fopen(cfg_file, "r");
	if (vio_fp == NULL) {
		vpf_err("error! cfg file not exist or file open fail\n");
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		vpf_err("open failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	ret = stat(cfg_file, &statbuf);
	if (ret < 0) {
		vpf_err("stat failed\n");
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	if (statbuf.st_size == 0) {
		vpf_err("stat size = 0\n");
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	filebuf = (char *)osal_malloc((size_t)statbuf.st_size + 1u);
	if (filebuf == NULL) {
		ret = -HBN_STATUS_NOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	memset(filebuf, 0, ((size_t)statbuf.st_size + 1u));

	fread_ret = (int32_t)fread(filebuf, (size_t)statbuf.st_size, 1, vio_fp);
	if (fread_ret < 1) {
		vpf_err("fread json failed."); /*PRQA S 1036,4423,1035*/
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	vpf_dbg("filebuf read size : %d\n", fread_ret);

	node = cJSON_Parse((const char *)filebuf);
	if (node == NULL) {
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	vflow_pipeline_json->root = node;

	vpf_store_cfg_directory(cfg_file);
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		(void)snprintf(name, sizeof(name), "pipeline%u", i);
		vflow_pipeline_json->pipeline[i] = cJSON_GetObjectItem(vflow_pipeline_json->root, name);
		if (vflow_pipeline_json->pipeline[i] != NULL) {
			pipeline_parse = 1;
			vflow_pipeline_json->vflow_json[i].bind =
				cJSON_GetObjectItem(vflow_pipeline_json->pipeline[i], "bind");
			vpf_dbg("Pipeline %d config found.\n", i);
			for (j = 0; j < HBN_MAX_VNODE_CONFIG; j++)
				vpf_parse_node_root(&vflow_pipeline_json->vflow_json[i],
						    vflow_pipeline_json->pipeline[i], j);
		}
	}
	vpf_log("vflow pipeline parse done.\n");

	if (pipeline_parse == 0) {
		ret = -HBN_STATUS_JSON_PARSE_FAIL;
		vpf_err("parse pipeline fail, invalid pipeline index.\n");
	}

err2:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(filebuf);
err1:
	(void)fclose(vio_fp);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Parse source node of bind cfg;
 *
 * @param[in] vflow_fd: vflow fd;
 * @param[in] config_id: config index;
 * @param[in] *node: src node;
 * @param[out] *bind_ctrl: src node infomation;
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
osal_static  int32_t json_parse_src_bind_cfg(hbn_vflow_handle_t vflow_fd, int32_t config_id,
	vpf_bind_ctrl_t *bind_ctrl, cJSON *node)
{
	int32_t ret = -1;
	uint32_t i;
	uint32_t size;
	char name[64];
	hb_vnode_type *support_list;
	vnode_module_t *vnode_module;

	size = vpf_get_support_list(&support_list);;
	for (i = 0; i < size; i++) {
		vnode_module = vnode_find_module(support_list[i]);
		if (vnode_module == NULL)
			continue;
		(void)snprintf(name, sizeof(name), "%s%u", vnode_module->node_name, config_id);
		if (strcmp(node->valuestring, name) == 0) {
			bind_ctrl->src_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, support_list[i], (uint32_t)config_id);
			ret = 0;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Parse destination node of bind cfg;
 *
 * @param[in] vflow_fd: vflow fd;
 * @param[in] config_id: config index;
 * @param[in] *node: dts node;
 * @param[out] *bind_ctrl: dts node infomation;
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
osal_static  int32_t json_parse_dst_bind_cfg(hbn_vflow_handle_t vflow_fd, int32_t config_id,
	vpf_bind_ctrl_t *bind_ctrl, cJSON *node)
{
	int32_t ret = -1;
	uint32_t i;
	uint32_t size;
	char name[64];
	hb_vnode_type *support_list;
	vnode_module_t *vnode_module;

	size = vpf_get_support_list(&support_list);;
	for (i = 0; i < size; i++) {
		vnode_module = vnode_find_module(support_list[i]);
		if (vnode_module == NULL)
			continue;
		(void)snprintf(name, sizeof(name), "%s%u", vnode_module->node_name, config_id);
		if (strcmp(node->valuestring, name) == 0) {
			bind_ctrl->dst_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, support_list[i], (uint32_t)config_id);
			ret = 0;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Check whether the scenario contain of ynr bypass or not;
 *
 * @param[in] vflow_fd: vflow fd;
 * @param[in] bind: binding json root;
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
osal_static  int32_t ynr_bypass_check(hbn_vflow_handle_t vflow_fd, vpf_bind_ctrl_t *bind_ctrl)
{
	int32_t ret;
	vnode_entity_t *src_vnode = NULL;
	vnode_entity_t *dst_vnode = NULL;
	hbn_vnode_handle_t ynr_vnode_fd;

	src_vnode = magic_fd_trans_vnode(bind_ctrl->src_vnode_fd);
	dst_vnode = magic_fd_trans_vnode(bind_ctrl->dst_vnode_fd);

	if (src_vnode != NULL && dst_vnode != NULL &&
		src_vnode->vnode_type == HB_ISP &&
		dst_vnode->vnode_type == HB_PYM &&
		bind_ctrl->src_out_chn == 1u &&
		bind_ctrl->dst_input_chn == 0u) {
		ynr_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_YNR, 0);
		if (ynr_vnode_fd < 0) { //j6e or j6b
			return 0;
		}
		ret = hbn_vflow_bind_vnode(vflow_fd, bind_ctrl->src_vnode_fd, 1,
						ynr_vnode_fd, 0);
		ret += hbn_vflow_bind_vnode(vflow_fd, ynr_vnode_fd, 1,
						bind_ctrl->dst_vnode_fd, 0);
		if (ret < 0) {
			vpf_err("bind vnode failed");
			return ret;
		}
		return 1;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Parse binding config;
 *
 * @param[in] vflow_fd: vflow fd;
 * @param[in] bind: binding json root;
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vflow_json_parse_bind_cfg(hbn_vflow_handle_t vflow_fd, const cJSON *bind)
{
	int32_t ret = 0;
	int32_t i;
	cJSON *p_node_tmp;
	int32_t nCount, nloop;
	cJSON *node;
	vpf_bind_ctrl_t bind_ctrl;
	int32_t bypass_ynr = 0;

	if (bind == NULL) {
		/*! <explain> bind json node is null*/
		vpf_warn("no bind found.\n");
		return 0;
	}

	nCount = cJSON_GetArraySize(bind);
	vpf_log("bind array size = %d\n", nCount);

	if (nCount > (int32_t)HBN_PIPELINE_BIND_MAX) {
		/*! <explain> bind node count more than HBN_PIPELINE_BIND_MAX*/
		ret = -HBN_STATUS_INIT_BIND_ERROR;
		vpf_err("bind count %d, exceed max count %d\n", nCount, HBN_PIPELINE_BIND_MAX);
		return ret;
	}

	for (nloop = 0; nloop < nCount; nloop++) {
		p_node_tmp = cJSON_GetArrayItem(bind, nloop);
		node = cJSON_GetObjectItem(p_node_tmp, "source");
		if (NULL != node) {
			for (i = 0; i < (int32_t)HBN_MAX_VNODE_CONFIG; i++) {
				ret = json_parse_src_bind_cfg(vflow_fd, i, &bind_ctrl, node);
				if (ret == 0) {
					vpf_log("parse bind src module found\n");
					break;
				}
			}
			if (i == (int32_t)HBN_MAX_VNODE_CONFIG) {
				/*! <explain> bind src invalid*/
				ret = -HBN_STATUS_INIT_BIND_ERROR;
				vpf_err("bind src invalid\n");
				return ret;
			}
			vpf_log("bind src %s done\n", node->valuestring);
		} else {
			/*! <explain> get source node of bind error*/
			ret = -HBN_STATUS_INIT_BIND_ERROR;
			vpf_err("get source node of bind error\n");
			return ret;
		}
		bind_ctrl.src_out_chn = (uint32_t)vpf_get_json_value(p_node_tmp, "src_out_channel");

		node = cJSON_GetObjectItem(p_node_tmp, "destination");
		if (NULL != node) {
			for (i = 0; i < (int32_t)HBN_MAX_VNODE_CONFIG; i++) {
				ret = json_parse_dst_bind_cfg(vflow_fd, i, &bind_ctrl, node);
				if (ret == 0) {
					vpf_log("parse bind dst module found\n");
					break;
				}
			}
			if (i == (int32_t)HBN_MAX_VNODE_CONFIG) {
				/*! <explain> bind src invalid*/
				ret = -HBN_STATUS_INIT_BIND_ERROR;
				vpf_err("bind dst invalid\n");
				return ret;
			}
			vpf_log("bind dst %s done\n", node->valuestring);
		} else {
			/*! <explain> get destination node of bind error*/
			ret = -HBN_STATUS_INIT_BIND_ERROR;
			vpf_err("get destination node of bind error\n");
			return ret;
		}
		bind_ctrl.dst_input_chn = (uint32_t)vpf_get_json_value(p_node_tmp, "dst_input_channel");

		vpf_log("bind%d: src_out_channel=%d, dst_input_channel=%d\n", nloop, bind_ctrl.src_out_chn,
			bind_ctrl.dst_input_chn);
		bypass_ynr = ynr_bypass_check(vflow_fd, &bind_ctrl);
		if (bypass_ynr < 0)
			return bypass_ynr;

		if (bypass_ynr == 0) {
			ret = hbn_vflow_bind_vnode(vflow_fd, bind_ctrl.src_vnode_fd, bind_ctrl.src_out_chn,
								bind_ctrl.dst_vnode_fd, bind_ctrl.dst_input_chn);
			if (ret != 0)
				return ret;
		}
	}

	vpf_log("done\n");

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Parse one node of one IP;
 *
 * @param[in] type: vnode type;
 * @param[in] root: json root;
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
osal_static  hbn_vnode_handle_t vnode_parser_and_config(hb_vnode_type type, cJSON *root)
{
	hbn_vnode_handle_t vnode_fd = -1;
	vnode_module_t *vnode_module;

	vnode_module = vnode_find_module(type);
	if (vnode_module != NULL && vnode_module->vnode_cfg_init != NULL)
		vnode_fd = vnode_module->vnode_cfg_init(root);

	return vnode_fd;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Parse all node of one IP;
 *
 * @param[in] vflow_fd: flow fd;
 * @param[in] *vnode_json: point to vnode_json_t instance;
 * @param[in] type: vnode type;
 * @param[out] *vnode_fd: vnode fd;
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
int32_t vnode_parse_and_create(hbn_vflow_handle_t vflow_fd,
		const vnode_json_t *vnode_json, hb_vnode_type type,
		hbn_vnode_handle_t *vnode_fd)
{
	int32_t ret = 0;
	int32_t i;

	vnode_entity_t *vnode = NULL;

	for (i = 0; i < (int32_t)HBN_MAX_VNODE_CONFIG; i++) {
		if (vnode_json->vnode_root[i] == NULL)
			continue;

		vnode_fd[i] = vnode_parser_and_config(type, vnode_json->vnode_root[i]);
		if (vnode_fd[i] < 0) {
			ret = (int32_t)vnode_fd[i];
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		vnode = magic_fd_trans_vnode(vnode_fd[i]);
		if (vnode == NULL) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}

		vnode->config_id = (int8_t)i;
		ret = hbn_vflow_add_vnode(vflow_fd, vnode_fd[i]);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Parse all node of one pipeline;
 *
 * @param[in] vflow_fd: flow fd;
 * @param[in] *vflow_json: point to vflow_json_t instance;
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
osal_static  int32_t vflow_json_parse_and_create(hbn_vflow_handle_t vflow_fd, vflow_json_t *vflow_json)
{
	int32_t ret = 0, i, j;
	uint32_t size;
	hb_vnode_type *support_list;
	hbn_vnode_handle_t vnode_fd[MAX_MODULE_NUM][HBN_MAX_VNODE_CONFIG] = { 0 };

	size = vpf_get_support_list(&support_list);
	for (i = 0; i < (int32_t)size; i++) {
		ret = vnode_parse_and_create(vflow_fd, &vflow_json->vnode_json[i], support_list[i], vnode_fd[i]);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

	return ret;
err:
	for (; i >= 0; i--) {
		for (j = 0; j < (int32_t)HBN_MAX_VNODE_CONFIG; j++) {
			if (vnode_fd[i][j] > 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.03
				hbn_vnode_close(vnode_fd[i][j]);
			}
		}
	}

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief create vflow and parse json config
 *
 * @param[in] *cfg_file: json file name and path
 * @param[out] *vflow_fd: vflow fd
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
int32_t vflow_create_json_cfg(const char *cfg_file, hbn_vflow_handle_t *vflow_fd)
{
	int32_t ret = 0;
	int32_t i = 0;
	vflow_pipeline_json_t vflow_pipeline_json = { 0 };
	vflow_entity_t *vflow = NULL;

	ret = vflow_pipeline_json_parse(cfg_file, &vflow_pipeline_json);
	if (ret < 0) {
		vpf_err("vflow_pipeline_json_parse failed");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_pipeline_json.pipeline[i] == NULL)
			continue;

		ret = hbn_vflow_create(&vflow_fd[i]);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err1;
		}

		ret = vflow_register_vflow_fd(vflow_fd[i], (uint8_t)i);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err1;
		}

		vflow = magic_fd_trans_vflow((uint32_t)vflow_fd[i]);
		if (vflow == NULL) {
			vpf_err("vflow = NUL, wrong vflow_fd 0x%llx\n", vflow_fd[i]);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err1;
		}
		vpf_log("pipeline%d ===========> flow_id %d\n", i, vflow->flow_id);

		ret = vflow_json_parse_and_create(vflow_fd[i], &vflow_pipeline_json.vflow_json[i]);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err1;
		}

		ret = vflow_json_parse_bind_cfg(vflow_fd[i], vflow_pipeline_json.vflow_json[i].bind);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err1;
		}
	}

	cJSON_Delete(vflow_pipeline_json.root);
	vpf_log("done\n");
	return ret;

err1:
	for (; i >= 0; i--) {
		if (vflow_pipeline_json.pipeline[i] == NULL)
			continue;
		hbn_vflow_destroy(vflow_fd[i]);
	}

	cJSON_Delete(vflow_pipeline_json.root);
err:

	return ret;
}
