/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "hb_media_error.h"
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[JpgStreamFeeder]"

/* 2Mb => 6Mb for 8192 x 8192 or bigger size */
#define STREAM_BUF_SIZE 0x600000U
#define JPG_DEC_FEEDER_DEFAULT_SINK_PORT_NUM 5

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	JpgDecConfig decConfig;
	jpu_buffer_t *bsBuffer;
	Uint32 numBuffers;
	BOOL last;
	BOOL bsAllocated;
	JpgRet errCode;
	BOOL debugLevel;
	char bitstreamFileName[MAX_FILE_PATH];
	const char *bitstreamFilePath;
	osal_file_t fp;
} JpgDecFeederCtx;

/**
 * CreateFeeder - create stream feeder
 * @com [in]: pointer to component object.
 * @componentParam [in]: component param.
 *
 * create stream feeder
 * - init stream feeder context
 *
 */
 //coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component JpgDecCreateFeeder(ComponentImpl *com, mc_component_config *componentParam)
{
	JpgDecFeederCtx *ctx;

	if (componentParam == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgDecFeederCtx *)osal_malloc(sizeof(JpgDecFeederCtx));
	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate JpgDecFeederCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset(ctx, 0x00, sizeof(JpgDecFeederCtx));
	ctx->instIdx = com->instIdx;
	ctx->component = com;
	ctx->decConfig = componentParam->jpgDecConfig;
	ctx->numBuffers = ctx->decConfig.streamBufCount;
	ctx->bsAllocated = FALSE;
	ctx->debugLevel = componentParam->jpgDecOpenParam.debug;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ctx->bitstreamFilePath = osal_getenv(ENV_JPU_DEC_INPUT_FILE_PATH);

	com->context = ctx;
	com->numSinkPortQueue = ctx->numBuffers;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->jpgDecOpenParam.debug;

	JLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component)com;
}

/**
 * GetParameterFeeder - get feeder parameter
 * @from [in]: get request from such component
 * @com [in]: pointer to this component
 * @commandType [in]: specific command type
 * @data [out]: result data
 *
 * get this component's parameter from connected component.
 * - GET_PARAM_FEEDER_BITSTREAM_BUF: get bit stream buffer info
 */
static CNMComponentParamRet JpgDecGetParamFeeder(ComponentImpl *from,
			ComponentImpl *com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;
	ParamDecBitstreamBuffer *bsBuf;
	PortContainer *container;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (data == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (ctx->bsAllocated == FALSE) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainer *) data;
		container->consumed = TRUE;
		break;
	case GET_PARAM_FEEDER_BITSTREAM_BUF:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		bsBuf = (ParamDecBitstreamBuffer *)data;
		bsBuf->num = ctx->numBuffers;
		bsBuf->jpu_bs = ctx->bsBuffer;
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet JpgDecSetParamFeeder(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case SET_PARAM_COM_PAUSE:
		if (data == NULL) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			ret = CNM_COMPONENT_PARAM_FAILURE;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			com->pause = *(BOOL *) data;
		}
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

/**
 * PrepareFeeder - prepare stream feeder
 * @com [in]: pointer to component object.
 * @done [out]: done or not done.
 *
 * prepare stream feeder
 * - request jpu dma buffer for bit stream
 * - queue jpu dma buffer to sinkPort inputQ
 */
 //coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecPrepareFeeder(ComponentImpl *com, BOOL *done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	JpgDecConfig *config = &ctx->decConfig;
	Uint32 i, j;
	Uint32 bsSize;
	jpu_buffer_t *bsBuffer;
	PortContainerES container;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (done == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL done.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	*done = FALSE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	bsBuffer = (jpu_buffer_t *)osal_malloc(ctx->numBuffers * sizeof(jpu_buffer_t));
	if (bsBuffer == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bs buffer room.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}
	bsSize = (config->bsSize == 0U) ? STREAM_BUF_SIZE : config->bsSize;

	if (config->externalBitstreamBuffer != FALSE) {
		JLOG(INFO, "%s[core%02d]%02d Component %s use external input streambuffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		for (i = 0; i < ctx->numBuffers; i++) {
			osal_memset(&bsBuffer[i], 0x00, sizeof(jpu_buffer_t));
			bsBuffer[i].size = config->bsSize;
		}
	} else {
		for (i = 0; i < ctx->numBuffers; i++) {
			bsBuffer[i].size = bsSize;
			if (jdi_allocate_dma_memory(com->coreIdx, &bsBuffer[i], DEC_BS, taskCtx->instIdx) < 0) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bitstream buffer.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
				for (j = 0; j < i; j++) {
					jdi_free_dma_memory(com->coreIdx, &bsBuffer[j]);
					osal_memset(&bsBuffer[j], 0x00, sizeof(jpu_buffer_t));
				}
				osal_free(bsBuffer);
				ctx->errCode = JPG_RET_INSUFFICIENT_RESOURCE;
				return FALSE;
			}
		}
	}
	ctx->bsBuffer = bsBuffer;
	/* empty sinkPort inputQ first */
	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}
	/* queue bs buffer to sinkPort inputQ */
	osal_memset(&container, 0x00, sizeof(PortContainerES));
	for (i = 0; i < ctx->numBuffers; i++) {
		container.buf = ctx->bsBuffer[i];
		container.srcBsIndex = (Int32)i;
		Queue_Enqueue(com->sinkPort.inputQ, &container);
	}
	ctx->bsAllocated = TRUE;

	if ((ctx->bitstreamFilePath != NULL) && (strcmp(ctx->bitstreamFilePath, "") != 0 ?
		TRUE : FALSE)) {
		(void)snprintf(ctx->bitstreamFileName, sizeof(ctx->bitstreamFileName), "%s_%d.mjpg",
			ctx->bitstreamFilePath, ctx->instIdx);
		ctx->fp = osal_fopen(ctx->bitstreamFileName, "wb");
		if (ctx->fp == NULL) {
			JLOG(INFO, "%s[core%02d]%02d Fail to open bitstream file \"%s\"\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->bitstreamFileName);
		} else {
			JLOG(INFO, "%s[core%02d]%02d Success to open bitstream file \"%s\"\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->bitstreamFileName);
		}
	}

	*done = TRUE;

	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/**
 * ExecuteFeeder - execute stream feeder
 * @com [in]: pointer to component object.
 * @in	[in]: in container
 * @out [out]: out container
 *
 * execute stream feeder.
 * - for stream reader component, we allcoate dma memory
 *	 and queue them into sinkPort in prepare stage.
 *	 fore execute stage, the framework code will move them to
 *	 srcPort's outputQ.
 * - therefore, below execute function just process srcPort inputQ
 *	 data to sinkPort outputQ;
 * - as app queue bs buffer, stream reader element just bypass data
 *	 and feed to deocder element;
 */
static BOOL JpgDecExecuteFeeder(ComponentImpl *com, PortContainer *in,
				PortContainer *out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *) com->context;
	PortContainerES *sinkData = (PortContainerES *)out;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (sinkData == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL out data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (ctx->last != FALSE) {
		sinkData->reuse = TRUE;
		sinkData->size = 0;
		sinkData->last = TRUE;
		return TRUE;
	}

	/* no data process, just bypass */
	sinkData->ownedByClient = TRUE;
	sinkData->reuse = FALSE;

	return TRUE;
}

/* code review E1: No need to return value */
/**
 * ReleaseFeeder - release stream feeder
 * @com [in]: pointer to component object.
 *
 * release stream feeder
 * - release jdi dma buffer
 */
static void JpgDecReleaseFeeder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->bsBuffer != NULL)) {
		if (ctx->decConfig.externalBitstreamBuffer == FALSE) {
			for (i = 0; i < ctx->numBuffers; i++) {
				if ((ctx->bsBuffer[i].phys_addr != 0U) && (ctx->bsBuffer[i].size != 0U)) {
					jdi_free_dma_memory(com->coreIdx, &ctx->bsBuffer[i]);
					osal_memset(&ctx->bsBuffer[i], 0x00, sizeof(jpu_buffer_t));
				}
			}
		}
	}
}

/**
 * DestroyFeeder - destroy stream feeder
 * @com [in]: pointer to component object.
 *
 * destroy stream feeder
 * - destroy stream feeder context
 */
static BOOL JpgDecDestroyFeeder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;

	if (ctx != NULL) {
		if (ctx->bsBuffer != NULL) {
			osal_free(ctx->bsBuffer);
			ctx->bsBuffer = NULL;
		}
		if (ctx->fp != NULL) {
			osal_fclose(ctx->fp);
		}
		JLOG(TRACE, "%s[core%02d]%02d Success to destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

/**
 * GetBufferInfo - get buffer info
 * @com [in]: pointer to component object.
 * @data [in]: port container
 * @buffer [out]: buffer info
 * @extraInfo [out]: extra info
 *
 * get buffer info
 * - called by dequeue input buffer,
 *	 fill buffer info according to srcPort->outputQ,
 *	 which is moved from sinkPort inputQ...
 *	 it is the bitstream buffer request from jpu.
 */
 //coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecGetBufInfoFeeder(ComponentImpl *com, PortContainer *data,
				media_codec_buffer_t *buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *) com->context;
	PortContainerES *sinkData = (PortContainerES *)data;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (buffer == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (sinkData == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	osal_memset(buffer, 0x00, sizeof(media_codec_buffer_t));
	buffer->type = MC_VIDEO_STREAM_BUFFER;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vstream_buf.phy_ptr = sinkData->buf.phys_addr;
	buffer->vstream_buf.vir_ptr = (uint8_t *)(sinkData->buf.virt_addr);
	buffer->vstream_buf.size = sinkData->buf.size;
	buffer->vstream_buf.src_idx = sinkData->srcBsIndex;
	buffer->vstream_buf.pts = 0;
	buffer->vstream_buf.stream_end = FALSE;

	return TRUE;
}

/* code review E1: No need to return value */
static void readBufData(ComponentImpl * com, media_codec_buffer_t * buffer) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *) com->context;

	if (ctx->fp == NULL) {
		return;
	}
	if (buffer->vstream_buf.vir_ptr != NULL &&
		buffer->vstream_buf.size != 0U) {
		osal_fwrite(buffer->vstream_buf.vir_ptr,
			(int32_t)buffer->vstream_buf.size, 1, ctx->fp);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecCheckBufValidFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;
	PortContainerES *sinkData = (PortContainerES *)data;
	Uint32 size = 0;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (buffer == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (sinkData == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	size = buffer->vstream_buf.size;
	// avoid bit stream empty interrupt
	if (ctx->decConfig.feedingMode == FEEDING_METHOD_FRAME_SIZE) {
		if (size != 0U && ((size % 256U) == 0U)) {
			size++;
		}
	}

	if (ctx->decConfig.externalBitstreamBuffer != FALSE) {
		if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
			(buffer->vstream_buf.vir_ptr != NULL) &&
			(buffer->vstream_buf.phy_ptr != 0U)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ctx->debugLevel >= DEBUG_LEVEL3) {
				if (((sinkData->buf.virt_addr != 0U) &&
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
					((hb_u8 *)sinkData->buf.virt_addr != buffer->vstream_buf.vir_ptr)) ||
					((sinkData->buf.phys_addr != 0U) && (sinkData->buf.phys_addr != (~0U)) &&
					(sinkData->buf.phys_addr != buffer->vstream_buf.phy_ptr))) {
					JLOG(INFO, "%s[core%02d]%02d Invalid external input buffer information: "
						"Buffer type=%d, Virtual addr=%p, Physical addr "
						"=0x%llx. It's in using!\n",
						FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vstream_buf.vir_ptr,
						buffer->vstream_buf.phy_ptr);
				}
			}
			sinkData->buf.fd = buffer->vstream_buf.fd;
			sinkData->buf.phys_addr = buffer->vstream_buf.phy_ptr;
			sinkData->buf.iova = sinkData->buf.phys_addr;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			sinkData->buf.virt_addr = (uint64_t)buffer->vstream_buf.vir_ptr;
			sinkData->size = size;
			sinkData->pts = buffer->vstream_buf.pts;
			// check the last stream
			if (buffer->vstream_buf.stream_end) {
				sinkData->last = TRUE;
				ctx->last = TRUE;
				JLOG(INFO, "%s[core%02d]%02d Component %s reaches the last external buffer.\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name);
			}
			sinkData->wrPtr = sinkData->buf.phys_addr + sinkData->size;
			sinkData->rdPtr = sinkData->buf.phys_addr;
			readBufData(com, buffer);
#ifdef CONFIG_HOBOT_CODEC_PAC
#ifdef USE_ION
			// Flush the cache buffer
			if (sinkData->size > 0) {
				if (jdi_flush_dma_memory(com->coreIdx, &sinkData->buf, 0,
					((sinkData->size < buffer->vstream_buf.size) ? sinkData->size :
					buffer->vstream_buf.size)) < 0) {
					JLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name, sinkData->buf.phys_addr, sinkData->buf.size);
				}
			}
#endif
#endif
			return TRUE;
		}

		JLOG(WARN, "%s[core%02d]%02d Invalid external input buffer information: "
			"Buffer type=%d, Virtual add =%p, Physical addr=0x%llx, Size=%u.\n"
			"The right buffer information "
			"should be Buffer type=%d, Virtual addr=%p, "
			"Physical addr=0x%llx, Size=%u.\n",
			FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vstream_buf.vir_ptr,
			buffer->vstream_buf.phy_ptr, buffer->vstream_buf.size, MC_VIDEO_STREAM_BUFFER,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t *) sinkData->buf.virt_addr, sinkData->buf.phys_addr,
			ctx->decConfig.bsSize);
		return FALSE;
	}

	if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
		(buffer->vstream_buf.phy_ptr == sinkData->buf.phys_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->vstream_buf.vir_ptr == (hb_u8 *)sinkData->buf.virt_addr) &&
		(buffer->vstream_buf.size <= sinkData->buf.size)) {
		/* check if last stream */
		if (buffer->vstream_buf.stream_end) {
			sinkData->last = TRUE;
			ctx->last = TRUE;
			JLOG(INFO, "%s[core%02d]%02d Component %s reaches the last buffer.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}

		/* update the container size */
		sinkData->pts = buffer->vstream_buf.pts;
		sinkData->size = size;
		readBufData(com, buffer);
#ifdef USE_ION
		// Flush the cache buffer
		if (sinkData->size > 0U) {
			if (jdi_flush_dma_memory(com->coreIdx, &sinkData->buf, 0,
				((sinkData->size < buffer->vstream_buf.size) ? sinkData->size :
				buffer->vstream_buf.size)) < 0) {
				JLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, sinkData->buf.phys_addr, sinkData->buf.size);
			}
		}
#endif
		return TRUE;
	}

	JLOG(INFO, "%s[core%02d]%02d Invalid input buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vstream_buf.vir_ptr,
		buffer->vstream_buf.phy_ptr, buffer->vstream_buf.size,
		MC_VIDEO_STREAM_BUFFER,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *) sinkData->buf.virt_addr, sinkData->buf.phys_addr,
		sinkData->buf.size);

	return FALSE;
}

static Uint32 JpgDecGetPortContainerSizeFeeder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;
	PortContainerES *inPort = (PortContainerES *)data;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (inPort == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in == FALSE) {
		return 0;
	}

	return inPort->size;
}

// return hb media error code
static Int32 JpgDecGetMediaErrorFeeder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecFeederCtx *ctx = (JpgDecFeederCtx *)com->context;
	Int32 ret = 0;

	if (ctx == NULL) {
		return HB_MEDIA_ERR_UNKNOWN;
	}

	ret = JPU_GetMediaErrorCode(ctx->errCode);
	if (ret == 0) {
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

ComponentImpl jpgStreamFeederComponentImpl = {
	"jdec_feeder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerES),
	JPG_DEC_FEEDER_DEFAULT_SINK_PORT_NUM,
	JpgDecCreateFeeder,
	JpgDecGetParamFeeder,
	JpgDecSetParamFeeder,
	JpgDecPrepareFeeder,
	JpgDecExecuteFeeder,
	JpgDecReleaseFeeder,
	JpgDecDestroyFeeder,
	JpgDecGetBufInfoFeeder,
	JpgDecCheckBufValidFeeder,
	JpgDecGetPortContainerSizeFeeder,
	NULL,
	JpgDecGetMediaErrorFeeder,
};
