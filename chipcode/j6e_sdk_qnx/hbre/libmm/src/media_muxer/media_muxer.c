/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <dlfcn.h>
#include "hb_media_muxer.h"
#include "hb_media_error.h"

#include "media_muxer_app.h"
#include "media_muxer_task.h"
#include "media_muxer_internal.h"
#include "media_codec/component/media_codec_app.h"

#define FILE_TAG "[MEDIAMUXER]"

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline hb_s32 get_err_of_query_result(MXTaskQueryError queryErr)
{
	hb_s32 ret = 0;

	if (queryErr == MX_TASK_INVALID_PARAMS) {
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	} else if (queryErr == MX_TASK_NOT_EXIST) {
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	} else if (queryErr == MX_TASK_WRONG_INST_IDX) {
		ret = HB_MEDIA_ERR_INVALID_INSTANCE;
	} else if (queryErr == MX_TASK_EXIST) {
		ret = 0;
	} else {
		VLOG(ERR, "%s Fail to get muxer task.(%s)\n",
			FILE_TAG, hb_mm_err2str(ret)); /* PRQA S 3469 */
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

hb_s32 hb_mm_mx_get_default_context(media_muxer_context_t * context)
{
	hb_s32 ret = 0;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	context->instance_index = -1;
	context->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 hb_mm_mx_initialize(media_muxer_context_t * context)
{
	hb_s32 ret = 0;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	// initialize the media muxer app environment
	ret = MXAppInitLocked();

	if (ret == 0) {
		// try to get the corresponding MXTaskContext
		MXTaskContext *task = NULL;
		MXTaskQueryError queryErr = MXAPPGetTaskLocked(context, &task);
		if (queryErr == MX_TASK_NOT_EXIST) {
			// create new task and add it to app
			task = MXTaskCreate();
			if (task != NULL) {
				ret = MXTaskInitLocked(task, context);
				if (ret == 0) {
					ret = MXAppAddTaskLocked(task);
					if (ret == 0) {
						VLOG(INFO, "%s Success to initialize the media muxer(task=%p, instance id=%d).\n",
							FILE_TAG, task, task->instIdx);
						context->instance_index = task->instIdx;
					} else {
						VLOG(ERR, "%s Fail to add muxer task.(%s)\n",
							FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
					}
				} else {
					VLOG(ERR, "%s Fail to initialize media muxer.(%s)\n",
						FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
				}
			} else {
				VLOG(ERR, "%s Fail to allocate muxer task.(%s)\n",
					FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
				ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
			}
		} else if (queryErr == MX_TASK_INVALID_PARAMS) {
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			VLOG(ERR, "%s <%s:%d> Fail to get muxer task.(%s)\n",
				FILE_TAG, __FUNCTION__, __LINE__, hb_mm_err2str(ret)); /* PRQA S 3469 */
		} else if (queryErr == MX_TASK_WRONG_INST_IDX) {
			ret = HB_MEDIA_ERR_INVALID_INSTANCE;
			VLOG(ERR, "%s <%s:%d> Fail to get muxer task.(%s)\n",
				FILE_TAG, __FUNCTION__, __LINE__, hb_mm_err2str(ret)); /* PRQA S 3469 */
		} else if (queryErr == MX_TASK_EXIST) {
			ret = MXTaskInitLocked(task, context);
		} else {
			VLOG(ERR, "%s Fail to get muxer task.(%s)\n", FILE_TAG,
				hb_mm_err2str(ret)); /*PRQA S 3469*/
			ret = HB_MEDIA_ERR_UNKNOWN;
		}

		if (task != NULL) {
			MXTaskDecRef(task);
		}
	}

	return ret;
}

hb_s32 hb_mm_mx_add_stream(media_muxer_context_t * context,
			const mx_stream_params_t * params)
{
	hb_s32 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL params.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	// try to get the corresponding MXTaskContext
	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskAddStreamLocked(task, params, context);
		if (ret == 0) {
			VLOG(INFO, "%s Success to add muxer stream(codec id = %d).\n",
				FILE_TAG, params->codec_id);
		} else {
			VLOG(ERR, "%s Fail to add muxer stream(codec id = %d).(%s)\n",
				FILE_TAG, params->codec_id, hb_mm_err2str(ret)); /*PRQA S 3469*/
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

hb_s32 hb_mm_mx_start(media_muxer_context_t * context)
{
	hb_s32 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskStartLocked(task, context);
		if (ret == 0) {
			VLOG(INFO, "%s Success to start muxer task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to start muxer task.(%s)\n",
				FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

hb_s32 hb_mm_mx_stop(media_muxer_context_t * context)
{
	hb_s32 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskStopLocked(task, context);
		if (ret == 0) {
			VLOG(INFO, "%s Success to stop muxer task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to stop muxer task.(%s)\n",
				FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
		}
		ret = MXAppDeleteTaskLocked(task);
		if (ret == 0) {
			VLOG(INFO, "%s Success to delete muxer task.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to delete muxer task.(%s)\n",
				FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

hb_s32 hb_mm_mx_write_stream(media_muxer_context_t * context,
		const mx_stream_t * buffer)
{
	hb_s32 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (buffer == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL buffer.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskWriteStreamLocked(task, buffer, context);
		if (ret != 0) {
			VLOG(ERR, "%s Fail to write muxer stream.(%s)\n",
				FILE_TAG, hb_mm_err2str(ret)); /*PRQA S 3469*/
		}
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mx_get_state(media_muxer_context_t * context,
			media_muxer_state_t * state)
{
	hb_s32 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (state == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL buffer.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskGetStateLocked(task, state, context);
		if (ret == 0) {
			VLOG(INFO, "%s Success to get muxer state.\n", FILE_TAG);
		} else {
			VLOG(ERR, "%s Fail to get muxer state.(%s)\n",
				FILE_TAG, hb_mm_err2str(ret));
		}
	} else if (queryErr != MX_TASK_INVALID_PARAMS && queryErr != MX_TASK_WRONG_INST_IDX) {
		*state = MEDIA_MUXER_STATE_UNINITIALIZED;
		ret = 0;
	} else {
		ret = get_err_of_query_result(queryErr);
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

hb_s32 hb_mm_mx_compare_ts(media_muxer_context_t * context,
			hb_s64 ts, hb_s64 ts2, hb_s32 solution)
{
	hb_s32 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	// try to get the corresponding MXTaskContext
	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskCompareTSLocked(task, ts, ts2, solution);
	} else {
		ret = 0;
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

hb_s64 hb_mm_mx_get_file_size(media_muxer_context_t * context)
{
	hb_s64 ret = 0;
	MXTaskContext *task = NULL;
	MXTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	// try to get the corresponding MXTaskContext
	queryErr = MXAPPGetTaskLocked(context, &task);
	if (queryErr == MX_TASK_EXIST) {
		ret = MXTaskGetFileSizeLocked(task);
	} else {
		ret = 0;
	}

	if (task != NULL) {
		MXTaskDecRef(task);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mx_probe_stream(hb_string input_file_name)
{
	hb_s32 ret = 0;
	void *ff_media_handle;
	ff_media_muxer_func_t muxerFunc = {NULL, };
	ff_media_muxer_repair_ctx_t repCtx;

	if (input_file_name == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL input_file_name.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_memset((void *)&repCtx, 0x00, (int32_t)sizeof(repCtx));
	ff_media_handle = dlopen(LIB_FF_MEDIA_PATH, RTLD_LAZY);
	if (ff_media_handle == NULL) {
		VLOG(ERR, "%s Fail to dlopen %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_PATH, dlerror());
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	muxerFunc.ff_media_muxer_probe_stream =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(ff_media_handle, LIB_FF_MEDIA_MUXER_PROBE_STREAM);
	if (muxerFunc.ff_media_muxer_probe_stream == NULL) {
		(void)dlclose(ff_media_handle);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	muxerFunc.ff_media_muxer_close_stream =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(ff_media_handle, LIB_FF_MEDIA_MUXER_CLOSE_STREAM);
	if (muxerFunc.ff_media_muxer_close_stream == NULL) {
		(void)dlclose(ff_media_handle);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	repCtx.inputFileName = input_file_name;
	ret = muxerFunc.ff_media_muxer_probe_stream(&repCtx);
	muxerFunc.ff_media_muxer_close_stream(&repCtx);
	(void)dlclose(ff_media_handle);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 hb_mm_mx_repair_stream(hb_string input_file_name,
		hb_string output_file_name)
{
	hb_s32 ret = 0;
	void *ff_media_handle;
	ff_media_muxer_func_t muxerFunc = {NULL, };
	ff_media_muxer_repair_ctx_t repCtx;

	if (input_file_name == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL input_file_name.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (output_file_name == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL output_file_name.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_memset((void *)&repCtx, 0x00, sizeof(repCtx));
	ff_media_handle = dlopen(LIB_FF_MEDIA_PATH, RTLD_LAZY);
	if (ff_media_handle == NULL) {
		VLOG(ERR, "%s Fail to dlopen %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_PATH, dlerror());
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	muxerFunc.ff_media_muxer_repair_stream =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(ff_media_handle, LIB_FF_MEDIA_MUXER_REPAIR_STREAM);
	if (muxerFunc.ff_media_muxer_repair_stream == NULL) {
		(void)dlclose(ff_media_handle);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	repCtx.inputFileName = input_file_name;
	repCtx.outputFileName = output_file_name;
	ret = muxerFunc.ff_media_muxer_repair_stream(&repCtx);
	(void)dlclose(ff_media_handle);

	return ret;
}
