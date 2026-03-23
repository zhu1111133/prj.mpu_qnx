/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <dlfcn.h>
#include "hb_media_error.h"
#include "media_muxer_task.h"
#include "media_muxer_parameters.h"
#include "ffmpeg_media_muxer/ffmpeg_media_muxer.h"
#include "media_codec/component/media_codec_app.h"

#define FILE_TAG "[MXTASK]"

/* code review E1: No need to return value */
void MXTaskIncRef(MXTaskContext * task)
{
	if (task == NULL) {
		VLOG(ERR, "%s Muxer task is NULL!\n", FILE_TAG);
	} else {
		__sync_fetch_and_add(&task->refCount, 1); /*PRQA S 3200,3335*/
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
MXTaskContext *MXTaskCreate(void)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MXTaskContext *ctx = (MXTaskContext *) osal_malloc((int32_t)sizeof(MXTaskContext));

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for new muxer task.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	(void)osal_memset((void *)ctx, 0x00, sizeof(MXTaskContext));
	ctx->instIdx = -1;
	ctx->taskState = MEDIA_MUXER_STATE_UNINITIALIZED;
	ctx->terminate = FALSE;
	ctx->releasing = FALSE;

	if (ctx->ff_media_handle == NULL) {
		ctx->ff_media_handle = dlopen(LIB_FF_MEDIA_PATH, RTLD_LAZY);
		if (ctx->ff_media_handle == NULL) {
			VLOG(ERR, "%s Fail to dlopen %s error %s!\n", FILE_TAG,
				LIB_FF_MEDIA_PATH, dlerror());
			osal_free((void *)ctx);
			return NULL;
		}
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_initialize = (hb_s32 (*)(struct _ff_media_muxer_ctx *, struct _media_muxer_context *))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_INITIALIZE);
	if (ctx->muxerFunc.ff_media_muxer_initialize == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_INITIALIZE, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_add_stream = (hb_s32 (*)(ff_media_muxer_ctx_t *, const mx_stream_params_t *))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_ADD_STREAM);
	if (ctx->muxerFunc.ff_media_muxer_add_stream == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_ADD_STREAM, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_write_frame = (hb_s32 (*)(ff_media_muxer_ctx_t *, const mx_stream_t *))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_WRITE_FRAME);
	if (ctx->muxerFunc.ff_media_muxer_write_frame == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_WRITE_FRAME, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_start = (hb_s32 (*)(ff_media_muxer_ctx_t *))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_START);
	if (ctx->muxerFunc.ff_media_muxer_start == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_START, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_stop = (hb_s32 (*)(ff_media_muxer_ctx_t *))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_STOP);
	if (ctx->muxerFunc.ff_media_muxer_stop == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_STOP, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_compare_pts = (hb_s32 (*)(ff_media_muxer_ctx_t *, hb_s64, hb_s64, hb_s32))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_COMPARE_PTS);
	if (ctx->muxerFunc.ff_media_muxer_compare_pts == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_COMPARE_PTS, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ctx->muxerFunc.ff_media_muxer_get_file_size = (hb_s64 (*)(ff_media_muxer_ctx_t *))
		MCAPPLoadSymbol(ctx->ff_media_handle, LIB_FF_MEDIA_MUXER_GET_FILE_SIZE);
	if (ctx->muxerFunc.ff_media_muxer_get_file_size == NULL) {
		VLOG(ERR, "%s Fail to dlsym %s error %s!\n", FILE_TAG,
			LIB_FF_MEDIA_MUXER_GET_FILE_SIZE, dlerror());
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		return NULL;
	}

	ctx->mutexLock = osal_mutex_create();
	if (ctx->mutexLock == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for new Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		(void)dlclose(ctx->ff_media_handle);
		osal_free((void *)ctx);
		ctx = NULL;
		return ctx;
	}
	MXTaskIncRef(ctx);

	return ctx;
}

/* code review E1: No need to return value */
inline static void MXTaskDestroy(MXTaskContext * task)
{
	MXTaskContext *ctx = task;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	if (ctx->mutexLock != NULL) {
		osal_mutex_destroy(ctx->mutexLock);
	}
	if (ctx->ff_media_handle != NULL) {
		(void)dlclose(ctx->ff_media_handle);
	}
	(void)osal_memset((void *)ctx, 0x00, sizeof(MXTaskContext));
	osal_free((void *)ctx);

	return;
}

/* code review E1: No need to return value */
void MXTaskDecRef(MXTaskContext * task)
{
	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
	} else {
		int32_t ref_count = (int32_t)__sync_sub_and_fetch(&task->refCount, 1); /*PRQA S 3200,3335*/
		if (ref_count == 0) {
			VLOG(INFO, "%s%02d Muxer task reference count is 0. Releasing task!\n",
				FILE_TAG, task->instIdx);
			if ((task->taskState == MEDIA_MUXER_STATE_INITIALIZED) ||
				(task->taskState == MEDIA_MUXER_STATE_STARTED) ||
				(task->taskState == MEDIA_MUXER_STATE_ERROR)) {
				task->muxerFunc.ff_media_muxer_stop(&task->muxerCtx);
			}
			MXTaskDestroy(task);
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MXTaskInitLocked(MXTaskContext * task, media_muxer_context_t * ctx)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL ctx.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mx_check_muxer_context(ctx);

	if (ret == 0) {
		(void)osal_mutex_lock(task->mutexLock);
		if ((task->releasing == FALSE) &&
			(task->taskState == MEDIA_MUXER_STATE_UNINITIALIZED)) {
			ret = task->muxerFunc.ff_media_muxer_initialize(
				&task->muxerCtx, ctx);
			if (ret == 0) {
				task->key = (void *)ctx;
				task->taskState = MEDIA_MUXER_STATE_INITIALIZED;
				task->output_file_name = ctx->output_file_name;
				task->output_format = ctx->output_format;
			}
		} else {
			VLOG(ERR, "%s%02d Unable to initialize task for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		(void)osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MXTaskAddStreamLocked(MXTaskContext * task,
		const mx_stream_params_t * params,
		const media_muxer_context_t * ctx)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL ctx.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mx_check_stream_params(params);

	if (ret == 0) {
		(void)osal_mutex_lock(task->mutexLock);
		if ((task->releasing == FALSE) &&
			(task->taskState == MEDIA_MUXER_STATE_INITIALIZED)) {
			ret = mx_check_static_muxer_context(ctx, task->output_file_name,
				task->output_format);
			if (ret != 0) {
				VLOG(ERR, "%s%02d <%s:%d> Invalid muxer context.\n",
					FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
			} else if (((MCTaskGetCodecTypeBase(params->codec_id) == MEDIA_CODEC_ID_H264) ||
				(MCTaskGetCodecTypeBase(params->codec_id) == MEDIA_CODEC_ID_H265)) &&
				(task->muxerCtx.haveVideo != FALSE)) {
				VLOG(ERR, "%s%02d Video stream has been added.\n", FILE_TAG, task->instIdx);
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			} else if (((params->codec_id == MEDIA_CODEC_ID_AAC) ||
				(params->codec_id == MEDIA_CODEC_ID_FLAC)) &&
				(task->muxerCtx.haveAudio != FALSE)) {
				VLOG(ERR, "%s%02d Audio stream has been added.\n", FILE_TAG, task->instIdx);
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			} else if ((params->codec_id == MEDIA_CODEC_ID_MOV_TEXT) &&
				(task->muxerCtx.haveSubtitle != FALSE)) {
				VLOG(ERR, "%s%02d Subtitle stream has been added.\n", FILE_TAG, task->instIdx);
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			} else {
				ret = task->muxerFunc.ff_media_muxer_add_stream(
					&task->muxerCtx, params);
			}
		} else {
			VLOG(ERR, "%s%02d Unable to add stream for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		(void)osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MXTaskStartLocked(MXTaskContext * task,
		const media_muxer_context_t * ctx)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL ctx.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_MUXER_STATE_INITIALIZED) &&
		((task->muxerCtx.haveAudio != FALSE) || (task->muxerCtx.haveVideo != FALSE))) {
		ret = mx_check_static_muxer_context(ctx, task->output_file_name,
			task->output_format);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> Invalid muxer context.\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		} else {
			ret = task->muxerFunc.ff_media_muxer_start(
				&task->muxerCtx);
			if (ret == 0) {
				task->taskState = MEDIA_MUXER_STATE_STARTED;
			}
		}
	} else {
		VLOG(ERR, "%s%02d Unable to start task for task state"
			"(Releasing=%d, taskState=%d, audio=%d, video=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState,
			task->muxerCtx.haveAudio,
			task->muxerCtx.haveVideo);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MXTaskStopLocked(MXTaskContext * task,
		const media_muxer_context_t * ctx)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL ctx.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		((task->taskState == MEDIA_MUXER_STATE_INITIALIZED) ||
		(task->taskState == MEDIA_MUXER_STATE_STARTED) ||
		(task->taskState == MEDIA_MUXER_STATE_ERROR))) {
		ret = mx_check_static_muxer_context(ctx, task->output_file_name,
			task->output_format);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> Invalid muxer context.\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		} else {
			ret = task->muxerFunc.ff_media_muxer_stop(&task->muxerCtx);
			if (ret == 0) {
				task->taskState = MEDIA_MUXER_STATE_UNINITIALIZED;
			}
		}
	} else {
		VLOG(ERR, "%s%02d Unable to stop task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MXTaskWriteStreamLocked(MXTaskContext * task, const mx_stream_t * buffer,
			const media_muxer_context_t * ctx)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL ctx.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (buffer == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mx_check_muxer_stream_buffer(buffer);

	if (ret == 0) {
		(void)osal_mutex_lock(task->mutexLock);
		if ((task->releasing == FALSE) &&
			(task->taskState == MEDIA_MUXER_STATE_STARTED)) {
			ret = mx_check_static_muxer_context(ctx,
					task->output_file_name, task->output_format);
			if (ret != 0) {
				VLOG(ERR, "%s%02d <%s:%d> Invalid muxer context.\n",
					FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
			} else {
				ret = task->muxerFunc.ff_media_muxer_write_frame(
					&task->muxerCtx, buffer);
			}
		} else {
			VLOG(ERR, "%s%02d Unable to write stream for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		(void)osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}

hb_s32 MXTaskGetStateLocked(const MXTaskContext * task,
		media_muxer_state_t * state,
		const media_muxer_context_t * ctx)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL ctx.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (state == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL state.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mx_check_static_muxer_context(ctx, task->output_file_name,
			task->output_format);

	if (ret == 0) {
		(void)osal_mutex_lock(task->mutexLock);
		*state = task->taskState;
		(void)osal_mutex_unlock(task->mutexLock);
	} else {
		VLOG(ERR, "%s%02d <%s:%d> Invalid muxer context.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
	}

	return ret;
}

hb_s32 MXTaskCompareTSLocked(MXTaskContext * task,
			hb_s64 ts, hb_s64 ts2, hb_s32 solution)
{
	hb_s32 ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	(void)osal_mutex_lock(task->mutexLock);
	ret = task->muxerFunc.ff_media_muxer_compare_pts(
		&task->muxerCtx, ts, ts2, solution);
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s64 MXTaskGetFileSizeLocked(MXTaskContext * task)
{
	hb_s64 size;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	(void)osal_mutex_lock(task->mutexLock);
	size = task->muxerFunc.ff_media_muxer_get_file_size(
		&task->muxerCtx);
	(void)osal_mutex_unlock(task->mutexLock);

	return size;
}
