/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[VideoReader]"
#define VIDEO_ENC_READER_DEFAULT_SINK_PORT_NUM 5

typedef enum {
	VIDEO_ENC_READER_STATE_OPEN,
	VIDEO_ENC_READER_STATE_READING,
} VideoEncReaderState;

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	EncHandle handle;
	Uint32 streamBufCount;
	Uint32 streamBufSize;
	vpu_buffer_t *bsBuffer;
	Int32 coreIdx;
	EndianMode streamEndian;
	VideoEncReaderState state;
	char bitstreamFileName[MAX_FILE_PATH];
	osal_file_t fp;
	BOOL ringBuffer;
	BOOL ringBufferWrapEnable;
	ProductId productID;
	media_codec_id_t id;
} VideoEncReaderContext;

static CNMComponentParamRet VideoEncGetParamReader(ComponentImpl * from,
								ComponentImpl * com,
								GetParameterCMD commandType,
								void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
	ParamEncBitstreamBuffer *bsBuf = NULL;
	PortContainer *container;
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;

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

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainer *) data;
		container->consumed = TRUE;
		break;
	case GET_PARAM_READER_BITSTREAM_BUF:
		if (ctx->bsBuffer == NULL) {
			ret = CNM_COMPONENT_PARAM_NOT_READY;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			bsBuf = (ParamEncBitstreamBuffer *) data;
			bsBuf->bs = ctx->bsBuffer;
			bsBuf->num = ctx->streamBufCount;
		}
		break;
	default:
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet VideoEncSetParamReader(ComponentImpl * from,
								ComponentImpl * com,
								SetParameterCMD commandType,
								void *data)
{
	// Set Reader Parameter

	return CNM_COMPONENT_PARAM_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncExecuteReader(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
	PortContainerES *srcData = (PortContainerES *) in;
	BOOL success = TRUE;
	CNMComponentParamRet ret;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	srcData->reuse = FALSE;
	srcData->ownedByClient = FALSE;

	switch (ctx->state) {
	case VIDEO_ENC_READER_STATE_OPEN:
		ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
				GET_PARAM_ENC_HANDLE, &ctx->handle);
		if (ComponentParamReturnTest(ret, &success) == FALSE) {
			return success;
		}

		ctx->state = VIDEO_ENC_READER_STATE_READING;
		VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_ENC_READER_STATE_READING.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		srcData->reuse = TRUE;
		break;
	case VIDEO_ENC_READER_STATE_READING:
		if ((srcData->size > 0U) || ((ctx->ringBuffer == TRUE) &&
			(ctx->ringBufferWrapEnable == FALSE) &&
			(srcData->last == TRUE))) {
			if (ctx->ringBuffer == TRUE) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				Uint8 *buf = (Uint8 *) osal_malloc(srcData->size);
				if (buf == NULL) {
					VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate ringBuffer!\n",
						FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
					return FALSE;
				}
				osal_memset(buf, 0x0, srcData->size);
				PhysicalAddress rd, paBsBufStart, paBsBufEnd;
				Uint32 readSize, room;

				rd = srcData->rdPtr;
				paBsBufStart = srcData->paBsBufStart;
				paBsBufEnd = srcData->paBsBufEnd;
				readSize = srcData->size;

				if (ctx->ringBufferWrapEnable == TRUE) {
					if ((rd + readSize) > paBsBufEnd) {
						room = (Uint32)(paBsBufEnd - rd);
						vdi_read_memory(ctx->coreIdx, rd, buf, (Int32)room,
							(int32_t)ctx->streamEndian);
						vdi_read_memory(ctx->coreIdx, paBsBufStart,
							&buf[room], ((Int32)readSize - (Int32)room), (int32_t)ctx->streamEndian);
					} else {
						vdi_read_memory(ctx->coreIdx, rd, buf, (Int32)readSize,
								(int32_t)ctx->streamEndian);
					}
					VPU_EncUpdateBitstreamBuffer(ctx->handle, (Int32)readSize);
				} else {	//ring=1, wrap=0
					// read whole data at once and no UpdateBS
					if (srcData->streamBufFull == 1U || srcData->last == TRUE) {
						vdi_read_memory(ctx->coreIdx, rd, buf, (Int32)readSize,
								(int32_t)ctx->streamEndian);
					}
				}
				if (srcData->streamBufFull == 1U) {
					if (ctx->ringBufferWrapEnable == FALSE) {
						vdi_free_dma_memory(ctx->coreIdx, &srcData->buf, ENC_BS,
							ctx->handle->instIndex);
						osal_memcpy(ctx->bsBuffer, &srcData->newBsBuf,
							sizeof(*ctx->bsBuffer));
					}
					srcData->buf.size = 0;
				}
				if (ctx->fp != NULL) {
					osal_fwrite(buf, (Int32)srcData->size, 1, ctx->fp);
				}
				if (buf != NULL) {
					osal_free(buf);
				}
			} else {
				srcData->ownedByClient = TRUE;
				// Don't do this for 420 because the changed streamRdPtr will affect the encoding
				if (ctx->productID != PRODUCT_ID_420) {
					VPU_EncUpdateBitstreamBuffer(ctx->handle, (int32_t)srcData->size);
				}

				if (srcData->streamBufFull == 1U) {
					srcData->buf.phys_addr = 0;
				}
			}
			if (1U == srcData->streamBufFull) {
				srcData->streamBufFull = 0U;
			}
		}

		srcData->ownedByClient = TRUE;
		if (srcData->last) {
			VLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	default:
		success = FALSE;
		break;
	}

	return success;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncPrepareReader(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
	Uint32 i, j, num;
	vpu_buffer_t *bsBuffer;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	*done = FALSE;
	num = ctx->streamBufCount;
	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	bsBuffer = (vpu_buffer_t *) osal_malloc(num * sizeof(vpu_buffer_t));
	if (bsBuffer == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate bsBuffer room!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}

	for (i = 0; i < num; i++) {
		bsBuffer[i].size = ctx->streamBufSize;
		if (vdi_allocate_dma_memory(ctx->coreIdx, &bsBuffer[i], ENC_BS,
			taskCtx->instIdx) < 0) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to allocate bitstream buffer\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			for (j = 0; j < i; j++) {
				vdi_free_dma_memory(ctx->coreIdx,
					&bsBuffer[j], ENC_BS, ctx->instIdx);
				osal_memset(&bsBuffer[j], 0x00, sizeof(jpu_buffer_t));
			}
			osal_free(bsBuffer);
			return FALSE;
		}
	}
	VLOG(INFO, "%s[core%02d]%02d Component %s allocate stream buffer(size=%d).\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->streamBufSize);
	ctx->bsBuffer = bsBuffer;
	ctx->state = VIDEO_ENC_READER_STATE_OPEN;
	if (ctx->bitstreamFileName[0]) {
		ctx->fp = osal_fopen(ctx->bitstreamFileName, "wb");
		if (ctx->fp == NULL) {
			VLOG(INFO, "%s[core%02d]%02d Faile to open output bin file: %s.\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->bitstreamFileName);
		}
		VLOG(INFO, "%s[core%02d]%02d Output bin file: %s.\n", FILE_TAG, com->coreIdx, com->instIdx, ctx->bitstreamFileName);
	}

	*done = TRUE;

	VLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void VideoEncReleaseReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->bsBuffer != NULL)) {
		for (i = 0; i < ctx->streamBufCount; i++) {
			if ((ctx->bsBuffer[i].size != 0U) && (ctx->bsBuffer[i].phys_addr != 0U)) {
				vdi_free_dma_memory(ctx->coreIdx,
					&ctx->bsBuffer[i], ENC_BS, ctx->instIdx);
				osal_memset(&ctx->bsBuffer[i], 0x00, sizeof(ctx->bsBuffer[i]));
			}
		}
	}
}

static BOOL VideoEncDestroyReader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;

	if (ctx != NULL) {
		if (ctx->bsBuffer != NULL) {
			osal_free(ctx->bsBuffer);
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
static Component VideoEncCreateReader(ComponentImpl * com,
					mc_component_config * componentParam)
{
	VideoEncReaderContext *ctx;

	if (componentParam == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = osal_malloc(sizeof(VideoEncReaderContext));
	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate VideoEncReaderContext.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset((void *)ctx, 0, sizeof(VideoEncReaderContext));

	//coverity[cert_arr38_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_arr38_01
	strncpy(ctx->bitstreamFileName,
		componentParam->videoEncConfig.bitstreamFileName, sizeof(ctx->bitstreamFileName));
	ctx->handle = NULL;
	ctx->coreIdx = componentParam->videoEncConfig.coreIdx;
	ctx->productID = componentParam->videoEncConfig.productId;
	ctx->streamEndian = (EndianMode) componentParam->videoEncConfig.stream_endian;
	ctx->streamBufCount = (Uint32)componentParam->encOpenParam.streamBufCount;
	ctx->streamBufSize = (Uint32)componentParam->encOpenParam.streamBufSize;
	ctx->ringBuffer =
		componentParam->encOpenParam.ringBufferEnable != 0 ? TRUE : FALSE;
	ctx->ringBufferWrapEnable =
		componentParam->encOpenParam.ringBufferWrapEnable != 0 ? TRUE : FALSE;
	ctx->id = componentParam->videoEncConfig.id;
	ctx->instIdx = com->instIdx;
	ctx->component = com;

	com->context = ctx;
	com->numSinkPortQueue = ctx->streamBufCount;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	com->cache_invalid_en = osal_getenv(ENV_VPU_ENC_OUT_CACHE_NO_INVALIDATE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->encOpenParam.debug;

	VLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncGetBufInfoReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	uint64_t tmp;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
	PortContainerES *srcData = (PortContainerES *) data;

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

	if (srcData == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	osal_memset(buffer, 0x00, sizeof(media_codec_buffer_t));
	buffer->type = MC_VIDEO_STREAM_BUFFER;
	if ((ctx->productID == PRODUCT_ID_420) && (srcData->sliceBufEnable != 0)) {
		buffer->vstream_buf.phy_ptr = srcData->newBsBuf.phys_addr +
			srcData->rdPtr - srcData->newBsBuf.iova;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		buffer->vstream_buf.vir_ptr = (uint8_t *) (
			srcData->newBsBuf.virt_addr + srcData->rdPtr -
			srcData->newBsBuf.iova);
		buffer->vstream_buf.size = srcData->size;
		buffer->vstream_buf.pts = srcData->info.pts;
		buffer->vstream_buf.fd = srcData->newBsBuf.fd;
		buffer->vstream_buf.stream_end = srcData->last;
		buffer->vstream_buf.src_idx = srcData->info.encSrcIdx;
	} else {
		buffer->vstream_buf.phy_ptr = srcData->buf.phys_addr;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		buffer->vstream_buf.vir_ptr = (uint8_t *) (srcData->buf.virt_addr);
		buffer->vstream_buf.size = srcData->size;
		buffer->vstream_buf.pts = srcData->info.pts;
		buffer->vstream_buf.fd = srcData->buf.fd;
		buffer->vstream_buf.stream_end = srcData->last;
		buffer->vstream_buf.src_idx = srcData->info.encSrcIdx;
	}
	if (extraInfo != NULL) {
		media_codec_output_buffer_info_t *bufInfo =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(media_codec_output_buffer_info_t *) extraInfo;
		mc_h264_h265_output_stream_info_t *info =
			&bufInfo->video_stream_info;
		info->frame_index = srcData->info.encPicCnt != 0 ? TRUE : FALSE;
		// TODO update this nalu type
		info->nalu_type = srcData->info.picType;
		if (mc_video_get_h26x_base_type(ctx->id) == MEDIA_CODEC_ID_H264) {
			info->slice_num = (hb_u32)srcData->info.numOfSlices;
			info->dependent_slice_num = 0;
			info->independent_slice_num = 0;
		} else {
			info->slice_num = 0;
			info->dependent_slice_num = (hb_u32)srcData->info.numOfSlices >> 16U;
			info->independent_slice_num = (hb_u32)srcData->info.numOfSlices & 0xFFU;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			info->ssd_y = ((uint64_t)srcData->info.picDistortionHigh << 32) | srcData->info.picDistortionLow;
			info->ssd_cb = ((uint64_t)srcData->info.picDistortionUHigh << 32) | srcData->info.picDistortionULow;
			info->ssd_cr = ((uint64_t)srcData->info.picDistortionVHigh << 32) | srcData->info.picDistortionVLow;
#endif
		}
		info->pic_skipped = (hb_u32)srcData->info.picSkipped;
		info->intra_block_num = (hb_u32)srcData->info.numOfIntra;
		info->skip_block_num = (hb_u32)srcData->info.numOfSkipBlock;
		info->avg_mb_qp = (hb_u32)srcData->info.avgCtuQp;
		info->enc_pic_byte = (hb_u32)srcData->info.encPicByte;
		info->enc_gop_pic_idx = srcData->info.encGopPicIdx;
		info->enc_pic_poc = srcData->info.encPicPoc;
		info->enc_src_idx = (hb_u32)srcData->info.encSrcIdx;
		info->enc_pic_cnt = (hb_u32)srcData->info.encPicCnt;
		info->enc_error_reason = srcData->info.errorReason;
		info->enc_warn_info = srcData->info.warnInfo;
		info->frame_cycle = (hb_u32)srcData->info.frameCycle;
		info->frame_start_addr = srcData->info.frameStartAddr;
		info->frame_size = (hb_s32)srcData->info.frameSize;
		info->temporal_id = srcData->info.temporal_id;
		info->longterm_ref_type = srcData->info.longterm_ref_type;
	}
#ifdef USE_ION
	if ((osal_env_is_empty(com->cache_invalid_en)) && (buffer->vstream_buf.size > 0U)) {
		// Invalide the cache buffer
		if (ctx->productID == PRODUCT_ID_420 &&
			(srcData->sliceBufEnable != 0 ? TRUE : FALSE)) {
			tmp = srcData->rdPtr - srcData->newBsBuf.iova +
				(uint64_t)buffer->vstream_buf.size;
			Uint32 inv_size = (uint32_t)(tmp & 0xffffffffU);
			if (inv_size > srcData->newBsBuf.size) {
				inv_size  = srcData->newBsBuf.size;
			}
			if (vdi_invalidate_dma_memory(ctx->coreIdx, &srcData->newBsBuf,
				0, inv_size, ENC_BS, ctx->handle->instIndex) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Component %s fails to invalidate slice buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, srcData->newBsBuf.phys_addr, inv_size);
			}
		} else {
			if (vdi_invalidate_dma_memory(ctx->coreIdx, &srcData->buf,
				0, buffer->vstream_buf.size, ENC_BS,
				ctx->handle->instIndex) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Component %s fails to invalidate buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, srcData->buf.phys_addr,
					buffer->vstream_buf.size);
			}
		}
	}
#endif

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncCheckBufValidReader(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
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

	if (sinkData->sliceBufEnable != 0) {
		if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
			(buffer->vstream_buf.phy_ptr == sinkData->newBsBuf.phys_addr +
			sinkData->rdPtr - sinkData->newBsBuf.iova) &&
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(buffer->vstream_buf.vir_ptr == (uint8_t *)(
			sinkData->newBsBuf.virt_addr + sinkData->rdPtr -
			sinkData->newBsBuf.iova))) {
			return TRUE;
		}
	} else {
		if ((buffer->type == MC_VIDEO_STREAM_BUFFER) &&
			(buffer->vstream_buf.phy_ptr == sinkData->buf.phys_addr) &&
			(buffer->vstream_buf.vir_ptr ==
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t *) sinkData->buf.virt_addr)) {
			return TRUE;
		}
	}

	VLOG(INFO, "%s[core%02d]%02d Invalid output buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vstream_buf.vir_ptr,
		buffer->vstream_buf.phy_ptr, buffer->vstream_buf.size, MC_VIDEO_STREAM_BUFFER,
		sinkData->buf.virt_addr, sinkData->buf.phys_addr, sinkData->buf.size);

	return FALSE;
}

static Uint32 VideoEncGetPortContainerSizeReader(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncReaderContext *ctx = (VideoEncReaderContext *) com->context;
	PortContainerES *outPort =  (PortContainerES *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (data == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in != FALSE) {
		return 0;
	}

	return outPort->size;
}

ComponentImpl streamReaderComponentImpl = {
	"venc_reader",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerES),
	VIDEO_ENC_READER_DEFAULT_SINK_PORT_NUM,
	VideoEncCreateReader,
	VideoEncGetParamReader,
	VideoEncSetParamReader,
	VideoEncPrepareReader,
	VideoEncExecuteReader,
	VideoEncReleaseReader,
	VideoEncDestroyReader,
	VideoEncGetBufInfoReader,
	VideoEncCheckBufValidReader,
	VideoEncGetPortContainerSizeReader,
};
