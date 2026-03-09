/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <sys/time.h>
#include "hb_media_error.h"
#include "media_codec_task.h"
#include "media_codec_component_list.h"
#include "media_codec/component/media_codec_video.h"

#define FILE_TAG "[TASK]"

MCAppType MCTaskGetAppType(media_codec_id_t codec_id)
{
	MCAppType type = MC_APP_NONE;

	switch (codec_id) {
	case MEDIA_CODEC_ID_H264:
	case MEDIA_CODEC_ID_H265:
		type = MC_APP_VIDEO;
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H265_HW1:
		type = MC_APP_VIDEO_HW1;
		break;
	case MEDIA_CODEC_ID_H264_HW2:
	case MEDIA_CODEC_ID_H265_HW2:
		type = MC_APP_VIDEO_HW2;
		break;
#endif
	case MEDIA_CODEC_ID_MJPEG:
	case MEDIA_CODEC_ID_JPEG:
		type = MC_APP_JPEG;
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_MJPEG_HW1:
	case MEDIA_CODEC_ID_JPEG_HW1:
		type = MC_APP_JPEG_HW1;
		break;
	case MEDIA_CODEC_ID_MJPEG_HW2:
	case MEDIA_CODEC_ID_JPEG_HW2:
		type = MC_APP_JPEG_HW2;
		break;
#endif
	case MEDIA_CODEC_ID_AAC:
	case MEDIA_CODEC_ID_FLAC:
	case MEDIA_CODEC_ID_PCM_MULAW:
	case MEDIA_CODEC_ID_PCM_ALAW:
	case MEDIA_CODEC_ID_ADPCM_G726:
	case MEDIA_CODEC_ID_ADPCM:
	case MEDIA_CODEC_ID_MP3:
	case MEDIA_CODEC_ID_MP2:
	case MEDIA_CODEC_ID_TAK:
	case MEDIA_CODEC_ID_AC3:
	case MEDIA_CODEC_ID_WMA:
	case MEDIA_CODEC_ID_AMR:
	case MEDIA_CODEC_ID_APE:
	case MEDIA_CODEC_ID_G729:
	case MEDIA_CODEC_ID_G723:
	case MEDIA_CODEC_ID_G722:
	case MEDIA_CODEC_ID_IAC:
	case MEDIA_CODEC_ID_RALF:
	case MEDIA_CODEC_ID_QDMC:
	case MEDIA_CODEC_ID_DTS:
	case MEDIA_CODEC_ID_GSM:
	case MEDIA_CODEC_ID_TTA:
	case MEDIA_CODEC_ID_QCELP:
	case MEDIA_CODEC_ID_MLP:
	case MEDIA_CODEC_ID_ATRAC1:
	case MEDIA_CODEC_ID_IMC:
	case MEDIA_CODEC_ID_EAC:
	case MEDIA_CODEC_ID_MP1:
	case MEDIA_CODEC_ID_SIPR:
	case MEDIA_CODEC_ID_OPUS:
	case MEDIA_CODEC_ID_CELT:
		type = MC_APP_AUDIO;
		break;
	default:
		type = MC_APP_NONE;
		break;
	}

	return type;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
MCAppType MCTaskGetAppTypeBase(media_codec_id_t codec_id)
{
	MCAppType type;
	type = MCTaskGetAppType(codec_id);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((type == MC_APP_VIDEO_HW1) || (type == MC_APP_VIDEO_HW2)) {
		type = MC_APP_VIDEO;
	} else if ((type == MC_APP_JPEG_HW1) || (type == MC_APP_JPEG_HW2)) {
		type = MC_APP_JPEG;
	}
	return type;
}

media_codec_id_t MCTaskGetCodecTypeBase(media_codec_id_t codec_id)
{
	media_codec_id_t ret = codec_id;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (mc_video_get_h26x_base_type(codec_id) == MEDIA_CODEC_ID_H264) {
		ret = MEDIA_CODEC_ID_H264;
	} else if (mc_video_get_h26x_base_type(codec_id) == MEDIA_CODEC_ID_H265) {
		ret = MEDIA_CODEC_ID_H265;
	} else if (mc_video_get_jpeg_base_type(codec_id) == MEDIA_CODEC_ID_MJPEG) {
		ret = MEDIA_CODEC_ID_MJPEG;
	} else if (mc_video_get_jpeg_base_type(codec_id) == MEDIA_CODEC_ID_JPEG) {
		ret = MEDIA_CODEC_ID_JPEG;
	}
	return ret;
}

int32_t MCTaskGetCoreIdxFromCodecId(media_codec_id_t codec_id)
{
	int32_t coreIdx = DEFAULT_CORE_IDX;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((codec_id == MEDIA_CODEC_ID_H264_HW1) ||
		(codec_id == MEDIA_CODEC_ID_H265_HW1) ||
		(codec_id == MEDIA_CODEC_ID_MJPEG_HW1) ||
		(codec_id == MEDIA_CODEC_ID_JPEG_HW1)) {
		coreIdx = 1;
	} else if ((codec_id == MEDIA_CODEC_ID_H264_HW2) ||
		(codec_id == MEDIA_CODEC_ID_H265_HW2) ||
		(codec_id == MEDIA_CODEC_ID_MJPEG_HW2) ||
		(codec_id == MEDIA_CODEC_ID_JPEG_HW2)) {
		coreIdx = 2;
	}
	return coreIdx;
}
#endif

static Int32 init_task_internal(MCTaskContext * task, int32_t *id)
{
	RetCode ret = RETCODE_SUCCESS;
	JpgRet jpgRet = JPG_RET_SUCCESS;

	if ((task == NULL) || (id == NULL)) {
		VLOG(ERR, "%s Invalid task %p or id %p.\n", FILE_TAG, task, id);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	*id = -1;
	switch (task->type) {
	case MC_APP_VIDEO:
		ret = VPU_AllocateInstId((uint32_t)task->coreIdx, id);
		break;
	case MC_APP_JPEG:
		jpgRet = JPU_AllocateInstId((uint32_t)task->coreIdx, id);
		break;
	case MC_APP_AUDIO:
		// here just set the id to 0, codec app will alocate the id again.
		*id = 0;
		break;
	default:
		ret = RETCODE_INVALID_PARAM;
		break;
	}

	if (ret != RETCODE_SUCCESS || jpgRet != JPG_RET_SUCCESS) {
		VLOG(ERR, "%s Fail allocate instance id.\n", FILE_TAG);
		return HB_MEDIA_ERR_NO_FREE_INSTANCE;
	}

	return 0;
}

static Int32 deinit_task_internal(MCTaskContext * task, int32_t id)
{
	RetCode ret = RETCODE_SUCCESS;
	JpgRet jpgRet = JPG_RET_SUCCESS;

	if (task == NULL) {
		VLOG(ERR, "%s Invalid task %p.\n", FILE_TAG, task);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	switch (task->type) {
	case MC_APP_VIDEO:
		ret = VPU_FreeInstId((uint32_t)task->coreIdx, id);
		break;
	case MC_APP_JPEG:
		jpgRet = JPU_FreeInstId((uint32_t)task->coreIdx, id);
		break;
	case MC_APP_AUDIO:
		ret = RETCODE_SUCCESS;
		break;
	default:
		ret = RETCODE_INVALID_PARAM;
		break;
	}

	if (ret != RETCODE_SUCCESS || jpgRet != JPG_RET_SUCCESS) {
		VLOG(ERR, "%s Fail to release instance id(%d).\n", FILE_TAG, id);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return 0;
}

static Int32 stop_task_component(MCTaskContext * task)
{
	Int32 ret = 0;
	uint32_t i;
	ComponentImpl *com;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	VLOG(INFO, "%s[core%02d]%02d Stop task components.\n", FILE_TAG, task->coreIdx, task->instIdx);

	for (i = 0; i < task->numComponents; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		com = (ComponentImpl *) task->componentList[i];
		if (com != NULL) {
			ComponentStop(com);
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static Int32 wait_task_component_quit(MCTaskContext * task)
{
	Int32 ret = 0;
	Uint32 i;
	ComponentImpl *com;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	VLOG(INFO, "%s[core%02d]%02d Wait task components quitting.\n", FILE_TAG, task->coreIdx, task->instIdx);

	for (i = 0; i < task->numComponents; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		com = (ComponentImpl *) task->componentList[i];
		if ((com != NULL) && (com->thread != NULL)) {
			while (ComponentWait(com) != 0) {
				VLOG(INFO, "%s[core%02d]%02d Waiting for component(%s)stopping.\n",
					FILE_TAG, task->coreIdx, task->instIdx, com->name);
				ComponentStop(com);	// stop again
			};
		}
	}

	// release order: encoder/decoder --> others.
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	void *QuitComList[MAX_COMPONENTS_IN_TASK] = {NULL};
	for (i = 0; i < task->numComponents; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		com = (ComponentImpl *)task->componentList[i];
		if (com == NULL)
			continue;
		if (com->type == CNM_COMPONENT_TYPE_FILTER) {
			QuitComList[i] = QuitComList[0];
			QuitComList[0] = com;	// swap filter to first.
		} else {
			QuitComList[i] = com;
		}
	}
	for (i = 0; i < task->numComponents; i++) {
		ComponentRelease(QuitComList[i]);
		ComponentDestroy(QuitComList[i], NULL);
		VLOG(INFO, "%s[core%02d]%02d Destroy task component(component number = %d).\n",
			FILE_TAG, task->coreIdx, task->instIdx, i);
	}
	for (i = 0; i < task->numComponents; i++) {
		task->componentList[i] = NULL;
	}
	VLOG(INFO, "%s[core%02d]%02d Quit task components(total component count = %d).\n",
		FILE_TAG, task->coreIdx, task->instIdx, task->numComponents);
	task->numComponents = 0;

	return ret;
}

/* code review E1: No need to return value */
void MCTaskIncRef(MCTaskContext * task)
{
	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
	} else {
		__sync_fetch_and_add(&task->refCount, 1);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
MCTaskContext *MCTaskCreate(void)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MCTaskContext *ctx = (MCTaskContext *) osal_malloc((Int32)sizeof(MCTaskContext));
	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for new task.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	osal_memset((void *)ctx, 0x00, (Int32)sizeof(MCTaskContext));
	ctx->oneTimeRun = TRUE;
	ctx->instIdx = -1;
	ctx->coreIdx = 0;
	ctx->pollFd = -1;
	ctx->type = MC_APP_NONE;
	ctx->taskState = MEDIA_CODEC_STATE_UNINITIALIZED;
	ctx->error = 0;
	ctx->terminate = FALSE;
	ctx->releasing = FALSE;
	ctx->product_id = PRODUCT_ID_NONE;
	ctx->lockAttr = osal_mutex_attr_create();
	if (ctx->lockAttr == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for Lock attr.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_free(ctx);
		return NULL;
	}
	ctx->mutexLock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->mutexLock == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for new Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_mutex_attr_destroy(ctx->lockAttr);
		osal_free(ctx);
		return NULL;
	}
	ctx->stateLock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->stateLock == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for state Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_mutex_destroy(ctx->mutexLock);
		osal_mutex_attr_destroy(ctx->lockAttr);
		osal_free(ctx);
		return NULL;
	}
	ctx->statusLock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->statusLock == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for status Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_mutex_destroy(ctx->stateLock);
		osal_mutex_destroy(ctx->mutexLock);
		osal_mutex_attr_destroy(ctx->lockAttr);
		osal_free(ctx);
		return NULL;
	}
	ctx->inputMutexLock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->inputMutexLock == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for status Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_mutex_destroy(ctx->statusLock);
		osal_mutex_destroy(ctx->stateLock);
		osal_mutex_destroy(ctx->mutexLock);
		osal_mutex_attr_destroy(ctx->lockAttr);
		osal_free(ctx);
		return NULL;
	}
	ctx->outputMutexLock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->outputMutexLock == NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to allocate memory for status Lock.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		osal_mutex_destroy(ctx->inputMutexLock);
		osal_mutex_destroy(ctx->statusLock);
		osal_mutex_destroy(ctx->stateLock);
		osal_mutex_destroy(ctx->mutexLock);
		osal_mutex_attr_destroy(ctx->lockAttr);
		osal_free(ctx);
		return NULL;
	}
	pthread_mutex_init(&ctx->dynamicParamsMutexLock,
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(const pthread_mutexattr_t *)ctx->lockAttr);
	pthread_condattr_init(&ctx->cond_attr);
	pthread_condattr_setclock(&ctx->cond_attr, CLOCK_MONOTONIC);
	pthread_cond_init(&ctx->dynamicParamsConfiguredCond, &ctx->cond_attr);
	pthread_cond_init(&ctx->outputDequeueCond, &ctx->cond_attr);
	pthread_cond_init(&ctx->outputQueueCond, &ctx->cond_attr);
	pthread_cond_init(&ctx->inputDequeueCond, &ctx->cond_attr);
	pthread_cond_init(&ctx->inputQueueCond, &ctx->cond_attr);
	pthread_cond_init(&ctx->userDataCond, &ctx->cond_attr);
	MCTaskIncRef(ctx);

	return ctx;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
inline static void MCTaskDestroy(MCTaskContext * task)
{
	MCTaskContext *ctx = task;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	wait_task_component_quit(task);

	if (ctx->mutexLock != NULL) {
		osal_mutex_destroy(ctx->mutexLock);
	}
	if (ctx->stateLock != NULL) {
		osal_mutex_destroy(ctx->stateLock);
	}
	if (ctx->statusLock != NULL) {
		osal_mutex_destroy(ctx->statusLock);
	}
	if (ctx->inputMutexLock != NULL) {
		osal_mutex_destroy(ctx->inputMutexLock);
	}
	if (ctx->outputMutexLock != NULL) {
		osal_mutex_destroy(ctx->outputMutexLock);
	}

	pthread_mutex_destroy(&ctx->dynamicParamsMutexLock);
	osal_mutex_attr_destroy(ctx->lockAttr);

	pthread_cond_destroy(&ctx->inputDequeueCond);
	pthread_cond_destroy(&ctx->inputQueueCond);
	pthread_cond_destroy(&ctx->outputDequeueCond);
	pthread_cond_destroy(&ctx->outputQueueCond);
	pthread_cond_destroy(&ctx->userDataCond);
	pthread_cond_destroy(&ctx->dynamicParamsConfiguredCond);
	pthread_condattr_destroy(&ctx->cond_attr);

	deinit_task_internal(task, ctx->instIdx);

	osal_memset(ctx, 0x00, (Int32)sizeof(MCTaskContext));
	osal_free(ctx);

	return;
}

/* code review E1: No need to return value */
void MCTaskDecRef(MCTaskContext * task)
{
	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
	} else {
		int32_t ref_count = (int32_t)__sync_sub_and_fetch(&task->refCount, 1);
		if (ref_count == 0) {
			VLOG(INFO, "%s[core%02d]%02d Task reference count is 0. Releasing task!\n",
				FILE_TAG, task->coreIdx, task->instIdx);
			MCTaskRelease(task);
			MCTaskDestroy(task);
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
Int32 MCTaskInitLocked(MCTaskContext * task, media_codec_id_t id, BOOL encoder,
			void *key)
{
	Int32 ret = 0;
	MCAppType type = MC_APP_NONE;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_mc_context_init_validity((int32_t)task->product_id, id, encoder);
	if (ret != 0) {
		VLOG(ERR, "%s[core%02d]%02d Invalid context parameters to init task.\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	type = MCTaskGetAppType(id);
	if ((type <= MC_APP_NONE) || (type >= MC_APP_TYPE_TOTAL)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid app type %d.\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__, type);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_UNINITIALIZED)) {
		task->type = MCTaskGetAppTypeBase(id);
		task->coreIdx = MCTaskGetCoreIdxFromCodecId(id);
		ret = init_task_internal(task, &task->instIdx);
		if (ret == 0) {
			task->id = id;
			task->key = key;
			task->isEncoder = encoder;
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			task->priority = ((media_codec_context_t *)key)->priority;
#endif
			osal_mutex_lock(task->stateLock);
			task->taskState = MEDIA_CODEC_STATE_INITIALIZED;
			osal_mutex_unlock(task->stateLock);
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to initialize task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

// Make sure this function is called before MCTaskDestroy
/*Int32 MCTaskResetLocked(MCTaskContext *task)
{
    Int32 ret = 0;
    MCTaskContext* ctx = task;
    if (!ctx) {
        VLOG(ERR, "%s Fail to init task internal parameters.\n", FILE_TAG);
        return HB_MEDIA_ERR_INVALID_PARAMS;
    }

    osal_mutex_lock(ctx->mutexLock);
    ret = deinit_task_internal(ctx->type, ctx->instIdx);
    ctx->type = MC_APP_NONE;
    ctx->instIdx = -1;
    ctx->key = NULL;
    ctx->appCtx = NULL;
    ctx->isEncoder = FALSE;
    ctx->taskState = MEDIA_CODEC_STATE_UNINITIALIZED;
    osal_mutex_unlock(ctx->mutexLock);

    return ret;
}*/

static Int32 MCTaskAddComp(MCTaskContext * task, Component component)
{
	MCTaskContext *ctx = (MCTaskContext *) task;
	Uint32 num;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (component == NULL) {
		VLOG(ERR, "%s[core%02d]%02d NULL component isn't allowed!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (ctx->numComponents == MAX_COMPONENTS_IN_TASK) {
		VLOG(ERR, "%s[core%02d]%02d Task has full components!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_UNKNOWN;
	}

	num = ctx->numComponents;
	ctx->componentList[num] = (void *)component;
	num++;
	ctx->numComponents = num;
	VLOG(INFO, "%s[core%02d]%02d Add task component(component number = %d)\n",
		FILE_TAG, task->coreIdx, task->instIdx, ctx->numComponents);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void set_internal_video_ctx(MCTaskContext * task,
			hb_vpu_ctx_info_t *vpu_ctx)
{

	vpu_ctx->valid = 1;
	vpu_ctx->context.instance_index = task->instIdx;
	vpu_ctx->context.encoder = task->isEncoder;

	if (task->isEncoder == TRUE) {
		VideoEncConfig *config = &task->config.videoEncConfig;
		vpu_ctx->context = config->codec_ctx;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		vpu_ctx->context.codec_id = MCTaskGetCodecTypeBase(task->id);
#endif
		vpu_ctx->ref_mode = config->ref_mode;
		vpu_ctx->intra_refr = config->intra_refr;
		vpu_ctx->rc_params = config->rc_params;
		vpu_ctx->deblk_filter = config->deblk_filter;
		vpu_ctx->sao_params = config->sao_params;
		vpu_ctx->entropy_params = config->entropy_params;
		vpu_ctx->vui_params = config->vui_params;
		vpu_ctx->vui_timing = config->vui_timing;
		vpu_ctx->slice_params = config->slice_params;
		vpu_ctx->force_idr_header = config->force_idr_header;
		vpu_ctx->enable_idr = config->enable_idr;
		vpu_ctx->noise_rd = config->noise_rd;
		vpu_ctx->smart_bg = config->smart_bg;
		vpu_ctx->pred_unit = config->pred_unit;
		vpu_ctx->transform_params = config->transform_params;
		vpu_ctx->roi_params = config->roi_params;
		vpu_ctx->mode_decision = config->mode_decision;
		vpu_ctx->cam_pipline = config->cam_info.cam_pipline;
		vpu_ctx->cam_channel = config->cam_info.cam_channel;
	} else {
		VideoDecConfig *config = &task->config.videoDecConfig;
		vpu_ctx->context = config->codec_ctx;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void set_internal_jpeg_ctx(MCTaskContext * task,
			hb_jpu_ctx_info_t *jpu_ctx)
{

	jpu_ctx->valid = 1;
	jpu_ctx->context.instance_index = task->instIdx;
	jpu_ctx->context.encoder = task->isEncoder;

	if (task->isEncoder == TRUE) {
		JpgEncConfig *config = &task->config.jpgEncConfig;
		jpu_ctx->context = config->codec_ctx;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		jpu_ctx->context.codec_id = MCTaskGetCodecTypeBase(task->id);
#endif
		jpu_ctx->jpeg_params = config->jpeg_params;
		jpu_ctx->mjpeg_params = config->mjpeg_params;
		jpu_ctx->rc_params = config->rc_params;
	} else {
		JpgDecConfig *config = &task->config.jpgDecConfig;
		jpu_ctx->context = config->codec_ctx;
	}

}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static Int32 setup_task_component(MCTaskContext * task,
				media_codec_context_t * context)
{
	Int32 ret = 0;
	Uint32 i;
	const char *input_name = NULL;
	const char *process_name = NULL;
	const char *output_name = NULL;
	ComponentImpl *input_comp = NULL;
	ComponentImpl *process_comp = NULL;
	ComponentImpl *output_comp = NULL;

	task->config.context = (void *)task;
	switch (task->type) {
	case MC_APP_VIDEO: {
		hb_vpu_ctx_info_t vpu_ctx = {0, };
		task->config.bitcode = task->appCtx->fmAddr;
		task->config.sizeOfBitcodeInWord = task->appCtx->fmSizeInWord;
		(void)snprintf(task->config.fwPath, sizeof(task->config.fwPath),
			"%s", task->appCtx->fwPath);
		if (context->encoder) {
			ret = mc_video_setup_videoenc_params(context,
					&task->config.encOpenParam, &task->config.videoEncConfig);
			//mc_video_print_videoEnc_params(&task->config.videoEncConfig,
			//			       &task->config.encOpenParam);
			if (ret == 0) {
				input_name = yuvFeederComponentImpl.name;
				process_name = waveEncoderComponentImpl.name;
				output_name = streamReaderComponentImpl.name;
			}
		} else {
			ret = mc_video_setup_videodec_params(context,
					&task->config.decOpenParam, &task->config.videoDecConfig);
			if (ret == 0) {
				input_name = streamFeederComponentImpl.name;
				process_name = waveDecoderComponentImpl.name;
				output_name = yuvRendererComponentImpl.name;
			}
		}
		if (ret == 0) {
			set_internal_video_ctx(task, &vpu_ctx);
			VPU_SetMCCtxInfo((uint32_t)task->coreIdx, task->instIdx, &vpu_ctx);
		}
		break;
	}
	case MC_APP_JPEG: {
		hb_jpu_ctx_info_t jpu_ctx = {0, };
		task->config.context = (void *)task;
		task->config.bitcode = NULL;
		task->config.sizeOfBitcodeInWord = 0;
		if (context->encoder) {
			task->config.jpgEncConfig.chip_id_str =
				task->appCtx != NULL ? task->appCtx->chip_id_str : NULL;
			ret = mc_video_setup_jpgenc_params(context,
					&task->config.jpgEncOpenParam, &task->config.jpgEncConfig);
			if (ret == 0) {
#ifdef ENABLE_JPEG
				input_name = jpgYuvFeederComponentImpl.name;
				process_name = codajEncoderComponentImpl.name;
				output_name = jpgStreamReaderComponentImpl.name;
#endif
			}
		} else {
			ret = mc_video_setup_jpgdec_params(context,
					&task->config.jpgDecOpenParam, &task->config.jpgDecConfig);
			if (ret == 0) {
#ifdef ENABLE_JPEG
				input_name = jpgStreamFeederComponentImpl.name;
				process_name = codajDecoderComponentImpl.name;
				output_name = jpgYuvRendererComponentImpl.name;
#endif
			}
		}
		if (ret == 0) {
			set_internal_jpeg_ctx(task, &jpu_ctx);
			JPU_SetMCCtxInfo((Uint32)task->coreIdx, task->instIdx, &jpu_ctx);
		}
		break;
	}
	case MC_APP_AUDIO:
		task->config.context = (void *)task;
		task->config.bitcode = NULL;
		task->config.sizeOfBitcodeInWord = 0;
		if (context->encoder) {
			task->config.audioEncParam = context->audio_enc_params;
			task->config.codecId = context->codec_id;
#ifdef ENABLE_AUDIO
			input_name = audioFrameFeederComponentImpl.name;
			process_name = audioEncoderComponentImpl.name;
			output_name = audioStreamReaderComponentImpl.name;
#endif
		} else {
			task->config.audioDecParam = context->audio_dec_params;
			task->config.codecId = context->codec_id;
#ifdef ENABLE_AUDIO
			input_name = audioStreamFeederComponentImpl.name;
			process_name = audioDecoderComponentImpl.name;
			output_name = audioFrameReaderComponentImpl.name;
#endif
		}
		break;
	default:
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
		break;
	}
	if (ret == 0) {
		input_comp = ComponentCreate(input_name, &task->config);
		process_comp = ComponentCreate(process_name, &task->config);
		output_comp = ComponentCreate(output_name, &task->config);
		ret = ((input_comp == NULL) || (process_comp == NULL) ||
			(output_comp == NULL)) ? HB_MEDIA_ERR_CODEC_NOT_FOUND : 0;
	}
	if ((ret != 0) || (MCTaskAddComp(task, input_comp) != 0) ||
		(MCTaskAddComp(task, process_comp) != 0) ||
		(MCTaskAddComp(task, output_comp) != 0)) {
		ret = ret != 0 ? ret : HB_MEDIA_ERR_CODEC_NOT_FOUND;
		VLOG(ERR, "%s[core%02d]%02d Fail to create task component.\n", FILE_TAG, task->coreIdx, task->instIdx);
		if (input_comp != NULL) {
			ComponentRelease(input_comp);
		}
		if (process_comp != NULL) {
			ComponentRelease(process_comp);
		}
		if (output_comp != NULL) {
			ComponentRelease(output_comp);
		}
	}

	if (ret == 0) {
		for (i = 0; i < task->numComponents - 1U; i++) {
			Component from = (Component) task->componentList[i];
			Component to = (Component) task->componentList[i + 1U];
			if (ComponentSetupTunnel(from, to) == FALSE) {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
				task->taskState = MEDIA_CODEC_STATE_ERROR;
				break;
			}
		}
		if (ret == 0) {
			for (i = 0; i < task->numComponents; i++) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ComponentSetupInternalTunnel(task->componentList[i], task->instIdx);
			}
			task->componentsConnected = TRUE;
			VLOG(INFO, "%s[core%02d]%02d Setup component tunnel.\n", FILE_TAG, task->coreIdx, task->instIdx);
			// TODO fix this
			// set the audio frame size
			if (context->codec_id <= MEDIA_CODEC_ID_CELT &&
				context->codec_id >= MEDIA_CODEC_ID_FLAC) {
				if (context->encoder) {
					context->audio_enc_params.frame_size =
						task->config.audioEncParam.frame_size;
				} else {
					context->audio_dec_params.internal_frame_size =
						task->config.audioDecParam.internal_frame_size;
				}
			}
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 setup_task_component_listener(MCTaskContext * task,
				media_codec_context_t * context)
{
	Int32 ret = 0;
	BOOL result;
	Uint32 com_index, indexInternal;
	ComponentListenerFunc func = NULL;
	void *listenContext = NULL;

	switch (context->codec_id) {
	case MEDIA_CODEC_ID_H264:
	case MEDIA_CODEC_ID_H265:
	case MEDIA_CODEC_ID_MJPEG:
	case MEDIA_CODEC_ID_JPEG:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	case MEDIA_CODEC_ID_H264_HW1:
	case MEDIA_CODEC_ID_H264_HW2:
	case MEDIA_CODEC_ID_H265_HW1:
	case MEDIA_CODEC_ID_H265_HW2:
	case MEDIA_CODEC_ID_MJPEG_HW1:
	case MEDIA_CODEC_ID_MJPEG_HW2:
	case MEDIA_CODEC_ID_JPEG_HW1:
	case MEDIA_CODEC_ID_JPEG_HW2:
#endif
		if (task->isEncoder) {
			if ((MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H264) ||
				(MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265)) {
				task->config.videoEncConfig.performance = FALSE;
				task->config.videoEncConfig.bandwidth = 0U;
				task->config.videoEncConfig.pfClock = VPU_HARDWARE_FREQUENCY;
				result = VideoSetupEncListenerCtx(&task->videoEncLsnCtx, &task->config);
				func = VideoEncoderListener;
				listenContext = &task->videoEncLsnCtx;
			} else {
				task->config.jpgEncConfig.pfClock = JPU_HARDWARE_FREQUENCY;
				result = JpgSetupEncListenerContext(&task->jpgEncLsnCtx, &task->config);
				func = JpgEncoderListener;
				listenContext = &task->jpgEncLsnCtx;
			}
		} else {
			if ((MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H264) ||
				(MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265)) {
				task->config.videoDecConfig.performance = FALSE;
				task->config.videoDecConfig.bandwidth = 0U;
				task->config.videoDecConfig.pfClock = VPU_HARDWARE_FREQUENCY;
				result = VideoSetupDecListenerCtx(&task->videoDecLsnCtx, &task->config, NULL);
				func = VideoDecoderListener;
				listenContext = &task->videoDecLsnCtx;
			} else {
				task->config.jpgDecConfig.pfClock = JPU_HARDWARE_FREQUENCY;
				result = JpgSetupDecListenerContext(&task->jpgDecLsnCtx, &task->config, NULL);
				func = JpgDecoderListener;
				listenContext = &task->jpgDecLsnCtx;
			}
		}
		if (result == TRUE) {
			for (com_index = 0; com_index < task->numComponents; com_index++) {
				if (task->isEncoder) {
					result = ComponentRegisterListener(
						task->componentList[com_index], COMPONENT_EVENT_ENC_ALL,
						func, listenContext);
				} else {
					result = ComponentRegisterListener(
						task->componentList[com_index], COMPONENT_EVENT_DEC_ALL,
						func, listenContext);
				}
				if (!result) {
					ret = HB_MEDIA_ERR_UNKNOWN;
					for (indexInternal = 0; indexInternal < com_index - 1U; indexInternal++) {
						ComponentUnregisterListener(task->componentList[com_index], func);
					}
					break;
				}
			}

			if (result) {
				ret = 0;
			}
		} else {
			ret = HB_MEDIA_ERR_UNKNOWN;
		}
		break;
	case MEDIA_CODEC_ID_AAC:
	case MEDIA_CODEC_ID_FLAC:
	case MEDIA_CODEC_ID_PCM_MULAW:
	case MEDIA_CODEC_ID_PCM_ALAW:
	case MEDIA_CODEC_ID_ADPCM_G726:
	case MEDIA_CODEC_ID_ADPCM:
	default:
		ret = 0;
		break;
	}

	return ret;
}

Int32 MCTaskConfigureLocked(MCTaskContext * task,
		media_codec_context_t * context)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid NULL context!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_mc_context_validity(context, (int32_t)task->product_id, (int32_t)task->chip_id);

	if (ret == 0) {
		osal_mutex_lock(task->mutexLock);
		if ((task->releasing == FALSE) &&
			(task->taskState == MEDIA_CODEC_STATE_INITIALIZED)) {
			ret = setup_task_component(task, context);
			if (ret == 0) {
				setup_task_component_listener(task, context);
				osal_mutex_lock(task->stateLock);
				if (task->taskState != MEDIA_CODEC_STATE_ERROR) {
					task->taskState = MEDIA_CODEC_STATE_CONFIGURED;
				} else {
					VLOG(ERR, "%s[core%02d]%02d Unable to configure task for task state"
						"(taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
					ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
				}
				osal_mutex_unlock(task->stateLock);
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to configure task for task state"
				"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		osal_mutex_unlock(task->mutexLock);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCTaskRegisterListernerLocked(MCTaskContext * task,
		const media_codec_callback_t *userCallback, void *userdata,
		media_codec_context_t * context)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid NULL context!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((userCallback == NULL) || (userdata == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d Invalid user callback data(userCallback=%p, userdata=%p).\n",
			FILE_TAG, task->coreIdx, task->instIdx, userCallback, userdata);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((userCallback->on_input_buffer_available == NULL) ||
		(userCallback->on_output_buffer_available == NULL) ||
		(userCallback->on_media_codec_message == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d Invalid user callback function(on_input_buffer_available=%p, "
			"on_output_buffer_available=%p, on_media_codec_message=%p).\n",
			FILE_TAG, task->coreIdx, task->instIdx, userCallback->on_input_buffer_available,
			userCallback->on_output_buffer_available,
			userCallback->on_media_codec_message);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_INITIALIZED)) {
		task->userCallback = *userCallback;
		task->userdata = userdata;
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to register listener for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCTaskRegisterVLCBufListernerLocked(MCTaskContext * task,
		const media_codec_callback_t *userCallback, void *userdata,
		media_codec_context_t * context)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid NULL context!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((userCallback == NULL) || (userdata == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d Invalid user callback data(userCallback=%p, userdata=%p).\n",
			FILE_TAG, task->coreIdx, task->instIdx, userCallback, userdata);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (userCallback->on_vlc_buffer_message == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid user callback function(on_vlc_buffer_message=%p).\n",
			FILE_TAG, task->coreIdx, task->instIdx, userCallback->on_vlc_buffer_message);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_INITIALIZED)) {
		task->vlcBufCallback = *userCallback;
		task->vlcUserdata = userdata;
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to register VLCBuf listener for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

#ifndef CONFIG_PREEMPT_RT
static Int32 set_thread_priority(MCTaskContext * task, ComponentImpl *com)
{
	Int32 ret = 0;
	Int32 policy = SCHED_FIFO;
	struct sched_param param;
	param.sched_priority = DEFAULT_TASK_PRIORITY;
	if (com->type == CNM_COMPONENT_TYPE_FILTER) {
		param.sched_priority = HIGH_TASK_PRIORITY;
		policy = SCHED_FIFO;
	} else {
		param.sched_priority = DEFAULT_TASK_PRIORITY;
		policy = SCHED_RR;
	}
	ret = pthread_setschedparam(*(pthread_t *)com->thread, policy, &param);
	if(ret == 0) {
		VLOG(INFO, "%s[core%02d]%02d Thread(%lu)dynamic set policy=%d prio = %d. \n",
			FILE_TAG, task->coreIdx, task->instIdx,
			*(pthread_t *)com->thread, policy, param.sched_priority);
	} else {
		VLOG(INFO, "%s[core%02d]%02d Thread(%lu)pthread_setschedparam failed.\n",
			FILE_TAG, task->coreIdx, task->instIdx, *(pthread_t *)com->thread);
	}
	ret = pthread_getschedparam(*(pthread_t*)com->thread, &policy, &param);
	if(ret == 0) {
		VLOG(INFO, "%s[core%02d]%02d Thread(%lu) policy=%d prio=%d. \n",
			FILE_TAG, task->coreIdx, task->instIdx,
			*(pthread_t *)com->thread, policy, param.sched_priority);
	} else {
		VLOG(INFO, "%s[core%02d]%02d Thread(%lu)pthread_getschedparam failed.\n",
		FILE_TAG, task->coreIdx, task->instIdx,
		*(pthread_t *)com->thread);
	}

	return ret;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
Int32 MCTaskStartLocked(MCTaskContext * task,
			const mc_av_codec_startup_params_t * info)
{
	Int32 ret = 0;
	Uint32 i;
	ComponentImpl *com = NULL;
	BOOL terminate = FALSE;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_CONFIGURED)) {
		if (task->componentsConnected == FALSE) {
			for (i = 0; i < task->numComponents - 1U; i++) {
				Component from = (Component) task->componentList[i];
				Component to = (Component) task->componentList[i + 1U];
				if (ComponentSetupTunnel(from, to) == FALSE) {
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
					MCTaskSetErrorStateLocked(task, ret);
					break;
				}
			}
			if (ret == 0) {
				for (i = 0; i < task->numComponents; i++) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					ComponentSetupInternalTunnel(task->componentList[i], task->instIdx);
				}
				task->componentsConnected = TRUE;
				VLOG(INFO, "%s[core%02d]%02d Setup component tunnel again.\n", FILE_TAG, task->coreIdx, task->instIdx);
			}
		}

		if (ret == 0) {
			if (info != NULL) {
				if (task->type == MC_APP_VIDEO) {
					task->config.videoEncConfig.start_info = *info;
				}
				if (task->type == MC_APP_JPEG) {
					task->config.jpgEncConfig.start_info = *info;
				}
			}
			for (i = 0; i < task->numComponents; i++) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				com = task->componentList[i];
				if (com == NULL) {
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
					terminate = TRUE;
					break;
				} else {
					hb_s32 receiveNum = (task->type == MC_APP_VIDEO) ?
						task->config.videoEncConfig.start_info.video_enc_startup_params.receive_frame_number :
						(task->type == MC_APP_JPEG ?
							task->config.jpgEncConfig.start_info.video_enc_startup_params.receive_frame_number :
							0);
					if (((task->type == MC_APP_VIDEO) || (task->type == MC_APP_JPEG)) &&
						(task->isEncoder == TRUE) &&
						((com->type == CNM_COMPONENT_TYPE_SOURCE) ||
						(com->type == CNM_COMPONENT_TYPE_FILTER))) {
						if (ComponentSetParameter(NULL, com, SET_PARAM_RECEIVE_NUMBER_PARAMS,
							(void *)&receiveNum) != CNM_COMPONENT_PARAM_SUCCESS) {
							VLOG(INFO, "%s[core%02d]%02d Fail to set receive number!\n",
								FILE_TAG, task->coreIdx, task->instIdx);
						}
					}
					if (ComponentExecute(com) == COMPONENT_STATE_TERMINATED) {
						ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
						terminate = TRUE;
						break;
					} else {
#ifndef CONFIG_PREEMPT_RT
						ret = set_thread_priority(task, com);
						if (ret != 0) {
							ret = HB_MEDIA_ERR_UNKNOWN;
						}
#endif
					}
				}
			}
			if (terminate == TRUE) {
				stop_task_component(task);
				wait_task_component_quit(task);
				task->terminate = terminate;
				MCTaskSetErrorStateLocked(task, ret);
			}
		}

		if (ret == 0) {
			osal_mutex_lock(task->stateLock);
			if (task->taskState != MEDIA_CODEC_STATE_ERROR) {
				task->taskState = MEDIA_CODEC_STATE_STARTED;
			} else {
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			}
			osal_mutex_unlock(task->stateLock);
		}
	} else if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_PAUSED)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			com = (ComponentImpl *)task->componentList[i];
			if (com == NULL) {
				ret = HB_MEDIA_ERR_UNKNOWN;
				break;
			} else {
				ComponentPause(com, FALSE);
			}
		}
		if (ret == 0) {
			osal_mutex_lock(task->stateLock);
			if (task->taskState != MEDIA_CODEC_STATE_ERROR) {
				task->taskState = MEDIA_CODEC_STATE_STARTED;
			} else {
				VLOG(ERR, "%s[core%02d]%02d Unable to start task for task state"
					"(taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			}
			osal_mutex_unlock(task->stateLock);
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to start task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCTaskStopLocked(MCTaskContext * task)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) && ((task->taskState == MEDIA_CODEC_STATE_STARTED) ||
		(task->taskState == MEDIA_CODEC_STATE_CONFIGURED) ||
		(task->taskState == MEDIA_CODEC_STATE_PAUSED))) {
		stop_task_component(task);
		ret = wait_task_component_quit(task);
		if (ret == 0) {
			// reset part of the internal state
			osal_mutex_lock(task->stateLock);
			task->taskState = MEDIA_CODEC_STATE_INITIALIZED;
			task->error = 0;
			task->componentsConnected = FALSE;
			osal_memset(&task->videoEncLsnCtx, 0x00, (int32_t)sizeof(task->videoEncLsnCtx));
			osal_memset(&task->videoDecLsnCtx, 0x00, (int32_t)sizeof(task->videoDecLsnCtx));
			osal_memset(&task->config, 0x00, (int32_t)sizeof(task->config));
			osal_memset(&task->status, 0x00, (int32_t)sizeof(task->status));
			osal_memset(&task->userCallback, 0x00, (int32_t)sizeof(task->userCallback));
			task->userdata = NULL;
			task->userStatusEnable = FALSE;
			osal_mutex_unlock(task->stateLock);
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to stop task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

Int32 MCTaskPauseLocked(MCTaskContext * task)
{
	Int32 ret = 0;
	Uint32 i = 0U;
	ComponentImpl *com = NULL;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_STARTED)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			com = (ComponentImpl *)task->componentList[i];
			if (com == NULL) {
				ret = HB_MEDIA_ERR_UNKNOWN;
				break;
			} else {
				ComponentPause(com, TRUE);
			}
		}
		if (ret == 0) {
			osal_mutex_lock(task->stateLock);
			if (task->taskState != MEDIA_CODEC_STATE_ERROR) {
				task->taskState = MEDIA_CODEC_STATE_PAUSED;
			} else {
				VLOG(ERR, "%s[core%02d]%02d Unable to pause task for task state"
					"(taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			}
			osal_mutex_unlock(task->stateLock);
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to pause task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

static Int32 flush_task_component(MCTaskContext * task)
{
	Int32 ret = 0;
	Uint32 i;
	ComponentImpl *com;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	VLOG(INFO, "%s[core%02d]%02d Flush task components.\n", FILE_TAG, task->coreIdx, task->instIdx);
	for (i = 0; i < task->numComponents; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		com = (ComponentImpl *) task->componentList[i];
		if (com != NULL) {
			ComponentPortFlush(com);
		}
	}
	for (i = 0; i < task->numComponents; i++) {
		ComponentWaitFlushFinished(task->componentList[i]);
	}

	osal_mutex_lock(task->statusLock);
	task->status.total_input_buf_cnt -= task->status.cur_input_buf_cnt;
	task->status.total_output_buf_cnt -= task->status.cur_output_buf_cnt;
	task->status.cur_input_buf_cnt = 0;
	task->status.cur_input_buf_size = 0;
	task->status.cur_output_buf_cnt = 0;
	task->status.cur_output_buf_size = 0;
	osal_mutex_unlock(task->statusLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCTaskFlushLocked(MCTaskContext * task)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) && (task->taskState == MEDIA_CODEC_STATE_STARTED)) {
		osal_mutex_lock(task->stateLock);
		if (task->taskState != MEDIA_CODEC_STATE_ERROR) {
			task->taskState = MEDIA_CODEC_STATE_FLUSHING;
		} else {
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
		osal_mutex_unlock(task->stateLock);
		if (ret == 0) {
			flush_task_component(task);
			osal_mutex_lock(task->stateLock);
			if (task->taskState != MEDIA_CODEC_STATE_ERROR) {
				task->taskState = MEDIA_CODEC_STATE_STARTED;
			} else {
				VLOG(ERR, "%s[core%02d]%02d Unable to flush task for task state"
					"(taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
				ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			}
			osal_mutex_unlock(task->stateLock);
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to flush task for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

Int32 MCTaskRelease(MCTaskContext * task)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((task->releasing == FALSE) && (task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED)) {
		task->releasing = TRUE;
		stop_task_component(task);
		osal_mutex_lock(task->stateLock);
		task->taskState = MEDIA_CODEC_STATE_UNINITIALIZED;
		osal_mutex_unlock(task->stateLock);
	} else {
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	return ret;
}

Int32 MCTaskGetStateLocked(MCTaskContext * task,
		media_codec_state_t * state)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (state == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL state.\n", FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	*state = task->taskState;
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 get_internal_status(MCTaskContext * task,
				media_codec_context_t * context,
				mc_inter_status_t * status)
{
	Int32 ret = 0;
	Uint32 i;
	ComponentImpl *comp = NULL;
	ComponentImpl *input_comp = NULL;
	ComponentImpl *process_comp = NULL;
	ComponentImpl *output_comp = NULL;

	for (i = 0; i < task->numComponents; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		comp = (ComponentImpl *) task->componentList[i];
		if (comp->type == CNM_COMPONENT_TYPE_SOURCE) {
			input_comp = comp;
		} else if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
			process_comp = comp;
		} else if (comp->type == CNM_COMPONENT_TYPE_SINK) {
			output_comp = comp;
		} else {
			VLOG(INFO, "%s[core%02d]%02d Invalid component type %d.\n", FILE_TAG, task->coreIdx, task->instIdx, comp->type);
			return HB_MEDIA_ERR_UNKNOWN;
		}
	}
	if ((input_comp == NULL) || (process_comp == NULL) || (output_comp == NULL)) {
		VLOG(INFO, "%s[core%02d]%02d Can't find enough components.\n", FILE_TAG, task->coreIdx, task->instIdx);
		return ret;
	}
	ComponentGetStatus(input_comp, process_comp, output_comp, status);
	if ((MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H264) ||
		(MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265)) {
		if (context->encoder) {
			VideoEncConfig *config = &(task->config.videoEncConfig);
			Int32 expect_recv_num, left_recv_num, left_enc_num;
			if ((uint32_t)config->configure_params_flag & (uint32_t)ENC_CONFIG_CAMERA) {
				status->pipeline = config->cam_info.cam_pipline;
				status->channel_port_id = config->cam_info.cam_channel;
			}
			osal_mutex_lock(task->statusLock);
			expect_recv_num = config->start_info.video_enc_startup_params.receive_frame_number;
			if (expect_recv_num > 0) {
				left_recv_num = expect_recv_num - (int32_t)status->total_input_buf_cnt;
				status->left_recv_frame = (left_recv_num > 0) ? (uint32_t)left_recv_num : 0U;
				left_enc_num = expect_recv_num - (int32_t)status->total_output_buf_cnt;
				status->left_enc_frame = (left_enc_num > 0) ? (uint32_t)left_enc_num : 0U;
			}
			osal_mutex_unlock(task->statusLock);
		}
	}

	return ret;
}

Int32 MCTaskGetStatusLocked(MCTaskContext * task,
		media_codec_context_t * context,
		mc_inter_status_t * status)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (status == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL status.\n", FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(status, 0x00, sizeof(*status));
	status->pipeline = -1;
	status->channel_port_id = -1;
	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED)) {
		ret = get_internal_status(task, context, status);
		if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
			ret = HB_MEDIA_ERR_UNKNOWN;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to get state for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
Int32 MCTaskDequeueInputBufferLocked(MCTaskContext * task,
		media_codec_buffer_t * buffer, hb_s32 timeout)
{
	Int32 ret = 0;
	Uint32 filterCompIndex;
	Int32 pthreadRet;
	ComponentImpl *comp = NULL;
	PortContainer *data = NULL;
	struct timespec monotime;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n", FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_STARTED) &&
		(task->userCallback.on_input_buffer_available == NULL)) {
		for (filterCompIndex = 0; filterCompIndex < task->numComponents;
			filterCompIndex++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[filterCompIndex];
			if (comp->type == CNM_COMPONENT_TYPE_SOURCE)
				break;
		}
		if (filterCompIndex == task->numComponents) {
			VLOG(ERR, "%s[core%02d]%02d Fail to find input component.\n", FILE_TAG, task->coreIdx, task->instIdx);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_INVALID_INSTANCE;
		}
		if (timeout > 0) {
			clock_gettime(CLOCK_MONOTONIC, &monotime);
			monotime.tv_sec += (int64_t)timeout / (int64_t)1000;
			monotime.tv_nsec += ((int64_t)timeout % (int64_t)1000) * (int64_t)1000 * (int64_t)1000;
			if (monotime.tv_nsec > 1000000000) {
				monotime.tv_sec += 1;
				monotime.tv_nsec -= 1000000000;
			}
		}

		while (((data = ComponentSourcePortGetData(comp, buffer)) == NULL) &&
			(comp->terminate == FALSE) && (timeout != 0) &&
			(task->taskState != MEDIA_CODEC_STATE_ERROR)) {
			if (timeout < 0) {
				pthreadRet = pthread_cond_wait(&task->inputDequeueCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) task->mutexLock);
			} else {
				pthreadRet = pthread_cond_timedwait(&task->inputDequeueCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) task->mutexLock, &monotime);
			}
			// Needs to get the component again
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[filterCompIndex];

			if ((pthreadRet != 0) || (comp == NULL)) {
				//VLOG(ERR,
				//     "%s There is wrong during dequeuing input buffer.(errno=%d)\n",
				//     FILE_TAG, pthreadRet);
				break;
			}
		}
		if (data == NULL) {
			if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
				ret = task->error;
			} else if ((comp == NULL) || (comp->terminate != FALSE)) {
				VLOG(ERR, "%s[core%02d]%02d %s The component(%s) has been terminated!\n",
					FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, comp != NULL ? comp->name : NULL);
				ret = HB_MEDIA_ERR_UNKNOWN;
			} else if (timeout != 0) {
				VLOG(TRACE, "%s[core%02d]%02d <%s:%d> timeout, buffer status: curIn=%d, curOut=%d\n",
						FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__,
						task->status.cur_input_buf_cnt, task->status.cur_output_buf_cnt);
				ret = HB_MEDIA_ERR_WAIT_TIMEOUT;
			} else {
				VLOG(ERR, "%s[core%02d]%02d Component %s isn't ready! Please wait for a moment.\n",
					FILE_TAG, task->coreIdx, task->instIdx, comp->name);
				ret = HB_MEDIA_ERR_UNKNOWN;
			}
		} else {
			ret = 0;
		}
	} else {
		if (task->userCallback.on_input_buffer_available != NULL) {
			VLOG(ERR, "%s[core%02d]%02d It's permitted in async mode.\n", FILE_TAG, task->coreIdx, task->instIdx);
		} else {
			VLOG(ERR, "%s[core%02d]%02d It's not allowd to do this operation. "
				"Please check the task state %d.\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		}
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
			ret = task->error;
		}
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCTaskQueueInputBufferLocked(MCTaskContext * task,
		media_codec_buffer_t * buffer, hb_s32 timeout)
{
	Int32 ret = 0;
	Int32 result;
	Uint32 i;
	ComponentImpl *comp = NULL;
	struct timespec monotime;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n", FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_STARTED) &&
		(task->userCallback.on_input_buffer_available == NULL)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[i];
			if (comp->type == CNM_COMPONENT_TYPE_SOURCE)
				break;
		}
		if (i == task->numComponents) {
			VLOG(ERR, "%s[core%02d]%02d Fail to find input component.\n", FILE_TAG, task->coreIdx, task->instIdx);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_INVALID_INSTANCE;
		}
		if (timeout > 0) {
			clock_gettime(CLOCK_MONOTONIC, &monotime);
			monotime.tv_sec += (int64_t)timeout / (int64_t)1000;
			monotime.tv_nsec += ((int64_t)timeout % (int64_t)1000) * (int64_t)1000 * (int64_t)1000;
			if (monotime.tv_nsec > 1000000000) {
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				monotime.tv_sec += 1;
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				monotime.tv_nsec -= 1000000000;
			}
		}

		result = ComponentSourcePortSetData(comp, buffer);
		if (result == 0) {
			ret = 0;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Fail to queue input buffer!\n", FILE_TAG, task->coreIdx, task->instIdx);
			ret = HB_MEDIA_ERR_UNKNOWN;
		}
	} else {
		if (task->userCallback.on_input_buffer_available != NULL) {
			VLOG(ERR, "%s[core%02d]%02d It's permitted in async mode.\n", FILE_TAG, task->coreIdx, task->instIdx);
		} else {
			VLOG(ERR, "%s[core%02d]%02d It's not allowd to do this operation. "
				"Please check the task state %d.\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		}
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
			ret = task->error;
		}
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
Int32 MCTaskDequeueOutputBufferLocked(MCTaskContext * task,
		media_codec_buffer_t * buffer,
		media_codec_output_buffer_info_t * info,
		hb_s32 timeout)
{
	Int32 ret = 0;
	Uint32 filterCompIndex;
	Int32 pthreadRet;
	ComponentImpl *comp = NULL;
	PortContainer *data = NULL;
	struct timespec monotime;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n", FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_STARTED) &&
		(task->userCallback.on_output_buffer_available == NULL)) {
		for (filterCompIndex = 0; filterCompIndex < task->numComponents;
			filterCompIndex++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[filterCompIndex];
			if (comp->type == CNM_COMPONENT_TYPE_SINK)
				break;
		}
		if (filterCompIndex == task->numComponents) {
			VLOG(ERR, "%s[core%02d]%02d Fail to find output component.\n", FILE_TAG, task->coreIdx, task->instIdx);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_INVALID_INSTANCE;
		}
		if (timeout > 0) {
			clock_gettime(CLOCK_MONOTONIC, &monotime);
			monotime.tv_sec += (int64_t)timeout / (int64_t)1000;
			monotime.tv_nsec += ((int64_t)timeout % (int64_t)1000) * (int64_t)1000 * (int64_t)1000;
			if (monotime.tv_nsec > 1000000000) {
				monotime.tv_sec += 1;
				monotime.tv_nsec -= 1000000000;
			}
		}

		while (((data = ComponentSinkPortGetData(comp, buffer, info)) == NULL) &&
			(comp->terminate == FALSE) && (timeout != 0) &&
			(task->taskState != MEDIA_CODEC_STATE_ERROR)) {
			if (timeout < 0) {
				pthreadRet = pthread_cond_wait(&task->outputDequeueCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) task->mutexLock);
			} else {
				pthreadRet = pthread_cond_timedwait(&task->outputDequeueCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) task->mutexLock,
								&monotime);
			}
			// Needs to get the component again
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[filterCompIndex];
			if (pthreadRet != 0 || comp == NULL) {
				//VLOG(ERR,
				//     "%s There is wrong during dequeuing output buffer.(errno=%d)\n",
				//     FILE_TAG, pthreadRet);
				break;
			}
		}
		if (data == NULL) {
			if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
				ret = task->error;
			} else if ((comp == NULL) || (comp->terminate != FALSE)) {
				VLOG(ERR, "%s[core%02d]%02d %s The component(%s) has been terminated!\n",
					FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, comp != NULL ? comp->name : NULL);
				ret = HB_MEDIA_ERR_UNKNOWN;
			} else if (timeout != 0) {
				VLOG(TRACE, "%s[core%02d]%02d <%s:%d> timeout, buffer status: curIn=%d, curOut=%d\n",
						FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__,
						task->status.cur_input_buf_cnt, task->status.cur_output_buf_cnt);
				ret = HB_MEDIA_ERR_WAIT_TIMEOUT;
			} else {
				VLOG(ERR, "%s[core%02d]%02d Component %s isn't ready! Please wait for a moment.\n",
					FILE_TAG, task->coreIdx, task->instIdx, comp->name);
				ret = HB_MEDIA_ERR_UNKNOWN;
			}
		} else {
			ret = 0;
		}
	} else {
		if (task->userCallback.on_output_buffer_available != NULL) {
			VLOG(ERR, "%s[core%02d]%02d It's permitted in async mode.\n", FILE_TAG, task->coreIdx, task->instIdx);
		} else {
			VLOG(ERR, "%s[core%02d]%02d It's not allowd to do this operation. "
				"Please check the task state %d.\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		}
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
			ret = task->error;
		}
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

Int32 MCTaskQueueOutputBufferLocked(MCTaskContext * task,
		media_codec_buffer_t * buffer, hb_s32 timeout)
{
	Int32 ret = 0;
	Int32 result;
	Uint32 i;
	ComponentImpl *comp;
	struct timespec monotime;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n", FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState == MEDIA_CODEC_STATE_STARTED) &&
		(task->userCallback.on_output_buffer_available == NULL)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[i];
			if (comp->type == CNM_COMPONENT_TYPE_SINK)
				break;
		}
		if (i == task->numComponents) {
			VLOG(ERR, "%s[core%02d]%02d Fail to find output component.\n", FILE_TAG, task->coreIdx, task->instIdx);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_INVALID_INSTANCE;
		}
		if (timeout > 0) {
			clock_gettime(CLOCK_MONOTONIC, &monotime);
			monotime.tv_sec += (int64_t)timeout / (int64_t)1000;
			monotime.tv_nsec += ((int64_t)timeout % (int64_t)1000) * (int64_t)1000 * (int64_t)1000;
			if (monotime.tv_nsec > 1000000000) {
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				monotime.tv_sec += 1;
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				monotime.tv_nsec -= 1000000000;
			}
		}
		result = ComponentSinkPortSetData(comp, buffer);
		if (result == 0) {
			ret = 0;
		} else {
			ret = HB_MEDIA_ERR_UNKNOWN;
		}
	} else {
		if (task->userCallback.on_output_buffer_available != NULL) {
			VLOG(ERR, "%s[core%02d]%02d It's permitted in async mode.\n", FILE_TAG, task->coreIdx, task->instIdx);
		} else {
			VLOG(ERR, "%s[core%02d]%02d It's not allowd to do this operation. "
				"Please check the task state %d.\n", FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		}
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		if (task->taskState == MEDIA_CODEC_STATE_ERROR) {
			ret = task->error;
		}
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
Int32 MCTaskGetConfig(MCTaskContext * task, media_codec_context_t * context,
		ENC_CONFIG_MESSAGE message, void *params)
{
	Int32 ret = 0;
	hb_u32 frameRate;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid NULL context!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((params == NULL) || (message <= ENC_CONFIG_NONE) ||
		(message >= ENC_CONFIG_TOTAL)) {
		VLOG(ERR, "%s[core%02d]%02d Invalid params(%p) or message(%d).\n", FILE_TAG, task->coreIdx, task->instIdx, params, message);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->isEncoder != context->encoder) {
		VLOG(ERR, "%s[core%02d]%02d Context %s is changed to %s.\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->isEncoder ? "encoder" : "decoder",
			context->encoder ? "encoder" : "decoder");
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	if (task->id != context->codec_id) {
		VLOG(ERR, "%s[core%02d]%02d Codec id %d is changed to %d.\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->id, context->codec_id);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_ERROR) &&
		(task->type == MC_APP_VIDEO) &&
		(task->isEncoder != FALSE)) {
		switch (message) {
		case ENC_CONFIG_LONGTERM_REF:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_longtermRef_params((mc_video_longterm_ref_mode_t *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_longterm_ref_mode_t *) params =
					task->config.videoEncConfig.ref_mode;
			}
			break;
		case ENC_CONFIG_INTRA_REFRESH:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_intraRefresh_params((mc_video_intra_refresh_params_t *)params,
					context->codec_id);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_intra_refresh_params_t *) params =
					task->config.videoEncConfig.intra_refr;
			}
			break;
		case ENC_CONFIG_RATE_CONTROL:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = mc_video_get_default_rate_control_params((mc_rate_control_params_t *)params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_rate_control_params_t *) params =
					task->config.videoEncConfig.rc_params;
			}
			break;
		case ENC_CONFIG_TRANS_BITRATE:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_transrate_params((hb_u32 *)params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(hb_u32 *) params = task->config.videoEncConfig.trans_rate;
			}
			break;
		case ENC_CONFIG_DEBLK_FILTER:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_deblkFilter_params((mc_video_deblk_filter_params_t *) params,
					context->codec_id);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_deblk_filter_params_t *) params =
					task->config.videoEncConfig.deblk_filter;
			}
			break;
		case ENC_CONFIG_SAO:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265) {
				if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
					((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					mc_video_get_default_sao_params((mc_h265_sao_params_t *) params);
				} else {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(mc_h265_sao_params_t *) params =
						task->config.videoEncConfig.sao_params;
				}
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_ENTROPY:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H264) {
				if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
					((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					mc_video_get_default_entropy_params(
						(mc_h264_entropy_params_t *) params);
				} else {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(mc_h264_entropy_params_t *) params =
						task->config.videoEncConfig.entropy_params;
				}
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_VUI:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				frameRate = mc_video_get_enc_frame_rate(context);
				if (frameRate) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					mc_video_get_default_VUI_params((mc_video_vui_params_t *) params,
						context->codec_id, frameRate);
				} else {
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
				}
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_vui_params_t *) params
					= task->config.videoEncConfig.vui_params;
			}
			break;
		case ENC_CONFIG_VUI_TIMING:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				frameRate = mc_video_get_enc_frame_rate(context);
				if (frameRate) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					mc_video_get_default_VUITiming_params(
						(mc_video_vui_timing_params_t *) params,
						context->codec_id, frameRate);
				} else {
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
				}
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_vui_timing_params_t *) params
					= task->config.videoEncConfig.vui_timing;
			}
			break;
		case ENC_CONFIG_SLICE:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_slice_params((mc_video_slice_params_t *) params,
					context->codec_id);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_slice_params_t *) params =
					task->config.videoEncConfig.slice_params;
			}
			break;
		case ENC_CONFIG_3DNR:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265) {
				if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
					((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					mc_video_get_default_3dnr_params((mc_video_3dnr_enc_params_t *) params);
				} else {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(mc_video_3dnr_enc_params_t *) params =
						task->config.videoEncConfig.noise_rd;
				}
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_SMART_BG:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_smartBG_params((mc_video_smart_bg_enc_params_t *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_smart_bg_enc_params_t *) params =
					task->config.videoEncConfig.smart_bg;
			}
			break;
		case ENC_CONFIG_MONOCHROMA:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_monochroma_params(
					(mc_video_monochroma_params_t *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_monochroma_params_t *) params =
					task->config.videoEncConfig.monochroma;
			}
			break;
		case ENC_CONFIG_PRED_UNIT:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_predUnit_params((mc_video_pred_unit_params_t *) params,
					context->codec_id);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_pred_unit_params_t *) params =
					task->config.videoEncConfig.pred_unit;
			}
			break;
		case ENC_CONFIG_TRANSFORM:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_transform_params((mc_video_transform_params_t *) params,
					context->codec_id);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_transform_params_t *) params =
					task->config.videoEncConfig.transform_params;
			}
			break;
		case ENC_CONFIG_ROI:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_roi_params((mc_video_roi_params_t *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_roi_params_t *) params =
					task->config.videoEncConfig.roi_params;
			}
			break;
		case ENC_CONFIG_ROI_AVG_QP:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_roi_avgQP_params((hb_u32 *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(hb_u32 *) params = task->config.videoEncConfig.roi_avg_qp;
			}
			break;
		case ENC_CONFIG_ROI_EX: {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_roi_params_ex_t *roi_params_ex = params;
				if (roi_params_ex->roi_idx >= MAX_ROI_NUMBER) {
					VLOG(ERR, "%s[core%02d]%02d Invalid roi index(%d). Should be [0, %d).\n",
						FILE_TAG, task->coreIdx, task->instIdx, roi_params_ex->roi_idx, MAX_ROI_NUMBER);
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
					break;
				}
				if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
					((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					mc_video_get_default_roi_params_ex(roi_params_ex->roi_idx,
						roi_params_ex);
				} else {
					task->config.videoEncConfig.roi_params_ex[roi_params_ex->roi_idx].roi_idx =
						roi_params_ex->roi_idx;
					*roi_params_ex =
						task->config.videoEncConfig.roi_params_ex[roi_params_ex->roi_idx];
				}
			}
			break;
		case ENC_CONFIG_MODE_DECISION:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_modeDecision_params((mc_video_mode_decision_params_t *)params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_mode_decision_params_t *) params =
					task->config.videoEncConfig.mode_decision;
			}
			break;
		case ENC_CONFIG_ENCODE_MODE:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_encodeMode_params((hb_s32 *)params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(hb_s32 *) params = task->config.videoEncConfig.encode_mode;
			}
			break;
		case ENC_CONFIG_ENABLE_EXP_HEADER:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.videoEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_explicitHeader_params((hb_s32 *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(hb_s32 *) params = task->config.videoEncConfig.explicit_header;
			}
			break;
		default:
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			break;
		}
	} else if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_ERROR) &&
		(task->type == MC_APP_JPEG) &&
		(task->isEncoder != FALSE)) {
		switch (message) {
		case ENC_CONFIG_RATE_CONTROL:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.jpgEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = mc_video_get_default_rate_control_params((mc_rate_control_params_t *)params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_rate_control_params_t *) params = task->config.jpgEncConfig.rc_params;
			}
			break;
		case ENC_CONFIG_SLICE:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.jpgEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_slice_params((mc_video_slice_params_t *) params, context->codec_id);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_video_slice_params_t *) params = task->config.jpgEncConfig.slice_params;
			}
			break;
		case ENC_CONFIG_MJPEG:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.jpgEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_mjpeg_params((mc_mjpeg_enc_params_t *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_mjpeg_enc_params_t *) params = task->config.jpgEncConfig.mjpeg_params;
			}
			break;
		case ENC_CONFIG_JPEG:
			if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) &&
				((uint32_t)task->config.jpgEncConfig.configure_params_flag & (uint32_t)message) == 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				mc_video_get_default_jpeg_params((mc_jpeg_enc_params_t *) params);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(mc_jpeg_enc_params_t *) params =
					task->config.jpgEncConfig.jpeg_params;
			}
			break;
		default:
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
			break;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to get config for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CALLS_01
Int32 MCTaskSetConfig(MCTaskContext * task, media_codec_context_t * context,
		ENC_CONFIG_MESSAGE message, const void *params)
{
	Int32 ret = 0;
	Uint32 i;
	uint32_t tmp;
	ComponentImpl *comp = NULL;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid NULL context!\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((message <= ENC_CONFIG_NONE) || message >= (ENC_CONFIG_TOTAL)) {
		VLOG(ERR, "%s[core%02d]%02d Invalid message(%d).\n", FILE_TAG, task->coreIdx, task->instIdx, message);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->isEncoder != context->encoder) {
		VLOG(ERR, "%s[core%02d]%02d Context %s is changed to %s.\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->isEncoder ? "encoder" : "decoder",
			context->encoder ? "encoder" : "decoder");
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	if (task->id != context->codec_id) {
		VLOG(ERR, "%s[core%02d]%02d Codec id %d is changed to %d.\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->id, context->codec_id);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_ERROR) &&
		(task->type == MC_APP_VIDEO) &&
		(task->isEncoder != FALSE)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[i];
			if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
				break;
			}
		}
		if (i == task->numComponents) {
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> Fail to find filter component.\n",
				FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
			comp = NULL;
		}

		if ((comp != NULL) && (comp->terminate == TRUE)) {
			VLOG(ERR, "%s[core%02d]%02d The component %s has been teminated.\n",
				FILE_TAG, task->coreIdx, task->instIdx, comp->name);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_PARAMS_SET_FAILURE;
		}
		switch (message) {
		case ENC_CONFIG_LONGTERM_REF:
			ret = MCTaskSetLongtermRefConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_longterm_ref_mode_t*)params, comp);
			break;
		case ENC_CONFIG_INTRA_REFRESH:
			ret = MCTaskSetIntraRefreshConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_intra_refresh_params_t *)params, comp,
					context->codec_id);
			break;
		case ENC_CONFIG_RATE_CONTROL:
			ret = MCTaskSetRateControlConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_rate_control_params_t *)params, comp,
					context->video_enc_params.width,
					context->video_enc_params.height);
			if (ret == 0) {
				context->video_enc_params.rc_params =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(const mc_rate_control_params_t *)params;
			}
			break;
		case ENC_CONFIG_TRANS_BITRATE:
			ret = MCTaskSetTransRateConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const hb_u32 *)params, comp);
			break;
		case ENC_CONFIG_DEBLK_FILTER:
			ret = MCTaskSetDeblkFilterConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_deblk_filter_params_t *)params, comp,
					context->codec_id);
			break;
		case ENC_CONFIG_SAO:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265) {
				ret = MCTaskSetSAOConfig(task,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						(const mc_h265_sao_params_t *)params, comp);
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_ENTROPY:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H264) {
				ret = MCTaskSetEntropyConfig(task,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						(const mc_h264_entropy_params_t *)params, comp);
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_VUI:
			ret = MCTaskSetVUIConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_vui_params_t*)params, comp,
					context->codec_id);
			break;
		case ENC_CONFIG_VUI_TIMING:
			ret = MCTaskSetVUITimingConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_vui_timing_params_t*)params, comp,
					context->codec_id);
			break;
		case ENC_CONFIG_SLICE:
			ret = MCTaskSetSliceConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_slice_params_t *)params, comp,
					context->codec_id, context->video_enc_params.width,
					context->video_enc_params.height);
			break;
		case ENC_CONFIG_INSERT_USERDATA:
			ret = MCTaskInsertUserData(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_external_user_data_info_t *)params, comp);
			break;
		case ENC_CONFIG_REQUEST_IDR:
			ret = MCTaskRequestIdr(task, comp, context->codec_id);
			break;
		case ENC_CONFIG_ENABLE_IDR:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			ret = MCTaskEnableIdr(task, (const hb_s32 *)params,
					comp, context->codec_id);
			break;
		case ENC_CONFIG_SKIP_PIC:
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			ret = MCTaskSkipPic(task, comp, (const hb_s32 *)params,
					context->video_enc_params.frame_buf_count);
			break;
		case ENC_CONFIG_3DNR:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265) {
				ret = MCTaskSet3DNRConfig(task,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						(const mc_video_3dnr_enc_params_t *)params, comp);
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_SMART_BG:
			ret = MCTaskSetSmartBgConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_smart_bg_enc_params_t *)params, comp);
			break;
		case ENC_CONFIG_MONOCHROMA:
			ret = MCTaskSetMonochromaConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_monochroma_params_t *)params, comp);
			break;
		case ENC_CONFIG_PRED_UNIT:
			ret = MCTaskSetPredUnitConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_pred_unit_params_t *)params, comp,
					context->codec_id);
			break;
		case ENC_CONFIG_TRANSFORM:
			ret = MCTaskSetTransformConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_transform_params_t *)params, comp,
					context->codec_id);
			break;
		case ENC_CONFIG_ROI:
			ret = MCTaskSetROIConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_roi_params_t *)params, comp,
					context->codec_id, context->video_enc_params.width,
					context->video_enc_params.height);
			break;
		case ENC_CONFIG_ROI_AVG_QP:
			ret = MCTaskSetROIAvgQPConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const hb_u32 *)params, comp);
			break;
		case ENC_CONFIG_ROI_EX:
			ret = MCTaskSetROIConfigEx(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_roi_params_ex_t *)params, comp,
					context->codec_id, context->video_enc_params.width,
					context->video_enc_params.height);
			break;
		case ENC_CONFIG_MODE_DECISION:
			if (MCTaskGetCodecTypeBase(context->codec_id) == MEDIA_CODEC_ID_H265) {
				ret = MCTaskSetModeDecisionConfig(task,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						(const mc_video_mode_decision_params_t *)params, comp);
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case ENC_CONFIG_ENCODE_MODE:
			ret = MCTaskSetEncodeModeConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(const hb_s32 *)params, comp);
			break;
		case ENC_CONFIG_CAMERA:
			ret = MCTaskSetCameraInfo(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_cam_info_t *)params, comp);
			break;
		case ENC_CONFIG_REQUEST_IDR_HEADER:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			ret = MCTaskRequestIdrHeader(task, (const hb_u32 *)params, comp);
			break;
		case ENC_CONFIG_ENABLE_EXP_HEADER:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			ret = MCTaskEnableExpHeader(task, (const hb_s32 *)params,
					comp, context->codec_id);
			break;
		default:
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			break;
		}
		if (ret == 0) {
			tmp = (uint32_t)task->config.videoEncConfig.configure_params_flag |
				(uint32_t)message;
			task->config.videoEncConfig.configure_params_flag = (int32_t)tmp;
			if (task->taskState >= MEDIA_CODEC_STATE_CONFIGURED) {
				if (task->taskState >= MEDIA_CODEC_STATE_CONFIGURED) {
					hb_vpu_ctx_info_t vpu_ctx = {0, };
					set_internal_video_ctx(task, &vpu_ctx);
					VPU_SetMCCtxInfo((uint32_t)task->coreIdx, task->instIdx, &vpu_ctx);
				}
			}
		}
	} else if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_ERROR) &&
		(task->type == MC_APP_JPEG) &&
		(task->isEncoder != FALSE)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[i];
			if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
				break;
			}
		}
		if (i == task->numComponents) {
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> Fail to find filter component.\n",
				FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
			comp = NULL;
		}
		if ((comp != NULL) && (comp->terminate == TRUE)) {
			VLOG(ERR, "%s[core%02d]%02d The component %s has been teminated.\n",
				FILE_TAG, task->coreIdx, task->instIdx, comp->name);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_PARAMS_SET_FAILURE;
		}
		switch (message) {
		case ENC_CONFIG_RATE_CONTROL:
			ret = MCTaskSetMjpegRateControlConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_rate_control_params_t *)params, comp,
					context->video_enc_params.width,
					context->video_enc_params.height);
			if (ret == 0) {
				context->video_enc_params.rc_params =
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(const mc_rate_control_params_t *)params;
			}
			break;
		case ENC_CONFIG_INSERT_USERDATA:
			ret = MCTaskInsertJpegUserData(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_external_user_data_info_t *)params, comp);
			break;
		case ENC_CONFIG_SLICE:
			ret = MCTaskSetMJPEGSliceConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_slice_params_t *)params, comp,
					context->codec_id,
					context->video_enc_params.width,
					context->video_enc_params.height);
			break;
		case ENC_CONFIG_MJPEG:
			ret = MCTaskSetMJPEGConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_mjpeg_enc_params_t *)params, comp,
					context->video_enc_params.width,
					context->video_enc_params.height);
			break;
		case ENC_CONFIG_JPEG:
			ret = MCTaskSetJPEGConfig(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_jpeg_enc_params_t *)params, comp,
					&context->video_enc_params);
			break;
		case ENC_CONFIG_CAMERA:
			ret = MCTaskSetCameraInfo(task,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(const mc_video_cam_info_t *)params, comp);
			break;
		default:
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			break;
		}
		if (ret == 0) {
			hb_jpu_ctx_info_t jpu_ctx = {0, };
			tmp = (uint32_t)task->config.jpgEncConfig.configure_params_flag |
				(uint32_t)message;
			task->config.jpgEncConfig.configure_params_flag = (int32_t)tmp;
			if ((int32_t)task->taskState >= (int32_t)MEDIA_CODEC_STATE_CONFIGURED) {
				set_internal_jpeg_ctx(task, &jpu_ctx);
				JPU_SetMCCtxInfo((Uint32)task->coreIdx, task->instIdx, &jpu_ctx);
			}
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to set config for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

// Need to hold lock before calling this function
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetLongtermRefConfig(MCTaskContext * task,
		const mc_video_longterm_ref_mode_t * params,
		ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_longtermRef_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.ref_mode = *params;
		} else if ((comp != NULL) &&
			(task->config.videoEncConfig.ref_mode.use_longterm == params->use_longterm)) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_LONGTERM_REF_PARAMS,
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_LONGTERM_REF_PARAMS,
					&(task->config.videoEncConfig.ref_mode));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set longtermRef for task state"
				"(taskState=%d, unchangable use_longterm=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				task->config.videoEncConfig.ref_mode.use_longterm,
				params->use_longterm);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;

}

// Need to hold lock before calling this function
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetIntraRefreshConfig(MCTaskContext * task,
			const mc_video_intra_refresh_params_t * params,
			ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_intraRefresh_params(params, id, task->product_id);

	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.intra_refr = *params;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set intraRefresh for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;

}

// Need to hold lock before calling this function
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskSetRateControlConfig(MCTaskContext * task,
			const mc_rate_control_params_t * params,
			ComponentImpl * comp, Int32 width, Int32 height)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_rate_control_params(params, width, height,
			task->product_id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.roi_mode = ROI_CTU_DISABE_MODE;
			mc_video_get_roi_mode(params, &task->config.videoEncConfig.roi_mode,
				task->product_id);
			task->config.videoEncConfig.rc_params = *params;
		} else if ((comp != NULL) &&
			(task->config.videoEncConfig.rc_params.mode == params->mode)) {
			ret = mc_video_check_rate_control_undymaic_params(params,
				&task->config.videoEncConfig.rc_params);
			if (ret != 0) {
				return ret;
			}
			if (ComponentSetParameter(NULL, comp, SET_PARAM_RATE_CONTROL_PARAMS,
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_RATE_CONTROL_PARAMS,
					&(task->config.videoEncConfig.rc_params));
				task->config.videoEncConfig.codec_ctx.video_enc_params.rc_params =
					task->config.videoEncConfig.rc_params;
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set rateControl for task state"
				"(taskState=%d, unchangable mode=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				task->config.videoEncConfig.rc_params.mode, params->mode);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetTransRateConfig(MCTaskContext * task,
			const hb_u32 * params, ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->product_id != PRODUCT_ID_420) {
		VLOG(INFO, "%s[core%02d]%02d Unsupported transrate for current product.\n", FILE_TAG, task->coreIdx, task->instIdx);
		return 0;
	}

	ret = mc_video_check_transrate_params(params, task->product_id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.trans_rate = *params;
		} else if ((comp != NULL) &&
			((task->config.videoEncConfig.rc_params.mode == MC_AV_RC_MODE_H265AVBR) ||
			 (task->config.videoEncConfig.rc_params.mode == MC_AV_RC_MODE_H265CBR))) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_TRANS_RATE_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_TRANS_RATE_PARAMS,
					&(task->config.videoEncConfig.trans_rate));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set transrate for task state"
				"(Releasing=%d, taskState=%d) and it's only for AVBR, CBR.\n",
				FILE_TAG, task->coreIdx, task->instIdx,
				task->releasing, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

// Need to hold lock before calling this function
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskSetMjpegRateControlConfig(MCTaskContext * task,
				  const mc_rate_control_params_t * params,
				  ComponentImpl * comp, Int32 width, Int32 height)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (params->mode != MC_AV_RC_MODE_MJPEGFIXQP) {
		VLOG(ERR, "%s[core%02d]%02d Mjpeg only support rc mode %d.\n",
			FILE_TAG, task->coreIdx, task->instIdx, MC_AV_RC_MODE_MJPEGFIXQP);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		return ret;
	}

	ret = mc_video_check_rate_control_params(params, width, height,
			task->product_id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.jpgEncConfig.rc_params = *params;
		} else if ((comp != NULL) &&
			(task->config.jpgEncConfig.rc_params.mode == params->mode)) {
			ret = mc_video_check_rate_control_undymaic_params(params,
				&task->config.jpgEncConfig.rc_params);
			if (ret != 0) {
				return ret;
			}
			if (ComponentSetParameter(NULL, comp, SET_PARAM_RATE_CONTROL_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_RATE_CONTROL_PARAMS,
					&(task->config.jpgEncConfig.rc_params));
				task->config.videoEncConfig.codec_ctx.video_enc_params.rc_params =
					task->config.jpgEncConfig.rc_params;
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set mjpeg rateControl for task state"
				"(taskState=%d, unchangable mode=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				task->config.jpgEncConfig.rc_params.mode, params->mode);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetDeblkFilterConfig(MCTaskContext * task,
			const mc_video_deblk_filter_params_t * params,
			ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_deblkFilter_params(params, id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.deblk_filter = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_DEBLK_FILTER_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_DEBLK_FILTER_PARAMS,
					&(task->config.videoEncConfig.deblk_filter));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set deblkFilter for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;

}

// Need to hold lock before calling this function
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetSAOConfig(MCTaskContext * task,
			const mc_h265_sao_params_t * params,
			ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_sao_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.sao_params = *params;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set sao for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetEntropyConfig(MCTaskContext * task,
			const mc_h264_entropy_params_t * params,
			ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->product_id == PRODUCT_ID_420) {
		VLOG(ERR, "%s[core%02d]%02d Unsupported entropy for current product.\n", FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	}
	ret = mc_video_check_entropy_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.entropy_params = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_ENTROPY_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_ENTROPY_PARAMS,
					&(task->config.videoEncConfig.entropy_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set entropy for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetVUIConfig(MCTaskContext * task,
			const mc_video_vui_params_t * params,
			ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_VUI_params(params, id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.vui_params = *params;
		} else if (task->product_id == PRODUCT_ID_420) {
			VLOG(ERR, "%s[core%02d]%02d Unsupported dynamic vui for current product.\n",
				FILE_TAG, task->coreIdx, task->instIdx);
			ret = HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_VUI_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_VUI_PARAMS,
					&(task->config.videoEncConfig.vui_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set vui for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskSetVUITimingConfig(MCTaskContext * task,
				const mc_video_vui_timing_params_t * params,
				ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;
	uint32_t tmp;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_VUITiming_params(params, id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			if (MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H264) {
				mc_video_vui_params_t *vui =
					&task->config.videoEncConfig.vui_params;
				mc_video_vui_timing_params_t *vuiTiming =
					&task->config.videoEncConfig.vui_timing;
				vui->h264_vui.vui_timing_info_present_flag = 1;
				vui->h264_vui.vui_num_units_in_tick =
					params->h264_timing.vui_num_units_in_tick;
				vuiTiming->h264_timing.vui_num_units_in_tick =
					params->h264_timing.vui_num_units_in_tick;
				vui->h264_vui.vui_time_scale =
					params->h264_timing.vui_time_scale;
				vuiTiming->h264_timing.vui_time_scale =
					params->h264_timing.vui_time_scale;
				vui->h264_vui.vui_fixed_frame_rate_flag =
					(hb_u8)params->h264_timing.fixed_frame_rate_flag;
				vuiTiming->h264_timing.fixed_frame_rate_flag =
					params->h264_timing.fixed_frame_rate_flag;
			} else {
				task->config.videoEncConfig.vui_timing = *params;
			}
			tmp = (uint32_t)task->config.videoEncConfig.configure_params_flag |
				(uint32_t)ENC_CONFIG_VUI_TIMING;
			task->config.videoEncConfig.configure_params_flag = (int32_t)tmp;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set vuiTiming for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetSliceConfig(MCTaskContext * task,
			const mc_video_slice_params_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			int32_t width, int32_t height)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_slice_params(params, id, width, height);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.slice_params = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_SLICE_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_SLICE_PARAMS,
					&(task->config.videoEncConfig.slice_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set slice for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskInsertUserData(MCTaskContext * task,
				const mc_external_user_data_info_t * params,
				ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_userdata_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			hb_u32 i = 0U;
			hb_u32 num = (hb_u32)sizeof(task->config.videoEncConfig.external_user_data)/
				(hb_u32)sizeof(task->config.videoEncConfig.external_user_data[0]);
			mc_external_user_data_info_t *info =
				task->config.videoEncConfig.external_user_data;
			for (i=0; i<num; i++) {
				if (info[i].user_data_valid == FALSE) {
					info[i].user_data_valid = TRUE;
					info[i].virt_addr = params->virt_addr;
					info[i].size = params->size;
					break;
				}
			}
			if (i == num) {
				VLOG(ERR, "%s[core%02d]%02d User data cache(%d) is full!\n", FILE_TAG, task->coreIdx, task->instIdx, num);
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			}
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_USER_DATA_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_INSERT_USER_DATA_PARAMS,
					task->config.videoEncConfig.external_user_data);
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to insert userdata for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskInsertJpegUserData(MCTaskContext * task,
			const mc_external_user_data_info_t * params,
			ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_userdata_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			hb_u32 i = 0U;
			hb_u32 num = (hb_u32)sizeof(task->config.jpgEncConfig.external_user_data)/
				(hb_u32)sizeof(task->config.jpgEncConfig.external_user_data[0]);
			mc_external_user_data_info_t *info =
				task->config.jpgEncConfig.external_user_data;
			for (i=0; i<num; i++) {
				if (info[i].user_data_valid == FALSE) {
					info[i].user_data_valid = TRUE;
					info[i].virt_addr = params->virt_addr;
					info[i].size = params->size;
					break;
				}
			}
			if (i == num) {
				VLOG(ERR, "%s[core%02d]%02d User data cache(%d) is full!\n", FILE_TAG, task->coreIdx, task->instIdx, num);
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			}
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_USER_DATA_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02s
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_INSERT_USER_DATA_PARAMS,
					task->config.jpgEncConfig.external_user_data);
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to insert jpeg userdata for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskRequestIdr(MCTaskContext * task, ComponentImpl * comp,
			media_codec_id_t id)
{
	Int32 ret = 0;
	mc_video_force_pic_type_t params = { 1U, FORCE_PIC_TYPE_IDR };

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_forcePicType_params(&params, id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.force_pic_type = params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_FORCE_PIC_TYPE_PARAMS,
				(void *)&params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_FORCE_PIC_TYPE_PARAMS,
					&(task->config.videoEncConfig.force_pic_type));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to request idr for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskEnableIdr(MCTaskContext * task, const hb_s32 *params,
		ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((*params != 0) && (*params != 1)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid params %d! Should be [%d, %d].\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__, *params, FALSE, TRUE);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
		task->config.videoEncConfig.enable_idr = *params;
	} else if (comp != NULL) {
		if (ComponentSetParameter(NULL, comp, SET_PARAM_ENABLE_IDR_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
			ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
		} else {
			ComponentGetParameter(NULL, comp, GET_PARAM_ENABLE_IDR_PARAMS,
				&(task->config.videoEncConfig.enable_idr));
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to enable idr for task state"
			"(taskState=%d).\n",
			FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskRequestIdrHeader(MCTaskContext * task,
		const hb_u32 *force_header, ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (force_header == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL force_header ptr!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_forceIdrHeader_params(*force_header);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.force_idr_header = *force_header;
		} else if (task->product_id == PRODUCT_ID_420) {
			VLOG(ERR, "%s Unsupported dynamic request idr header for current "
				"product.\n", FILE_TAG);
			ret = HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_FORCE_IDR_HEADER_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)force_header) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_FORCE_IDR_HEADER_PARAMS,
					&(task->config.videoEncConfig.force_idr_header));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to request idr header for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSkipPic(MCTaskContext * task, ComponentImpl * comp,
			const hb_s32 *pic_index, hb_u32 fbcount)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (pic_index == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL pic_index ptr!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if ((*pic_index < 0) || (*pic_index >= (int32_t)fbcount)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid params %d! Should be (%d, %d).\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__, *pic_index, 0, fbcount);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.skip_pic.skip_pic_enable = 1;
			task->config.videoEncConfig.skip_pic.src_idx = *pic_index;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_SKIP_PIC_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)pic_index) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_SKIP_PIC_PARAMS,
					&(task->config.videoEncConfig.skip_pic));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to skip pic for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSet3DNRConfig(MCTaskContext * task,
			const mc_video_3dnr_enc_params_t * params,
			ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->product_id == PRODUCT_ID_420) {
		VLOG(ERR, "%s[core%02d]%02d Unsupported noise reduction for current product.\n",
			FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	}

	ret = mc_video_check_3dnr_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.noise_rd = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_3DNR_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_3DNR_PARAMS,
					&(task->config.videoEncConfig.noise_rd));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set 3dnr for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetSmartBgConfig(MCTaskContext * task,
			const mc_video_smart_bg_enc_params_t * params,
			ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->product_id == PRODUCT_ID_420) {
		VLOG(ERR, "%s[core%02d]%02d Unsupported smart bg for current product.\n",
			FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	}

	ret = mc_video_check_smartBG_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.smart_bg = *params;
		} else if ((comp != NULL) &&
			(task->config.videoEncConfig.smart_bg.bg_detect_enable == params->bg_detect_enable)) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_SMART_BG_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_SMART_BG_PARAMS,
					&(task->config.videoEncConfig.smart_bg));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set smart bg for task state"
				"(taskState=%d, unchangable bg_detect_enable=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				task->config.videoEncConfig.smart_bg.bg_detect_enable,
				params->bg_detect_enable);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetMonochromaConfig(MCTaskContext * task,
			const mc_video_monochroma_params_t * params,
			ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_monochroma_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.monochroma = *params;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set monochroma for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskSetPredUnitConfig(MCTaskContext * task,
			const mc_video_pred_unit_params_t * params,
			ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;
	mc_video_pred_unit_params_t *predUnit;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_predUnit_params(params, id);
	if (ret == 0) {
		predUnit = &task->config.videoEncConfig.pred_unit;
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			*predUnit = *params;
			if ((task->product_id == PRODUCT_ID_420) && (MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H265) &&
				(predUnit->h265_pred_unit.strong_intra_smoothing_enabled_flag == 1U)) {
				VLOG(ERR, "%s[core%02d]%02d Invalid strong_intra_smoothing_enabled_flag(%d). Should be %d.\n",
					FILE_TAG, task->coreIdx, task->instIdx, predUnit->h265_pred_unit.strong_intra_smoothing_enabled_flag, 0);
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
		} else if ((comp != NULL) && ((MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H264) ||
			(predUnit->h265_pred_unit.strong_intra_smoothing_enabled_flag ==
			params->h265_pred_unit.strong_intra_smoothing_enabled_flag))) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_PRED_UNIT_PARAMS,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
					(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_PRED_UNIT_PARAMS, predUnit);
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set predunit for task state"
				"(taskState=%d, unchangable strong_intra_smoothing_enabled_flag=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				predUnit->h265_pred_unit.strong_intra_smoothing_enabled_flag,
				params->h265_pred_unit.strong_intra_smoothing_enabled_flag);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskSetTransformConfig(MCTaskContext * task,
			const mc_video_transform_params_t * params,
			ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;
	mc_video_transform_params_t *transform_params;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_transform_params(params, id, (int32_t)task->product_id);
	if (ret == 0) {
		transform_params = &task->config.videoEncConfig.transform_params;
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			*transform_params = *params;
		} else if ((comp != NULL) && (((MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H264) &&
			(transform_params->h264_transform.user_scaling_list_enable ==
			params->h264_transform.user_scaling_list_enable)) ||
			((MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H265) &&
			(transform_params->h265_transform.user_scaling_list_enable ==
			params->h265_transform.user_scaling_list_enable)))) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_TRANSFORM_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_TRANSFORM_PARAMS, transform_params);
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set transform for task state"
				"(taskState=%d, unchangable user_scaling_list_enable=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				(MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H265 ?
				transform_params->h265_transform.user_scaling_list_enable :
				transform_params->h264_transform.user_scaling_list_enable),
				(MCTaskGetCodecTypeBase(id) == MEDIA_CODEC_ID_H265 ?
				params->h265_transform.user_scaling_list_enable :
				params->h264_transform.user_scaling_list_enable));
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetROIConfig(MCTaskContext * task,
			const mc_video_roi_params_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			Int32 width, Int32 height)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_roi_params(params, id, width, height);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.roi_mode = ROI_CTU_ROI_QP_MODE;
			task->config.videoEncConfig.roi_params = *params;
		} else if ((comp != NULL) &&
			(task->config.videoEncConfig.roi_params.roi_enable == params->roi_enable) &&
			(task->config.videoEncConfig.roi_mode == ROI_CTU_ROI_QP_MODE)) {
			if (ComponentSetParameter (NULL, comp, SET_PARAM_ROI_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_ROI_PARAMS,
					&(task->config.videoEncConfig.roi_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set roi for task state"
				"(taskState=%d, unchangable roi_enable=(%d->%d), roi_mode=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				task->config.videoEncConfig.roi_params.roi_enable,
				params->roi_enable, task->config.videoEncConfig.roi_mode);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetROIAvgQPConfig(MCTaskContext * task,
			const hb_u32 * params, ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_roi_avgQP_params(params, task->product_id);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.roi_avg_qp = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_ROI_AVGQP_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_ROI_AVGQP_PARAMS,
					&(task->config.videoEncConfig.roi_avg_qp));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set roi avg qp for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskSetROIConfigEx(MCTaskContext * task,
			const mc_video_roi_params_ex_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			Int32 width, Int32 height)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->product_id != PRODUCT_ID_420) {
		VLOG(ERR, "%s[core%02d]%02d Unsupported roi ex for current product.\n",
			FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	}

	ret = mc_video_check_roi_params_ex(params, id, width, height);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.roi_mode = params->roi_mode;
			task->config.videoEncConfig.roi_ex_mode = params->roi_mode;
			task->config.videoEncConfig.roi_params_ex[params->roi_idx] = *params;
		} else if ((comp != NULL) &&
			(task->config.videoEncConfig.roi_mode == params->roi_mode)) {
			task->config.videoEncConfig.roi_ex_mode = params->roi_mode;
			if (ComponentSetParameter(NULL, comp, SET_PARAM_ROI_PARAMS_EX,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_ROI_PARAMS_EX,
					&(task->config.videoEncConfig.roi_params_ex[params->roi_idx]));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set roi config ex for task state"
				"(taskState=%d, unchangable roi_mode=(%d->%d)).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState,
				task->config.videoEncConfig.roi_mode,
				params->roi_mode);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetModeDecisionConfig(MCTaskContext * task,
			const mc_video_mode_decision_params_t * params, ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->product_id == PRODUCT_ID_420) {
		VLOG(ERR, "%s[core%02d]%02d Unsupported mode decision for current product.\n",
			FILE_TAG, task->coreIdx, task->instIdx);
		return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
	}

	ret = mc_video_check_modeDecision_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.mode_decision = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_MODE_DECISION_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_MODE_DECISION_PARAMS,
					&(task->config.videoEncConfig.mode_decision));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set mode decision for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetEncodeModeConfig(MCTaskContext * task,
		hb_s32 params, ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_encodeMode_params(params);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.videoEncConfig.encode_mode = params;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set encode mode for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetMJPEGSliceConfig(MCTaskContext * task,
			const mc_video_slice_params_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			Int32 width, Int32 height)
{
	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

#ifdef J6
	VLOG(ERR, "%s[core%02d]%02d Unsupported Slice for current product.\n",
		FILE_TAG, task->coreIdx, task->instIdx);
	return HB_MEDIA_ERR_UNSUPPORTED_FEATURE;
#else

	int32_t ret = mc_video_check_mjpeg_slice_params(params, id, width, height);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.jpgEncConfig.slice_params = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_SLICE_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_SLICE_PARAMS,
					&(task->config.jpgEncConfig.slice_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set mjpeg slice for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetMJPEGConfig(MCTaskContext * task,
			const mc_mjpeg_enc_params_t * params,
			ComponentImpl * comp, Int32 width, Int32 height)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = mc_video_check_mjpeg_params(params, width, height);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.jpgEncConfig.mjpeg_params = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_MJPEG_ENC_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_MJPEG_ENC_PARAMS,
					&(task->config.jpgEncConfig.mjpeg_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set mjpeg for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetJPEGConfig(MCTaskContext * task,
			   const mc_jpeg_enc_params_t * params,
			   ComponentImpl * comp, mc_video_codec_enc_params_t *encParam)
{
	Int32 ret = 0;
	JpgEncConfig config;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if ((params == NULL) || (encParam == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid params %p or encParam %p!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__, params, encParam);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(&config, 0x00, sizeof(config));
	ret = mc_video_get_internal_format(&config, encParam);
	if (ret != 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to get interal format(ret=%d).", FILE_TAG, task->coreIdx, task->instIdx, ret);
		return ret;
	}
	ret = mc_video_check_jpeg_params(params, encParam->width,
			encParam->height, config.sourceSubsample,
			encParam->rot_degree);
	if (ret == 0) {
		if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
			task->config.jpgEncConfig.jpeg_params = *params;
		} else if (comp != NULL) {
			if (ComponentSetParameter(NULL, comp, SET_PARAM_JPEG_ENC_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_PARAMS_SET_FAILURE;
			} else {
				ComponentGetParameter(NULL, comp, GET_PARAM_JPEG_ENC_PARAMS,
					&(task->config.jpgEncConfig.jpeg_params));
			}
		} else {
			VLOG(ERR, "%s[core%02d]%02d Unable to set jpeg for task state"
				"(taskState=%d).\n",
				FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskSetCameraInfo(MCTaskContext * task,
		const mc_video_cam_info_t *params, ComponentImpl * comp)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
		task->config.videoEncConfig.cam_info = *params;
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to set camera info for task state"
			"(taskState=%d).\n",
			FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
hb_s32 MCTaskOpenFdLocked(MCTaskContext * task, media_codec_id_t id,
		Int32 * fd)
{
	Int32 ret = 0;
	RetCode vpuRet = RETCODE_SUCCESS;
	JpgRet jpuRet = JPG_RET_SUCCESS;
	MCAppType type = MC_APP_NONE;
	Uint32 i;
	ComponentImpl *comp = NULL;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (fd == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL fd ptr!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	type = MCTaskGetAppType(id);
	if (type <= MC_APP_NONE || type >= MC_APP_TYPE_TOTAL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid app type %d.\n", FILE_TAG, task->coreIdx, task->instIdx, type);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_ERROR)) {
		switch (task->type) {
		case MC_APP_VIDEO:
			if (task->pollFd == -1) {
				vpuRet = VPU_OpenPollFd((uint32_t)task->coreIdx, task->instIdx,
							(int32_t)VPU_EVENT_NONE, fd);
				if (vpuRet != RETCODE_SUCCESS) {
					ret = HB_MEDIA_ERR_CODEC_OPEN_FAIL;
				} else {
					for (i = 0; i < task->numComponents; i++) {
						//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						comp = (ComponentImpl *) task->componentList[i];
						if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
							ComponentSignalUserFd(comp, *fd);
							break;
						}
					}
					if (i == task->numComponents) {
						task->pollFd = *fd;
					}
				}
			} else {
				*fd = task->pollFd;
			}
			break;
		case MC_APP_JPEG:
			if (task->pollFd == -1) {
				jpuRet = JPU_OpenPollFd((Uint32)task->coreIdx, task->instIdx, (int32_t)JPU_EVENT_NONE, fd);
				if (jpuRet != JPG_RET_SUCCESS) {
					ret = HB_MEDIA_ERR_CODEC_OPEN_FAIL;
				} else {
					for (i = 0; i < task->numComponents; i++) {
						//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						comp = (ComponentImpl *) task->componentList[i];
						if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
							ComponentSignalUserFd(comp, *fd);
							break;
						}
					}
					if (i == task->numComponents) {
						task->pollFd = *fd;
					}
				}
			} else {
				*fd = task->pollFd;
			}
			break;
		case MC_APP_AUDIO:
		default:
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			break;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to open fd for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskCloseFdLocked(MCTaskContext * task, media_codec_id_t id,
		Int32 fd)
{
	Int32 ret = 0;
	RetCode vpuRet = RETCODE_SUCCESS;
	JpgRet jpgRet = JPG_RET_SUCCESS;
	MCAppType type = MC_APP_NONE;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (fd <= 0) {
		VLOG(ERR, "%s[core%02d]%02d Invalid fd %d.\n", FILE_TAG, task->coreIdx, task->instIdx, fd);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	type = MCTaskGetAppType(id);
	if (type <= MC_APP_NONE || type >= MC_APP_TYPE_TOTAL) {
		VLOG(ERR, "%s[core%02d]%02d Invalid app type %d.\n", FILE_TAG, task->coreIdx, task->instIdx, type);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED)) {
		switch (task->type) {
		case MC_APP_VIDEO:
			if (task->pollFd == fd) {
				vpuRet = VPU_ClosePollFd((uint32_t)task->coreIdx, fd);
				if (vpuRet != RETCODE_SUCCESS) {
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
				} else {
					task->pollFd = -1;
				}
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case MC_APP_JPEG:
			if (task->pollFd == fd) {
				jpgRet = JPU_ClosePollFd((Uint32)task->coreIdx, fd);
				if (jpgRet != JPG_RET_SUCCESS) {
					ret = HB_MEDIA_ERR_INVALID_PARAMS;
				} else {
					task->pollFd = -1;
				}
			} else {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
			break;
		case MC_APP_AUDIO:
		default:
			ret = HB_MEDIA_ERR_INVALID_PARAMS;
			break;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to close fd for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 MCTaskSetErrorStateLocked(MCTaskContext * task, hb_s32 err)
{
	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->stateLock);
	if ((task->releasing == FALSE) &&
		(task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_ERROR)) {
		task->taskState = MEDIA_CODEC_STATE_ERROR;
		task->error = err;
	}
	osal_mutex_unlock(task->stateLock);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
hb_s32 MCTaskGetUserData(MCTaskContext * task,
			mc_user_data_buffer_t * params, hb_s32 timeout)
{
	Uint32 filterCompIndex;
	ComponentImpl *comp = NULL;
	struct timespec monotime;
	Int32 pthreadRet, ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_memset(params, 0x00, sizeof(*params));
	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) && (task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->taskState != MEDIA_CODEC_STATE_INITIALIZED) &&
		(task->type == MC_APP_VIDEO) && (task->isEncoder == FALSE)) {
		for (filterCompIndex = 0; filterCompIndex < task->numComponents;
			filterCompIndex++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[filterCompIndex];
			if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
				break;
			}
		}
		if (filterCompIndex == task->numComponents) {
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> Fail to find filter component.\n",
				FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
			comp = NULL;
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_PARAMS_GET_FAILURE;
		}

		if ((comp != NULL) && (comp->terminate == TRUE)) {
			VLOG(ERR, "%s[core%02d]%02d The component %s has been teminated.\n",
				FILE_TAG, task->coreIdx, task->instIdx, comp->name);
			osal_mutex_unlock(task->mutexLock);
			return HB_MEDIA_ERR_PARAMS_GET_FAILURE;
		}

		if (timeout > 0) {
			clock_gettime(CLOCK_MONOTONIC, &monotime);
			monotime.tv_sec += (int64_t)timeout / (int64_t)1000;
			monotime.tv_nsec += ((int64_t)timeout % (int64_t)1000) * (int64_t)1000 * (int64_t)1000;
			if (monotime.tv_nsec > 1000000000) {
				monotime.tv_sec += 1;
				monotime.tv_nsec -= 1000000000;
			}
		}
		while ((CNM_COMPONENT_PARAM_SUCCESS != ComponentGetParameter(NULL,
				comp, GET_PARAM_USER_DATA_PARAMS, (void *)params)) &&
				(comp->terminate == FALSE) && (timeout != 0)) {
			if (timeout < 0) {
				pthreadRet = pthread_cond_wait(&task->userDataCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) task->mutexLock);
			} else {
				pthreadRet = pthread_cond_timedwait(&task->userDataCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) task->mutexLock, &monotime);
			}
			// Needs to get the component again
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			comp = (ComponentImpl *) task->componentList[filterCompIndex];
			if ((pthreadRet != 0) || (comp == NULL)) {
				//VLOG(ERR,
				//     "%s There is wrong during dequeuing output buffer.(errno=%d)\n",
				//     FILE_TAG, pthreadRet);
				break;
			}
		}
		if (params->user_data_valid == FALSE) {
			if (comp == NULL || comp->terminate != FALSE) {
				VLOG(ERR, "%s[core%02d]%02d %s The component has been terminated!\n",
					FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__);
				ret = HB_MEDIA_ERR_UNKNOWN;
			} else if (timeout != 0) {
				//VLOG(ERR,
				//     "%s Dequeue output buffer timed out!\n",
				//     FILE_TAG);
				ret = HB_MEDIA_ERR_WAIT_TIMEOUT;
			} else {
				VLOG(ERR, "%s[core%02d]%02d Component %s isn't ready! Please wait for a moment.\n",
					FILE_TAG, task->coreIdx, task->instIdx, comp->name);
				ret = HB_MEDIA_ERR_UNKNOWN;
			}
		} else {
			ret = 0;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to get userdata for task state"
			"(Releasing=%d, taskState=%d, type=%d, isEncoder=%d).\n",
			FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState,
			task->type, task->isEncoder);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 MCTaskReleaseUserData(MCTaskContext * task,
			const mc_user_data_buffer_t * params)
{
	Uint32 i;
	Int32 ret = 0;
	ComponentImpl *comp = NULL;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) && (task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED) &&
		(task->type == MC_APP_VIDEO) &&
		(task->isEncoder == FALSE)) {
		for (i = 0; i < task->numComponents; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
			comp = (ComponentImpl *) task->componentList[i];
			if (comp->type == CNM_COMPONENT_TYPE_FILTER) {
				break;
			}
		}
		if (i == task->numComponents) {
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> Fail to find filter component.\n",
				FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
			comp = NULL;
		}

		if (comp != NULL) {
			if (ComponentGetParameter(NULL, comp, GET_PARAM_FREE_USER_DATA_PARAMS,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
				(void *)params) != CNM_COMPONENT_PARAM_SUCCESS) {
				ret = HB_MEDIA_ERR_INVALID_PARAMS;
			}
		} else {
			ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to release userdata for task state"
			"(Releasing=%d, taskState=%d, type=%d, isEncoder=%d).\n",
			FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState,
			task->type, task->isEncoder);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hb_s32 MCTaskEnableExpHeader(MCTaskContext * task, const hb_s32 *params,
		ComponentImpl * comp, media_codec_id_t id)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (params == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL params!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((*params != 0) && (*params != 1)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid params %d! Should be [%d, %d].\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__, *params, FALSE, TRUE);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((task->taskState == MEDIA_CODEC_STATE_INITIALIZED) && (comp == NULL)) {
		task->config.videoEncConfig.explicit_header = *params;
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to enable expheader for task state"
			"(taskState=%d).\n",
			FILE_TAG, task->coreIdx, task->instIdx, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	return ret;
}

hb_s32 MCTaskSetStatusLocked(MCTaskContext * task,
		media_codec_context_t * context,
		mc_user_status_t * status)
{
	Int32 ret = 0;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (status == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL status!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (context == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL context!\n",
			FILE_TAG, task->coreIdx, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	if ((task->releasing == FALSE) && (task->taskState != MEDIA_CODEC_STATE_UNINITIALIZED)) {
		osal_mutex_lock(task->statusLock);
		task->userStatus = *status;
		task->userStatusEnable = TRUE;
		osal_mutex_unlock(task->statusLock);
	} else {
		VLOG(ERR, "%s[core%02d]%02d Unable to set status for task state"
			"(Releasing=%d, taskState=%d).\n", FILE_TAG, task->coreIdx, task->instIdx,
			task->releasing, task->taskState);
		ret = HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}
