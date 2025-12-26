/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <sched.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include "vpm_pipeline.h"
#include <ctype.h>
#include "hbn_vpf_interface.h"
#include "pym_vnode.h"
#include "gdc_vnode.h"
#include "isp_vnode.h"
#include "vin_vnode.h"
#include "ynr_vnode.h"
#include "hb_vpm_data_info.h"
#include "hbn_api_isp.h"
#include "hbn_idu_vnode.h"

hb_vio_pipeline_t *g_pipeline[HB_VIO_PIPELINE_MAX] = { 0 }; //gloabl pipeline handle,for pipe handle get and control

/**
 * @file vpm_pipeline.c
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create the vin instance body, parse and check the vin configuration parameters
 *
 * @param[in] const pipeline_entity_json_t * entity_cfg: Pointer to the instance body configuration
 * @param[in] uint32_t pipe_id: Specified software data path id
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval Less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vio_vin_entity_create(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json,
				     uint32_t pipe_id)
{
	int32_t ret = 0;
	int32_t module_id;
	cJSON *module_root;

	module_id = vnode_type_cov_module_id(HB_VIN);
	module_root = vflow_pipeline_json->vflow_json[pipe_id].vnode_json[module_id].vnode_root[0];
	if (module_root != NULL) {
		pipeline->vin_entity = vin_entity_create(pipe_id);
		if (pipeline->vin_entity != NULL) {
			ret = vin_entity_parser_config(module_root, &(pipeline->vin_entity->vin_cfg));
			if (ret != 0) {
				/*! <explain> pym entity parser failed*/
				vio_err("pipe:%u vin entity parser failed.\n", pipe_id);
				hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_2,
						       EVENT_ERROR_LEVEL_1, pipe_id);
				return ret;
			}
			vio_log("pipe:%u vin entity create done.\n", pipe_id);
		} else {
			/*! <explain> vin entity create failed*/
			vio_err("pipe:%u vin entity create failed.\n", pipe_id);
			ret = -HB_VIO_NO_MEMORY_FAIL;
		}
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create the isp instance body, parse and check the isp configuration parameters
 *
 * @param[in] const pipeline_entity_json_t * entity_cfg: Pointer to the instance body configuration
 * @param[in] uint32_t pipe_id: Specified software data path id
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vio_isp_entity_create(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json,
				     uint32_t pipe_id)

{
	int32_t ret = 0;
	int32_t module_id;
	cJSON *module_root;

	module_id = vnode_type_cov_module_id(HB_ISP);
	module_root = vflow_pipeline_json->vflow_json[pipe_id].vnode_json[module_id].vnode_root[0];
	if (module_root != NULL) {
		pipeline->isp_entity = isp_entity_create(pipe_id);
		if (pipeline->isp_entity != NULL) {
			ret = isp_entity_parser_config(module_root, &pipeline->isp_entity->isp_cfg);
			if (ret != 0) {
				/*! <explain> isp entity parser failed*/
				vio_err("pipe:%u isp entity parser failed.\n", pipe_id);
				hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_1,
						       EVENT_ERROR_LEVEL_1, pipe_id);
				return ret;
			}

			vio_log("pipe:%u isp entity create done.\n", pipe_id);
		} else {
			/*! <explain> isp entity create failed*/
			vio_err("pipe:%u isp entity create failed.\n", pipe_id);
			ret = -HB_VIO_NO_MEMORY_FAIL;
		}
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create the ynr instance body, parse and check the ynr configuration parameters
 *
 * @param[in] const pipeline_entity_json_t * entity_cfg: Pointer to the instance body configuration
 * @param[in] uint32_t pipe_id: Specified software data path id
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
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
osal_static int32_t vio_ynr_entity_create(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json,
				     uint32_t pipe_id)

{
	int32_t ret = 0;
	int32_t module_id;
	cJSON *module_root;
	ynr_info_t *ynr_cfg;
	pym_cfg_t *pym_cfg;
	uint32_t has_ynr_ip = 0u;

	module_id = vnode_type_cov_module_id(HB_YNR);
	module_root = vflow_pipeline_json->vflow_json[pipe_id].vnode_json[module_id].vnode_root[0];
	if (module_root != NULL) {
		pipeline->ynr_entity = ynr_entity_create(pipe_id);
		if (pipeline->ynr_entity != NULL) {
			ret = ynr_node_parser_config(module_root, &(pipeline->ynr_entity->ynr_cfg));
			if (ret != 0) {
				/*! <explain> pym entity parser failed*/
				vio_err("pipe:%u ynr entity parser failed.\n", pipe_id);
				return ret;
			}
			vio_log("pipe:%u ynr entity create done.\n", pipe_id);
		} else {
			/*! <explain> ynr entity create failed*/
			vio_err("pipe:%u ynr entity create failed.\n", pipe_id);
			ret = -HB_VIO_NO_MEMORY_FAIL;
		}
	} else if (pipeline->isp_entity != NULL && pipeline->pym_entity != NULL) {	//bypass
		vio_log("pipe:%u j6x ynr bypass\n", pipe_id);
		pym_cfg = &pipeline->pym_entity->pym_cfg;
		has_ynr_ip = hbn_get_ip_version(HB_YNR, pym_cfg->hw_id);
		if (has_ynr_ip != 0u && pym_cfg->pym_mode != PYM_M2M_MODE) {
			pipeline->ynr_entity = ynr_entity_create(pipe_id);
			if (pipeline->ynr_entity != NULL) {
				ynr_cfg = &pipeline->ynr_entity->ynr_cfg;
				ynr_cfg->link_mode = pym_cfg->pym_mode;
				ynr_cfg->slot_id = pym_cfg->slot_id;
				ynr_cfg->ch_img_height = pym_cfg->chn_ctrl.src_in_height;
				ynr_cfg->ch_img_width = pym_cfg->chn_ctrl.src_in_width;
				ynr_cfg->hw_id = pym_cfg->hw_id;
				ynr_cfg->nr2d_en = 0;
				ynr_cfg->nr3d_en = 0;
			} else {
				vio_err("pipe:%u ynr bypass entity create failed.\n", pipe_id);
				ret = -HB_VIO_NO_MEMORY_FAIL;
			}
		} else {
			vio_log("ynr_entity_create none");
		}

	} else {
		return 0;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create the isp instance body, parse and check the pym configuration parameters
 *
 * @param[in] const pipeline_entity_json_t * entity_cfg: Pointer to the instance body configuration
 * @param[in] uint32_t pipe_id: Specified software data path id
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval Less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vio_pym_entity_create(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json,
				     uint32_t pipe_id)

{
	int32_t ret = 0;
	int32_t module_id;
	cJSON *module_root;

	module_id = vnode_type_cov_module_id(HB_PYM);
	module_root = vflow_pipeline_json->vflow_json[pipe_id].vnode_json[module_id].vnode_root[0];
	if (module_root != NULL) {
		pipeline->pym_entity = pym_entity_create(pipe_id);
		if (pipeline->pym_entity != NULL) {
			ret = pym_entity_parser_config(module_root, &(pipeline->pym_entity->pym_cfg));
			if (ret != 0) {
				/*! <explain> pym entity parser failed*/
				vio_err("pipe:%u pym entity parser failed.\n", pipe_id);
				hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_2,
						       EVENT_ERROR_LEVEL_1, pipe_id);
				return ret;
			}

			vio_log("pipe:%u pym entity create done.\n", pipe_id);
		} else {
			/*! <explain> pym entity create failed*/
			vio_err("pipe:%u pym entity create failed.\n", pipe_id);
			ret = -HB_VIO_NO_MEMORY_FAIL;
		}
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create the isp instance body, parse and check the gdc configuration parameters
 *
 * @param[in] const pipeline_entity_json_t * entity_cfg: Pointer to the instance body configuration
 * @param[in] uint32_t pipe_id: Specified software data path id
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vio_gdc_entity_create(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json,
				     uint32_t pipe_id)

{
	int32_t ret = 0;
	int32_t module_id;
	cJSON *module_root;

	module_id = vnode_type_cov_module_id(HB_GDC);
	module_root = vflow_pipeline_json->vflow_json[pipe_id].vnode_json[module_id].vnode_root[0];
	if (module_root != NULL) {
		pipeline->gdc_entity = gdc_entity_create(pipe_id);
		if (pipeline->gdc_entity != NULL) {
			ret = gdc_entity_parser_config(module_root, &pipeline->gdc_entity->cfg);
			if (ret != 0) {
				/*! <explain> gdc_entity_parser_config failed*/
				vio_err("pipe:%u gdc_entity_parser_config failed.\n", pipe_id);
				hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_3,
						       EVENT_ERROR_LEVEL_1, pipe_id);
				return ret;
			}
			vio_log("pipe:%u gdc entity create done.\n", pipe_id);
		} else {
			/*! <explain> gdc entity create failed*/
			vio_err("pipe:%u gdc entity create failed.\n", pipe_id);
			ret = -HB_VIO_NO_MEMORY_FAIL;
		}
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create each node under the data path of pipeline software. If any, parse and check the parameters of each node
 *
 * @param[in] const pipeline_entity_json_t * entity_cfg: Pointer to the instance body configuration
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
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
osal_static int32_t vio_pipeline_entity_create(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json)
{
	int32_t ret;
	uint32_t pipe_id;
	hbn_vflow_handle_t vflow_handle_fd;
	hbn_version_t version;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	pipe_id = pipeline->pipeline_id;
	vio_log("pipe:%u  vio_pipeline_entity_create in\n", pipe_id);

	ret = hbn_vflow_create_pipeline(&vflow_handle_fd, pipe_id);
	if (ret < 0) {
		/*! <explain> create vflow pipeline failed*/
		vio_err(" create vflow pipeline failed");
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	ret = hbn_vflow_get_version(&version);
	if (ret < 0) {
		/*! <explain> hbn_vflow_get_versionfailed*/
		vio_err(" hbn vflow get version failed");
		return -HB_VIO_INIT_FAIL;
	}
	vio_log("version V%d.%d.\n", version.major, version.minor);
	pipeline->vflow_fd = vflow_handle_fd;

	ret = vio_vin_entity_create(pipeline, vflow_pipeline_json, pipe_id);
	if (ret != 0) {
		hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		return ret;
	}

	ret = vio_isp_entity_create(pipeline, vflow_pipeline_json, pipe_id);
	if (ret != 0) {
		hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		return ret;
	}

	ret = vio_pym_entity_create(pipeline, vflow_pipeline_json, pipe_id);
	if (ret != 0) {
		hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		return ret;
	}

	ret = vio_ynr_entity_create(pipeline, vflow_pipeline_json, pipe_id);
	if (ret != 0) {
		hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		return ret;
	}

	ret = vio_gdc_entity_create(pipeline, vflow_pipeline_json, pipe_id);
	if (ret != 0) {
		hb_utils_send_sfmu_msg(EventIdVpmPipelineCreateErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		return ret;
	}
	vio_log("pipe:%u  vio_pipeline_entity_create success\n", pipe_id);

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Destroy the instance body of each node under the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static void vio_pipeline_entity_destroy(hb_vio_pipeline_t *pipeline)
{
	uint32_t pipe_id;

	if (pipeline != NULL) {
		pipe_id = pipeline->pipeline_id;

		if (pipeline->vin_entity != NULL) {
			vin_entity_destroy(pipeline->vin_entity);
			pipeline->vin_entity = NULL;
		}

		if (pipeline->isp_entity != NULL) {
			isp_entity_destroy(pipeline->isp_entity);
			pipeline->isp_entity = NULL;
		}

		if (pipeline->ynr_entity != NULL) {
			ynr_entity_destroy(pipeline->ynr_entity);
			pipeline->ynr_entity = NULL;
		}

		if (pipeline->pym_entity != NULL) {
			pym_entity_destroy(pipeline->pym_entity);
			pipeline->pym_entity = NULL;
		}

		if (pipeline->gdc_entity != NULL) {
			gdc_entity_destroy(pipeline->gdc_entity);
			pipeline->gdc_entity = NULL;
		}
		vio_log("Pipe:%u vio_pipeline_entity_destroy done.\n", pipe_id);
	}
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief print pipeline bind chain map
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] int32_t nCount: total bind relation count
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void vio_print_pipeline_bind_chain(hb_vio_pipeline_t *pipeline, int32_t nCount)
{
	int32_t nloop;
	char *src;
	char *dst;
	char *pre_dst;
	char pipeline_bind_chain[MAX_FILE_NAME] = {};

	vio_dbg("pipeline_bind_chain = %s\n", pipeline_bind_chain);

	for (nloop = 0; nloop < nCount; nloop++) {
		src = pipeline->bind_ctrl[nloop].src;
		if (nloop - 1 >= 0) {
			pre_dst = pipeline->bind_ctrl[nloop - 1].dst;
			if (strcmp(pre_dst, src) == 0) {
				strcat(pipeline_bind_chain, "->");
				vio_dbg("pipeline_bind_chain = %s,nloop = %d", pipeline_bind_chain, nloop);
			} else {
				vio_dbg("pipeline_bind_chain = %s,nloop = %d", pipeline_bind_chain, nloop);
				break;
			}
		} else {
			strcat(pipeline_bind_chain, src);
			strcat(pipeline_bind_chain, "->");
			vio_dbg("pipeline_bind_chain = %s\n", pipeline_bind_chain);
		}

		dst = pipeline->bind_ctrl[nloop].dst;
		strcat(pipeline_bind_chain, dst);
		vio_dbg("pipeline_bind_chain = %s,nloop = %d", pipeline_bind_chain, nloop);
	}

	vio_log("<<<<<<<<<<<first pipeline_bind_chain: %s  >>>>>>>>>>>>>>>>>", pipeline_bind_chain);

}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief vio parse bind config and bind node
 *
 * @param[in] const cJSON * bind: bind json node to be parsed
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t vio_json_parse_bind_cfg(const cJSON *bind_cfg, hb_vio_pipeline_t *pipeline)
{
	cJSON *p_node_tmp;
	int32_t nCount, nloop;
	char *src;
	char *dst;
	int32_t ret;
	cJSON *node;
	hbn_vnode_handle_t src_vnode_magic_id = 0;
	hbn_vnode_handle_t dst_vnode_magic_id = 0;

	if (bind_cfg == NULL) {
		vio_warn("no bind found.");
        return 0;
    }

	nCount = cJSON_GetArraySize(bind_cfg);
	vio_log("bind array size = %d", nCount);

	if (nCount > (int32_t)HBN_PIPELINE_BIND_MAX) {
		/*! <explain> bind node count more than HBN_PIPELINE_BIND_MAX*/
		vio_err("bind count %d, exceed max count %d\n", nCount, HBN_PIPELINE_BIND_MAX);
		return -HB_VIO_BIND_INIT_FAIL;
	}

	for (nloop = 0; nloop < nCount; nloop++) {
		p_node_tmp = cJSON_GetArrayItem(bind_cfg, nloop);
		node = cJSON_GetObjectItem(p_node_tmp, "source");
		if (NULL != node) {
			ret = cjson_string_cpy(pipeline->bind_ctrl[nloop].src, node->valuestring, HW_MAX_VNODE_NAME);
			if (ret < 0) {
				/*! <explain> get source node string of bind error*/
				vio_err("get source node string of bind error \n");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else {
			/*! <explain> get source node of bind error*/
			vio_err("get source node of bind error \n");
			return -HB_VIO_BIND_INIT_FAIL;
		}
		pipeline->bind_ctrl[nloop].src_out_chn =
			(uint32_t)hb_utils_get_json_value(p_node_tmp, "src_out_channel");

		node = cJSON_GetObjectItem(p_node_tmp, "destination");
		if (NULL != node) {
			ret = cjson_string_cpy(pipeline->bind_ctrl[nloop].dst, node->valuestring, HW_MAX_VNODE_NAME);
			if (ret < 0) {
				/*! <explain> get destination node string of bind error*/
				vio_err("get destination node string of bind error \n");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else {
			/*! <explain> get destination node of bind error*/
			vio_err("get destination node of bind error \n");
			return -HB_VIO_BIND_INIT_FAIL;
		}
		pipeline->bind_ctrl[nloop].dst_input_chn =
			(uint32_t)hb_utils_get_json_value(p_node_tmp, "dst_input_channel");

		vio_log("bind%d:source=%s,src_out_channel=%d, destination=%s, dst_input_channel=%d", nloop,
			pipeline->bind_ctrl[nloop].src, pipeline->bind_ctrl[nloop].src_out_chn,
			pipeline->bind_ctrl[nloop].dst, pipeline->bind_ctrl[nloop].dst_input_chn);

		src = pipeline->bind_ctrl[nloop].src;

		if (strcmp(src, "vin_node0") == 0) {
			if (pipeline->vin_entity != NULL) {
				src_vnode_magic_id = pipeline->vin_entity->vin_vnode_fd;
				vio_log("bind src:cim ,fd = %lld", src_vnode_magic_id);
			} else {
				/*! <explain> vin enity is null*/
				vio_err("vin enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(src, "isp_node0") == 0) {
			if (pipeline->isp_entity != NULL) {
				src_vnode_magic_id = pipeline->isp_entity->isp_vnode_fd;
				vio_log("bind src:isp ,fd = %lld", src_vnode_magic_id);
			} else {
				/*! <explain> isp enity is null*/
				vio_err("isp enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(src, "pym_node0") == 0) {
			if (pipeline->pym_entity != NULL) {
				src_vnode_magic_id = pipeline->pym_entity->pym_vnode_fd;
				vio_log("bind src:pym ,fd = %lld", src_vnode_magic_id);
			} else {
				/*! <explain> pym enity is null*/
				vio_err("pym enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(src, "gdc_node0") == 0) {
			if (pipeline->gdc_entity != NULL) {
				src_vnode_magic_id = pipeline->gdc_entity->gdc_vnode_fd;
				vio_log("bind src:gdc ,fd = %lld", src_vnode_magic_id);
			} else {
				/*! <explain> gdc enity is null*/
				vio_err("gdc enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(src, "ynr_node0") == 0) {
			if (pipeline->ynr_entity != NULL) {
				src_vnode_magic_id = pipeline->ynr_entity->ynr_vnode_fd;
				vio_log("bind dst:ynr ,fd = %lld", src_vnode_magic_id);
			} else {
				/*! <explain> ynr enity is null*/
				vio_err("ynr enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(src, "idu_node0") == 0) {
			vio_log("bind src is idu node");
		} else {
			/*! <explain> bind src invalid*/
			vio_err("bind src invalid \n");
			return -HB_VIO_BIND_INIT_FAIL;
		}

		dst = pipeline->bind_ctrl[nloop].dst;
		if (strcmp(dst, "vin_node0") == 0) {
			if (pipeline->vin_entity != NULL) {
				dst_vnode_magic_id = pipeline->vin_entity->vin_vnode_fd;
				vio_log("bind dst:cim ,fd = %lld", dst_vnode_magic_id);
			} else {
				/*! <explain> vin enity is null*/
				vio_err("vin enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(dst, "isp_node0") == 0) {
			if (pipeline->isp_entity != NULL) {
				dst_vnode_magic_id = pipeline->isp_entity->isp_vnode_fd;
				vio_log("bind dst:isp ,fd = %lld", dst_vnode_magic_id);
			} else {
				/*! <explain> isp enity is null*/
				vio_err("isp enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(dst, "pym_node0") == 0) {
			if (pipeline->pym_entity != NULL) {
				dst_vnode_magic_id = pipeline->pym_entity->pym_vnode_fd;
				vio_log("bind dst:pym ,fd = %lld", dst_vnode_magic_id);
			} else {
				/*! <explain> pym enity is null*/
				vio_err("pym enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(dst, "gdc_node0") == 0) {
			if (pipeline->gdc_entity != NULL) {
				dst_vnode_magic_id = pipeline->gdc_entity->gdc_vnode_fd;
				vio_log("bind dst:gdc ,fd = %lld", dst_vnode_magic_id);
			} else {
				/*! <explain> gdc enity is null*/
				vio_err("gdc enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(dst, "ynr_node0") == 0) {
			if (pipeline->ynr_entity != NULL) {
				dst_vnode_magic_id = pipeline->ynr_entity->ynr_vnode_fd;
				vio_log("bind dst:ynr ,fd = %lld", dst_vnode_magic_id);
			} else {
				/*! <explain> ynr enity is null*/
				vio_err("ynr enity is null");
				return -HB_VIO_BIND_INIT_FAIL;
			}
		} else if (strcmp(dst, "idu_node0") == 0) {
			vio_log("bind dst is idu node");
		} else {
			/*! <explain> bind dst invalid*/
			vio_err("bind dst invalid \n");
			return -HB_VIO_BIND_INIT_FAIL;
		}
	}

	ret = vflow_json_parse_bind_cfg(pipeline->vflow_fd, bind_cfg);
	if (ret < 0) {
		/*! <explain> vpf parse bind error*/
		vio_err("vpf parse bind error\n");
		return -HB_VIO_BIND_INIT_FAIL;
	}

	vio_print_pipeline_bind_chain(pipeline, nCount);

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize the instance body of each node under the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t vio_pipeline_entity_init(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	int32_t module_id;
	hbn_vflow_handle_t vflow_handle_fd;
	vflow_entity_t *vflow = NULL;
	hbn_vnode_handle_t gdc_vnode_magic_id = 0;
	hbn_vnode_handle_t pym_vnode_magic_id = 0;
	hbn_vnode_handle_t isp_vnode_magic_id = 0;
	hbn_vnode_handle_t vin_vnode_magic_id = 0;
	hbn_vnode_handle_t ynr_vnode_magic_id = 0;
	hbn_vnode_handle_t idu_vnode_magic_id = 0;
	cJSON *module_root;
	disp_cfg_t disp_cfg;

	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer\n");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_1,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	pipe_id = pipeline->pipeline_id;
	vio_dbg("vio_pipeline_entity_init Pipeline %d config found.\n", pipe_id);

	vflow_handle_fd = pipeline->vflow_fd;
	vflow = magic_fd_trans_vflow((uint32_t)vflow_handle_fd);
	if (vflow == NULL) {
		/*! <explain> create vflow pipeline failed*/
		vio_err("get vflow failed");
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	if (pipeline->vin_entity != NULL) {
		vin_vnode_magic_id = vin_vnode_init(&pipeline->vin_entity->vin_cfg);
		if (vin_vnode_magic_id < 0) {
			/*! <explain> vin vnode init fail*/
			vio_err("Pipe:%u vin vnode init failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		ret = hbn_vflow_add_vnode(vflow->magic_id, vin_vnode_magic_id);
		if (ret < 0) {
			hbn_vnode_close(vin_vnode_magic_id);
			vio_err("Pipe:%u vin vnode add failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		pipeline->vin_entity->vin_vnode_fd = vin_vnode_magic_id;
		ret = vin_entity_init(pipeline->vin_entity);
		if (ret < 0) {
			/*! <explain> vin entity init fail*/
			vio_err("Pipe:%u vin entity init failed.\n", pipe_id);
			return ret;
		}
		vio_log("vin entity init done, vnode fd = 0x%lx\n", pipeline->vin_entity->vin_vnode_fd);
	}

	if (pipeline->isp_entity != NULL) {
		isp_vnode_magic_id = isp_vnode_init(&pipeline->isp_entity->isp_cfg);
		if (isp_vnode_magic_id < 0) {
			/*! <explain> vin vnode init fail*/
			vio_err("Pipe:%u isp vnode init failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		ret = hbn_vflow_add_vnode(vflow->magic_id, isp_vnode_magic_id);
		if (ret < 0) {
			hbn_vnode_close(isp_vnode_magic_id);
			vio_err("Pipe:%u isp vnode add failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		pipeline->isp_entity->isp_vnode_fd = isp_vnode_magic_id;
		ret = isp_entity_init(pipeline->isp_entity);
		if (ret < 0) {
			/*! <explain> isp entity init failed*/
			vio_err("pipe:%u isp entity init failed.\n", pipe_id);
			return ret;
		}
		vio_log("isp entity init done, vnode fd = 0x%lx\n", pipeline->isp_entity->isp_vnode_fd);
	}

	if (pipeline->ynr_entity != NULL) {
		ynr_vnode_magic_id = ynr_vnode_init(&pipeline->ynr_entity->ynr_cfg);
		if (ynr_vnode_magic_id < 0) {
			/*! <explain> vin vnode init fail*/
			vio_err("Pipe:%u ynr vnode init failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		ret = hbn_vflow_add_vnode(vflow->magic_id, ynr_vnode_magic_id);
		if (ret < 0) {
			hbn_vnode_close(ynr_vnode_magic_id);
			vio_err("Pipe:%u ynr vnode add failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		pipeline->ynr_entity->ynr_vnode_fd = ynr_vnode_magic_id;
		ret = ynr_entity_init(pipeline->ynr_entity);
		if (ret < 0) {
			/*! <explain> ynr entity init failed*/
			vio_err("pipe:%u ynr entity init failed.\n", pipe_id);
			return ret;
		}
		vio_log("ynr entity init done, vnode fd = 0x%lx\n", pipeline->ynr_entity->ynr_vnode_fd);
	}

	if (pipeline->pym_entity != NULL) {
		pym_vnode_magic_id = pym_vnode_init(&pipeline->pym_entity->pym_cfg);
		if (pym_vnode_magic_id < 0) {
			/*! <explain> vin vnode init fail*/
			vio_err("Pipe:%u pym vnode init failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		ret = hbn_vflow_add_vnode(vflow->magic_id, pym_vnode_magic_id);
		if (ret < 0) {
			hbn_vnode_close(pym_vnode_magic_id);
			vio_err("Pipe:%u pym vnode add failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		pipeline->pym_entity->pym_vnode_fd = pym_vnode_magic_id;
		ret = pym_entity_init(pipeline->pym_entity);
		if (ret < 0) {
			/*! <explain> Pym entity init failed*/
			vio_err("Pipe:%u Pym entity init failed.\n", pipe_id);
			return ret;
		}
		vio_log("pym entity init done, vnode fd = 0x%lx\n", pipeline->pym_entity->pym_vnode_fd);
	}

	if (pipeline->gdc_entity != NULL) {
		gdc_vnode_magic_id = gdc_vnode_init(&pipeline->gdc_entity->cfg);
		if (gdc_vnode_magic_id < 0) {
			/*! <explain> vin vnode init fail*/
			vio_err("Pipe:%u gdc vnode init failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		ret = hbn_vflow_add_vnode(vflow->magic_id, gdc_vnode_magic_id);
		if (ret < 0) {
			hbn_vnode_close(gdc_vnode_magic_id);
			vio_err("Pipe:%u gdc vnode add failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		pipeline->gdc_entity->gdc_vnode_fd = gdc_vnode_magic_id;
		ret = gdc_entity_init(pipeline->gdc_entity);
		if (ret < 0) {
			/*! <explain> gdc entity to init failed*/
			vio_err("pipe:%u gdc entity to init failed.\n", pipe_id);
			return ret;
		}
		vio_log("gdc entity init done, vnode fd = 0x%lx\n", pipeline->gdc_entity->gdc_vnode_fd);
	}

	module_id = vnode_type_cov_module_id(HB_IDU);
	module_root = vflow_pipeline_json->vflow_json[pipe_id].vnode_json[module_id].vnode_root[0];
	if (module_root != NULL) {
		ret = idu_node_parser_config(module_root, &disp_cfg);
		if (ret < 0) {
			vio_err("Pipe:%u idu vnode parse fail.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		idu_vnode_magic_id = idu_vnode_init(&disp_cfg);
		if (idu_vnode_magic_id < 0) {
			/*! <explain> vin vnode init fail*/
			vio_err("Pipe:%u idu vnode init failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		ret = hbn_vflow_add_vnode(vflow->magic_id, idu_vnode_magic_id);
		if (ret < 0) {
			hbn_vnode_close(idu_vnode_magic_id);
			vio_err("Pipe:%u idu vnode add failed.\n", pipe_id);
			return -HB_VIO_VNODE_INIT_FAIL;
		}
		vio_log("idu init done, vnode fd = 0x%lx\n", idu_vnode_magic_id);
	}
	if (vflow_pipeline_json->vflow_json[pipe_id].bind != NULL) {
		ret = vio_json_parse_bind_cfg(vflow_pipeline_json->vflow_json[pipe_id].bind, pipeline);
		if (ret < 0) {
			/*! <explain> vio bind init failed*/
			vio_err("pipe:%u vio bind init failed.\n", pipe_id);
			return ret;
		}
	}

	vio_log("Pipe:%u vio_pipeline_entity_init done.\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief De-initialize the sample body of each node under the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t vio_pipeline_entity_deinit(const hb_vio_pipeline_t *pipeline)
{
	uint32_t pipe_id;
	int32_t ret = 0;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer\n");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_2,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	hbn_vflow_destroy(pipeline->vflow_fd);

	vio_log("pipe:%u  clean done.\n", pipe_id);

	if (pipeline->vin_entity != NULL) {
		ret += vin_entity_deinit(pipeline->vin_entity);
		if (ret < 0) {
			vio_dbg("Pipe:%u vin_entity_deinit failed, ret = %d\n", pipe_id, ret);
		}
	}

	if (pipeline->isp_entity != NULL) {
		ret = isp_entity_deinit(pipeline->isp_entity);
		if (ret < 0) {
			vio_dbg("Pipe:%u isp_entity_deinit failed, ret = %d\n", pipe_id, ret);
		}
	}

	if (pipeline->pym_entity != NULL) {
		ret += pym_entity_deinit(pipeline->pym_entity);
		if (ret < 0) {
			vio_dbg("Pipe:%u pym_entity_deinit failed, ret = %d\n", pipe_id, ret);
		}
	}

	if (pipeline->gdc_entity != NULL) {
		ret += gdc_entity_deinit(pipeline->gdc_entity);
		if (ret < 0) {
			vio_dbg("Pipe:%u gdc_entity_deinit failed, ret = %d\n", pipe_id, ret);
		}
	}

	if (pipeline->ynr_entity != NULL) {
		ret += ynr_entity_deinit(pipeline->ynr_entity);
		if (ret < 0) {
			vio_dbg("Pipe:%u ynr_entity_deinit failed, ret = %d\n", pipe_id, ret);
		}
	}

	vio_log("Pipe:%u vio_pipeline_entity_deinit done.\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Start the instance body of each node under the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vio_pipeline_entity_start(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineStartStopErr, __LINE__, SUB_EVENT_NUMBER_1,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;
	ret = hbn_vflow_start(pipeline->vflow_fd);
	if (ret < 0) {
		vio_err("Pipe:%u hbn vflow start failed, ret = %d\n", pipe_id, ret);
		return -HB_VIO_START_FAIL;
	}
	if (pipeline->pym_entity != NULL) {
		pipeline->pym_entity->pipe_state = (uint32_t)PIPELINE_STATE_START;
	}
	vio_log("Pipe:%u vio_pipeline_entity_start done.\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Stop the instance body of each node under the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vio_pipeline_entity_stop(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineStartStopErr, __LINE__, SUB_EVENT_NUMBER_2,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;
	ret = hbn_vflow_stop(pipeline->vflow_fd);
	if (ret < 0) {
		vio_err("Pipe:%u hbn vflow stop failed, ret = %d\n", pipe_id, ret);
		return -HB_VIO_STOP_FAIL;
	}
	if (pipeline->pym_entity != NULL) {
		pipeline->pym_entity->pipe_state = (uint32_t)PIPELINE_STATE_STOP;
	}
	vio_log("Pipe:%u  pipeline_entity_stop done.\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] vio_pipeline_json_t * pipeline_cfg: Structure pointing to software data path configuration
 * @param[out] hb_vio_pipeline_t * pipeline: Pointer to software data path
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_init(hb_vio_pipeline_t *pipeline, const vflow_pipeline_json_t *vflow_pipeline_json)
{
	int32_t ret;
	uint32_t pipe_id;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_3,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	vio_log("pipe:%u  vio_pipeline_init in\n", pipe_id);

	ret = vio_pipeline_entity_create(pipeline, vflow_pipeline_json);
	if (ret < 0) {
		/*! <explain> pipeline_entity_create failed*/
		vio_err("pipe:%u  pipeline_entity_create failed.\n", pipe_id);
		return ret;
	}

	ret = vio_pipeline_entity_init(pipeline, vflow_pipeline_json);
	if (ret < 0) {
		vio_err("pipe:%u pipeline_entity init failed.\n", pipe_id);
		(void)vio_pipeline_entity_deinit(pipeline);
		vio_pipeline_entity_destroy(pipeline);
		return ret;
	}
	vio_log("pipe:%u  pipeline_init success out\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief De-initialize the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_deinit(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret;
	uint32_t pipe_id;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_4,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	ret = vio_pipeline_entity_deinit(pipeline);
	vio_log("pipe:%u  vio_pipeline_deinit.\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create the structure of the software data path pipeline to control the subsequent software data path
 *
 * @param[in] uint32_t pipeline_id: ID of software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
hb_vio_pipeline_t *vio_pipeline_create(uint32_t pipeline_id)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	hb_vio_pipeline_t *me = (hb_vio_pipeline_t *)osal_malloc(sizeof(hb_vio_pipeline_t)); /*PRQA S 5118*/

	if (me != NULL) {
		(void)memset((void *)me, 0, sizeof(hb_vio_pipeline_t));
		me->pipeline_id = pipeline_id;
		me->pipe_state = PIPELINE_STATE_CREATE;
		(void)pthread_mutex_init(&me->pipeline_lock, NULL);
		vio_log("pipe :%u  create done!\n", pipeline_id);
	}
	return me;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Destroy the structure of the software data path pipeline
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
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
void vio_pipeline_destroy(hb_vio_pipeline_t *pipeline)
{
	if (pipeline != NULL) {
		(void)pthread_mutex_destroy(&pipeline->pipeline_lock);
		vio_pipeline_entity_destroy(pipeline);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]
		free((void *)pipeline); /*PRQA S 5118*/
	}
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Start the specified software data path
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_start(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret;
	uint32_t pipe_id;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineStartStopErr, __LINE__, SUB_EVENT_NUMBER_7,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	ret = vio_pipeline_entity_start(pipeline);
	if (ret < 0) {
		/*! <explain> vio pipeline entity start failed*/
		vio_err("pipe:%u vio pipeline entity start failed.\n", pipe_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Stop the specified software data path
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_stop(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret;
	uint32_t pipe_id;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineStartStopErr, __LINE__, SUB_EVENT_NUMBER_8,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	ret = vio_pipeline_entity_stop(pipeline);
	if (ret < 0) {
		/*! <explain> vio pipeline entity stop failed*/
		vio_err("pipe:%u vio pipeline entity stop failed.\n", pipe_id);
	}

	return ret;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get vio src buffer info from src buffer_mgr
 *
 * @param[in] buffer_mgr_t fb_src_mgr pointer
 * @param[in] buffer_mgr_t buf_info pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vio_src_buf_info_get(buffer_mgr_t * fb_src_mgr, hbn_buf_info_t* buf_info)
{
	int32_t ret = 0;
	int32_t i;
	buf_node_t *fb_buf_node;

	if (fb_src_mgr != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]
		fb_buf_node = (buf_node_t *)fb_src_mgr->buf_nodes;
		buf_info->buf_num = (int32_t)fb_src_mgr->num_buffers;
		buf_info->buf_type = (uint32_t)HB_MEM_BUFFER_TYPE_GRAPHIC;
		for (i = 0; i < buf_info->buf_num; i++) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
			ret = hb_mem_get_graph_buf_with_vaddr((uint64_t)fb_buf_node[i].vio_buf.img_addr.addr[0],
									&buf_info->buf[i]);
			if (ret < 0) {
				/*! <explain> get graph buffer fail*/
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
				vio_err("get graph buf[%d] fail, addr = 0x%llx\n", i, (uint64_t)fb_buf_node[i].vio_buf.img_addr.addr[0]);
			}
		}
	}
	return ret;
}
#endif

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Obtain the image information of the specified software data path
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] VIO_INFO_TYPE_E type: input data type
 * @param[out] const void *info: image information pointer
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t vio_pipeline_get_info(VIO_INFO_TYPE_E type, hb_vio_pipeline_t *pipe_handle, void *info)
{
	uint32_t pipe_id;
	int32_t ret = 0;
	chn_img_info_t *pym_img_info;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	buffer_mgr_t * fb_src_mgr;
	vnode_entity_t *vnode;
	vnode_buffer_mgr_t *obuf_mgr;
#endif

	if (NULL == pipe_handle) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInfoErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipe_handle->pipeline_id;

	if (info == NULL) {
		/*! <explain> input data is NULL*/
		vio_err("input data is NULL\n");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInfoErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		return -HB_VIO_GET_INFO_NULL;
	}
	(void)pthread_mutex_lock(&pipe_handle->pipeline_lock);
	switch (type) {
	case HB_VIO_CALLBACK_ENABLE:
	case HB_VIO_CALLBACK_DISABLE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*((uint32_t *)info) = pipe_handle->enabled_msg_type;
		break;
	case HB_VIO_ISP_IMG_INFO:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = isp_get_img_size(pipe_handle->isp_entity, (chn_img_info_t *)info);
		break;
	case HB_VIO_PYM_V3_IMG_INFO:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		pym_img_info = (chn_img_info_t *)info;
		ret = pym_get_img_size(pipe_handle->pym_entity, pym_img_info);
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case HB_VIO_GDC_BUF_INFO:
		if (pipe_handle->gdc_entity != NULL) {
			fb_src_mgr = pipe_handle->gdc_entity->fb_buffer_mgr;
			if (fb_src_mgr != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = vio_src_buf_info_get(fb_src_mgr, &((vio_buf_info_t*)info)->ibuf);
			}
			vnode = magic_fd_trans_vnode(pipe_handle->gdc_entity->gdc_vnode_fd);
			if (vnode != NULL) {
				obuf_mgr = vnode->out_buf_mgr[0];
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				hbn_get_buf_info(obuf_mgr, &((vio_buf_info_t*)info)->obuf);
			}
		}
		break;
	case HB_VIO_PYM_BUF_INFO:
		if (pipe_handle->pym_entity != NULL) {
			fb_src_mgr = pipe_handle->pym_entity->fb_src_mgr;
			if (fb_src_mgr != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = vio_src_buf_info_get(fb_src_mgr, &((vio_buf_info_t*)info)->ibuf);
			}
			vnode = magic_fd_trans_vnode(pipe_handle->pym_entity->pym_vnode_fd);
			if (vnode != NULL) {
				obuf_mgr = vnode->out_buf_mgr[0];
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				hbn_get_buf_info(obuf_mgr, &((vio_buf_info_t*)info)->obuf);
			}
		}
		break;
	case HB_VIO_ISP_BUF_INFO:
		if (pipe_handle->isp_entity != NULL) {
			fb_src_mgr = pipe_handle->isp_entity->fb_src_mgr;
			if (fb_src_mgr != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = vio_src_buf_info_get(fb_src_mgr, &((vio_buf_info_t*)info)->ibuf);
			}
			vnode = magic_fd_trans_vnode(pipe_handle->isp_entity->isp_vnode_fd);
			if (vnode != NULL) {
				obuf_mgr = vnode->out_buf_mgr[0];
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				hbn_get_buf_info(obuf_mgr, &((vio_buf_info_t*)info)->obuf);
			}
		}
		break;
	case HB_VIO_CIM_BUF_INFO:
		if (pipe_handle->vin_entity != NULL) {
			fb_src_mgr = pipe_handle->vin_entity->fb_src_mgr;
			if (fb_src_mgr != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = vio_src_buf_info_get(fb_src_mgr, &((vio_buf_info_t*)info)->ibuf);
			}
			vnode = magic_fd_trans_vnode(pipe_handle->vin_entity->vin_vnode_fd);
			if (vnode != NULL) {
				obuf_mgr = vnode->out_buf_mgr[0];
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				hbn_get_buf_info(obuf_mgr, &((vio_buf_info_t*)info)->obuf);
			}
		}
		break;
	case HB_VIO_EMBED_BUF_INFO:
		if (pipe_handle->vin_entity != NULL) {
			fb_src_mgr = pipe_handle->vin_entity->fb_src_mgr;
			if (fb_src_mgr != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = vio_src_buf_info_get(fb_src_mgr, &((vio_buf_info_t*)info)->ibuf);
			}
			vnode = magic_fd_trans_vnode(pipe_handle->vin_entity->vin_vnode_fd);
			if (vnode != NULL) {
				obuf_mgr = vnode->out_buf_mgr[3];
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				hbn_get_buf_info(obuf_mgr, &((vio_buf_info_t*)info)->obuf);
			}
		}
		break;
	case HB_VIO_CIM_ROI_BUF_INFO:
		if (pipe_handle->vin_entity != NULL) {
			fb_src_mgr = pipe_handle->vin_entity->fb_src_mgr;
			if (fb_src_mgr != NULL) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = vio_src_buf_info_get(fb_src_mgr, &((vio_buf_info_t*)info)->ibuf);
			}
			vnode = magic_fd_trans_vnode(pipe_handle->vin_entity->vin_vnode_fd);
			if (vnode != NULL) {
				obuf_mgr = vnode->out_buf_mgr[4];
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				hbn_get_buf_info(obuf_mgr, &((vio_buf_info_t*)info)->obuf);
			}
		}
		break;
#endif
	default:
		/*! <explain> invaild data type*/
		vio_err("pipe:%u  invaild type:%d .not support.\n", pipe_id, (int32_t)type);
		ret = -HB_VIO_INVALID_INFO_TYPE;
		hb_utils_send_sfmu_msg(EventIdVpmPipelineInfoErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		break;
	}
	vio_dbg("pipe:%u  info type:%d , get msg:%u \n", pipe_id, (int32_t)type, pipe_handle->enabled_msg_type);
	(void)pthread_mutex_unlock(&pipe_handle->pipeline_lock);

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release a type of buffer in the specified software data path data
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] VIO_DATA_TYPE_E data_type : Data description is the same as hb_vpm_get_data
 * @param[in] const void *img_info: Pointer to the image information to be released
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t vio_pipeline_data_free(const hb_vio_pipeline_t *pipeline, const VIO_DATA_TYPE_E data_type, const void *img_info)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	const hb_vio_buffer_t *normal_buf;
	pym_entity_t *pym_handle;
	gdc_entity_t *gdc_handle;
	isp_entity_t *isp_handle;
	vin_entity_t *vin_handle;

	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineDataFreeErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	switch (data_type) {
	case HB_VIO_PYM_DATA_V3:
	case HB_VIO_PYM_FEEDBACK_SRC_DATA:
		pym_handle = pipeline->pym_entity;
		if (pym_handle != NULL) {
			ret = pym_entity_put_buf(pym_handle, data_type, img_info);
			if (ret < 0) {
				/*! <explain> pym buf type free failed*/
				vio_err("pipe:%u pym buf type %d free failed.\n", pipe_id, (int32_t)data_type);
				return ret;
			}
		} else {
			/*! <explain> pym entity not init*/
			vio_err("Pipe:%u Pym entity not init.\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdVpmPipelineDataFreeErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipe_id);
			return -HB_VIO_PIPE_ENTITY_NULL_POINTER;
		}
		break;
	case HB_VIO_GDC_DATA:
	case HB_VIO_GDC_FEEDBACK_SRC_DATA:
		gdc_handle = pipeline->gdc_entity;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		normal_buf = (const hb_vio_buffer_t *)img_info;
		if (gdc_handle != NULL) {
			ret = gdc_entity_put_buf(gdc_handle, normal_buf);
			if (ret < 0) {
				/*! <explain> gdc entity buf free failed*/
				vio_err("pipe:%u gdc entity buf free failed.\n", pipe_id);
			}
		} else {
			/*! <explain> gdc entity null*/
			vio_err("pipe:%u gdc entity null\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdVpmPipelineDataFreeErr, __LINE__, SUB_EVENT_NUMBER_3,
					       EVENT_ERROR_LEVEL_1, pipe_id);
			return -HB_VIO_PIPE_ENTITY_NULL_POINTER;
		}
		break;
	case HB_VIO_ISP_YUV_DATA:
	case HB_VIO_ISP_RAW_DATA:
		isp_handle = pipeline->isp_entity;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		normal_buf = (const hb_vio_buffer_t *)img_info;
		if (isp_handle != NULL) {
			ret = isp_entity_put_buf(isp_handle, normal_buf);
			if (ret < 0) {
				/*! <explain> isp buf free failed*/
				vio_err("pipe:%u isp buf free failed.\n", pipe_id);
			}
		} else {
			/*! <explain> isp entity null*/
			vio_err("pipe:%u isp entity null!\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdVpmPipelineDataFreeErr, __LINE__, SUB_EVENT_NUMBER_5,
					       EVENT_ERROR_LEVEL_1, pipe_id);
			return -HB_VIO_PIPE_ENTITY_NULL_POINTER;
		}
		break;

	case HB_VIO_CIM_RAW_DATA:
	case HB_VIO_CIM_YUV_DATA:
	case HB_VIO_CIM_ROI_DATA:
	case HB_VIO_EMBED_DATA:
		vin_handle = pipeline->vin_entity;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		normal_buf = (const hb_vio_buffer_t *)img_info;
		if (vin_handle != NULL) {
			ret = vin_entity_put_buf(vin_handle, data_type, normal_buf);
			if (ret < 0) {
				/*! <explain> vin buf free failed*/
				vio_err("pipe:%u vin buf free failed", pipe_id);
			}
		} else {
			/*! <explain> vin entity null*/
			vio_err("pipe:%u vin entity null", pipe_id);
			hb_utils_send_sfmu_msg(EventIdVpmPipelineDataFreeErr, __LINE__, SUB_EVENT_NUMBER_5,
					       EVENT_ERROR_LEVEL_1, pipe_id);
			return -HB_VIO_PIPE_ENTITY_NULL_POINTER;
		}
		break;
	default:
		/*! <explain> not support data type*/
		vio_err("not support data type:%d.\n", (int32_t)data_type);
		ret = -HB_VIO_INVALID_DATATYPE;
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Check a specified buffer parameter
 *
 * @param[in] const hb_vio_buffer_t *buf: buffer pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t normal_buf_check(const hb_vio_buffer_t *buf)
{
	if (buf == NULL) {
		vio_err("buf is null\n");
		return -1;
	}
	if ((buf->img_info.buf_index < 0) || (buf->img_info.pipeline_id >= HB_VIO_PIPELINE_MAX) ||
	    (buf->img_info.data_type >= HB_VIO_DATA_TYPE_MAX) || (buf->img_addr.paddr[0] == 0u) ||
	    (buf->img_addr.addr[0] == NULL)) {
		/*! <explain> invalid buf info was set*/
		vio_err("invalid buf info was set, pls check.\n");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineBufCheckErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief process pym data
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] const hb_vio_buffer_t * src_img_info: pym source buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_pym_process(const hb_vio_pipeline_t *pipeline, const hb_vio_buffer_t *src_img_info)
{
	int32_t ret;
	uint32_t pipe_id;
	pym_entity_t *pym_handle;
	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelinePymProcessErr, __LINE__, SUB_EVENT_NUMBER_1,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;

	ret = normal_buf_check(src_img_info);
	if (ret < 0) {
		hb_utils_send_sfmu_msg(EventIdVpmPipelinePymProcessErr, __LINE__, SUB_EVENT_NUMBER_2,
				       EVENT_ERROR_LEVEL_1, pipe_id);
		return -HB_VIO_RUN_INVALID_INPUT_BUF;
	}
	pym_handle = pipeline->pym_entity;

	ret = pym_process_wrapper(pym_handle, src_img_info);
	if (ret < 0) {
		/*! <explain> pym process failed*/
		vio_err("Pipe:%d  pym process failed.\n", pipe_id);
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Set the cfg bin of the gdc module to set the gdc configuration parameters
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] const char *cfg_buf: gdc cfg bin buffer
 * @param[in] uint64_t cfg_size: gdc cfg bin size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_set_gdc_cfgbin(const hb_vio_pipeline_t *pipeline, const char *cfg_buf, uint64_t cfg_size)
{
	int32_t ret;
	uint32_t pipe_id;
	gdc_entity_t *gdc_handle;

	if (NULL == pipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineSetGdcErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = pipeline->pipeline_id;
	gdc_handle = pipeline->gdc_entity;
	ret = gdc_update_binary(gdc_handle, cfg_buf, cfg_size);
	vio_dbg("pipe:%d  gdc update binary done!\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief process gdc image data
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] const gdc_config_t *user_gdc_cfg: Pointer to gdc user configuration
 * @param[in] const hb_vio_buffer_t * src_img_info: Pointer to the gdc input buffer image
 * @param[in] hb_vio_buffer_t * dst_img_info: Pointer to gdc output buffer image
 * @param[in] int32_t rotate:Set gdc rotatable angle 0,90,180,270.
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_gdc_process(const hb_vio_pipeline_t *pipeline, const gdc_config_t *user_gdc_cfg,
				 const hb_vio_buffer_t *src_img_info, hb_vio_buffer_t *dst_img_info, int32_t rotate,
				 int32_t adv_user)
{
	int32_t ret;
	uint32_t pipe_id;
	gdc_entity_t *gdc_handle;
	//buf_node_t *dst_buf;
	//hb_vio_buffer_t *vio_buf;
	ret = normal_buf_check(src_img_info);
	if (ret < 0) {
		return -HB_VIO_RUN_INVALID_INPUT_BUF;
	}
	pipe_id = pipeline->pipeline_id;
	gdc_handle = pipeline->gdc_entity;

	vio_dbg("pipe:%u Get gdc process start.\n", pipe_id);
	ret = gdc_process_wrapper(gdc_handle, user_gdc_cfg, src_img_info, dst_img_info, rotate, adv_user);

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Specify the software data path, perform different actual operations through the type, and obtain the data structure corresponding to the type.
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] VIO_DATA_TYPE_E data_type: Indicates the type of information waiting to be obtained
 * @param[out] void *data: Indicates the data to be received. The data structure of specific parameters is distinguished according to the data type
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t vio_pipeline_get_data(const hb_vio_pipeline_t *vioPipeline, VIO_DATA_TYPE_E data_type, void *data)
{
	int32_t ret;
	uint32_t pipe_id;
	pym_entity_t *pym_handle;
	gdc_entity_t *gdc_handle;
	isp_entity_t *isp_handle;
	vin_entity_t *vin_handle;
	hb_vio_buffer_t *hb_vbuf;
	uint32_t frame_count;

	if (NULL == vioPipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineGetDataErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	if (NULL == data) {
		/*! <explain> get data null pointer*/
		vio_err("get data null pointer");
		return -HB_VIO_GET_BUFFER_NULL_POINTER;
	}

	pipe_id = vioPipeline->pipeline_id;
	gdc_handle = vioPipeline->gdc_entity;
	isp_handle = vioPipeline->isp_entity;
	pym_handle = vioPipeline->pym_entity;
	vin_handle = vioPipeline->vin_entity;

	switch (data_type) {
	case HB_VIO_PYM_DATA_V3:
	case HB_VIO_PYM_FEEDBACK_SRC_DATA:

		ret = pym_entity_get_buf(pym_handle, data_type, data);
		if (ret < 0) {
			/*! <explain> pym get buf failed */
			vio_err("Pipe:%u pym get buf failed type:%d \n", pipe_id, (int32_t)data_type);
		}

		break;
	case HB_VIO_GDC_FEEDBACK_SRC_DATA:
	case HB_VIO_GDC_DATA:
		ret = gdc_entity_get_buf(gdc_handle, data_type, data);
		if (ret < 0) {
			/*! <explain> gdc get buf failed*/
			vio_err("Pipe:%u gdc get buf failed type:%d .\n", pipe_id, (int32_t)data_type);
		}
		break;
	case HB_VIO_ISP_YUV_DATA:
	case HB_VIO_ISP_RAW_DATA:
	case HB_VIO_SIF_FEEDBACK_SRC_DATA:
		ret = isp_entity_get_buf(isp_handle, data_type, data);
		if (ret < 0) {
			/*! <explain> isp get buf failed*/
			vio_err("isp get buf failed type:%d \n", (int32_t)data_type);
		}

		break;
	case HB_VIO_CIM_RAW_DATA:
	case HB_VIO_CIM_YUV_DATA:
	case HB_VIO_CIM_ROI_DATA:
	case HB_VIO_EMBED_DATA:
	case HB_VIO_CIM_FEEDBACK_SRC_DATA:
		ret = vin_entity_get_buf(vin_handle, data_type, data);
		if (ret < 0) {
			/*! <explain> vin get buf failed*/
			vio_err("vin get buf failed type:%d \n", (int32_t)data_type);
		} 
		else {
			if (data_type == HB_VIO_EMBED_DATA) {
				hb_vbuf = (hb_vio_buffer_t *) data;
				frame_count = (hb_vbuf->img_addr.addr[0][0x5c] << 24) | (hb_vbuf->img_addr.addr[0][0x5f] << 16)|
							(hb_vbuf->img_addr.addr[0][0x62] << 8) | (hb_vbuf->img_addr.addr[0][0x65]);
				vio_err("emb head data: frameid %d frame count %d\n",  hb_vbuf->img_info.frame_id, frame_count);
			}
			if (data_type == HB_VIO_CIM_ROI_DATA) {
				hb_vbuf = (hb_vio_buffer_t *) data;
				frame_count = (hb_vbuf->img_addr.addr[0][0x327e] << 24) | (hb_vbuf->img_addr.addr[0][0x3281] << 16)|
							(hb_vbuf->img_addr.addr[0][0x3284] << 8) | (hb_vbuf->img_addr.addr[0][0x3287]);
				vio_err("emb footer data: frameid %d frame count %d\n",  hb_vbuf->img_info.frame_id, frame_count);
			}
		}
		break;
	default:
		/*! <explain> invalid data type*/
		vio_err("invalid type:%d  not support.\n", (int32_t)data_type);
		ret = -HB_VIO_INVALID_DATATYPE;
		hb_utils_send_sfmu_msg(EventIdVpmPipelineGetDataErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Specify the software data path, perform different actual operations through the type,
 * and obtain the data structure corresponding to the type and condition time.
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] VIO_DATA_TYPE_E data_type: Indicates the type of information waiting to be obtained
 * @param[in] int32_t cond_time:
 * Indicates that the frame data that meets the time requirement is acquired, and the acquired frame always meets the time requirement_ need >= time_ curr - diff;
 * •=0 Clear the queue immediately and wait for the next frame;
 * •>0 Find the "earliest" frame in the queue whose time is "greater than or equal to" the current time-time requirement;
 * •<0 Clear the queue immediately and wait for the next frame whose time is "greater than or equal to" the current time+| time |;
 * @param[out] void *data: Indicates the data to be received. The data structure of specific parameters is distinguished according to the data type
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_get_data_cond(const hb_vio_pipeline_t *vioPipeline, VIO_DATA_TYPE_E data_type, void *data,
				   int32_t cond_time)
{
	int32_t ret;
	uint32_t pipe_id;
	pym_entity_t *pym_handle;
	isp_entity_t *isp_handle;

	if (NULL == vioPipeline) {
		/*! <explain> pipeline null pointer*/
		vio_err("pipeline null pointer");
		hb_utils_send_sfmu_msg(EventIdVpmPipelineGetDataErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	pipe_id = vioPipeline->pipeline_id;

	switch (data_type) {
	case HB_VIO_PYM_DATA_V3:
		pym_handle = vioPipeline->pym_entity;
		ret = pym_entity_get_buf_cond(pym_handle, data_type, data, cond_time);
		if (ret < 0) {
			/*! <explain> pym get buf failed*/
			vio_err("Pipe:%u pym get buf failed type:%d \n", pipe_id, (int32_t)data_type);
		}

		break;
	case HB_VIO_ISP_YUV_DATA:
	case HB_VIO_ISP_RAW_DATA:
		isp_handle = vioPipeline->isp_entity;
		ret = isp_entity_get_buf_cond(isp_handle, data_type, data, cond_time);
		if (ret < 0) {
			/*! <explain> isp get buf failed*/
			vio_err("isp get buf failed type:%d \n", (int32_t)data_type);
		}
		break;
	default:
		/*! <explain> invalid data type*/
		vio_err("invalid type:%d  not support.\n", (int32_t)data_type);
		ret = -HB_VIO_INVALID_DATATYPE;
		hb_utils_send_sfmu_msg(EventIdVpmPipelineGetDataErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1,
				       pipe_id);
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief After the video system is initialized, obtain the isp raw reinjection address through hb_vpm_get_data and reinjection the external RAW image into the acquired address, enabling isp to process the reinjection data.
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[in] const hb_vio_buffer_t * feedback_src: Pointer to the buffer to be recharged.
 * @param[in] int32_t timeout: When timeout=- 1, it is non-blocking, and can continuously pour multiple frames.
 * When timeout=0, one frame is processed and then poured back to the next frame. When it cannot be poured back,
 * it will wait. When timeout>0, the next frame will be poured back after one frame is processed. 
 * Wait for the timeout time to return. The timeout is the processing time of one frame.
 *
 * @param[out] None
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_run_raw(const hb_vio_pipeline_t *pipeline, const hb_vio_buffer_t *feedback_src, int32_t timeout)
{
	int32_t ret;
	uint32_t pipe_id;
	if ((pipeline == NULL) || (feedback_src == NULL)) {
		/*! <explain> pipeline handle is null or input buffer is null*/
		vio_err("null param set in pipeline_run_raw timeout = %d\n", timeout);
		hb_utils_send_sfmu_msg(EventIdVpmPipelineRunRawErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (pipeline == NULL)
			return -HB_VIO_PIPELINE_NULL_POINTER;
		else
			return -HB_VIO_ISP_BUF_NULL;
	}
	pipe_id = pipeline->pipeline_id;

	ret = normal_buf_check(feedback_src);
	if (ret < 0) {
		return -HB_VIO_RUN_INVALID_INPUT_BUF;
	}

	if (feedback_src->img_info.data_type == HB_VIO_CIM_FEEDBACK_SRC_DATA) {
		ret = vin_process_wrapper(pipeline->vin_entity, feedback_src);
		if (ret < 0) {
			/*! <explain> vin raw buf process failed*/
			vio_err("Pipe:%u vin raw buf %d process failed\n", pipe_id, feedback_src->img_info.buf_index);
			return ret;
		}
	} else {
		ret = isp_process_wrapper(pipeline->isp_entity, feedback_src);
		if (ret < 0) {
			/*! <explain> isp raw buf process failed*/
			vio_err("Pipe:%u isp raw buf %d process failed\n", pipe_id, feedback_src->img_info.buf_index);
			return ret;
		}
	}
	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief pause the CIM data flow of the specified software channel; 暂停指定软件通道的CIM数据流
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_pause(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret;
	if ((pipeline == NULL)) {
		/*! <explain> pipeline handle is null*/
		vio_err("pipeline handle is null");
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	ret = hbn_vflow_pause(pipeline->vflow_fd);
	if (ret < 0) {
		return -HB_VIO_PAUSE_FAIL;
	}
	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief resume the CIM data flow of the specified software channel; 恢复指定软件通道的CIM数据流
 *
 * @param[in] hb_vio_pipeline_t * pipeline: Pointer to software data path
 * @param[out] None
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vio_pipeline_resume(const hb_vio_pipeline_t *pipeline)
{
	int32_t ret;
	if ((pipeline == NULL)) {
		/*! <explain> pipeline handle is null*/
		vio_err("pipeline handle is null");
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	ret = hbn_vflow_resume(pipeline->vflow_fd);
	if (ret < 0) {
		return -HB_VIO_RESUME_FAIL;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get gdc buffer information
 *
 * @param[in] uint32_t pipeline_id: To execute the software data path to obtain data
 * @param[out] vcs_gdc_info_t *gdc_buf_info: Pointer to execute gdc buffer information
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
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
int32_t vio_pipeline_gdc_buf_info_get(uint32_t pipeline_id, vcs_gdc_info_t *gdc_buf_info)
{
	int32_t ret = -1;
	hb_vio_pipeline_t *pipeline;
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Wrong pipe id was set. Pipe:%u  Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX);
		hb_utils_send_sfmu_msg(EventIdVpmPipelineBufInfoGetErr, __LINE__, SUB_EVENT_NUMBER_1,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipeline = g_pipeline[pipeline_id];

	if (pipeline != NULL) {
		if (pipeline->pipe_state == PIPELINE_STATE_INIT) {
			(void)memset((void *)gdc_buf_info, 0, sizeof(vcs_gdc_info_t));
			ret = gdc_buf_info_attach(pipeline->gdc_entity, gdc_buf_info);
		} else {
			/*! <explain> pipe was not init state*/
			vio_err("Pipe:%u pipe was not init state.\n", pipeline_id);
		}
	} else {
		/*! <explain> pipeline hanld is null*/
		vio_err("Pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmPipelineBufInfoGetErr, __LINE__, SUB_EVENT_NUMBER_2,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get pym buffer information
 *
 * @param[in] uint32_t pipeline_id: To execute the software data path to obtain data
 * @param[out] vcs_pym_info_t *pym_info: Pointer to execute pym buffer information
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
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
int32_t vio_pipeline_pym_buf_info_get(uint32_t pipeline_id, vcs_pym_info_t *pym_info)
{
	int32_t ret = -1;
	hb_vio_pipeline_t *pipeline;
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Wrong pipe id was set. Pipe:%u  Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX);
		hb_utils_send_sfmu_msg(EventIdVpmPipelineBufInfoGetErr, __LINE__, SUB_EVENT_NUMBER_3,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipeline = g_pipeline[pipeline_id];

	if (pipeline != NULL) {
		if (pipeline->pipe_state == PIPELINE_STATE_INIT) {
			(void)memset((void *)pym_info, 0, sizeof(vcs_pym_info_t));
			ret = pym_buf_info_attach(pipeline->pym_entity, pym_info);
		} else {
			/*! <explain> pipe was not init state*/
			vio_err("Pipe:%u pipe was not init state.\n", pipeline_id);
		}
	} else {
		/*! <explain> pipeline hanld is null*/
		vio_err("pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmPipelineBufInfoGetErr, __LINE__, SUB_EVENT_NUMBER_4,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t get_ynr_fd_by_pipe(uint32_t pipeline_id, hbn_vnode_handle_t *p_ynr_fd)
{
	int32_t ret = -1;
	hb_vio_pipeline_t *pipeline;
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Wrong pipe id was set. Pipe:%u  Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipeline = g_pipeline[pipeline_id];

	if (pipeline != NULL && pipeline->ynr_entity != NULL) {
		*p_ynr_fd = pipeline->ynr_entity->ynr_vnode_fd;
		ret = 0;
	} else {
		/*! <explain> pipeline hanld is null*/
		vio_err("pipe:%u or ynr entity was NULL \n", pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	vio_log("get_ynr_fd_by_pipe done Pipe:%u,fd=%lld,\n", pipeline_id, *p_ynr_fd);
	return ret;
}
