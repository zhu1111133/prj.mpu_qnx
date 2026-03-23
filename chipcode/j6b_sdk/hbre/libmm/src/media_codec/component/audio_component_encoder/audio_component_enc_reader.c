/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "main_helper.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[AudioStreamReader]"

#define AUDIO_ENCODER_EXTRA_SIZE 128

typedef struct {
	Int32 instIdx;
	BOOL bsAllocated;
	Uint32 streamBufCount;
	Uint32 streamBufSize;
	vpu_buffer_t *bsBuffer;
	Int32 fd;
	mc_audio_codec_enc_params_t encParam;
} AudioEncReaderCtx;

static CNMComponentParamRet AudioEncGetParamStreamReader(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;
	ParamEncBitstreamBuffer *buf;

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

	if (ctx->bsAllocated == FALSE) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		// do nothing
		break;
	case GET_PARAM_READER_BITSTREAM_BUF:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		buf = (ParamEncBitstreamBuffer *) data;
		buf->bs = ctx->bsBuffer;
		buf->num = ctx->streamBufCount;
		break;
	default:
		VLOG(INFO, "%s%02d CommandType not support:%d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return paramRet;
}

static CNMComponentParamRet AudioEncSetParamStreamReader(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;

	switch (commandType) {
	default:
		VLOG(ERR, "%s%02d Unknown SetParameterCMD Type : %d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_FAILURE;
		break;
	}

	return paramRet;
}

static BOOL AudioEncExecuteStreamReader(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;
	PortContainerAudio *sinkData = (PortContainerAudio *) in;
	BOOL success = TRUE;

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

	sinkData->reuse = FALSE;

	sinkData->ownedByClient = TRUE;
	if (sinkData->last) {
		//com->terminate = srcData->last;
		VLOG(INFO, "%s%02d Component %s gets the last stream.\n", FILE_TAG, ctx->instIdx, com->name);
	}

	return success;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncPrepareStreamReader(ComponentImpl * com, BOOL * done)
{
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_FAILURE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *)com->context;
	Uint32 i, j;
	BOOL success;
	Int32 ret = 0;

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

	// TODO fix the size
	paramRet = ComponentGetParameter(com, com->srcPort.connectedComponent,
					GET_PARAM_ENC_FRAME_BUF_SIZE, &ctx->streamBufSize);
	if (ComponentParamReturnTest(paramRet, &success) == FALSE) {
		return success;
	}

	ctx->streamBufSize += (uint32_t)AUDIO_ENCODER_EXTRA_SIZE;

	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->bsBuffer = (vpu_buffer_t *) osal_malloc(ctx->streamBufCount * sizeof(vpu_buffer_t));
	if (ctx->bsBuffer == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate frame buffer room.\n", FILE_TAG, ctx->instIdx);
		return FALSE;
	}

	osal_memset((void *)ctx->bsBuffer, 0x00, ctx->streamBufCount * sizeof(vpu_buffer_t));
	for (i = 0; i < ctx->streamBufCount; i++) {
		ctx->bsBuffer[i].size = ctx->streamBufSize;
#ifdef ENABLE_AUDIO_ION
		ret = AllocateIonMemory(ctx->fd, &ctx->bsBuffer[i],
			(AUDIO_ION_FLAG << 16) | ENC_WORK, 0);
#else
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ctx->bsBuffer[i].virt_addr = (Uint64)osal_malloc(ctx->bsBuffer[i].size);
#endif
		if ((ret != 0) || (ctx->bsBuffer[i].virt_addr <= 0U)) {
			VLOG(ERR, "%s%02d Fail to allocate audio reader buffer.\n", FILE_TAG, ctx->instIdx);
			for (j = 0; j < i; j++) {
#ifdef ENABLE_AUDIO_ION
				ReleaseIonMemory(ctx->fd, &ctx->bsBuffer[j]);
#else
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				osal_free((void *)ctx->bsBuffer[j].virt_addr);
#endif
				osal_memset(&ctx->bsBuffer[j], 0x00, sizeof(vpu_buffer_t));
			}
			osal_free(ctx->bsBuffer);
			ctx->bsBuffer = NULL;
			return FALSE;
		}
	}

	ctx->bsAllocated = TRUE;

	*done = TRUE;

	VLOG(TRACE, "%s%02d Success to prepare %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void AudioEncReleaseStreamReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *)com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->bsBuffer != NULL)) {
		for (i = 0; i < ctx->streamBufCount; i++) {
			if (ctx->bsBuffer[i].size) {
#ifdef ENABLE_AUDIO_ION
				ReleaseIonMemory(ctx->fd, &ctx->bsBuffer[i]);
#else
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				osal_free((void *)ctx->bsBuffer[i].virt_addr);
#endif
			}
			osal_memset(&ctx->bsBuffer[i], 0x00, sizeof(vpu_buffer_t));
		}
	}
}

static BOOL AudioEncDestroyStreamReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;

	if (ctx != NULL) {
		if (ctx->bsBuffer != NULL) {
			osal_free(ctx->bsBuffer);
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

static Component AudioEncCreateStreamReader(ComponentImpl * com,
					mc_component_config * componentParam)
{
	AudioEncReaderCtx *ctx;

	if (componentParam == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (AudioEncReaderCtx *)osal_malloc(sizeof(AudioEncReaderCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate AudioEncReaderCtx.\n", FILE_TAG, com->instIdx);
		return NULL;
	}

	osal_memset((void *)ctx, 0x00, sizeof(AudioEncReaderCtx));
#ifdef ENABLE_AUDIO_ION
	ctx->fd = ion_open();
	if (ctx->fd <= 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to open ion device.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		osal_free(ctx);
		return NULL;
	}
#endif

	ctx->bsAllocated = FALSE;
	ctx->encParam = componentParam->audioEncParam;
	ctx->streamBufCount = (Uint32)ctx->encParam.packet_count;

	com->context = ctx;
	com->numSinkPortQueue = ctx->streamBufCount;

	VLOG(TRACE, "%s%02d Success to create %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncGetStreamBufInfoReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;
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

	osal_memset(buffer, 0x00, sizeof(media_codec_buffer_t));
	buffer->type = MC_AUDIO_STREAM_BUFFER;
	buffer->astream_buf.phy_ptr = sinkData->buf.phys_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->astream_buf.vir_ptr = (uint8_t *) (sinkData->buf.virt_addr);
	// TODO update
	buffer->astream_buf.size = sinkData->size;
	buffer->astream_buf.pts = sinkData->pts;
	buffer->astream_buf.stream_end = sinkData->last;

	if (extraInfo != NULL) {
		/*media_codec_output_buffer_info_t *bufInfo =
		    (media_codec_output_buffer_info_t *) extraInfo;
		mc_audio_output_stream_info_t *info =
		    &bufInfo->audio_stream_info;*/
	}
	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioEncCheckStreamBufValidReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;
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
	if ((buffer->type == MC_AUDIO_STREAM_BUFFER) &&
		(buffer->astream_buf.phy_ptr == sinkData->buf.phys_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->astream_buf.vir_ptr == (uint8_t *) sinkData->buf.virt_addr) &&
		(buffer->astream_buf.size <= sinkData->buf.size)) {
		return TRUE;
	}

	VLOG(INFO, "%s%02d Invalid output buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, ctx->instIdx, buffer->type, buffer->astream_buf.vir_ptr,
		buffer->astream_buf.phy_ptr, buffer->astream_buf.size, MC_AUDIO_STREAM_BUFFER,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *)sinkData->buf.virt_addr, sinkData->buf.phys_addr,
		sinkData->buf.size);

	return FALSE;
}

static Uint32 AudioEncGetPortContainerSizeReader(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncReaderCtx *ctx = (AudioEncReaderCtx *) com->context;
	PortContainerAudio *outPort = (PortContainerAudio *) data;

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

	return outPort->size;
}

ComponentImpl audioStreamReaderComponentImpl = {
	"audio_stream_reader",
	NULL,
	{0,},
	{0,},
	(uint32_t)sizeof(PortContainerAudio),
	AUDIO_ENC_DEFAULT_PACKET_BUF_CNT,
	AudioEncCreateStreamReader,
	AudioEncGetParamStreamReader,
	AudioEncSetParamStreamReader,
	AudioEncPrepareStreamReader,
	AudioEncExecuteStreamReader,
	AudioEncReleaseStreamReader,
	AudioEncDestroyStreamReader,
	AudioEncGetStreamBufInfoReader,
	AudioEncCheckStreamBufValidReader,
	AudioEncGetPortContainerSizeReader,
};
