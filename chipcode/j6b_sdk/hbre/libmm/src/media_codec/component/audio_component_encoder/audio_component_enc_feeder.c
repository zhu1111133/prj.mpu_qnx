/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "main_helper.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[AudioFrameFeeder]"

typedef struct {
	Int32 instIdx;
	BOOL fbAllocated;
	vpu_buffer_t *pFbSrcMem;
	Uint32 frameSize;
	BOOL last;
	Int32 feedingNum;
	Uint32 numBuffers;
	Int32 fd;
	mc_audio_codec_enc_params_t encParam;
} AudioEncFeederContext;

static CNMComponentParamRet AudioEncGetParamFrameFeeder(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (data == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (ctx->fbAllocated == FALSE) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_YUVFEEDER_FRAME_BUF:
		data = (void *)ctx->pFbSrcMem;
		break;
	default:
		VLOG(INFO, "%s%02d CommandType not support:%d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return paramRet;
}

static CNMComponentParamRet AudioEncSetParamFrameFeeder(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;

	switch (commandType) {
	default:
		VLOG(ERR, "%s%02d Unknown SetParameterCMD Type : %d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_FAILURE;
		break;
	}

	return paramRet;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncPrepareFrameFeeder(ComponentImpl * com, BOOL * done)
{
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_FAILURE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *)com->context;
	BOOL success;
	Uint32 i, j;
	Int32 ret = 0;
	Queue *srcQ, *tempQ;
	PortContainerAudio *out;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (done == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL done.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	*done = FALSE;

	paramRet = ComponentGetParameter(com, com->sinkPort.connectedComponent,
				GET_PARAM_ENC_FRAME_BUF_SIZE, &ctx->frameSize);
	if (ComponentParamReturnTest(paramRet, &success) == FALSE) {
		return success;
	}

	ctx->encParam.frame_size = (hb_s32)ctx->frameSize;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pFbSrcMem = (vpu_buffer_t *) osal_malloc(ctx->numBuffers * sizeof(vpu_buffer_t));
	if (ctx->pFbSrcMem == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate frame buffer room.\n", FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	osal_memset((void *)ctx->pFbSrcMem, 0x00, ctx->numBuffers * sizeof(vpu_buffer_t));

	for (i = 0; i < ctx->numBuffers; i++) {
		ctx->pFbSrcMem[i].size = (Uint32)ctx->encParam.frame_size;
#ifdef ENABLE_AUDIO_ION
		ret = AllocateIonMemory(ctx->fd, &ctx->pFbSrcMem[i],
			(AUDIO_ION_FLAG << 16) | ENC_WORK, 0);
#else
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ctx->pFbSrcMem[i].virt_addr = (Uint64)osal_malloc(ctx->pFbSrcMem[i].size);
#endif
		if ((ret != 0) || (ctx->pFbSrcMem[i].virt_addr == 0U)) {
			VLOG(ERR, "%s%02d Fail to allocate audio feeder buffer.\n", FILE_TAG, ctx->instIdx);
			for (j = 0; j < i; j++) {
#ifdef ENABLE_AUDIO_ION
				ReleaseIonMemory(ctx->fd, &ctx->pFbSrcMem[j]);
#else
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				osal_free((void *)ctx->pFbSrcMem[j].virt_addr);
#endif
				osal_memset(&ctx->pFbSrcMem[j], 0x00, sizeof(vpu_buffer_t));
			}
			osal_free(ctx->pFbSrcMem);
			ctx->pFbSrcMem = NULL;
			return FALSE;
		}
	}

	srcQ = com->sinkPort.inputQ;
	tempQ = Queue_Copy(NULL, srcQ);

	// Flush all data.
	Queue_Flush(srcQ);

	for (i = 0; i < ctx->numBuffers; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		out = (PortContainerAudio *) Queue_Dequeue(tempQ);
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		out->buf = ctx->pFbSrcMem[i];
		Queue_Enqueue(srcQ, (void *)out);
	}
	Queue_Destroy(tempQ);

	ctx->fbAllocated = TRUE;

	*done = TRUE;

	VLOG(TRACE, "%s%02d Success to prepare %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncExecuteFrameFeeder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *) com->context;
	PortContainerAudio *sinkData = (PortContainerAudio *) out;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (sinkData == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL out data.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	out->reuse = FALSE;

	if (ctx->last) {
		VLOG(INFO, "%s%02d Component %s gets last frame!\n", FILE_TAG, ctx->instIdx, com->name);
		out->reuse = FALSE;
		sinkData->size = 0;
		sinkData->last = TRUE;
		sinkData->consumed = TRUE;
		return TRUE;
	}

	ctx->feedingNum++;
	out->ownedByClient = TRUE;

	return TRUE;
}

/* code review E1: No need to return value */
static void AudioEncReleaseFrameFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *)com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->pFbSrcMem != NULL)) {
		for (i = 0; i < ctx->numBuffers; i++) {
			if (ctx->pFbSrcMem[i].size != 0U) {
#ifdef ENABLE_AUDIO_ION
				ReleaseIonMemory(ctx->fd, &ctx->pFbSrcMem[i]);
#else
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				osal_free((void *)ctx->pFbSrcMem[i].virt_addr);
#endif
			}
			osal_memset(&ctx->pFbSrcMem[i], 0x00, sizeof(vpu_buffer_t));
		}
	}
}

static BOOL AudioEncDestroyFrameFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *)com->context;

	if (ctx != NULL) {
		if (ctx->pFbSrcMem != NULL) {
			osal_free(ctx->pFbSrcMem);
		}

#ifdef ENABLE_AUDIO_ION
		if (ctx->fd > 0) {
			ion_close(ctx->fd);
		}
#endif
		VLOG(TRACE, "%s%02d Success to destroy %s.\n", FILE_TAG, ctx->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component AudioEncCreateFrameFeeder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	AudioEncFeederContext *ctx;

	if (componentParam == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (AudioEncFeederContext *)osal_malloc(sizeof(AudioEncFeederContext));
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate AudioEncFeederContext.\n", FILE_TAG, com->instIdx);
		return NULL;
	}

	osal_memset((void *)ctx, 0x00, sizeof(AudioEncFeederContext));
#ifdef ENABLE_AUDIO_ION
	ctx->fd = ion_open();
	if (ctx->fd <= 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to open ion device.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		osal_free(ctx);
		return NULL;
	}
#endif

	ctx->fbAllocated = FALSE;
	ctx->encParam = componentParam->audioEncParam;
	ctx->numBuffers = (Uint32)ctx->encParam.frame_buf_count;
	ctx->instIdx = com->instIdx;

	com->numSinkPortQueue = ctx->numBuffers;
	com->context = ctx;

	VLOG(TRACE, "%s%02d Success to create %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncGetFrameBufInfo(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *)com->context;
	PortContainerAudio *sinkData = (PortContainerAudio *)data;;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (sinkData == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}


	osal_memset(buffer, 0x00, sizeof(media_codec_buffer_t));
	buffer->type = MC_AUDIO_FRAME_BUFFER;
	buffer->aframe_buf.phy_ptr = sinkData->buf.phys_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->aframe_buf.vir_ptr = (uint8_t *)sinkData->buf.virt_addr;
	buffer->aframe_buf.size = sinkData->buf.size;
	buffer->aframe_buf.sample_fmt = ctx->encParam.sample_fmt;
	buffer->aframe_buf.sample_rate = ctx->encParam.sample_rate;
	buffer->aframe_buf.channel_layout = ctx->encParam.channel_layout;
	buffer->aframe_buf.pts = 0;
	buffer->aframe_buf.frame_end = FALSE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncCheckFrameBufValid(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *) com->context;
	PortContainerAudio *sinkData = (PortContainerAudio *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (sinkData == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	// TODO update
	if ((buffer->type == MC_AUDIO_FRAME_BUFFER) &&
		(buffer->aframe_buf.phy_ptr == sinkData->buf.phys_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->aframe_buf.vir_ptr == (uint8_t *)sinkData->buf.virt_addr) &&
		(buffer->aframe_buf.size <= sinkData->buf.size)) {
		// check the last frame
		if (buffer->aframe_buf.frame_end) {
			sinkData->last = TRUE;
			ctx->last = TRUE;
			VLOG(INFO, "%s%02d Component %s reaches the last frame.\n",
				FILE_TAG, ctx->instIdx, com->name);
		}
		// update the container size
		sinkData->pts = buffer->aframe_buf.pts;
		sinkData->size = buffer->aframe_buf.size;

		return TRUE;
	}

	VLOG(ERR, "%s%02d Invalid input buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, ctx->instIdx, buffer->type, buffer->aframe_buf.vir_ptr,
		buffer->aframe_buf.phy_ptr, buffer->aframe_buf.size, MC_VIDEO_FRAME_BUFFER,
		sinkData->buf.virt_addr, sinkData->buf.phys_addr, sinkData->buf.size);

	return FALSE;
}

static Uint32 AudioEncGetPortContainerSize(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncFeederContext *ctx = (AudioEncFeederContext *) com->context;;
	PortContainerAudio *inPort = (PortContainerAudio *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (inPort == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in == FALSE) {
		return 0;
	}

	return inPort->size;
}

ComponentImpl audioFrameFeederComponentImpl = {
	"audio_frame_feeder",
	NULL,
	{0,},
	{0,},
	(uint32_t)sizeof(PortContainerAudio),
	AUDIO_ENC_DEFAULT_FRAME_BUF_CNT,
	AudioEncCreateFrameFeeder,
	AudioEncGetParamFrameFeeder,
	AudioEncSetParamFrameFeeder,
	AudioEncPrepareFrameFeeder,
	AudioEncExecuteFrameFeeder,
	AudioEncReleaseFrameFeeder,
	AudioEncDestroyFrameFeeder,
	AudioEncGetFrameBufInfo,
	AudioEncCheckFrameBufValid,
	AudioEncGetPortContainerSize,
};
