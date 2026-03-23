/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[AudioStreamFeeder]"

typedef struct {
	Int32 instIdx;
	BOOL bufAllocated;
	vpu_buffer_t *bsBuffer;
	Uint32 numBuffers;
	BOOL last;
	Int32 fd;
	mc_audio_codec_dec_params_t decParam;
} AudioDecStreamFeederCtx;

static CNMComponentParamRet AudioDecGetParamStreamFeeder(ComponentImpl * from,
		ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;
	ParamDecBitstreamBuffer *bsBuf;
	PortContainer *container;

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

	if (ctx->bufAllocated == FALSE) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		// This query command is sent from the comonponent core.
		// If input data are consumed in sequence, it should return TRUE through PortContainer::consumed.
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		container = (PortContainer *) data;
		container->consumed = TRUE; // TODO check this
		break;
	case GET_PARAM_FEEDER_BITSTREAM_BUF:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		bsBuf = (ParamDecBitstreamBuffer *) data;
		bsBuf->num = ctx->numBuffers;
		bsBuf->bs = ctx->bsBuffer;
		break;
	case GET_PARAM_FEEDER_EOS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(BOOL *) data = ctx->last;
		break;
	default:
		VLOG(INFO, "%s%02d CommandType not support:%d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return paramRet;
}

static CNMComponentParamRet AudioDecSetParamStreamFeeder(ComponentImpl * from,
		ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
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
static BOOL AudioDecPrepareStreamFeeder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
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

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->bsBuffer = (vpu_buffer_t *) osal_malloc(ctx->numBuffers * sizeof(vpu_buffer_t));
	if (ctx->bsBuffer == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate bs buffer room.\n", FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	osal_memset(ctx->bsBuffer, 0x00, ctx->numBuffers * sizeof(vpu_buffer_t));

	for (i = 0; i < ctx->numBuffers; i++) {
		ctx->bsBuffer[i].size = (Uint32)ctx->decParam.packet_buf_size;
#ifdef ENABLE_AUDIO_ION
		ret = AllocateIonMemory(ctx->fd, &ctx->bsBuffer[i],
			(AUDIO_ION_FLAG << 16) | DEC_WORK, 0);
#else
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ctx->bsBuffer[i].virt_addr = (Uint64)osal_malloc(ctx->bsBuffer[i].size);
#endif
		if ((ret != 0) || (ctx->bsBuffer[i].virt_addr <= 0U)) {
			VLOG(ERR, "%s%02d Fail to allocate audio feeder buffer.\n", FILE_TAG, ctx->instIdx);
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

	srcQ = com->sinkPort.inputQ;
	tempQ = Queue_Copy(NULL, srcQ);

	// Flush all data.
	Queue_Flush(srcQ);

	for (i = 0; i < ctx->numBuffers; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		out = (PortContainerAudio *) Queue_Dequeue(tempQ);
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		out->buf = ctx->bsBuffer[i];
		Queue_Enqueue(srcQ, (void *)out);
	}
	Queue_Destroy(tempQ);

	ctx->bufAllocated = TRUE;
	*done = TRUE;

	VLOG(TRACE, "%s%02d Success to prepare %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return TRUE;
}

static BOOL AudioDecExecuteStreamFeeder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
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

	if (ctx->last) {
		VLOG(INFO, "%s%02d Component %s gets last stream!\n", FILE_TAG, ctx->instIdx, com->name);
		out->reuse = TRUE;
		sinkData->size = 0;
		sinkData->last = TRUE;
		return TRUE;
	}

	sinkData->ownedByClient = TRUE;
	sinkData->reuse = FALSE;

	return TRUE;
}

/* code review E1: No need to return value */
static void AudioDecReleaseStreamFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->bsBuffer != NULL)) {
		for (i = 0; i < ctx->numBuffers; i++) {
			if (ctx->bsBuffer[i].size) {
#ifdef ENABLE_AUDIO_ION
				ReleaseIonMemory(ctx->fd, &ctx->bsBuffer[i]);
#else
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				osal_free((void *)ctx->bsBuffer[i].virt_addr);
#endif
				osal_memset(&ctx->bsBuffer[i], 0x00, sizeof(vpu_buffer_t));
			}
		}
	}
}

static BOOL AudioDecDestroyStreamFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;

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

static Component AudioDecCreateStreamFeeder(ComponentImpl * com,
					mc_component_config * comConfig)
{
	AudioDecStreamFeederCtx *ctx;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (AudioDecStreamFeederCtx *)osal_malloc(sizeof(AudioDecStreamFeederCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate AudioDecStreamFeederCtx.\n", FILE_TAG, com->instIdx);
		return NULL;
	}
	osal_memset((void *)ctx, 0x00, sizeof(AudioDecStreamFeederCtx));

#ifdef ENABLE_AUDIO_ION
	ctx->fd = ion_open();
	if (ctx->fd <= 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to open ion device.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		osal_free(ctx);
		return NULL;
	}
#endif

	ctx->bufAllocated = FALSE;
	ctx->decParam = comConfig->audioDecParam;
	ctx->numBuffers = (Uint32)ctx->decParam.packet_count;

	com->context = ctx;
	com->numSinkPortQueue = ctx->numBuffers;

	VLOG(TRACE, "%s%02d Success to create %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioDecGetStreamBufInfoFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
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
	buffer->astream_buf.size = sinkData->buf.size;
	buffer->astream_buf.pts = 0;
	buffer->astream_buf.stream_end = FALSE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL AudioDecCheckStreamBufValidFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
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
		// check the last stream
		if (buffer->astream_buf.stream_end) {
			sinkData->last = TRUE;
			ctx->last = TRUE;
			VLOG(INFO, "%s%02d Component %s reaches the last stream.\n",
				FILE_TAG, ctx->instIdx, com->name);
		}
		// update the container size
		sinkData->pts = buffer->astream_buf.pts;
		sinkData->size = buffer->astream_buf.size;

		return TRUE;
	}

	VLOG(ERR, "%s%02d Invalid input buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, ctx->instIdx,buffer->type, buffer->astream_buf.vir_ptr,
		buffer->astream_buf.phy_ptr, buffer->astream_buf.size, MC_AUDIO_STREAM_BUFFER,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *) sinkData->buf.virt_addr, sinkData->buf.phys_addr,
		sinkData->buf.size);

	return FALSE;
}

static Uint32 AudioDecGetPortContainerSizeFeeder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecStreamFeederCtx *ctx = (AudioDecStreamFeederCtx *) com->context;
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

ComponentImpl audioStreamFeederComponentImpl = {
	"audio_stream_feeder",
	NULL,
	{0,},
	{0,},
	(uint32_t)sizeof(PortContainerAudio),
	AUDIO_ENC_DEFAULT_PACKET_BUF_CNT,
	AudioDecCreateStreamFeeder,
	AudioDecGetParamStreamFeeder,
	AudioDecSetParamStreamFeeder,
	AudioDecPrepareStreamFeeder,
	AudioDecExecuteStreamFeeder,
	AudioDecReleaseStreamFeeder,
	AudioDecDestroyStreamFeeder,
	AudioDecGetStreamBufInfoFeeder,
	AudioDecCheckStreamBufValidFeeder,
	AudioDecGetPortContainerSizeFeeder,
};
