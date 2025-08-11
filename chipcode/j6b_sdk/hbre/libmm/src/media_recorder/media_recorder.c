/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "hb_media_recorder.h"
#include "hb_media_error.h"

#include "media_recorder_app.h"
#include "media_recorder_parameters.h"
#include "media_recorder_task.h"

#define FILE_TAG "[MEDIARECORDER]"

//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline hb_s32 get_err_of_query_result(MRTaskQueryError queryErr)
{
	hb_s32 ret = 0;

	if (queryErr == MR_TASK_INVALID_PARAMS) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	} else if (queryErr == MR_TASK_NOT_EXIST) {
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	} else if (queryErr == MR_TASK_WRONG_INST_IDX) {
		ret = HB_MEDIA_ERR_INVALID_INSTANCE;
	} else if (queryErr == MR_TASK_EXIST) {
		ret = 0;
	} else {
		VLOG(ERR, "%s Fail to get recorder task.(%s)\n",
			FILE_TAG, hb_mm_err2str(ret)); /* PRQA S 3469 */
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_get_default_context(media_recorder_context_t *context)
{
	hb_s32 ret = 0;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	context->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	context->max_file_duration = 0;
	context->max_file_size = 0;
	context->instance_index = -1;

	return ret;
}

//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 hb_mm_mr_initialize(media_recorder_context_t *context)
{
	hb_s32 ret = 0;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	// initialize the media recorder app environment
	ret = MRAppInitLocked();

	if (ret == 0) {
		// try to get the corresponding MRTaskContext
		MRTaskContext *task = NULL;
		MRTaskQueryError queryErr = MRAPPGetTaskLocked(context, &task);
		if (queryErr == MR_TASK_NOT_EXIST) {
			// create new task and add it to app
			task = MRTaskCreate();
			if (task != NULL) {
				ret = MRTaskInitLocked(task, context);
				if (ret == 0) {
					ret = MRAppAddTaskLocked(task);
					if (ret == 0) {
						VLOG(INFO, "%s Success to initialize the media recorder(task=%p, instance id=%d).\n",
							FILE_TAG, task, task->instIdx);
						context->instance_index = task->instIdx;
					} else {
						VLOG(ERR, "%s Fail to add recorder task.(%s)\n",
							FILE_TAG, hb_mm_err2str(ret)); /* PRQA S 3469 */
					}
				} else {
					VLOG(ERR, "%s Fail to initialize media recorder.(%s)\n",
						FILE_TAG, hb_mm_err2str(ret)); /* PRQA S 3469 */
				}
			} else {
				VLOG(ERR, "%s Fail to allocate recorder task.(%s)\n", FILE_TAG,
					hb_mm_err2str(ret)); /* PRQA S 3469 */
				ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
			}
		} else if (queryErr == MR_TASK_INVALID_PARAMS) {
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			VLOG(ERR, "%s <%s:%d> Fail to get recorder task.(%s)\n",
				FILE_TAG, __FUNCTION__, __LINE__, hb_mm_err2str(ret)); /* PRQA S 3469 */
		} else if (queryErr == MR_TASK_WRONG_INST_IDX) {
			ret = HB_MEDIA_ERR_INVALID_INSTANCE;
			VLOG(ERR, "%s <%s:%d> Fail to get recorder task.(%s)\n",
				FILE_TAG, __FUNCTION__, __LINE__, hb_mm_err2str(ret)); /* PRQA S 3469 */
		} else if (queryErr == MR_TASK_EXIST) {
			ret = MRTaskInitLocked(task, context);
		} else {
			VLOG(ERR, "%s Fail to get recorder task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
			ret = HB_MEDIA_ERR_UNKNOWN;
		}

		if (task != NULL) {
			MRTaskDecRef(task);
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_set_listener(media_recorder_context_t
		*context, media_recorder_listener listener, void *userdata)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((listener == NULL) || (userdata == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid user listener data(listener=%p, userdata=%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, listener, userdata);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	// try to get the corresponding MRTaskContext
	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskSetListenerLocked(task, context, listener, userdata);
		if (ret == 0) {
			VLOG(INFO, "%s Success to set recorder listener.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to set recorder listener.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_get_mr_video_source(media_recorder_context_t
		*context, mr_video_encoder_params_t *params)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	// try to get the corresponding MRTaskContext
	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskGetVideoSourceLocked(task, context, params);
		if (ret == 0) {
			VLOG(INFO, "%s Success to get video source.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to get video source.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret));
		}
	} else if (queryErr == MR_TASK_NOT_EXIST) {
		mr_get_default_video_source(params);
		ret = 0;
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_set_mr_video_source(media_recorder_context_t
		*context, const mr_video_encoder_params_t *params)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	// try to get the corresponding MRTaskContext
	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskSetVideoSourceLocked(task, context, params);
		if (ret == 0) {
			VLOG(INFO, "%s Success to set video source.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to set video source.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_get_mr_video_source_ex(media_recorder_context_t
		*context, mr_video_encoder_params_ex_t *params)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	// try to get the corresponding MRTaskContext
	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskGetVideoSourceExLocked(task, context, params);
		if (ret == 0) {
			VLOG(INFO, "%s Success to get ex video source.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to get ex video source.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret));
		}
	} else if (queryErr == MR_TASK_NOT_EXIST) {
		ret = mr_get_default_video_source_ex(params);
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_set_mr_video_source_ex(media_recorder_context_t
		*context, const mr_video_encoder_params_ex_t *params)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskSetVideoSourceExLocked(task, context, params);
		if (ret == 0) {
			VLOG(INFO, "%s Success to set ex video source.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to set ex video source.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_get_mr_audio_source(media_recorder_context_t
		*context, mr_audio_encoder_params_t *params)
{
#ifdef __QNX__
	VLOG(ERR, "%s <%s:%d> Not support alsa in QNX.\n", FILE_TAG, __FUNCTION__, __LINE__);
	return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
#else
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;
	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	
	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskGetAudioSourceLocked(task, context, params);
		if (ret == 0) {
			VLOG(INFO, "%s Success to get audio source.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to get audio source.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret));
		}
	} else if (queryErr == MR_TASK_NOT_EXIST) {
		mr_get_default_audio_source(params);
		ret = 0;
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}
	return ret;
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_set_mr_audio_source(media_recorder_context_t
		*context, const mr_audio_encoder_params_t *params)
{
#ifdef __QNX__
	VLOG(ERR, "%s <%s:%d> Not support alsa in QNX.\n", FILE_TAG, __FUNCTION__, __LINE__);
	return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
#else
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;
	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskSetAudioSourceLocked(task, context, params);
		if (ret == 0) {
			VLOG(INFO, "%s Success to set audio source.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to set audio source.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}
	return ret;
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_set_camera(media_recorder_context_t *context,
		hb_s32 pipeline, hb_s32 channel_port_id)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
#if defined(J5) || defined(J6)
		// Using the pym idx 0
		ret = MRTaskSetCameraLocked(task, context, pipeline, channel_port_id, 0);
#else
		ret = MRTaskSetCameraLocked(task, context, pipeline, channel_port_id, -1);
#endif
		if (ret == 0) {
			VLOG(INFO, "%s Success to set camera information.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to set camera information.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_set_camera_pym(media_recorder_context_t *context,
			hb_s32 pipeline, hb_s32 channel_port_id, hb_s32 layer_idx)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskSetCameraLocked(task, context, pipeline, channel_port_id,
				layer_idx);
		if (ret == 0) {
			VLOG(INFO, "%s Success to set camera pym information.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to set camera pym information.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_configure(media_recorder_context_t *context)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	
	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskConfigureLocked(task, context);
		if (ret == 0) {
			VLOG(INFO, "%s Success to configure recorder task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to configure recorder task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_prepare(media_recorder_context_t *context)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskPrepareLocked(task);
		if (ret == 0) {
			VLOG(INFO, "%s Success to prepare recorder task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to prepare recorder task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_stop(media_recorder_context_t *context)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskStopLocked(task);
		if (ret == 0) {
			VLOG(INFO, "%s Success to stop recorder task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to stop recorder task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_start(media_recorder_context_t *context)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskStartLocked(task);
		if (ret == 0) {
			VLOG(INFO, "%s Success to start recorder task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to start recorder task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_release(media_recorder_context_t *context)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskRelease(task);
		if (ret == 0) {
			ret = MRAppDeleteTaskLocked(task);
			if (ret == 0) {
				VLOG(INFO, "%s Success to delete recorder task.\n", FILE_TAG);
			} else {
				VLOG(ERR, "%s Fail to delete recorder task.(%s)\n",
					FILE_TAG, hb_mm_err2str(ret)); /* PRQA S 3469 */
			}
		} else {
			VLOG(ERR, "%s Fail to release recorder task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /* PRQA S 3469 */
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mr_get_state(media_recorder_context_t *context,
		media_recorder_state_t *state)
{
	hb_s32 ret = 0;
	MRTaskContext *task = NULL;
	MRTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (state == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL state.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MRAPPGetTaskLocked(context, &task);
	if (queryErr == MR_TASK_EXIST) {
		ret = MRTaskGetStateLocked(task, state);
		if (ret == 0) {
			VLOG(INFO, "%s Success to get recorder state.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to get recorder state.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret));
		}
	} else if (queryErr == MR_TASK_NOT_EXIST) {
		*state = MEDIA_RECORDER_STATE_UNINITIALIZED;
		ret = 0;
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MRTaskDecRef(task);
	}

	return ret;
}
