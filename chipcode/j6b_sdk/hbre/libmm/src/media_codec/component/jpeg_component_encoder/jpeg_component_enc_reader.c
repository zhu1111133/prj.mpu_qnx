/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[JPGEncReader]"
#define JPG_ENC_READER_DEFAULT_SINK_PORT_NUM 5
#ifdef CONFIG_HOBOT_CODEC_PAC
#define JPEG_ENCODE_HEADER_SIZE 640U
#endif

typedef enum {
	JPG_ENC_READER_STATE_OPEN,
	JPG_ENC_READER_STATE_READING,
} JpgEncReaderState;

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	JpgEncHandle handle;
	Uint32 streamBufCount;
	Uint32 streamBufSize;
	jpu_buffer_t *bsBuffer;
	JpgEncReaderState state;
	Uint32 picWidth;
	Uint32 picHeight;
} JpgEncReaderCtx;

/**
 * CreateReader - create stream reader instance
 * @comp [in]: pointer to component object.
 * @mc_component_config [in]: component parameter
 *
 * create stream reader instance
 * - init stream reader context
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component JpgEncCreateReader(ComponentImpl * com,
					mc_component_config * componentParam)
{
	JpgEncReaderCtx *ctx;

	if (componentParam == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgEncReaderCtx *)osal_malloc(sizeof(JpgEncReaderCtx));
	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate JpgEncReaderCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset((void *)ctx, 0x00, sizeof(JpgEncReaderCtx));

	ctx->streamBufCount = componentParam->jpgEncOpenParam.streamBufCount;
	ctx->streamBufSize = componentParam->jpgEncOpenParam.streamBufSize;
	ctx->picWidth = componentParam->jpgEncOpenParam.picWidth;
	ctx->picHeight = componentParam->jpgEncOpenParam.picHeight;
	ctx->instIdx = com->instIdx;
	ctx->component = com;

	com->context = ctx;
	com->numSinkPortQueue = ctx->streamBufCount;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	com->cache_invalid_en = osal_getenv(ENV_JPU_ENC_OUT_CACHE_NO_INVALIDATE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->jpgEncOpenParam.debug;

	JLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component)com;
}

static CNMComponentParamRet JpgEncGetParamReader(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *) com->context;
	ParamEncBitstreamBuffer *bsBuf;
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

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		container = (PortContainer *) data;
		container->consumed = TRUE;
		break;
	case GET_PARAM_READER_BITSTREAM_BUF:
		if (ctx->bsBuffer == NULL) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		bsBuf = (ParamEncBitstreamBuffer *) data;
		bsBuf->jpu_bs = ctx->bsBuffer;
		bsBuf->num = ctx->streamBufCount;
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet JpgEncSetParamReader(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	// Set Reader Parameter

	return CNM_COMPONENT_PARAM_SUCCESS;
}

/**
 * PrepareReader - prepare stream reader
 * @comp [in]: pointer to component object.
 * @done [out]: result
 *
 * prepare stream reader
 * - prepare bitstream dma buffer
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncPrepareReader(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *)com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	jpu_buffer_t *bsBuffer;
	Uint32 num, i, j;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	num = ctx->streamBufCount;

	*done = FALSE;

	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	/* prepare bitstream buffer */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	bsBuffer = (jpu_buffer_t *)osal_malloc(num * sizeof(jpu_buffer_t));
	if (bsBuffer == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate bs buffer room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	for (i = 0; i < num; i++) {
		bsBuffer[i].size = ctx->streamBufSize;
		if (jdi_allocate_dma_memory(com->coreIdx, &bsBuffer[i], ENC_BS, taskCtx->instIdx) < 0) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bitstream buffer.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			for (j = 0; j < i; j++) {
				jdi_free_dma_memory(com->coreIdx, &bsBuffer[j]);
				osal_memset(&bsBuffer[j], 0x00, sizeof(jpu_buffer_t));
			}
			osal_free(bsBuffer);
			return FALSE;
		}
	}
	ctx->bsBuffer = bsBuffer;
	ctx->state = JPG_ENC_READER_STATE_OPEN;

	*done = TRUE;

	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/**
 * ExecuteReader - execute stream reader
 * @comp [in]: pointer to component object.
 * @in	 [in]: srcPort container
 * @out  [out]: sinkPort Container
 *
 * execute stream reader
 * - bitstream read from encoder
 * - handle srcPort data & fill output buffer
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncExecuteReader(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	CNMComponentParamRet ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *)com->context;
	PortContainerES *srcData = (PortContainerES *)in;
	BOOL success = TRUE;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (srcData == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL in data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	srcData->reuse = FALSE;
	srcData->ownedByClient = FALSE;

	switch (ctx->state) {
	case JPG_ENC_READER_STATE_OPEN:
		srcData->reuse = TRUE;
		ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
				GET_PARAM_ENC_HANDLE, &ctx->handle);
		if (ComponentParamReturnTest(ret, &success) == FALSE) {
			JLOG(ERR, "%s[core%02d]%02d Fail to get encoder handle.\n", FILE_TAG, com->coreIdx, com->instIdx);
			return success;
		}

		ctx->state = JPG_ENC_READER_STATE_READING;
		JLOG(INFO, "%s[core%02d]%02d Component %s enters into JPG_ENC_READER_STATE_READING.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		break;
	case JPG_ENC_READER_STATE_READING:
		srcData->reuse = FALSE;
		srcData->ownedByClient = TRUE;
		if (srcData->last) {
			JLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d Component %s unknown state %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->state);
		break;
	}

	return TRUE;
}

/* code review E1: No need to return value */
/**
 * ReleaseReader - release resource of stream reader
 * @comp [in]: pointer to component object.
 *
 * release resource of stream reader
 */
static void JpgEncReleaseReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *)com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->bsBuffer != NULL)) {
		for (i = 0; i < ctx->streamBufCount; i++) {
			if ((ctx->bsBuffer[i].phys_addr != 0U) && (ctx->bsBuffer[i].size != 0U)) {
				jdi_free_dma_memory(com->coreIdx, &ctx->bsBuffer[i]);
				osal_memset(&ctx->bsBuffer[i], 0x00, sizeof(jpu_buffer_t));
			}
		}
	}
}

/**
 * DestroyReader - destroy stream reader
 * @comp [in]: pointer to component object.
 *
 * destroy stream reader
 */
static BOOL JpgEncDestroyReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *)com->context;

	if (ctx != NULL) {
		if (ctx->bsBuffer != NULL) {
			osal_free(ctx->bsBuffer);
			ctx->bsBuffer = NULL;
		}

		JLOG(TRACE, "%s[core%02d]%02d Success to destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

/**
 * GetBufferInfo - get buffer info
 * @comp	  [in]: pointer to component object.
 * @data	  [in]: port container, it is srcPort here
 * @buffer	  [out]: encoded buffer
 * @extraInfo [out]: extra info
 *
 * get encoded buffer info from srcPort of stream reader
 * element.
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncGetBufInfoReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *)com->context;
	PortContainerES *sinkData = (PortContainerES *)data;
#ifdef CONFIG_HOBOT_CODEC_PAC
	int32_t offset = JPEG_ENCODE_HEADER_SIZE;
#endif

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
	if (sinkData->sliceBufEnable) {
		buffer->vstream_buf.phy_ptr = sinkData->newBsBuf.phys_addr +
			sinkData->rdPtr - sinkData->newBsBuf.iova;
		buffer->vstream_buf.vir_ptr =
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t *)(sinkData->newBsBuf.virt_addr + sinkData->rdPtr -
			sinkData->newBsBuf.iova);
		buffer->vstream_buf.size = sinkData->size;
		buffer->vstream_buf.pts = sinkData->pts;
		buffer->vstream_buf.fd = sinkData->newBsBuf.fd;
		buffer->vstream_buf.stream_end = sinkData->last;
		buffer->vstream_buf.src_idx = sinkData->jpgInfo.encSrcIdx;
	} else {
		buffer->vstream_buf.phy_ptr = sinkData->buf.phys_addr;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		buffer->vstream_buf.vir_ptr = (uint8_t *)( sinkData->buf.virt_addr);
		buffer->vstream_buf.size = sinkData->size;
		buffer->vstream_buf.pts = sinkData->pts;
		buffer->vstream_buf.fd = sinkData->buf.fd;
		buffer->vstream_buf.stream_end = sinkData->last;
		buffer->vstream_buf.src_idx = sinkData->jpgInfo.encSrcIdx;
	}
	if (extraInfo != NULL) {
		media_codec_output_buffer_info_t *bufInfo =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(media_codec_output_buffer_info_t *) extraInfo;
		mc_mjpeg_jpeg_output_stream_info_t *info =
			&bufInfo->jpeg_stream_info;
		info->frame_cycle = sinkData->jpgInfo.frameCycle;
		info->frame_start_addr = sinkData->jpgInfo.frameStartAddr;
		info->frame_size = (Int32)sinkData->jpgInfo.frameSize;
		info->slice_idx = sinkData->sliceHeight != 0U ?
			(sinkData->jpgInfo.encodedSliceYPos / sinkData->sliceHeight) - 1U : 0U;
		info->slice_num = sinkData->sliceHeight != 0U ?
			(ctx->picHeight + sinkData->sliceHeight - 1U)/sinkData->sliceHeight : 0U;
	}
#ifdef USE_ION
	if ((osal_env_is_empty(com->cache_invalid_en)) && (buffer->vstream_buf.size > 0U)) {
		// Invalide the cache buffer
		if (sinkData->sliceBufEnable) {
			Uint32 inv_size = (Uint32)(sinkData->rdPtr - sinkData->newBsBuf.iova) +
							buffer->vstream_buf.size;
			if (inv_size > sinkData->newBsBuf.size) {
				inv_size = sinkData->newBsBuf.size;
			}
#ifdef CONFIG_HOBOT_CODEC_PAC
			if (jdi_invalidate_dma_memory(com->coreIdx, &sinkData->newBsBuf, offset, inv_size - offset) < 0) {
#else
			if (jdi_invalidate_dma_memory(com->coreIdx, &sinkData->newBsBuf, 0, inv_size) < 0) {
#endif
				JLOG(ERR, "%s[core%02d]%02d Component %s fails to invalidate slice buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, sinkData->newBsBuf.phys_addr, inv_size);
			}
		} else {
#ifdef CONFIG_HOBOT_CODEC_PAC
			if (jdi_invalidate_dma_memory(com->coreIdx, &sinkData->buf, offset, buffer->vstream_buf.size-offset) < 0) {
#else
			if (jdi_invalidate_dma_memory(com->coreIdx, &sinkData->buf, 0, buffer->vstream_buf.size) < 0) {
#endif
				JLOG(ERR, "%s[core%02d]%02d Component %s fails to invalidate buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, sinkData->buf.phys_addr,
					buffer->vstream_buf.size);
			}
		}
	}
#endif

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncCheckBufValidReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *)com->context;
	PortContainerES *sinkData = (PortContainerES *) data;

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

	if (sinkData->sliceBufEnable != 0) {
		if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
			(buffer->vstream_buf.phy_ptr == sinkData->newBsBuf.phys_addr +
			sinkData->rdPtr - sinkData->newBsBuf.iova) &&
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(buffer->vstream_buf.vir_ptr == (uint8_t *)(
			sinkData->newBsBuf.virt_addr + sinkData->rdPtr - sinkData->newBsBuf.iova))) {
			return TRUE;
		}
	} else {
		if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
			(buffer->vstream_buf.phy_ptr == sinkData->buf.phys_addr) &&
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(buffer->vstream_buf.vir_ptr == (uint8_t *) sinkData->buf.virt_addr)) {
			return TRUE;
		}
	}

	JLOG(INFO, "%s[core%02d]%02d Invalid output buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vstream_buf.vir_ptr,
		buffer->vstream_buf.phy_ptr, buffer->vstream_buf.size, MC_VIDEO_STREAM_BUFFER,
		sinkData->buf.virt_addr, sinkData->buf.phys_addr, sinkData->buf.size);

	return FALSE;
}

static Uint32 JpgEncGetPortContainerSizeReader(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncReaderCtx *ctx = (JpgEncReaderCtx *) com->context;
	PortContainerES *outPort = (PortContainerES *) data;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (data == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in != FALSE) {
		return 0;
	}

	return outPort->size;
}

ComponentImpl jpgStreamReaderComponentImpl = {
	"jenc_reader",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerES),
	JPG_ENC_READER_DEFAULT_SINK_PORT_NUM,
	JpgEncCreateReader,
	JpgEncGetParamReader,
	JpgEncSetParamReader,
	JpgEncPrepareReader,
	JpgEncExecuteReader,
	JpgEncReleaseReader,
	JpgEncDestroyReader,
	JpgEncGetBufInfoReader,
	JpgEncCheckBufValidReader,
	JpgEncGetPortContainerSizeReader,
};
