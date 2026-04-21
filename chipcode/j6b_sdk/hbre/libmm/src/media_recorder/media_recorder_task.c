/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <dlfcn.h>
#include "hb_media_error.h"
#include "media_recorder_video_encoder.h"
#include "media_recorder_audio_encoder.h"
#include "media_recorder_parameters.h"
#include "media_recorder_muxer.h"

#define FILE_TAG "[MRTASK]"

/* code review E1: No need to return value */
void MRTaskIncRef(MRTaskContext * task)
{
	if (task == NULL) {
		VLOG(ERR, "%s Recorder task is NULL!\n", FILE_TAG);
	} else {
		__sync_fetch_and_add(&task->refCount, 1); /*PRQA S 3200,3335*/
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
MRTaskContext *MRTaskCreate(void)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MRTaskContext *ctx = (MRTaskContext *)osal_malloc((int32_t)sizeof(MRTaskContext));

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for new recorder task.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	(void)osal_memset((void *)ctx, 0x00, (int32_t)sizeof(MRTaskContext));
	ctx->instIdx = -1;
	ctx->taskState = MEDIA_RECORDER_STATE_UNINITIALIZED;
	ctx->terminate = FALSE;
	ctx->releasing = FALSE;
	ctx->mutexLock = osal_mutex_create();
	if (ctx->mutexLock == NULL) {
		VLOG(ERR, "%s %s:%d Fail to allocate memory for new Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_free((void *)ctx);
		ctx = NULL;
		return ctx;
	}
	ctx->cb_mutexLock = osal_mutex_create();
	if (ctx->cb_mutexLock == NULL) {
		VLOG(ERR, "%s %s:%d Fail to allocate memory for new cb Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_mutex_destroy(ctx->mutexLock);
		osal_free((void *)ctx);
		ctx = NULL;
		return ctx;
	}
	(void)pthread_mutex_init(&ctx->cam_buf_lock, NULL); /*PRQA S 2736*/

	mr_get_default_video_source(&ctx->video_params);
	(void)hb_mm_mc_get_default_context(ctx->video_params.codec_id,
		TRUE, &ctx->vcodec_ctx);
	mr_get_default_audio_source(&ctx->audio_params);

	MRTaskIncRef(ctx);

	return ctx;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
inline static void MRTaskDestroy(MRTaskContext * task)
{
	MRTaskContext *ctx = task;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	if (ctx->mutexLock != NULL) {
		osal_mutex_destroy(ctx->mutexLock);
	}
	if (ctx->cb_mutexLock != NULL) {
		osal_mutex_destroy(ctx->cb_mutexLock);
	}

	(void)pthread_mutex_destroy(&ctx->cam_buf_lock);

	if (task->cam_buf != NULL) {
		osal_free((void *)task->cam_buf);
		task->cam_buf = NULL;
	}

	if (task->vio_handle != NULL) {
		(void)dlclose(task->vio_handle);
		task->vio_handle = NULL;
	}

#ifndef TEST_RECORDER_AUDIO
	if (task->alsa_handle != NULL) {
		(void)dlclose(task->alsa_handle);
		task->alsa_handle = NULL;
	}
#endif

	(void)osal_memset((void *)ctx, 0x00, (int32_t)sizeof(MRTaskContext));
	osal_free((void *)ctx);

	return;
}

/* code review E1: No need to return value */
void MRTaskDecRef(MRTaskContext * task)
{
	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t ref_count = __sync_sub_and_fetch(&task->refCount, 1); /*PRQA S 3200,3335*/
		if (ref_count == 0) {
			VLOG(INFO, "%s%02d Recorder task reference count is 0. Releasing task!\n",
				FILE_TAG, task->instIdx);
			task->stopping = TRUE;
			(void)mr_muxer_release(task);
			if (task->video_valid != FALSE) {
				(void)mr_video_encoder_release(task);
			}
			if (task->audio_valid != FALSE) {
				(void)mr_audio_encoder_release(task);
			}
			task->finished = FALSE;
			task->stopping = FALSE;
			MRTaskDestroy(task);
		}
	}
}

hb_s32 MRTaskInitLocked(MRTaskContext * task, media_recorder_context_t *ctx)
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

	ret = mr_check_recorder_context(ctx);

	if (ret == 0) {
		(void)osal_mutex_lock(task->mutexLock);
		if ((task->releasing == FALSE) &&
			(task->taskState == MEDIA_RECORDER_STATE_UNINITIALIZED)) {
			task->mr_ctx = *ctx;
			task->key = (void *)ctx;
			task->taskState = MEDIA_RECORDER_STATE_INITIALIZED;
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

hb_s32 MRTaskSetListenerLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		media_recorder_listener listener, void *userdata)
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
	if ((listener == NULL) || (userdata == NULL)) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid user listener data(listener=%p, userdata=%p).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, listener, userdata);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_context_unchangable_params(task, ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}


	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_RECORDER_STATE_INITIALIZED)) {
		task->userCallback = listener;
		task->userdata = userdata;
	} else {
		VLOG(ERR, "%s%02d Unable to set listener for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MRTaskGetVideoSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		mr_video_encoder_params_t *params)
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
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_context_unchangable_params(task, ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE)
		&& (task->taskState != MEDIA_RECORDER_STATE_UNINITIALIZED)
		&& (task->taskState != MEDIA_RECORDER_STATE_ERROR)) {
		*params = task->video_params;
	} else {
		VLOG(ERR, "%s%02d Unable to get video source for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MRTaskSetVideoSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		const mr_video_encoder_params_t *params)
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
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_video_source(params);
	if (ret == 0) {
		ret = mr_check_recorder_context_unchangable_params(task, ctx);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
			return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	if (ret == 0) {
		osal_mutex_lock(task->mutexLock);
		if ((!task->releasing) &&
			(task->taskState == MEDIA_RECORDER_STATE_INITIALIZED)) {
			ret = mr_setup_video_recorder_context(params, task);
			if (ret == 0) {
				task->video_params = *params;
				task->video_valid = TRUE;
			} else {
				VLOG(ERR, "%s%02d Fail to setup video encoder configuration.\n",
					FILE_TAG, task->instIdx);
				task->video_valid = FALSE;
			}
		} else {
			VLOG(ERR, "%s%02d Unable to set video source for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		(void)osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MRTaskGetVideoSourceExLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		mr_video_encoder_params_ex_t *params)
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
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_context_unchangable_params(task, ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->mutexLock);
	if ((!task->releasing) &&
		(task->taskState != MEDIA_RECORDER_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_RECORDER_STATE_ERROR)) {
		params->mr_video_source = task->video_params.mr_video_source;
		params->codec_id = task->video_params.codec_id;
		params->video_enc_params = task->vcodec_ctx.video_enc_params;
		ret = mr_get_video_info(&params->video_enc_params, task);
	} else {
		VLOG(ERR, "%s%02d Unable to get video ex source for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MRTaskSetVideoSourceExLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		const mr_video_encoder_params_ex_t *params)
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
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_video_source_ex(params);
	if (ret == 0) {
		ret = mr_check_recorder_context_unchangable_params(task, ctx);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
			return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	if (ret == 0) {
		osal_mutex_lock(task->mutexLock);
		if ((!task->releasing) &&
			(task->taskState == MEDIA_RECORDER_STATE_INITIALIZED)) {
			ret = mr_setup_video_recorder_context_ex(params, task);
			if (ret == 0) {
				task->video_valid = TRUE;
			} else {
				VLOG(ERR, "%s%02d Fail to setup video encoder configuration.\n",
					FILE_TAG, task->instIdx);
				task->video_valid = FALSE;
			}
		} else {
			VLOG(ERR, "%s%02d Unable to set video ex source for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		(void)osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MRTaskGetAudioSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		mr_audio_encoder_params_t *params)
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
	if (params == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_context_unchangable_params(task, ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->mutexLock);
	if ((!task->releasing) &&
		(task->taskState != MEDIA_RECORDER_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_RECORDER_STATE_ERROR)) {
		*params = task->audio_params;
	} else {
		VLOG(ERR, "%s%02d Unable to get audio source for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MRTaskSetAudioSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		const mr_audio_encoder_params_t *params)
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
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL params.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mr_check_recorder_audio_source(params);
	if (ret == 0) {
		ret = mr_check_recorder_context_unchangable_params(task, ctx);
		if (ret != 0) {
			VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
				FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
			return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	if (ret == 0) {
		osal_mutex_lock(task->mutexLock);
		if ((!task->releasing) &&
			(task->taskState == MEDIA_RECORDER_STATE_INITIALIZED)) {
			ret = mr_setup_audio_recorder_context(params, task);
			if (ret == 0) {
				task->audio_params = *params;
				task->audio_valid = TRUE;
			} else {
				VLOG(ERR, "%s%02d Fail to setup audio encoder configuration.\n",
					FILE_TAG, task->instIdx);
				task->audio_valid = FALSE;
			}
		} else {
			VLOG(ERR, "%s%02d Unable to set audio source for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		(void)osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}

hb_s32 MRTaskConfigureLocked(MRTaskContext * task, media_recorder_context_t *ctx)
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

	ret = mr_check_recorder_context_unchangable_params(task, ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->mutexLock);
	if ((!task->releasing) &&
		(task->taskState == MEDIA_RECORDER_STATE_INITIALIZED)) {
		ret = mr_check_recorder_config_validity(task);
		if (ret == 0) {
			task->taskState = MEDIA_RECORDER_STATE_CONFIGURED;
		}
	} else {
		VLOG(ERR, "%s%02d Unable to configure task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MRTaskPrepareLocked(MRTaskContext * task)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_RECORDER_STATE_CONFIGURED)) {
		if (task->video_valid != FALSE) {
			ret = mr_video_encoder_init(task);
		}
		if ((ret == 0) && (task->audio_valid == TRUE)) {
			ret = mr_audio_encoder_init(task);
		}
		if (ret == 0) {
			ret = mr_muxer_init(task);
		}
		if (ret == 0) {
			task->taskState = MEDIA_RECORDER_STATE_PREPARED;
		}
	} else {
		VLOG(ERR, "%s%02d Unable to prepare task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MRTaskStartLocked(MRTaskContext * task)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_RECORDER_STATE_PREPARED)) {
		if (task->video_valid == TRUE) {
			ret = mr_video_encoder_start(task);
		}
		if ((ret == 0) && (task->audio_valid == TRUE)) {
			ret = mr_audio_encoder_start(task);
		}
		if (ret == 0) {
			ret = mr_muxer_start(task);
		}
		if (ret == 0) {
			task->taskState = MEDIA_RECORDER_STATE_STARTED;
		}
	} else {
		VLOG(ERR, "%s%02d Unable to start task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MRTaskStopLocked(MRTaskContext * task)
{
	hb_s32 ret = 0, ret2 = 0, ret3 =0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_RECORDER_STATE_STARTED)) {
		task->stopping = TRUE;
		ret = mr_muxer_release(task);
		if (task->video_valid != FALSE) {
			ret2 = mr_video_encoder_release(task);
		}
		if (task->audio_valid != FALSE) {
			ret3 = mr_audio_encoder_release(task);
		}
		if ((ret == 0) && (ret2 == 0) && (ret3 == 0)) {
			task->taskState = MEDIA_RECORDER_STATE_INITIALIZED;
		} else {
			ret = HB_MEDIA_ERR_UNKNOWN;
		}

		if (task->cam_buf != NULL) {
			osal_free((void *)task->cam_buf);
			task->cam_buf = NULL;
		}
		task->finished = FALSE;
		task->stopping = FALSE;
	} else {
		VLOG(ERR, "%s%02d Unable to stop task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MRTaskRelease(MRTaskContext * task)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_RECORDER_STATE_UNINITIALIZED)) {
		task->releasing = TRUE;
		task->taskState = MEDIA_RECORDER_STATE_UNINITIALIZED;
	} else {
		VLOG(ERR, "%s%02d Unable to release task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	return ret;
}

hb_s32 MRTaskGetStateLocked(const MRTaskContext *task, media_recorder_state_t *state)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (state == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL state.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->mutexLock);
	*state = task->taskState;
	(void)osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MRTaskCallUserCBLocked(const MRTaskContext * task,
		hb_s32 event_type, hb_s32 event, hb_s32 message)
{
	hb_s32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	(void)osal_mutex_lock(task->cb_mutexLock);
	if (task->userCallback != NULL) {
		task->userCallback(event_type, event, message, task->userdata);
	}
	(void)osal_mutex_unlock(task->cb_mutexLock);

	return ret;
}

hb_s32 MRTaskSetCameraLocked(MRTaskContext * task, media_recorder_context_t *ctx,
		hb_s32 pipeline, hb_s32 channel_port_id, hb_s32 layer_idx)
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

	ret = mr_check_recorder_context_unchangable_params(task, ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> media_recorder_context_t has been changed.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->cb_mutexLock);
	if ((!task->releasing) &&
		(task->taskState == MEDIA_RECORDER_STATE_INITIALIZED)) {
		task->pipeline = pipeline;
		task->channel_port_id = channel_port_id;
		task->layer_idx = layer_idx;
	} else {
		VLOG(ERR, "%s%02d Unable to set camera for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	(void)osal_mutex_unlock(task->cb_mutexLock);

	return ret;
}
