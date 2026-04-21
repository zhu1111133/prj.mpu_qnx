/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <time.h>
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"
#define FILE_TAG "[VideoStreamFeeder]"

#define VIDEO_DEC_FEEDER_DEFAULT_SINK_PORT_NUM 5

// max bitstream size(HEVC:10MB,VP9:not specified)
#define STREAM_BUF_SIZE_HEVC    (10U*1024U*1024U)
// max bitstream size(HEVC:10MB,VP9:not specified)
#define STREAM_BUF_SIZE_VP9     (20U*1024U*1024U)
// max bitstream size(HEVC:10MB,VP9:not specified)
#define STREAM_BUF_SIZE_AV1     (40*1024*1024)
// max bitstream size()
#define STREAM_BUF_SIZE_AVS2    (40*1024*1024)
#define STREAM_BUF_SIZE         0x700000
#define FEEDING_SIZE            0x20000

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	VideoDecConfig decConfig;
	vpu_buffer_t *bsBuffer;
	vpu_buffer_t intBsBuffer;
	Uint32 numBuffers;
	PhysicalAddress nextWrPtr;
	Uint32 bsMargin;
	DecHandle handle;
	BOOL last;
	BOOL debugLevel;
	char bitstreamFileName[MAX_FILE_PATH];
	const char *bitstreamFilePath;
	osal_file_t fp;
} VideoDecFeederCtx;

static CNMComponentParamRet VideoDecGetParamFeeder(ComponentImpl * from,
								ComponentImpl * com,
								GetParameterCMD commandType,
								void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	ParamDecBitstreamBuffer *bsBuf;
	PortContainer *container;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (data == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (ctx->bsBuffer == NULL) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		// This query command is sent from the comonponent core.
		// If input data are consumed in sequence, it should return TRUE through PortContainer::consumed.
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainer *) data;
		container->consumed = TRUE;
		break;
	case GET_PARAM_FEEDER_BITSTREAM_BUF:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		bsBuf = (ParamDecBitstreamBuffer *) data;
		if (ctx->decConfig.bitstreamMode == BS_MODE_PIC_END) {
			bsBuf->num = ctx->numBuffers;
			bsBuf->bs = ctx->bsBuffer;
		} else {
			bsBuf->num = 1;
			bsBuf->bs = &ctx->intBsBuffer;
		}
		break;
	case GET_PARAM_FEEDER_EOS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(BOOL *) data = ctx->last;
		break;
	default:
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet VideoDecSetParamFeeder(ComponentImpl * from,
								ComponentImpl * com,
								SetParameterCMD commandType,
								void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case SET_PARAM_COM_PAUSE:
		if (data == NULL) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			ret = CNM_COMPONENT_PARAM_FAILURE;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			com->pause = *(BOOL *) data;
		}
		break;
	case SET_PARAM_FEEDER_START_INJECT_ERROR:
		break;
	case SET_PARAM_FEEDER_STOP_INJECT_ERROR:
		break;
	case SET_PARAM_FEEDER_RESET:
		ctx->nextWrPtr = ctx->bsBuffer[0].phys_addr;
		break;
	default:
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecPrepareFeeder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	VideoDecConfig *decConfig;
	Uint32 i, j;
	vpu_buffer_t *bsBuffer;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	Queue *srcQ, *tempQ;
	PortContainerES *out;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (done == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL done.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	decConfig = &ctx->decConfig;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	bsBuffer = (vpu_buffer_t *) osal_malloc(ctx->numBuffers * sizeof(vpu_buffer_t));
	if (bsBuffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bs buffer room.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (decConfig->externalBitstreamBuffer) {
		VLOG(INFO, "%s[core%02d]%02d Component %s use external input streambuffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		for (i = 0; i < ctx->numBuffers; i++) {
			osal_memset(&bsBuffer[i], 0x00, sizeof(vpu_buffer_t));
			bsBuffer[i].size = (Uint32)decConfig->bsSize;
		}
	} else {
		for (i = 0; i < ctx->numBuffers; i++) {
			bsBuffer[i].size = (Uint32)decConfig->bsSize;
			if (vdi_allocate_dma_memory(decConfig->coreIdx, &bsBuffer[i],
				DEC_BS, taskCtx->instIdx) < 0) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bitstream buffer.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
				for (j = 0; j < i; j++) {
					vdi_free_dma_memory(decConfig->coreIdx, &bsBuffer[j], DEC_BS, taskCtx->instIdx);
					osal_memset(&bsBuffer[j], 0x00, sizeof(vpu_buffer_t));
				}
				osal_free(bsBuffer);
				return FALSE;
			}
		}
	}
	if (ctx->decConfig.bitstreamMode == BS_MODE_INTERRUPT) {
		ctx->intBsBuffer.size = (Uint32)decConfig->bsSize;
		if (vdi_allocate_dma_memory(decConfig->coreIdx, &ctx->intBsBuffer,
			DEC_TASK, taskCtx->instIdx) < 0) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bitstream buffer.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			if (decConfig->externalBitstreamBuffer == FALSE) {
				for (j = 0; j < ctx->numBuffers; j++) {
					vdi_free_dma_memory(decConfig->coreIdx, &bsBuffer[j], DEC_TASK, taskCtx->instIdx);
					osal_memset(&bsBuffer[j], 0x00, sizeof(vpu_buffer_t));
				}
			}
			osal_free(bsBuffer);
			return FALSE;
		}
	}

	srcQ = com->sinkPort.inputQ;
	tempQ = Queue_Copy(NULL, srcQ);

	// Flush all data.
	Queue_Flush(srcQ);

	for (i = 0; i < ctx->numBuffers; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		out = (PortContainerES *) Queue_Dequeue(tempQ);
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		out->srcBsIndex = (Int32)i;
		out->buf = bsBuffer[i];
		Queue_Enqueue(srcQ, (void *)out);
	}
	Queue_Destroy(tempQ);
	ctx->bsBuffer = bsBuffer;

	if ((ctx->bitstreamFilePath != NULL) && (strcmp(ctx->bitstreamFilePath, "") != 0)) {
		(void)snprintf(ctx->bitstreamFileName, sizeof(ctx->bitstreamFileName), "%s_%d.stream",
			ctx->bitstreamFilePath, ctx->instIdx);
		ctx->fp = osal_fopen(ctx->bitstreamFileName, "wb");
		if (ctx->fp == NULL) {
			VLOG(INFO, "%s[core%02d]%02d Fail to open bitstream file \"%s\"\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->bitstreamFileName);
		} else {
			VLOG(INFO, "%s[core%02d]%02d Success to open bitstream file \"%s\"\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->bitstreamFileName);
		}
	}

	*done = TRUE;

	VLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecExecuteFeeder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	PortContainerES *container = (PortContainerES *) out;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (container == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL out data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (ctx->last) {
		VLOG(INFO, "%s[core%02d]%02d Component %s gets last input data!\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		container->reuse = FALSE;
		container->size = 0;
		container->last = TRUE;
		container->consumed = TRUE;
		return TRUE;
	}

	if (ctx->decConfig.bitstreamMode == BS_MODE_INTERRUPT) {
		container->rdPtr = container->buf.phys_addr;
	}
	container->ownedByClient = TRUE;
	container->reuse = FALSE;
	/* To stop sending an element stream.
	   A user will clear pause state when he gets the stream-end flag form the VPU */
	com->pause = ctx->decConfig.streamEndFlag;

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void VideoDecReleaseFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	Uint32 i = 0;

	if (ctx != NULL) {
		if (0U != ctx->intBsBuffer.phys_addr) {
			vdi_free_dma_memory(ctx->decConfig.coreIdx, &ctx->intBsBuffer,
				DEC_TASK, ctx->instIdx);
			osal_memset(&ctx->intBsBuffer, 0x00, sizeof(vpu_buffer_t));
		}

		if ((ctx->decConfig.externalBitstreamBuffer == FALSE) &&
			(NULL != ctx->bsBuffer)) {
			for (i = 0; i < ctx->numBuffers; i++) {
				if ((ctx->bsBuffer[i].phys_addr != 0U) &&
					(ctx->bsBuffer[i].size != 0U)) {
					vdi_free_dma_memory(ctx->decConfig.coreIdx, &ctx->bsBuffer[i],
						DEC_BS, ctx->instIdx);
					osal_memset(&ctx->bsBuffer[i], 0x00, sizeof(vpu_buffer_t));
				}
			}
		}
	}
}

static BOOL VideoDecDestroyFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;

	if (ctx != NULL) {
		if (ctx->bsBuffer != NULL) {
			osal_free(ctx->bsBuffer);
			ctx->bsBuffer = NULL;
		}
		if (ctx->fp != NULL) {
			osal_fclose(ctx->fp);
		}

		VLOG(TRACE, "%s[core%02d]%02d Success to destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component VideoDecCreateFeeder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	VideoDecFeederCtx *ctx;
	int32_t tmp = 0;

	if (componentParam == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = osal_malloc(sizeof(VideoDecFeederCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate VideoDecFeederCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}

	osal_memset((void *)ctx, 0, sizeof(VideoDecFeederCtx));
	ctx->decConfig = componentParam->videoDecConfig;
	ctx->numBuffers = (Uint32)ctx->decConfig.streamBufCount;
	if (ctx->decConfig.bsSize == 0U) {
		switch (ctx->decConfig.bitFormat) {
		case STD_AV1 :
			ctx->decConfig.bsSize = STREAM_BUF_SIZE_AV1;
			break;
		case STD_VP9 :
			ctx->decConfig.bsSize = STREAM_BUF_SIZE_VP9;
			break;
		case STD_AVS2 :
			ctx->decConfig.bsSize = STREAM_BUF_SIZE_AVS2;
			break;
		default:
			ctx->decConfig.bsSize = (ctx->decConfig.bitFormat == STD_VP9) ?
				STREAM_BUF_SIZE_VP9 : STREAM_BUF_SIZE_HEVC;
		}
	}
	/* 2048 = GBU_SIZE x 2 */
	tmp = PRODUCT_ID_W_SERIES((int32_t)ctx->decConfig.productId) ? 0 : 2048;
	ctx->bsMargin = (uint32_t)tmp;
	ctx->debugLevel = componentParam->decOpenParam.debug;
	ctx->instIdx = com->instIdx;
	ctx->component = com;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ctx->bitstreamFilePath = osal_getenv(ENV_VPU_DEC_INPUT_FILE_PATH);

	com->context = ctx;
	com->numSinkPortQueue = ctx->numBuffers;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->decOpenParam.debug;

	VLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecGetBufInfoFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	PortContainerES *sinkData = (PortContainerES *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (sinkData == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	osal_memset(buffer, 0x00, sizeof(media_codec_buffer_t));
	buffer->type = MC_VIDEO_STREAM_BUFFER;
	buffer->vstream_buf.phy_ptr = sinkData->buf.phys_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vstream_buf.vir_ptr = (uint8_t *)(sinkData->buf.virt_addr);
	// TODO update
	buffer->vstream_buf.size = sinkData->buf.size;
	buffer->vstream_buf.src_idx = sinkData->srcBsIndex;
	buffer->vstream_buf.pts = 0;
	buffer->vstream_buf.fd = sinkData->buf.fd;
	buffer->vstream_buf.stream_end = FALSE;

	return TRUE;
}

/* code review E1: No need to return value */
static void readBufData(ComponentImpl * com, media_codec_buffer_t * buffer) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;

	if (ctx->fp == NULL) {
		return;
	}
	if ((buffer->vstream_buf.vir_ptr != NULL) &&
		(buffer->vstream_buf.size != 0U)) {
		osal_fwrite(buffer->vstream_buf.vir_ptr,
			(int32_t)buffer->vstream_buf.size, 1, ctx->fp);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecCheckBufValidFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	PortContainerES *sinkData = (PortContainerES *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (buffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL buffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (sinkData == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	// TODO update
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
					(((sinkData->buf.phys_addr != 0U) && (sinkData->buf.phys_addr != (~0U))) &&
					(sinkData->buf.phys_addr != buffer->vstream_buf.phy_ptr))) {
					VLOG(INFO, "%s[core%02d]%02d Invalid external input buffer information: "
						"Buffer type=%d, Virtual addr=%p, Physical addr"
						"=0x%llx Size =%d. It's in using!\n", FILE_TAG, com->coreIdx, com->instIdx,
						buffer->type, buffer->vstream_buf.vir_ptr,
						buffer->vstream_buf.phy_ptr,
						buffer->vstream_buf.size);
				}
			}
			sinkData->buf.fd = buffer->vstream_buf.fd;
			sinkData->buf.phys_addr = buffer->vstream_buf.phy_ptr;
#if defined(J6)
			sinkData->buf.iova = 0;
#else
			sinkData->buf.iova = sinkData->buf.phys_addr;
#endif
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			sinkData->buf.virt_addr = (Uint64)buffer->vstream_buf.vir_ptr;
			sinkData->size = buffer->vstream_buf.size;
			sinkData->pts = buffer->vstream_buf.pts;
			// check the last stream
			if (buffer->vstream_buf.stream_end) {
				sinkData->last = TRUE;
				ctx->last = TRUE;
				VLOG(INFO, "%s[core%02d]%02d Component %s reaches the last external buffer.\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name);
			}
			sinkData->wrPtr = sinkData->buf.phys_addr + sinkData->size;
			sinkData->rdPtr = sinkData->buf.phys_addr;
			readBufData(com, buffer);
			//TODO(lei.zhu) flush the input cached buffer?
#ifdef CONFIG_HOBOT_CODEC_PAC
#ifdef USE_ION
			// Flush the cache buffer
			if (sinkData->size > 0) {
				if (vdi_flush_dma_memory(ctx->decConfig.coreIdx, &sinkData->buf,
					0, sinkData->size, DEC_BS, 0) < 0) {
					VLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name,
						sinkData->buf.phys_addr, sinkData->size);
				}
			}
#endif
#endif
			return TRUE;
		}

		VLOG(WARN, "%s[core%02d]%02d Invalid external input buffer information: "
			"Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx "
			"Size = %d.\n"
			"The right buffer information should be Buffer type=%d, "
			"Virtual addr=%p, Physical addr=0x%llx, Size=%lu.\n", FILE_TAG, com->coreIdx, com->instIdx,
			buffer->type,
			buffer->vstream_buf.vir_ptr, buffer->vstream_buf.phy_ptr,
			buffer->vstream_buf.size, MC_VIDEO_STREAM_BUFFER,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t *)sinkData->buf.virt_addr, sinkData->buf.phys_addr,
			ctx->decConfig.bsSize);
		return FALSE;
	}

	if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
		(buffer->vstream_buf.phy_ptr == sinkData->buf.phys_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->vstream_buf.vir_ptr == (uint8_t *) sinkData->buf.virt_addr) &&
		(buffer->vstream_buf.size <= sinkData->buf.size)) {
		// check the last stream
		if (buffer->vstream_buf.stream_end) {
			sinkData->last = TRUE;
			ctx->last = TRUE;
			VLOG(INFO, "%s[core%02d]%02d Component %s reaches the last.\n", FILE_TAG, com->coreIdx, com->instIdx,
				com->name);
		}
		// update the container size
		sinkData->size = buffer->vstream_buf.size;
		sinkData->pts = buffer->vstream_buf.pts;
		readBufData(com, buffer);
#ifdef USE_ION
		// Flush the cache buffer
		if (sinkData->size > 0U) {
			if (vdi_flush_dma_memory(ctx->decConfig.coreIdx, &sinkData->buf,
				0, sinkData->size, DEC_BS, 0) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name,
					sinkData->buf.phys_addr, sinkData->size);
			}
		}
#endif
		return TRUE;
	}

	VLOG(INFO, "%s[core%02d]%02d Invalid input buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n The right buffer information "
		"should be Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vstream_buf.vir_ptr,
		buffer->vstream_buf.phy_ptr, buffer->vstream_buf.size, MC_VIDEO_STREAM_BUFFER,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *)sinkData->buf.virt_addr, sinkData->buf.phys_addr,
		sinkData->buf.size);

	return FALSE;
}

static Uint32 VideoDecGetPortContainerSizeFeeder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecFeederCtx *ctx = (VideoDecFeederCtx *) com->context;
	PortContainerES *inPort = (PortContainerES *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (inPort == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in == FALSE) {
		return 0;
	}

	return inPort->size;
}

ComponentImpl streamFeederComponentImpl = {
	"vdec_feeder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerES),
	VIDEO_DEC_FEEDER_DEFAULT_SINK_PORT_NUM,
	VideoDecCreateFeeder,
	VideoDecGetParamFeeder,
	VideoDecSetParamFeeder,
	VideoDecPrepareFeeder,
	VideoDecExecuteFeeder,
	VideoDecReleaseFeeder,
	VideoDecDestroyFeeder,
	VideoDecGetBufInfoFeeder,
	VideoDecCheckBufValidFeeder,
	VideoDecGetPortContainerSizeFeeder,
};
