//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include "vpm_pipeline.h"
#include "hb_vpm_interface.h"
/**
 * @file hb_vpm_interface.c
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9.01
static hbn_vnode_handle_t g_vnode_fd[HB_VIO_PIPELINE_MAX][HB_MODULE_MAX] = { 0 };

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize all pipelines configured in the configuration file according to the incoming configuration file, including isp&pym&gdc, CIM and mipi configurations; 
 *
 * @param[in] const char *cfg_file: The absolute path of the vpm configuration file. The path length should not exceed 256 bytes
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated g_pipeline
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vpm_init(const char *cfg_file)
{
	int32_t ret;
	int32_t pipe_id;

#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (cfg_file == NULL) {
		vio_err("cfg file is null");
		return -HB_VIO_OPEN_CFG_FAIL;
	}

	vflow_pipeline_json_t vflow_pipeline_json = { 0 };
	ret = vflow_pipeline_json_parse(cfg_file, &vflow_pipeline_json);

	if (ret == 0) {
		for (pipe_id = 0; pipe_id < (int32_t)HB_VIO_PIPELINE_MAX; pipe_id++) {
			if (vflow_pipeline_json.pipeline[pipe_id] != NULL) {
				ret = hb_vpm_init_pipeline((uint32_t)pipe_id, cfg_file, &vflow_pipeline_json);
				if (ret < 0) {
					/*! <explain> init failed*/
					vio_err("Pipeline %u init failed.\n", pipe_id);
					break;
				}
			}
		}
		if (ret != 0) {
			pipe_id = (pipe_id - 1);
			for (; pipe_id >= 0; pipe_id--) {
				vio_log("Pipeline %u rollback deinit for init.\n", pipe_id);
				(void)hb_vpm_deinit_pipeline((uint32_t)pipe_id);
			}
		}
	} else {
		/*! <explain> Pipeline parser failed*/
		vio_err("Pipeline parser failed \n");
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_1,
				       EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_PAESER_FAIL;
	}
	cJSON_Delete(vflow_pipeline_json.root);
	vio_log("hb_vio_init out\n");

#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm total init done.Time cost(%ld)ms.\n", hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize pipeline configured in the configuration file according to the incoming configuration file, including isp&pym&gdc, CIM and mipi configurations; 
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] const char *cfg_file: The absolute path of the vpm configuration file. The path length should not exceed 256 bytes
 * @param[in] flow_pipeline_json_t * pflow_pipeline_json: pointer to pipeline json config
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated g_pipeline
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vpm_init_pipeline(uint32_t pipeline_id, const char *cfg_file, vflow_pipeline_json_t *pflow_pipeline_json)
{
	int32_t ret = 0;
	vflow_pipeline_json_t vflow_pipeline_json = { 0 };
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_2,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	if (pflow_pipeline_json == NULL) {
		ret = vflow_pipeline_json_parse(cfg_file, &vflow_pipeline_json);
	} else {
		memcpy(&vflow_pipeline_json, pflow_pipeline_json, sizeof(vflow_pipeline_json_t));
	}

	if (ret < 0) {
		/*! <explain> vio pipeline parse failed*/
		vio_err("Pipe:%u  vio_entity_parser null cfg.\n", pipeline_id);
		g_pipeline[pipeline_id] = NULL;
		return -HB_VIO_PAESER_FAIL;
	}
	if (vflow_pipeline_json.pipeline[pipeline_id] != NULL) {
		if ((g_pipeline[pipeline_id] != NULL) && (g_pipeline[pipeline_id]->pipe_state == PIPELINE_STATE_INIT)) {
			/*! <explain> pipeline already init*/
			vio_err("Pipe:%u  already init.\n", pipeline_id);
			if (pflow_pipeline_json == NULL)
			    cJSON_Delete(vflow_pipeline_json.root);
			return -HB_VIO_PIPE_ALREADY_EXIST;
		}

		if (g_pipeline[pipeline_id] != NULL) {
			/*! <explain> pipeline already init*/
			vio_err("Pipe:%u already exsit,may memory leak in before deinit.\n", pipeline_id);
			if (pflow_pipeline_json == NULL)
				cJSON_Delete(vflow_pipeline_json.root);
			return -HB_VIO_PIPE_ALREADY_EXIST;
		}

		g_pipeline[pipeline_id] = vio_pipeline_create(pipeline_id);
		ret = vio_pipeline_init(g_pipeline[pipeline_id], &vflow_pipeline_json);
		if (ret < 0) {
			/*! <explain> vio_pipeline_init failed*/
			vio_err("Pipe:%u vio_pipeline_init failed.\n", pipeline_id);
			vio_pipeline_destroy(g_pipeline[pipeline_id]);
			g_pipeline[pipeline_id] = NULL;
			if (pflow_pipeline_json == NULL)
				cJSON_Delete(vflow_pipeline_json.root);
			return ret;
		}
		g_pipeline[pipeline_id]->pipe_state = PIPELINE_STATE_INIT;
		vio_log("pipeline:%u  init done !\n", pipeline_id);

	} else {
		/*! <explain> vio_entity_parser failed*/
		vio_err("Pipe:%u  vio_entity_parser failed \n", pipeline_id);
		ret = -HB_VIO_JSON_CFG_PIPELINE_NULL;
	}

	if (pflow_pipeline_json == NULL)
		cJSON_Delete(vflow_pipeline_json.root);

#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_log("vpm pipe %d init done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief De-initialize all initialized pipelines and release the resources of the initialization request
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated g_pipeline
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_deinit(void)
{
	int32_t ret = 0;
	hb_vio_pipeline_t *pipe_handle;

	for (uint32_t pipe_id = 0; pipe_id < HB_VIO_PIPELINE_MAX; pipe_id++) {
		pipe_handle = g_pipeline[pipe_id];
		if (pipe_handle != NULL) {
			ret = hb_vpm_deinit_pipeline(pipe_id);
			vio_log("Pipeline %u deinit done.\n", pipe_id);
		}
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Specify a vpm pipeline resource release
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vpm_deinit_pipeline(uint32_t pipeline_id)
{
	int32_t ret = 0;
	hb_vio_pipeline_t *pipe_handle;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_6,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if (pipe_handle->pipe_state == PIPELINE_STATE_DEINIT) {
			vio_log("pipe:%u  pipline already deinit!\n", pipeline_id);
			return 0;
		}

		if (pipe_handle->pipe_state == PIPELINE_STATE_START ||
		    pipe_handle->pipe_state == PIPELINE_STATE_PAUSE) {
			vio_log("pipe:%u  Try to deinit in start state, stop first !\n", pipeline_id);
			ret = vio_pipeline_stop(pipe_handle);
			if (ret < 0) {
				vio_log("pipe:%u Pipeline_stop in start state failed!"
					"force deinit\n",
					pipeline_id);
			}
		}
		ret = vio_pipeline_deinit(pipe_handle);
		if (ret < 0) {
			/*! <explain> vio pipeline deinit failed*/
			vio_err("pipe:%u  deinit failed\n", pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_7,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
		}
		pipe_handle->pipe_state = PIPELINE_STATE_DEINIT;
		vio_pipeline_destroy(g_pipeline[pipeline_id]);
		g_pipeline[pipeline_id] = NULL;
		vio_log("pipe:%u  clean done.\n", pipeline_id);
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Enable corresponding pipeline
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_vpm_start_pipeline(uint32_t pipeline_id)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];
	if (pipe_handle != NULL) {
		if ((pipe_handle->pipe_state == PIPELINE_STATE_INIT) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			vio_log("vio pipeline:%u  try to start.\n", pipeline_id);
		} else if (pipe_handle->pipe_state == PIPELINE_STATE_START ||
			   pipe_handle->pipe_state == PIPELINE_STATE_PAUSE) {
			vio_log("vio pipeline:%u  already start. skip.\n", pipeline_id);
			return 0;
		} else {
			/*! <explain> vio_pipeline_start in wrong pipe state*/
			vio_err("vio_pipeline_start:%u  in wrong pipe state:%d \n", pipeline_id,
				(int32_t)pipe_handle->pipe_state);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}

		ret = vio_pipeline_start(pipe_handle);
		if (ret < 0) {
			/*! <explain> vio_pipeline_start failed*/
			vio_err("pipe:%u vio_pipeline_start failed \n", pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_3,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return ret;
		}
		pipe_handle->pipe_state = PIPELINE_STATE_START;
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipeline:%d  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_log("vpm pipe %d start done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief disable corresponding pipeline
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_stop_pipeline(uint32_t pipeline_id)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (g_pipeline[pipeline_id] == NULL) {
		/*! <explain> pipeline was null*/
		vio_err("pipeline:%d  was null !\n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	pipe_handle = g_pipeline[pipeline_id];
	if (pipe_handle->pipe_state == PIPELINE_STATE_STOP) {
		vio_log("hb_vpm_stop_pipeline:%u  was called alread!\n", pipe_handle->pipeline_id);
		return 0;
	}
	if (pipe_handle->pipe_state != PIPELINE_STATE_START && pipe_handle->pipe_state != PIPELINE_STATE_PAUSE) {
		/*! <explain> was called without pipe start*/
		vio_err("hb_vio_stop_pipeline:%u "
			"was called without pipe start\n",
			pipe_handle->pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_INVALID_OPERATION;
	}
	ret = vio_pipeline_stop(pipe_handle);
	pipe_handle->pipe_state = PIPELINE_STATE_STOP;
	if (ret < 0) {
		/*! <explain> hb_vio_stop failed*/
		vio_err("pipeline:%d hb_vio_stop failed \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceStartStopErr, __LINE__, SUB_EVENT_NUMBER_8, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get the parameters of the corresponding pipeline through info_type
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] VIO_INFO_TYPE_E info_type:Parameter type to obtain, type description: HB_VIO_ISP_IMG_INFO, ISP memory information; HB_VIO_PYM_V3_IMG_INFO, PYM memory information
 * 
 * @param[out] void *info:Indicates the data to be received, and the data structure of specific parameters. According to info_ Type differentiation
 * 
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_get_param(uint32_t pipeline_id, VIO_INFO_TYPE_E info_type, void *info)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetSetParaErr, __LINE__, SUB_EVENT_NUMBER_3,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	if (g_pipeline[pipeline_id] != NULL) {
		pipe_handle = g_pipeline[pipeline_id];
		ret = vio_pipeline_get_info(info_type, pipe_handle, info);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipeline:%d  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetSetParaErr, __LINE__, SUB_EVENT_NUMBER_4,
				       EVENT_ERROR_LEVEL_1, pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Obtain the data of the corresponding pipeline through the corresponding datatype;
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 *
 * @param[in] VIO_DATA_TYPE_E data_type:The type of data to be obtained; data_ Type description:
 * HB_VIO_PYM_DATA_V3
 * Get pym processing results. J6 is the most commonly used type:
 * HB_VIO_ISP_YUV_DATA
 * To obtain the yuv data output by the isp, you need to cooperate with isp_dma_output_format parameter settings in the configuration file:
 * HB_VIO_ISP_RAW_DATA
 * To obtain the raw data output by the isp, you need to cooperate with isp_dma_output_format parameter settings in the configuration file:
 * @param[out] void *data:The data to be obtained, and the data type corresponds to the datatype; 
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_get_data(uint32_t pipeline_id, VIO_DATA_TYPE_E data_type, void *data)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data invaild no pipe start or in STOP*/
			vio_err("pipe:%u get_data invaild no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_get_data(pipe_handle, data_type, data);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_log("vpm pipe %d get data done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get the data of the corresponding pipelineid conditionally through the corresponding datatype and the set times parameter
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default0
 * @param[in] VIO_DATA_TYPE_E data_type:The type of data to be obtained; data_type description: HB_VIO_PYM_DATA_V3,Get pym processing results. J6 is the most commonly used type
 * @param[in] int32_t times:Set the relative time to acquire frames.
 * Time parameter description:
 * times = 0:Clear the current cache frame and wait for the next frame,
 * times > 0:Find the earliest frame in the cache that meets the current time-time requirement,
 * times < 0:Clear the current cache frame and wait for the frame after the current time.
 * range:[-1056, 1056],default:0
 * @param[out] void *data:The data to be obtained, and the data type corresponds to the datatype
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_get_data_conditional(uint32_t pipeline_id, VIO_DATA_TYPE_E data_type, void *data, int32_t cond_time)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild after pipe init or STOP*/
			vio_err("pipe:%u get_data vaild after pipe init or STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_5,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_get_data_cond(pipe_handle, data_type, data, cond_time);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release the cim data corresponding to pipelineid, and hb_vio_get_data is used to obtain the isp data;
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] hb_vio_buffer_t * dst_img_info:cim memory to be freed
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_free_cimbuf(uint32_t pipeline_id, VIO_DATA_TYPE_E data_type, const hb_vio_buffer_t *dst_img_info)
{
	int32_t ret;
	hb_vio_pipeline_t *pipeline;
	const hb_vio_buffer_t *buf;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (dst_img_info == NULL) {
		/*! <explain> free null buffer*/
		vio_err("pipe:%u  free null buffer \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_VIN_BUF_NULL;
	}

	pipeline = g_pipeline[pipeline_id];
	buf = dst_img_info;
	if (pipeline != NULL) {
		if ((pipeline->pipe_state <= PIPELINE_STATE_INIT) || (pipeline->pipe_state == PIPELINE_STATE_DEINIT)) {
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_data_free(pipeline, data_type, (const void *)buf);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	if (ret < 0) {
		vio_log("pipe:%u  cim data_free (type%d) index:%d  failed!\n", pipeline_id,
			(int32_t)buf->img_info.data_type, buf->img_info.buf_index);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release the isp data corresponding to pipelineid, and hb_vio_get_data is used to obtain the isp data;
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] hb_vio_buffer_t * dst_img_info:isp memory to be freed
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_free_ispbuf(uint32_t pipeline_id, const hb_vio_buffer_t *dst_img_info)
{
	int32_t ret;
	hb_vio_pipeline_t *pipeline;
	const hb_vio_buffer_t *buf;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (dst_img_info == NULL) {
		/*! <explain> free null buffer*/
		vio_err("pipe:%u  free null buffer \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_ISP_BUF_NULL;
	}

	pipeline = g_pipeline[pipeline_id];
	buf = dst_img_info;
	if (pipeline != NULL) {
		if ((pipeline->pipe_state <= PIPELINE_STATE_INIT) || (pipeline->pipe_state == PIPELINE_STATE_DEINIT)) {
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_data_free(pipeline, buf->img_info.data_type, (const void *)buf);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	if (ret < 0) {
		vio_log("pipe:%u  isp data_free (type%d) index:%d  failed!\n", pipeline_id,
			(int32_t)buf->img_info.data_type, buf->img_info.buf_index);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release the pym data corresponding to pipelineid, and hb_vio_get_data is used to obtain the pym data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] VIO_DATA_TYPE_E data_type:Released data type, parameter description,HB_VIO_PYM_DATA_V3,J6 most commonly used type
 * @param[in] void * dst_img_info:pym memory to be freed
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_free_pymbuf(uint32_t pipeline_id, VIO_DATA_TYPE_E data_type, const void *img_info)
{
	int32_t ret;
	hb_vio_pipeline_t *pipeline;
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (img_info == NULL) {
		/*! <explain> free null buffer*/
		vio_err("pipe:%u  free null buffer \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PYM_BUF_NULL;
	}

	pipeline = g_pipeline[pipeline_id];

	if (pipeline != NULL) {
		if ((pipeline->pipe_state <= PIPELINE_STATE_INIT) || (pipeline->pipe_state == PIPELINE_STATE_DEINIT)) {
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_data_free(pipeline, data_type, img_info);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("Pipe:%u  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	if (ret < 0) {
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_8, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release the gdc data corresponding to pipelineid, and hb_vio_get_data is used to obtain the gdc data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] hb_vio_buffer_t * dst_img_info:gdc memory to be freed
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_free_gdcbuf(uint32_t pipeline_id, const hb_vio_buffer_t *dst_img_info)
{
	int32_t ret;
	hb_vio_pipeline_t *pipeline;
	const hb_vio_buffer_t *buf;
	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_9, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (dst_img_info == NULL) {
		/*! <explain> free null buffer*/
		vio_err("pipe:%u  free null buffer \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_10, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_GDC_BUF_NULL;
	}

	pipeline = g_pipeline[pipeline_id];
	buf = dst_img_info;
	if (pipeline != NULL) {
		if ((pipeline->pipe_state <= PIPELINE_STATE_INIT) || (pipeline->pipe_state == PIPELINE_STATE_DEINIT)) {
			vio_err("pipe:%u invalid operation \n", pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_data_free(pipeline, buf->img_info.data_type, (const void *)buf);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_11, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
	if (ret < 0) {
		vio_log("pipe:%u  gdc data_free (type%d) index:%d  failed!\n", pipeline_id,
			(int32_t)buf->img_info.data_type, buf->img_info.buf_index);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceFreeBufErr, __LINE__, SUB_EVENT_NUMBER_12, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Enable pym to process the reinjection data of the corresponding pipeline
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range [0, 23],default:0
 * @param[in] hb_vio_buffer_t * src_img_info:Pym memory to be processed
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_run_pym(uint32_t pipeline_id, const hb_vio_buffer_t *src_img_info)
{
	int32_t ret;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunPymErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	if (src_img_info == NULL) {
		/*! <explain> pym input image is NULL*/
		vio_err("pym input image is NULL\n");
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunPymErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PYM_BUF_NULL;
	}

	hb_vio_pipeline_t *pipeline = g_pipeline[pipeline_id];
	if (pipeline != NULL) {
		if ((pipeline->pipe_state >= PIPELINE_STATE_DEINIT) || (pipeline->pipe_state < PIPELINE_STATE_START) ||
		    (pipeline->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipeline->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_pym_process(pipeline, src_img_info);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunPymErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d run done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Set cfg bin of gdc module
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] cfg_buf:config buffer of gdc cfg bin
 * @param[in] cfg_size:size of gdc cfg bin
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_set_gdc_cfg(uint32_t pipeline_id, const uint32_t *cfg_buf, uint64_t cfg_size)
{
	hb_vio_pipeline_t *pipe_handle;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceSetGdcErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (g_pipeline[pipeline_id] == NULL) {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  unexist\n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceSetGdcErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	pipe_handle = g_pipeline[pipeline_id];
	if ((pipe_handle->pipe_state < PIPELINE_STATE_INIT) || (pipe_handle->pipe_state > PIPELINE_STATE_STOP)) {
		/*! <explain> gdc cfg bin update in invaild state*/
		vio_err("pipe:%u  gdc cfg bin update in invaild state:%d .\n", pipeline_id,
			(int32_t)pipe_handle->pipe_state);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceSetGdcErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_INVALID_OPERATION;
	}
	return vio_pipeline_set_gdc_cfgbin(pipe_handle, (const char *)cfg_buf, cfg_size);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Set cfg bin of gdc module
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] uint32_t gdc_id:gdc hardware id;range:[0, 1],default:0
 * @param[in] cfg_buf:config buffer of gdc cfg bin
 * @param[in] cfg_size:size of gdc cfg bin 
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_set_gdc_cfg_opt(uint32_t pipeline_id, uint32_t gdc_id, const uint32_t *cfg_buf, uint64_t cfg_size)
{
	hb_vio_pipeline_t *pipe_handle;
	uint32_t hw_id;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (g_pipeline[pipeline_id] == NULL) {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  unexist\n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceSetGdcErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	pipe_handle = g_pipeline[pipeline_id];
	if ((pipe_handle->pipe_state < PIPELINE_STATE_INIT) || (pipe_handle->pipe_state > PIPELINE_STATE_STOP)) {
		/*! <explain> gdc cfg bin update in invaild state*/
		vio_err("pipe:%u  gdc cfg bin update in invaild state:%d .\n", pipeline_id,
			(int32_t)pipe_handle->pipe_state);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceSetGdcErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_INVALID_OPERATION;
	}

	if (pipe_handle->gdc_entity == NULL) {
		vio_err("gdc handle was invaild\n");
		return -HB_VIO_GDC_NULL_POINTER;
	}
	hw_id = pipe_handle->gdc_entity->cfg.hw_id;
	if (gdc_id != hw_id || gdc_id > GDC_MAX_HW_ID) {
		vio_err("Pipe:%u invalid gdc id %d was set.cfg %d, Max allow %d", pipeline_id, gdc_id, hw_id, GDC_MAX_HW_ID);
		return -HB_VIO_GDC_INVALID_HW_ID;
	}

	return vio_pipeline_set_gdc_cfgbin(pipe_handle, (const char *)cfg_buf, cfg_size);
}


/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Enable gdc corresponding to pipelineid to correct the process distortion of src data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] hb_vio_buffer_t * src_img_info:Input image memory needed to process gdc
 * @param[in] int32_t rotate:Indicates the rotation angle to be processed, and supports an angle of 0,90,180,270
 * @param[out]  hb_vio_buffer_t * dst_img_info:Out image memory of gdc after process
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_vpm_run_gdc(uint32_t pipeline_id, const hb_vio_buffer_t *src_img_info, hb_vio_buffer_t *dst_img_info,
		       int32_t rotate)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	if ((src_img_info == NULL) || (dst_img_info == NULL)) {
		/*! <explain> src or dst buf set was null */
		vio_err("src or dst buf set was null   pipe:%u \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		if (src_img_info == NULL) {
			return -HB_VIO_GDC_RUN_SRC_BUF_NULL;
		}
		return -HB_VIO_GDC_RUN_DST_BUF_NULL;
	}
	if ((rotate == (int32_t)ROTATION_0) || (rotate == (int32_t)ROTATION_90) || (rotate == (int32_t)ROTATION_180) || (rotate == (int32_t)ROTATION_270)) {
		vio_dbg("Gdc process rotate : %d\n", rotate);
	} else {
		/*! <explain> gdc invalid rotate was set */
		vio_err("gdc invalid rotate was set \n");
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_GDC_RUN_INVALID_DEGREE;
	}

	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}

		ret = vio_pipeline_gdc_process(pipe_handle, NULL, src_img_info, dst_img_info, rotate, 0);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was NULL !\n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d run gdc done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif
	if (ret < 0) {
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Enable gdc corresponding to pipelineid to correct the process distortion of src data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] uint32_t gdc_id:gdc hardware id;range:[0, 1],default:0
 * @param[in] hb_vio_buffer_t * src_img_info:Input image memory needed to process gdc
 * @param[in] int32_t rotate:Indicates the rotation angle to be processed, and supports an angle of 0,90,180,270
 * @param[out]  hb_vio_buffer_t * dst_img_info:Out image memory of gdc after process
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_vpm_run_gdc_opt(uint32_t pipeline_id, uint32_t gdc_id, const hb_vio_buffer_t *src_img_info,
			   hb_vio_buffer_t *dst_img_info, int32_t rotate)
{
	int32_t ret;
	uint32_t hw_id;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if ((src_img_info == NULL) || (dst_img_info == NULL)) {
		/*! <explain> src or dst buf set was null*/
		vio_err("src or dst buf set was null pipe:%u \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		if (src_img_info == NULL) {
			return -HB_VIO_GDC_RUN_SRC_BUF_NULL;
		}
		return -HB_VIO_GDC_RUN_DST_BUF_NULL;
	}
	if ((rotate == (int32_t)ROTATION_0) || (rotate == (int32_t)ROTATION_90) || (rotate == (int32_t)ROTATION_180) || (rotate == (int32_t)ROTATION_270)) {
		vio_dbg("Gdc process rotate : %d\n", rotate);
	} else {
		/*! <explain> gdc invalid rotate was set*/
		vio_err("gdc invalid rotate was set \n");
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_8, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_GDC_RUN_INVALID_DEGREE;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if (pipe_handle->gdc_entity == NULL) {
			vio_err("gdc handle was invaild\n");
			return -HB_VIO_GDC_NULL_POINTER;
		}
		hw_id = pipe_handle->gdc_entity->cfg.hw_id;
		if (gdc_id != hw_id || gdc_id > GDC_MAX_HW_ID) {
			vio_err("Pipe:%u invalid gdc id %d was set.cfg %d, Max allow %d", pipeline_id, gdc_id, hw_id, GDC_MAX_HW_ID);
			return -HB_VIO_GDC_INVALID_HW_ID;
		}
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_gdc_process(pipe_handle, NULL, src_img_info, dst_img_info, rotate, 0);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_9, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d run gdc done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif
	if (ret < 0) {
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_10, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Enable gdc corresponding to pipelineid to correct the process distortion of src data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] uint32_t gdc_id:gdc hardware id;range:[0, 1],default:0
 * @param[in] const gdc_config_t *gdc_cfg:User's gdc configuration
 * @param[in] hb_vio_buffer_t * src_img_info:Input image memory needed to process gdc
 * @param[in] int32_t rotate:Indicates the rotation angle to be processed, and supports an angle of 0,90,180,270
 * @param[out]  hb_vio_buffer_t * dst_img_info:Out image memory of gdc after process
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_vpm_run_gdc_adv(uint32_t pipeline_id, uint32_t gdc_id, const gdc_config_t *gdc_cfg,
			   const hb_vio_buffer_t *src_img_info, hb_vio_buffer_t *dst_img_info, int32_t rotate)
{
	int32_t ret;
	uint32_t hw_id;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if ((src_img_info == NULL) || (dst_img_info == NULL) || (gdc_cfg == NULL)) {
		/*! <explain> cfg or buf set null*/
		vio_err("Pipe:%u  cfg or buf set null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_12, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		if (gdc_cfg == NULL) {
			return -HB_VIO_GDC_RUN_ADV_CFG_NULL;
		}
		if (src_img_info == NULL) {
			return -HB_VIO_GDC_RUN_SRC_BUF_NULL;
		}
		return -HB_VIO_GDC_RUN_DST_BUF_NULL;
	}
	if ((rotate == (int32_t)ROTATION_0) || (rotate == (int32_t)ROTATION_90) || (rotate == (int32_t)ROTATION_180) || (rotate == (int32_t)ROTATION_270)) {
		vio_dbg("Gdc process rotate : %d\n", rotate);
	} else {
		/*! <explain> gdc invalid rotate was set*/
		vio_err("gdc invalid rotate was set \n");
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_13, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_GDC_RUN_INVALID_DEGREE;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if (pipe_handle->gdc_entity == NULL) {
			vio_err("gdc handle was invaild\n");
			return -HB_VIO_GDC_NULL_POINTER;
		}
		hw_id = pipe_handle->gdc_entity->cfg.hw_id;
		if (gdc_id != hw_id || gdc_id > GDC_MAX_HW_ID) {
			vio_err("Pipe:%u invalid gdc id %d was set.cfg %d, Max allow %d", pipeline_id, gdc_id, hw_id, GDC_MAX_HW_ID);
			return -HB_VIO_GDC_INVALID_HW_ID;
		}
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_gdc_process(pipe_handle, gdc_cfg, src_img_info, dst_img_info, rotate, 0);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_14, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d run gdc done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif
	if (ret < 0) {
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_15, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Enable gdc corresponding to pipelineid to correct the process distortion of src data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] uint32_t gdc_id]:gdc hardware id;range:[0, 1],defaul:0
 * @param[in] const gdc_config_t *gdc_cfg:User's gdc configuration;
 * @param[in] hb_vio_buffer_t * src_img_info:Input image memory needed to process gdc
 * @param[in] int32_t rotate:Indicates the rotation angle to be processed, and supports an angle of 0,90,180,270
 * @param[out]  hb_vio_buffer_t * dst_img_info:Out image memory of gdc after process allocated by user
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_vpm_run_gdc_adv_user(uint32_t pipeline_id, uint32_t gdc_id, const gdc_config_t *gdc_cfg,
				const hb_vio_buffer_t *src_img_info, hb_vio_buffer_t *dst_img_info, int32_t rotate)
{
	int32_t ret;
	uint32_t hw_id;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Wrong pipe id was set*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if ((src_img_info == NULL) || (dst_img_info == NULL) || (gdc_cfg == NULL)) {
		/*! <explain> cfg or buf set null*/
		vio_err("Pipe:%u  cfg or buf set null \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_10, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		if (gdc_cfg == NULL) {
			return -HB_VIO_GDC_RUN_ADV_CFG_NULL;
		}
		if (src_img_info == NULL) {
			return -HB_VIO_GDC_RUN_SRC_BUF_NULL;
		}
		return -HB_VIO_GDC_RUN_DST_BUF_NULL;
	}
	if ((rotate == (int32_t)ROTATION_0) || (rotate == (int32_t)ROTATION_90) || (rotate == (int32_t)ROTATION_180) || (rotate == (int32_t)ROTATION_270)) {
		vio_dbg("Gdc process rotate : %d\n", rotate);
	} else {
		/*! <explain> dc invalid rotate was set */
		vio_err("gdc invalid rotate was set \n");
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_11, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_GDC_RUN_INVALID_DEGREE;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if (pipe_handle->gdc_entity == NULL) {
			vio_err("gdc handle was invaild\n");
			return -HB_VIO_GDC_NULL_POINTER;
		}
		hw_id = pipe_handle->gdc_entity->cfg.hw_id;
		if (gdc_id != hw_id || gdc_id > GDC_MAX_HW_ID) {
			vio_err("Pipe:%u invalid gdc id %d was set.cfg %d, Max allow %d", pipeline_id, gdc_id, hw_id, GDC_MAX_HW_ID);
			return -HB_VIO_GDC_INVALID_HW_ID;
		}
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_gdc_process(pipe_handle, gdc_cfg, src_img_info, dst_img_info, rotate, 1);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunGdcErr, __LINE__, SUB_EVENT_NUMBER_12, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d run gdc done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief After the video system is initialized, hb_vio_get_datag obtain the isp raw reinjection address and reinjection the external RAW image into the acquired address,
 * enabling isp to process the reinjection data
 *
 * @param[in] uint32_t pipeline_id:pipeline id;range:[0, 23],default:0
 * @param[in] hb_vio_buffer_t * feedback_src:Input image memory needed to process isp
 * @param[in] int32_t timeout: timeout of process;range:[0, 2147483647],default:0
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail;return error code
 *
 * @data_read g_pipeline
 * @data_updated g_VpmInitStatus
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_run_raw(uint32_t pipeline_id, const hb_vio_buffer_t *feedback_src, int32_t timeout)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunRawErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			hb_utils_send_sfmu_msg(EventIdVpmIntFaceGetDataErr, __LINE__, SUB_EVENT_NUMBER_2,
					       EVENT_ERROR_LEVEL_1, pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_run_raw(pipe_handle, feedback_src, timeout);
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u  was NULL \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdVpmIntFaceRunRawErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d run isp raw done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief pause the CIM data flow of the specified software channel; 暂停指定软件通道的CIM数据流
 *
 * @param[in] uint32_t pipeline_id:pipeline id;软件通道id;range:[0, 23],default:0
 * @param[out] None
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vpm_pause_pipeline(uint32_t pipeline_id)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif
	vio_log("pipe:%u pause in \n", pipeline_id);

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if (pipe_handle->pipe_state == PIPELINE_STATE_PAUSE) {
			vio_log("pipe:%u already pause \n", pipeline_id);
			return 0;
		}
		if ((pipe_handle->pipe_state >= PIPELINE_STATE_DEINIT) ||
		    (pipe_handle->pipe_state < PIPELINE_STATE_START) ||
		    (pipe_handle->pipe_state == PIPELINE_STATE_STOP)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u no pipe start or in STOP.\n", pipe_handle->pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_pause(pipe_handle);
		if (ret == 0) {
			pipe_handle->pipe_state = PIPELINE_STATE_PAUSE;
		}
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u was NULL \n", pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d pause done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief resume the CIM data flow of the specified software channel; 恢复指定软件通道的CIM数据流
 *
 * @param[in] uint32_t pipeline_id:pipeline id;软件通道id;range:[0, 23],default:0
 * @param[out] None
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vpm_resume_pipeline(uint32_t pipeline_id)
{
	int32_t ret;
	hb_vio_pipeline_t *pipe_handle;
#ifdef HB_VPM_MEASURE_TIME
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);
#endif

	vio_log("pipe:%u resume in \n", pipeline_id);

	if (pipeline_id >= HB_VIO_PIPELINE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d\n", pipeline_id, HB_VIO_PIPELINE_MAX_ID);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}
	pipe_handle = g_pipeline[pipeline_id];

	if (pipe_handle != NULL) {
		if ((pipe_handle->pipe_state != PIPELINE_STATE_PAUSE)) {
			/*! <explain> get_data vaild no pipe start or in STOP*/
			vio_err("pipe:%u not in pause state\n", pipe_handle->pipeline_id);
			return -HB_VIO_INVALID_OPERATION;
		}
		ret = vio_pipeline_resume(pipe_handle);
		if (ret == 0) {
			pipe_handle->pipe_state = PIPELINE_STATE_START;
		}
	} else {
		/*! <explain> pipeline was null*/
		vio_err("pipe:%u was NULL \n", pipeline_id);
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}
#ifdef HB_VPM_MEASURE_TIME
	(void)gettimeofday(&time_end, NULL);
	vio_dbg("vpm pipe %d resume done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
#endif

	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Convert module type to vnode type; 把模块类型转成vnode类型
 *
 * @param[in] VIO_MODULE_TYPE_E module_type;模块类型
 * @param[out] None
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static hb_vnode_type module_type_cov_vnode_type(VIO_MODULE_TYPE_E module_type)
{
	hb_vnode_type vnode_type;

	switch (module_type) {
		case HB_VIN_MODULE:
			vnode_type = HB_VIN;
			break;
		default:
			vnode_type = HB_VNODE_TYPE_MAX;
			vio_err("wrong module_type %d\n", module_type);
			break;
	}

	return vnode_type;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Get vnode handle; 获取vnode句柄
 *
 * @param[in] uint32_t pipeline_id:pipeline id;软件通道id;range:[0, 23],default:0
 * @param[in] VIO_MODULE_TYPE_E module_type: 模块类型
 * @param[out] hbn_vnode_handle_t *vnode_fd: vnode handle
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read g_pipeline
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vpm_get_vnode_handle(uint32_t pipeline_id, VIO_MODULE_TYPE_E module_type, hbn_vnode_handle_t *vnode_fd)
{
	int32_t ret = 0;
	hb_vnode_type vnode_type;
	hbn_vnode_handle_t tmp_fd;
	hbn_vflow_handle_t vflow_fd[HB_VIO_PIPELINE_MAX];

	ret = hbn_vflow_get_fd(vflow_fd);
	if (ret < 0) {
		vio_err("hbn_vflow_get_fd fail ret %d\n", ret);
		return ret;
	}

	vnode_type = module_type_cov_vnode_type(module_type);
	if (vflow_fd[pipeline_id] != 0) {
		tmp_fd = hbn_vflow_get_vnode_handle(vflow_fd[pipeline_id], vnode_type, 0);
		if (tmp_fd > 0) {
			*vnode_fd = tmp_fd;
			return 0;
		}
	}

	if (g_vnode_fd[pipeline_id][module_type] != 0) {
		*vnode_fd = g_vnode_fd[pipeline_id][module_type];
		return 0;
	}

	ret = hbn_vnode_open(vnode_type, 0, AUTO_ALLOC_ID, &tmp_fd);
	if (ret < 0) {
		vio_err("hbn_vnode_open fail ret %d\n", ret);
		return ret;
	}
	*vnode_fd = tmp_fd;
	g_vnode_fd[pipeline_id][module_type] = tmp_fd;

	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief set event callback function;设置事件回调函数
 *
 * @param[in] uint32_t pipeline_id:pipeline id ; 软件通道id;range:[0, 23],default:0
 * @param[in] VIO_MODULE_TYPE_E module_type: 模块类型编号
 * @param[in] VIO_EVENT_TYPE_E event_type：事件类型
 * @param[in] void (*event_callback)(void* fault_info): callback function handler;回调函数指针
 * @param[out] None
 *
 * @retval zero: Success;成功
 * @retval less than zero: Fail, return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/X5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vpm_set_event_callback(uint32_t pipeline_id, VIO_MODULE_TYPE_E module_type,
	VIO_EVENT_TYPE_E event_type, void (*event_callback)(void *event_info))
{
	int32_t ret = 0;
	hbn_vnode_handle_t vnode_fd;
	vnode_event_fliter_t evt_filter;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX || module_type >= HB_MODULE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d or wrong module type %d\n",
				pipeline_id, HB_VIO_PIPELINE_MAX_ID, module_type);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	ret = vpm_get_vnode_handle(pipeline_id, module_type, &vnode_fd);
	if (ret < 0) {
		vio_err("vpm_get_vnode_handle fail ret %d\n", ret);
		return ret;
	}

	evt_filter.flow_id = pipeline_id;
	evt_filter.event_fliter = (uint32_t) event_type;
	ret = hbn_vnode_set_event_filter(vnode_fd, &evt_filter);
	if (ret < 0) {
		vio_err("hbn_vnode_set_event_filter fail ret %d\n", ret);
		return ret;
	}
	ret = hbn_vnode_set_event_callback(vnode_fd, event_callback);
	if (ret < 0) {
		vio_err("hbn_vnode_set_event_callback failed ret %d\n", ret);
		return ret;
	}

	return ret;
}

/**
 * @NO{S09E06C01I}
 * @ASIL{B}
 * @brief Get the parameters of the corresponding pipeline through info_type; 通过info_type获取对应pipeline的参数。
 *
 * @param[in] uint32_t pipeline_id:pipeline id ; 软件通道id;range:[0, 23],default:0
 * @param[in] VIO_MODULE_TYPE_E module_type：模块类型编号
 * @param[in] VIO_INFO_E info_type 信息类型
 *
 * @param[out] void *info:Parameters to be obtained; 需要获取的参数。
 *
 * @retval E_OK: Success;成功
 * @retval E_NOT_OK: Fail,return error code;失败,返回错误码;range:[-10000,-1]
 *
 * @data_read g_multi_flag:multi process flag;多进程共享处理标志
 * @data_updated None
 * @compatibility HW: X3/J3/J5/X5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vpm_get_info(uint32_t pipeline_id, VIO_MODULE_TYPE_E module_type, VIO_INFO_E info_type, void *info)
{
	int32_t ret = 0;
	uint32_t param = 0;
	hbn_vnode_handle_t vnode_fd;
	vpf_ext_ctrl_t ext_ctrl;

	if (pipeline_id >= HB_VIO_PIPELINE_MAX || module_type >= HB_MODULE_MAX) {
		/*! <explain> Pipe id more than HB_VIO_PIPELINE_MAX*/
		vio_err("Pipe:%u Wrong pipe id was set. Max allow %d or wrong module type %d\n",
				pipeline_id, HB_VIO_PIPELINE_MAX_ID, module_type);
		return -HB_VIO_PIPELINE_ID_INVALID;
	}

	if (info == NULL){
		vio_err("info = NULL\n");
		return -HB_VIO_PIPELINE_NULL_POINTER;
	}

	ret = vpm_get_vnode_handle(pipeline_id, module_type, &vnode_fd);
	if (ret < 0) {
		vio_err("vpm_get_vnode_handle fail ret %d\n", ret);
		return ret;
	}

	switch (info_type) {
		case FPS_INFO:
		case WORK_STATUS:
			param = pipeline_id;
			ext_ctrl.id = (uint32_t)info_type;
			ext_ctrl.arg = &param;
			ret = hbn_vnode_get_ctrl(vnode_fd, &ext_ctrl);
			if (ret < 0) {
				vio_err("hbn_vnode_get_ctrl fail ret %d\n", ret);
				return ret;
			}
			break;
		default:
			ret = -HB_VIO_INVALID_DATATYPE;
			vio_err("wrong info type %d\n", info_type);
			break;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	*(uint32_t *)info = param;

	return ret;
}