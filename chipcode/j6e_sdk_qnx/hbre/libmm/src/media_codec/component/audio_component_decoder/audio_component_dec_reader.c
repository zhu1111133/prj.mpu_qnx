/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"
#define FILE_TAG "[AudioYUVRenderer]"

typedef struct {
	Int32 instIdx;
	vpu_buffer_t *pFbSrcMem;
	BOOL fbAllocated;
	Uint32 fbCount;
	Uint32 fbSize;
	Int32 fd;
	mc_audio_codec_dec_params_t decParam;
} AudioDecFrameReaderCtx;

static CNMComponentParamRet AudioDecGetParamFrameReader(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;
	ParamDecFB *allocFb;
	PortContainer *container;
	PortContainerAudioDec *srcData;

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
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		// This query command is sent from the comonponent core.
		// If input data are consumed in sequence, it should return TRUE through PortContainer::consumed.
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		container = (PortContainer *) data;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		srcData = (PortContainerAudioDec *) data;
		container->consumed = srcData->consumed;
		break;
	case GET_PARAM_RENDERER_FRAME_BUF:
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		allocFb = (ParamDecFB *) data;
		allocFb->bs = ctx->pFbSrcMem;
		allocFb->num = ctx->fbCount;
		break;
	default:
		VLOG(INFO, "%s%02d CommandType not support:%d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return paramRet;
}

static CNMComponentParamRet AudioDecSetParamFrameReader(ComponentImpl * from,
		ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;

	switch (commandType) {
	default:
		VLOG(ERR, "%s%02d Unknown SetParameterCMD Type : %d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_FAILURE;
		break;
	}

	return paramRet;
}

static BOOL AudioDecExecuteFrameReader(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	PortContainerAudioDec *sinkData = (PortContainerAudioDec *) in;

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

	sinkData->ownedByClient = TRUE;
	sinkData->reuse = FALSE;

	if (sinkData->last == TRUE) {
		// com->terminate = TRUE;
		VLOG(INFO, "%s%02d Component %s gets the last frame.\n", FILE_TAG, ctx->instIdx, com->name);
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioDecPrepareFrameReader(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	CNMComponentParamRet paramRet;
	Int32 ret = 0;
	Uint32 i, j;
	BOOL success;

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

	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	paramRet = ComponentGetParameter(com, com->srcPort.connectedComponent,
					GET_PARAM_DEC_FRAME_BUF_SIZE, &ctx->fbSize);
	if (ComponentParamReturnTest(paramRet, &success) == FALSE) {
		return success;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pFbSrcMem = (vpu_buffer_t *) osal_malloc(ctx->fbCount * sizeof(vpu_buffer_t));
	if (ctx->pFbSrcMem == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate frame buffer room.\n", FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	osal_memset((void *)ctx->pFbSrcMem, 0x00, ctx->fbCount * sizeof(vpu_buffer_t));

	for (i=0; i<ctx->fbCount; i++) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ctx->pFbSrcMem[i].size = ctx->fbSize*(Uint32)ctx->decParam.frame_cache_size;
#ifdef ENABLE_AUDIO_ION
		ret = AllocateIonMemory(ctx->fd, &ctx->pFbSrcMem[i],
			(AUDIO_ION_FLAG << 16) | ENC_WORK, 0);
#else
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ctx->pFbSrcMem[i].virt_addr = (Uint64)osal_malloc(
										ctx->pFbSrcMem[i].size);
#endif
		if ((ret != 0) || (ctx->pFbSrcMem[i].virt_addr == 0U)) {
			VLOG(ERR, "%s%02d Fail to allocate audio reader buffer.\n", FILE_TAG, ctx->instIdx);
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
	ctx->fbAllocated = TRUE;
	// Nothing to do
	*done = TRUE;

	VLOG(TRACE, "%s%02d Success to prepare %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void AudioDecReleaseFrameReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *)com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->pFbSrcMem != NULL)) {
		for (i = 0; i < ctx->fbCount; i++) {
			if (ctx->pFbSrcMem[i].size) {
#ifdef ENABLE_AUDIO_ION
				ReleaseIonMemory(ctx->fd, &ctx->pFbSrcMem[i]);
#else
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				osal_free((void *)ctx->pFbSrcMem[i].virt_addr);
#endif
				osal_memset(&ctx->pFbSrcMem[i], 0x00, sizeof(vpu_buffer_t));
			}
		}
	}
}

static BOOL AudioDecDestroyFrameReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *)com->context;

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
static Component AudioDecCreateFrameReader(ComponentImpl * com,
					mc_component_config * componentParam)
{
	AudioDecFrameReaderCtx *ctx;

	if (componentParam == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (AudioDecFrameReaderCtx *) osal_malloc(sizeof(AudioDecFrameReaderCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate AudioDecFrameReaderCtx.\n", FILE_TAG, com->instIdx);
		return NULL;
	}
	osal_memset(ctx, 0, sizeof(AudioDecFrameReaderCtx));

#ifdef ENABLE_AUDIO_ION
	ctx->fd = ion_open();
	if (ctx->fd <= 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to open ion device.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		osal_free(ctx);
		return NULL;
	}
#endif

	ctx->decParam = componentParam->audioDecParam;
	ctx->fbAllocated = FALSE;
	ctx->fbCount = (Uint32)ctx->decParam.frame_buf_count;
	ctx->fbSize = 0;
	com->context = ctx;
	com->numSinkPortQueue = ctx->fbCount;

	VLOG(TRACE, "%s%02d Success to create %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return (Component) com;
}

static BOOL AudioDecGetFrameBufInfoReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	PortContainerAudioDec *sinkData = (PortContainerAudioDec *) data;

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
	buffer->aframe_buf = sinkData->outInfo;

	if (extraInfo != NULL) {
		/*media_codec_output_buffer_info_t *bufInfo =
		    (media_codec_output_buffer_info_t *) extraInfo;
		mc_audio_output_frame_info_t *info =
		    &bufInfo->audio_frame_info;*/
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioDecCheckFrameBufValidReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	PortContainerAudioDec *sinkData = (PortContainerAudioDec *) data;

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

	if ((buffer->type == MC_AUDIO_FRAME_BUFFER) &&
		(buffer->aframe_buf.phy_ptr == sinkData->buf.phys_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->aframe_buf.vir_ptr == (uint8_t *)sinkData->buf.virt_addr) &&
		(buffer->aframe_buf.size <= sinkData->buf.size)) {
		return TRUE;
	}

	VLOG(INFO, "%s%02d Invalid output buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr =0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, ctx->instIdx, buffer->type, buffer->aframe_buf.vir_ptr,
		buffer->aframe_buf.phy_ptr, buffer->aframe_buf.size, MC_VIDEO_FRAME_BUFFER,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *)sinkData->buf.virt_addr, sinkData->buf.phys_addr,
		sinkData->buf.size);

	return FALSE;
}

static Uint32 AudioDecGetPortContainerSizeReader(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecFrameReaderCtx *ctx = (AudioDecFrameReaderCtx *) com->context;
	PortContainerAudioDec *outPort = (PortContainerAudioDec *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (outPort == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in != FALSE) {
		return 0;
	}

	return outPort->buf.size;
}

ComponentImpl audioFrameReaderComponentImpl = {
	"audio_frame_reader",
	NULL,
	{0,},
	{0,},
	(uint32_t)sizeof(PortContainerAudioDec),
	AUDIO_ENC_DEFAULT_FRAME_BUF_CNT,
	AudioDecCreateFrameReader,
	AudioDecGetParamFrameReader,
	AudioDecSetParamFrameReader,
	AudioDecPrepareFrameReader,
	AudioDecExecuteFrameReader,
	AudioDecReleaseFrameReader,
	AudioDecDestroyFrameReader,
	AudioDecGetFrameBufInfoReader,
	AudioDecCheckFrameBufValidReader,
	AudioDecGetPortContainerSizeReader,
};
