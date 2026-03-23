/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[JPGYuvFeeder]"
#define JPG_ENC_FEEDER_DEFAULT_SINK_PORT_NUM 5

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	JpgEncConfig encConfig;
	JpgEncOpenParam encOpenParam;
	Uint32 fbCount;
	Uint32 bitDepth;
	JPG_FRAME_BUF *pFrameBuf;
	jpu_buffer_t *pVbBase;
	BOOL enableConvert;
	JPG_FRAME_BUF pBackFrameBuf;
	jpu_buffer_t pBackVbBase;
	BOOL last;
	Int32 frameOutNum;
	Int32 feedingNum;
	char yuvFileName[MAX_FILE_PATH];
	const char *yuvFilePath;
	osal_file_t fp;
	BOOL debugLevel;
} JpgEncFeederCtx;

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet getFbSize(JpgEncFeederCtx *ctx, JpgFrameFormat subsample,
				JpgCbCrInterLeave cbcrIntlv, PackedFormat packed,
				Uint32 rotation, BOOL scalerOn, Uint32 width,
				Uint32 height, Uint32 bytePerPixel,
				Uint32 *fbLumaSize, Uint32 *fbChromaSize, Uint32 *fbSize,
				Uint32 *fbLumaStride, Uint32 *fbChromaStride, Uint32 *alignWidth,
				Uint32 *alignHeight)
{
	Uint32 fbLumaHeight, fbChromaHeight;
	ComponentImpl *com = (ComponentImpl *)ctx->component;

	if ((fbLumaSize == NULL) || (fbChromaSize == NULL) || (fbSize == NULL) ||
		(fbLumaStride == NULL) || (fbChromaStride == NULL) || (alignWidth == NULL) ||
		(alignHeight == NULL)) {
		JLOG(ERR, "%s[core%02d]%02d Invalid input pointer!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return JPG_RET_FAILURE;
	}
	if (rotation == 90U || rotation == 270U) {
		if (subsample == JPG_FORMAT_422) {
			subsample = JPG_FORMAT_440;
		} else if (subsample == JPG_FORMAT_440) {
			subsample = JPG_FORMAT_422;
		} else {
			JLOG(TRACE, "%s[core%02d]%02d Subsample is %d!\n",
				FILE_TAG, com->coreIdx, com->instIdx, subsample);
		}
	}

	*alignWidth = ((subsample == JPG_FORMAT_420) || (subsample == JPG_FORMAT_422)) ?
		JPU_CEIL(16U, width) : JPU_CEIL(8U, width);
	*alignHeight = ((subsample == JPG_FORMAT_420) || (subsample == JPG_FORMAT_440)) ?
		JPU_CEIL(16U, height) : JPU_CEIL(8U, height);

	JLOG(INFO, "%s[core%02d]%02d AllocateFrameBuffer subsample=%d cbcrIntlv=%d packed=%d "
		"alignedwidth=%d alignheight=%d.\n",
		FILE_TAG, com->coreIdx, com->instIdx, subsample, cbcrIntlv, packed, *alignWidth, *alignHeight);

	GetJpgFrameBufStride(subsample, cbcrIntlv, packed, scalerOn, *alignWidth,
		*alignHeight, bytePerPixel, fbLumaStride, &fbLumaHeight,
		fbChromaStride, &fbChromaHeight, NULL, NULL);

	*fbLumaSize   = (*fbLumaStride) * fbLumaHeight;
	*fbChromaSize = (*fbChromaStride) * fbChromaHeight;

	if (cbcrIntlv == JPG_CBCR_SEPARATED) {
		/* fbChromaSize MUST be zero when format is packed mode */
		*fbSize = (*fbLumaSize) + 2U * (*fbChromaSize);
	} else {
		/* Semi-planar */
		*fbSize = (*fbLumaSize) + (*fbChromaSize);
	}

	JLOG(INFO, "%s[core%02d]%02d FbLumaStride=%d fbLumaHeight=%d fbChromaStride=%d "
		"fbChromaHeight=%d, fbLumaSize=%d, fbChromaSize=%d.\n",
		FILE_TAG, com->coreIdx, com->instIdx, *fbLumaStride, fbLumaHeight, *fbChromaStride, fbChromaHeight,
		*fbLumaSize, *fbChromaSize);

	return JPG_RET_SUCCESS;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void setFrameBuffer(JPG_FRAME_BUF *frameBuf, jpu_buffer_t *vb,
				JpgFrameFormat sourceSubsample, JpgCbCrInterLeave cbcrIntlv,
				Uint32 fbLumaSize, Uint32 fbChromaSize,
				Uint32  fbLumaStride, Uint32 fbChromaStride,
				Uint32 alignWidth, Uint32 alignHeight, Uint32 idx)
{
	frameBuf->Format = (uint32_t)sourceSubsample;
	frameBuf->Index  = idx;
	frameBuf->vbY.phys_addr = vb->phys_addr;
	frameBuf->vbY.iova = vb->iova;
	frameBuf->vbY.virt_addr = vb->virt_addr;
	frameBuf->vbY.size = fbLumaSize;
	frameBuf->vbY.fd = vb->fd;

	if (fbChromaSize != 0U) {
		frameBuf->vbCb.phys_addr = frameBuf->vbY.phys_addr + frameBuf->vbY.size;
		frameBuf->vbCb.iova = frameBuf->vbY.iova + frameBuf->vbY.size;
		frameBuf->vbCb.virt_addr = frameBuf->vbY.virt_addr + frameBuf->vbY.size;
		frameBuf->vbCb.size = fbChromaSize;
		frameBuf->vbCb.fd = 0;

		frameBuf->vbCr.phys_addr = (cbcrIntlv == JPG_CBCR_SEPARATED) ?
			(frameBuf->vbCb.phys_addr + frameBuf->vbCb.size) : 0U;
		frameBuf->vbCr.iova = (cbcrIntlv == JPG_CBCR_SEPARATED) ?
			(frameBuf->vbCb.iova + frameBuf->vbCb.size) : 0U;
		frameBuf->vbCr.virt_addr = (cbcrIntlv == JPG_CBCR_SEPARATED) ?
			(frameBuf->vbCb.virt_addr + frameBuf->vbCb.size) : 0U;
		frameBuf->vbCr.size = (cbcrIntlv == JPG_CBCR_SEPARATED) ? fbChromaSize : 0U;
		frameBuf->vbCr.fd = 0;
	}

	frameBuf->strideY = fbLumaStride;
	frameBuf->strideC = fbChromaStride;
	frameBuf->width = alignWidth;
	frameBuf->height = alignHeight;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet allocateFrameBuffer(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	JpgEncOpenParam *encOpenParam = &ctx->encOpenParam;
	JpgCbCrInterLeave cbcrIntlv = encOpenParam->chromaInterleave;
	JpgFrameFormat sourceSubsample = encOpenParam->sourceFormat;
	PackedFormat packedFormat = encOpenParam->packedFormat;
	Uint32  fbLumaSize, fbChromaSize, fbSize;
	Uint32  fbLumaStride, fbChromaStride;
	Uint32 alignWidth, alignHeight;
	Uint32  i, j;
	BOOL scalerOn = FALSE;
	Uint32 bitDepth = ctx->bitDepth;
	Uint32  bytePerPixel = (bitDepth + 7U)/8U;

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return JPG_RET_FAILURE;
	}

	if (getFbSize(ctx, sourceSubsample,
		cbcrIntlv, packedFormat,
		0, scalerOn, encOpenParam->picWidth,
		encOpenParam->picHeight, bytePerPixel, &fbLumaSize,
		&fbChromaSize, &fbSize, &fbLumaStride, &fbChromaStride,
		&alignWidth, &alignHeight) != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to get fb size.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return JPG_RET_FAILURE;
	}

	// allocate back frame buffer for convert yuv
	if (ctx->enableConvert) {
		ctx->pBackVbBase.size = fbSize;
		if (jdi_allocate_dma_memory(com->coreIdx, &ctx->pBackVbBase, ENC_SRC, taskCtx->instIdx) < 0) {
			ctx->pBackVbBase.size = 0;
			JLOG(ERR, "%s[core%02d]%02d Fail to allocate back frame buffer size=%d.\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->pBackVbBase.size);
			return JPG_RET_FAILURE;
		}
		setFrameBuffer(&ctx->pBackFrameBuf, &ctx->pBackVbBase,
			sourceSubsample, cbcrIntlv,
			fbLumaSize, fbChromaSize, fbLumaStride, fbChromaStride,
			alignWidth, alignHeight, 0);
	}

	if (ctx->encConfig.convert_format != ctx->encConfig.pix_fmt) {
		cbcrIntlv = ((ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV400) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV420P) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV444P) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUYV422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YVYU422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_UYVY422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_UYVY422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_VYUY422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV444)) ? JPG_CBCR_SEPARATED :
			(((ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV12) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV16) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV24)) ? JPG_CBCR_INTERLEAVE :
			JPG_CRCB_INTERLEAVE);
		sourceSubsample = ((ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV420P) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV12) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV21)) ? JPG_FORMAT_420 :
			(((ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV16) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV61) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUYV422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_UYVY422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YVYU422) ||
			(ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_VYUY422)) ? JPG_FORMAT_422 :
			((ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV400) ? JPG_FORMAT_400 :
			JPG_FORMAT_444));
		if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUYV422) {
			packedFormat = PACKED_JPG_FORMAT_422_YUYV;
		} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_UYVY422) {
			packedFormat = PACKED_JPG_FORMAT_422_UYVY;
		} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YVYU422) {
			packedFormat = PACKED_JPG_FORMAT_422_YVYU;
		} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_VYUY422) {
			packedFormat = PACKED_JPG_FORMAT_422_VYUY;
		} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV444) {
			packedFormat = PACKED_JPG_FORMAT_444;
		} else {
			packedFormat = PACKED_JPG_FORMAT_NONE;
		}
		if (getFbSize(ctx, sourceSubsample, cbcrIntlv, packedFormat,
			0, scalerOn, encOpenParam->picWidth,
			encOpenParam->picHeight, bytePerPixel, &fbLumaSize,
			&fbChromaSize, &fbSize, &fbLumaStride, &fbChromaStride,
			&alignWidth, &alignHeight) != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to get fb size.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			if (ctx->pBackVbBase.size != 0U) {
				jdi_free_dma_memory(com->coreIdx, &ctx->pBackVbBase);
			}
			return JPG_RET_FAILURE;
		}
	}

	if (ctx->encConfig.externel_buffer) {
		for (i = 0; i < ctx->fbCount; i++) {
			osal_memset(&ctx->pVbBase[i], 0x00, sizeof(jpu_buffer_t));
			ctx->pVbBase[i].size = fbSize;
			ctx->pVbBase[i].phys_addr = (~0UL);
		}
		JLOG(INFO, "%s[core%02d]%02d Using external frame buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
	} else {
		for (i = 0; i < ctx->fbCount; i++) {
			ctx->pVbBase[i].size = fbSize;
			if (jdi_allocate_dma_memory(com->coreIdx, &(ctx->pVbBase[i]), ENC_SRC, taskCtx->instIdx) < 0) {
				ctx->pVbBase[i].size = 0;
				JLOG(ERR, "%s[core%02d]%02d Fail to allocate frame buffer size=%d\n",
					FILE_TAG, com->coreIdx, com->instIdx, ctx->pVbBase[i].size);
				for (j = 0; j < i; j++) {
					jdi_free_dma_memory(com->coreIdx, &ctx->pVbBase[i]);
					osal_memset(&ctx->pVbBase[i], 0x00, sizeof(jpu_buffer_t));
				}
				if (ctx->pBackVbBase.size != 0U) {
					jdi_free_dma_memory(com->coreIdx, &ctx->pBackVbBase);
				}
				return JPG_RET_FAILURE;
			}
		}
	}

	for (i = 0; i < ctx->fbCount; i++) {
		setFrameBuffer(&ctx->pFrameBuf[i], &ctx->pVbBase[i],
			sourceSubsample, cbcrIntlv,
			fbLumaSize, fbChromaSize, fbLumaStride, fbChromaStride,
			alignWidth, alignHeight, i);
	}

	return JPG_RET_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component JpgEncCreateYuvFeeder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	JpgEncFeederCtx *ctx;

	if (componentParam == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgEncFeederCtx *) osal_malloc(sizeof(JpgEncFeederCtx));
	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate JpgEncFeederCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}

	osal_memset((void *)ctx, 0x00, sizeof(JpgEncFeederCtx));
	ctx->encConfig = componentParam->jpgEncConfig;
	ctx->encOpenParam = componentParam->jpgEncOpenParam;
	ctx->fbCount = ctx->encOpenParam.sourceBufCount;
	ctx->bitDepth = (ctx->encOpenParam.jpg12bit == FALSE) ? 8U : 12U;
	ctx->last = FALSE;
	ctx->enableConvert = ctx->encConfig.enable_convert;
	ctx->frameOutNum =
		componentParam->jpgEncConfig.start_info.video_enc_startup_params.receive_frame_number;
	ctx->instIdx = com->instIdx;
	ctx->component = com;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ctx->yuvFilePath = osal_getenv(ENV_JPU_ENC_INPUT_FILE_PATH);
	ctx->debugLevel = componentParam->jpgEncOpenParam.debug;

	com->context = ctx;
	com->numSinkPortQueue = ctx->encOpenParam.sourceBufCount;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->jpgEncOpenParam.debug;

	JLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component)com;
}

static CNMComponentParamRet JpgEncGetParamYuvFeeder(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *) com->context;
	ParamEncJPEGYUVBuffer *allocFb;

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
	case GET_PARAM_YUVFEEDER_FRAME_BUF:
		if (ctx->pFrameBuf == NULL) {
			ret = CNM_COMPONENT_PARAM_NOT_READY;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			allocFb = (ParamEncJPEGYUVBuffer *)data;
			allocFb->pBackFrameBuf = &ctx->pBackFrameBuf;
			allocFb->pBackVbBase = &ctx->pBackVbBase;
			allocFb->pFrameBuf = ctx->pFrameBuf;
			allocFb->pVbBase = ctx->pVbBase;
		}
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet JpgEncSetParamYuvFeeder(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *) com->context;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case SET_PARAM_RECEIVE_NUMBER_PARAMS:
		if (data == NULL) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			ret = CNM_COMPONENT_PARAM_FAILURE;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			ctx->frameOutNum = *(Int32 *) data;
			ctx->encConfig.start_info.video_enc_startup_params.receive_frame_number =
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				*(int *) data;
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
 * PrepareYuvFeeder - prepare yuv feeder component
 * @com [in]: pointer to component object.
 * @done [out]: if prepare is done.
 *
 * Prepare yuv feeder, some work like below:
 * - request frame buffer from jpu
 * - fill frame buffer to sinkPort's inputQ
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncPrepareYuvFeeder(ComponentImpl *com, BOOL *done)
{
	JpgRet ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *)com->context;
	Uint32 i;
	PortContainerYuv defaultData;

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

	*done = FALSE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pFrameBuf = (JPG_FRAME_BUF *) osal_malloc(ctx->fbCount *
						sizeof(JPG_FRAME_BUF));
	if (ctx->pFrameBuf == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate frame buffer room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	osal_memset((void *)ctx->pFrameBuf, 0x00, ctx->fbCount * sizeof(JPG_FRAME_BUF));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pVbBase = (jpu_buffer_t *) osal_malloc(ctx->fbCount * sizeof(jpu_buffer_t));
	if (ctx->pVbBase == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate vb room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx->pFrameBuf);
		ctx->pFrameBuf = NULL;
		return FALSE;
	}
	osal_memset((void *)ctx->pVbBase, 0x00, ctx->fbCount * sizeof(jpu_buffer_t));

	/* request frame buffer from jpu */
	ret = allocateFrameBuffer(com);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate frame buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx->pFrameBuf);
		ctx->pFrameBuf = NULL;
		osal_free(ctx->pVbBase);
		ctx->pVbBase = NULL;
		return FALSE;
	}

	/* Fill default data into the input queue of the sink port. */
	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	osal_memset(&defaultData, 0x00, sizeof(PortContainerYuv));
	for (i = 0; i < ctx->fbCount; i++) {
		defaultData.srcFbIndex = (Int32)i;
		Queue_Enqueue(com->sinkPort.inputQ, (void *)&defaultData);
	}

	if ((ctx->yuvFilePath != NULL) && strcmp(ctx->yuvFilePath, "") != 0) {
		(void)snprintf(ctx->yuvFileName, sizeof(ctx->yuvFileName), "%s_%d.yuv",
			ctx->yuvFilePath, ctx->instIdx);
		ctx->fp = osal_fopen(ctx->yuvFileName, "wb");
		if (ctx->fp == NULL) {
			JLOG(INFO, "%s[core%02d]%02d Fail to open yuv file \"%s\".\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->yuvFileName);
		} else {
			JLOG(INFO, "%s[core%02d]%02d Success to open yuv file \"%s\".\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->yuvFileName);
		}
	}

	*done = TRUE;

	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncExecuteYuvFeeder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *)com->context;
	PortContainerYuv *sinkData = (PortContainerYuv *)out;
	Int32 fbIdx;
	JPG_FRAME_BUF *pFrame;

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

	if (ctx->last) {
		sinkData->reuse = TRUE;
		sinkData->last = TRUE;
		return TRUE;
	}

	fbIdx = sinkData->srcFbIndex;
	if (fbIdx < 0 || fbIdx >= (Int32)ctx->fbCount) {
		JLOG(ERR, "%s[core%02d]%02d Fail to execute feeder for invalid fb index(%d)!\n",
			FILE_TAG, com->coreIdx, com->instIdx, fbIdx);
		return FALSE;
	}
	pFrame = &ctx->pFrameBuf[fbIdx];
	sinkData->fb.stride = (Int32)pFrame->strideY;
	sinkData->fb.strideC = (Int32)pFrame->strideC;
	sinkData->fb.bufY = pFrame->vbY.phys_addr;
	sinkData->fb.bufCb = pFrame->vbCb.phys_addr;
	sinkData->fb.bufCr = pFrame->vbCr.phys_addr;
	sinkData->fb.bufYSize = pFrame->vbY.size;
	sinkData->fb.bufCbSize = pFrame->vbCb.size;
	sinkData->fb.bufCrSize = pFrame->vbCr.size;
	sinkData->fb.bufYIova = pFrame->vbY.iova;
	sinkData->fb.bufCbIova = pFrame->vbCb.iova;
	sinkData->fb.bufCrIova = pFrame->vbCr.iova;
	sinkData->fb.width = (Int32)pFrame->width;
	sinkData->fb.height = (Int32)pFrame->height;
	sinkData->fb.size = ctx->pVbBase[fbIdx].size;
	sinkData->reuse = FALSE;
	sinkData->ownedByClient = TRUE;
	ctx->feedingNum++;
	if ((ctx->feedingNum > ctx->frameOutNum) && (ctx->frameOutNum > 0)) {
		ctx->last = TRUE;
		sinkData->last = ctx->last;
		return TRUE;
	}

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void JpgEncReleaseYuvFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *)com->context;
	Uint32 i = 0;

	if (ctx != NULL) {
		if ((ctx->pVbBase != NULL) && (ctx->encConfig.externel_buffer == FALSE)) {
			for (i = 0; i < ctx->fbCount; i++) {
				if ((ctx->pVbBase[i].phys_addr != 0U) && (ctx->pVbBase[i].size != 0U)) {
					jdi_free_dma_memory(com->coreIdx, &ctx->pVbBase[i]);
					osal_memset(&ctx->pVbBase[i], 0x00, sizeof(jpu_buffer_t));
				}
			}
		}
		if ((ctx->pBackVbBase.phys_addr != 0U) && (ctx->pBackVbBase.size != 0U)) {
			jdi_free_dma_memory(com->coreIdx, &ctx->pBackVbBase);
			osal_memset(&ctx->pBackVbBase, 0x00, sizeof(jpu_buffer_t));
		}
	}
}

static BOOL JpgEncDestroyYuvFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *)com->context;

	if (ctx != NULL) {
		if (ctx->pFrameBuf != NULL) {
			osal_free(ctx->pFrameBuf);
		}
		if (ctx->pVbBase != NULL) {
			osal_free(ctx->pVbBase);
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

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncGetBufInfoFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *)com->context;
	PortContainerYuv *sinkData = (PortContainerYuv *)data;
	Int32 fbIdx;
	JPG_FRAME_BUF *pFrame;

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

	fbIdx = sinkData->srcFbIndex;
	if ((fbIdx < 0) || (fbIdx >= (Int32)ctx->fbCount)) {
		JLOG(ERR, "%s[core%02d]%02d Fail to get buffer info for invalid fb index(%d)!\n",
			FILE_TAG, com->coreIdx, com->instIdx, fbIdx);
		return FALSE;
	}
	pFrame = &ctx->pFrameBuf[fbIdx];
	buffer->type = MC_VIDEO_FRAME_BUFFER;
	buffer->vframe_buf.phy_ptr[0] = pFrame->vbY.phys_addr;
	buffer->vframe_buf.phy_ptr[1] = pFrame->vbCb.phys_addr;
	buffer->vframe_buf.phy_ptr[2] = pFrame->vbCr.phys_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vframe_buf.vir_ptr[0] = (uint8_t*)pFrame->vbY.virt_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vframe_buf.vir_ptr[1] = (uint8_t*)pFrame->vbCb.virt_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vframe_buf.vir_ptr[2] = (uint8_t*)pFrame->vbCr.virt_addr;
	buffer->vframe_buf.size = sinkData->fb.size;
	buffer->vframe_buf.compSize[0] = pFrame->vbY.size;
	buffer->vframe_buf.compSize[1] = pFrame->vbCb.size;
	buffer->vframe_buf.compSize[2] = pFrame->vbCr.size;
	buffer->vframe_buf.width = sinkData->fb.width;
	buffer->vframe_buf.height = sinkData->fb.height;
	buffer->vframe_buf.pix_fmt = ctx->encConfig.pix_fmt;
	buffer->vframe_buf.stride = sinkData->fb.stride;
	buffer->vframe_buf.vstride = sinkData->fb.strideC;
	buffer->vframe_buf.fd[0] = pFrame->vbY.fd;
	buffer->vframe_buf.fd[1] = 0;
	buffer->vframe_buf.fd[2] = 0;
	buffer->vframe_buf.pts = 0;
	buffer->vframe_buf.frame_end = FALSE;
	buffer->vframe_buf.flags = 0;
	buffer->vframe_buf.src_idx = sinkData->srcFbIndex;

	return TRUE;
}

/* code review E1: No need to return value */
static void readBufData(ComponentImpl * com, media_codec_buffer_t * buffer) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *) com->context;
	Int32 i;

	if (ctx->fp == NULL) {
		return;
	}
	for (i = 0; i < 3; i++) {
		if ((buffer->vframe_buf.vir_ptr[i] != NULL) &&
			(buffer->vframe_buf.size != 0U) &&
			(buffer->vframe_buf.compSize[i] != 0U)) {
			osal_fwrite(buffer->vframe_buf.vir_ptr[i],
				(int32_t)buffer->vframe_buf.compSize[i], 1, ctx->fp);
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncCheckBufValidFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *) com->context;
	PortContainerYuv *sinkData = (PortContainerYuv *) data;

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

	if (ctx->encConfig.externel_buffer != FALSE) {
		if ((buffer->type == MC_VIDEO_FRAME_BUFFER) &&
			(buffer->vframe_buf.vir_ptr[0] != NULL) &&
			(buffer->vframe_buf.phy_ptr[0] != 0U)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ctx->debugLevel >= DEBUG_LEVEL3) {
				if (((ctx->pFrameBuf[sinkData->srcFbIndex].vbY.virt_addr != 0U) &&
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
					((uint8_t *)ctx->pFrameBuf[sinkData->srcFbIndex].vbY.virt_addr !=
					buffer->vframe_buf.vir_ptr[0])) ||
					((sinkData->fb.bufY != 0U) &&
					(sinkData->fb.bufY != (PhysicalAddress)-1) &&
					(sinkData->fb.bufY != buffer->vframe_buf.phy_ptr[0]))) {
					JLOG(INFO, "%s[core%02d]%02d Invalid external input buffer information: "
						"Buffer type=%d, Virtual addr=%p, Physical addr =0x%llx. It's in using!\n",
						FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
						buffer->vframe_buf.phy_ptr[0]);
				}
			}
			sinkData->fb.bufY = buffer->vframe_buf.phy_ptr[0];
			sinkData->fb.bufCb = buffer->vframe_buf.phy_ptr[1];
			sinkData->fb.bufCr = buffer->vframe_buf.phy_ptr[2];
#if defined(J6)
			sinkData->fb.bufYIova = 0;
			sinkData->fb.bufCbIova = 0;
			sinkData->fb.bufCrIova = 0;
#else
			sinkData->fb.bufYIova = sinkData->fb.bufY;
			sinkData->fb.bufCbIova = sinkData->fb.bufCb;
			sinkData->fb.bufCrIova = sinkData->fb.bufCr;
#endif
			sinkData->fb.bufYSize = buffer->vframe_buf.compSize[0];
			sinkData->fb.bufCbSize = buffer->vframe_buf.compSize[1];
			sinkData->fb.bufCrSize = buffer->vframe_buf.compSize[2];
			sinkData->fb.size = buffer->vframe_buf.size;
			sinkData->pts = buffer->vframe_buf.pts;
			ctx->pFrameBuf[sinkData->srcFbIndex].vbY.virt_addr =
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(Uint64)buffer->vframe_buf.vir_ptr[0];
			ctx->pFrameBuf[sinkData->srcFbIndex].vbCb.virt_addr =
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(Uint64)buffer->vframe_buf.vir_ptr[1];
			ctx->pFrameBuf[sinkData->srcFbIndex].vbCr.virt_addr =
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(Uint64)buffer->vframe_buf.vir_ptr[2];
			if (buffer->vframe_buf.frame_end == TRUE) {
				sinkData->last = TRUE;
				ctx->last = TRUE;
				JLOG(INFO, "%s[core%02d]%02d Component %s reaches the last external frame.\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name);
			}
			readBufData(com, buffer);
#ifdef CONFIG_HOBOT_CODEC_PAC
#ifdef USE_ION
			// Flush the cache buffer
			if (sinkData->fb.size > 0) {
				ctx->pVbBase[sinkData->srcFbIndex].fd = buffer->vframe_buf.fd[0];
				if (jdi_flush_dma_memory(com->coreIdx, &ctx->pVbBase[sinkData->srcFbIndex], 0,
					sinkData->fb.size) < 0 ) {
					JLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name,
						ctx->pVbBase[sinkData->srcFbIndex].phys_addr, sinkData->fb.size);
				}
			}
#endif
#endif
			return TRUE;
		}

		JLOG(WARN, "%s[core%02d]%02d Invalid external input buffer information: "
			"Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n"
			"The right buffer information "
			"should be Buffer type=%d, Virtual addr=0x%llx, "
			"Physical addr=0x%llx, Size=%u.\n",
			FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
			buffer->vframe_buf.phy_ptr[0], buffer->vframe_buf.size, MC_VIDEO_FRAME_BUFFER,
			ctx->pFrameBuf[sinkData->srcFbIndex].vbY.virt_addr,
			sinkData->fb.bufY, ctx->pVbBase[sinkData->srcFbIndex].size);
		return FALSE;
	}

	if ((buffer->type == MC_VIDEO_FRAME_BUFFER) &&
		(buffer->vframe_buf.phy_ptr[0] == sinkData->fb.bufY) &&
		(buffer->vframe_buf.vir_ptr[0] ==
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *)ctx->pFrameBuf[sinkData->srcFbIndex].vbY.virt_addr) &&
		(buffer->vframe_buf.size <= sinkData->fb.size)) {
		sinkData->fb.size = buffer->vframe_buf.size;
		sinkData->pts = buffer->vframe_buf.pts;
		if (buffer->vframe_buf.frame_end == TRUE) {
			sinkData->last = TRUE;
			ctx->last = TRUE;
			JLOG(INFO, "%s[core%02d]%02d Component %s reaches the last frame.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		readBufData(com, buffer);
#ifdef USE_ION
		// Flush the cache buffer
		if (sinkData->fb.size > 0U) {
			if (jdi_flush_dma_memory(com->coreIdx, &ctx->pVbBase[sinkData->srcFbIndex], 0,
				sinkData->fb.size) < 0 ) {
				JLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name,
					ctx->pVbBase[sinkData->srcFbIndex].phys_addr, sinkData->fb.size);
			}
		}
#endif
		return TRUE;
	}

	JLOG(INFO, "%s[core%02d]%02d Invalid input buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n The right buffer information "
		"should be Buffer type=%d, Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
		buffer->vframe_buf.phy_ptr[0], buffer->vframe_buf.size, MC_VIDEO_FRAME_BUFFER,
		ctx->pFrameBuf[sinkData->srcFbIndex].vbY.virt_addr, sinkData->fb.bufY,
		sinkData->fb.size);

	return FALSE;
}

static Uint32 JpgEncGetPortContainerSizeFeeder(struct ComponentImpl *com,
					PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncFeederCtx *ctx = (JpgEncFeederCtx *)com->context;
	PortContainerYuv *inPort = (PortContainerYuv *) data;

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

	return inPort->fb.size;
}

ComponentImpl jpgYuvFeederComponentImpl = {
	"jenc_feeder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerYuv),
	JPG_ENC_FEEDER_DEFAULT_SINK_PORT_NUM,
	JpgEncCreateYuvFeeder,
	JpgEncGetParamYuvFeeder,
	JpgEncSetParamYuvFeeder,
	JpgEncPrepareYuvFeeder,
	JpgEncExecuteYuvFeeder,
	JpgEncReleaseYuvFeeder,
	JpgEncDestroyYuvFeeder,
	JpgEncGetBufInfoFeeder,
	JpgEncCheckBufValidFeeder,
	JpgEncGetPortContainerSizeFeeder,
};
