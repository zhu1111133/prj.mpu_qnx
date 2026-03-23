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

#define FILE_TAG "[JPGDecRenderer]"
#define JPG_DEC_RENDER_DEFAULT_SINK_PORT_NUM 5
#define MAX_JPG_SEQ_NUM 10

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	JpgDecHandle handle;
	JpgDecConfig decConfig;
	JpgDecInitialInfo *initialInfo;
	JpgDecOpenParam decOpenParam;
	JPG_FRAME_BUF *pFbSrcMem;
	jpu_buffer_t *pVbBase;
	JPG_FRAME_BUF backFbSrcMem;
	jpu_buffer_t backVbBase;

	Uint32 fbCount;
	Uint32 fbSize;
	BOOL fbAllocated;
	JpgRet errCode;
	Queue *seqMemQ;
	BOOL remainingFbs[MAX_REG_FRAME];
	osal_mutex_attr_t lockAttr;
	osal_mutex_t lock;
} JpgDecRendererCtx;

typedef struct JpgDecSeqMemInfo {
	Uint32 linearNum;
	Uint32 remainingCount;
	Uint32 sequenceNo;
	jpu_buffer_t pVbBase[MAX_REG_FRAME];
} JpgDecSeqMemInfo;

/**
 * CreateRenderer - create jpeg renderer
 * @com [in]: pointer to component object.
 * @componentParam [in]: component param.
 *
 * create jpeg renderer
 * - create & init renderer context
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component JpgDecCreateRenderer(ComponentImpl *com,
					mc_component_config *componentParam)
{
	JpgDecRendererCtx *ctx;

	if (componentParam == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgDecRendererCtx *)osal_malloc(sizeof(JpgDecRendererCtx));
	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate JpgDecRendererCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset(ctx, 0x00, sizeof(JpgDecRendererCtx));
	ctx->instIdx = com->instIdx;
	ctx->component = com;
	ctx->decConfig = componentParam->jpgDecConfig;
	ctx->decOpenParam = componentParam->jpgDecOpenParam;
	ctx->fbAllocated = FALSE;
	ctx->seqMemQ = Queue_Create(MAX_JPG_SEQ_NUM, (uint32_t)sizeof(JpgDecSeqMemInfo));
	if (ctx->seqMemQ == NULL){
		JLOG(ERR, "%s[core%02d]%02d Fail to create seq queue.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx);
		return NULL;
	}
	ctx->lockAttr = osal_mutex_attr_create();
	if (ctx->lockAttr == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to create lock attr.\n", FILE_TAG, com->coreIdx, com->instIdx);
		Queue_Destroy(ctx->seqMemQ);
		osal_free(ctx);
		return NULL;
	}

	ctx->lock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->lock == NULL){
		JLOG(ERR, "%s[core%02d]%02d Fail to create lock.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_mutex_attr_destroy(ctx->lockAttr);
		Queue_Destroy(ctx->seqMemQ);
		osal_free(ctx);
		return NULL;
	}

	com->context = ctx;
	com->numSinkPortQueue = ctx->decConfig.frameBufCount;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	com->cache_invalid_en = osal_getenv(ENV_JPU_DEC_OUT_CACHE_NO_INVALIDATE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->jpgDecOpenParam.debug;

	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component)com;
}

static CNMComponentParamRet JpgDecGetParamRenderer(ComponentImpl *from,
			ComponentImpl *com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *)com->context;
	ParamJpegDecFrameBuf *allocFb;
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

	if (ctx->fbAllocated == FALSE) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainer *) data;
		container->consumed = TRUE;
		break;
	case GET_PARAM_RENDERER_FRAME_BUF:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		allocFb = (ParamJpegDecFrameBuf *) data;
		allocFb->stride = ctx->pFbSrcMem[0].strideY;
		allocFb->num = ctx->fbCount;
		allocFb->fb = ctx->pFbSrcMem;
		allocFb->fbSize = ctx->fbSize;
		allocFb->backFb = &ctx->backFbSrcMem;
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

/* code review E1: No need to return value */
static void freeFrameBuffer(Int32 coreIdx, Int32 idx, JpgDecSeqMemInfo * info)
{
	if ((idx >= 0) && (info->pVbBase[idx].phys_addr != 0U) && (info->pVbBase[idx].size > 0U)) {
		jdi_free_dma_memory(coreIdx, &info->pVbBase[idx]);
		osal_memset((void *)&info->pVbBase[idx], 0x00, sizeof(jpu_buffer_t));
	}
}

/* code review E1: No need to return value */
static void releaseFrame(ComponentImpl *com, JpgDecOutputInfo* result)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	osal_mutex_lock(ctx->lock);
	if (result->indexFrameDisplay >= 0) {
		if (ctx->initialInfo->sequenceNo != result->sequenceNo) {
			// Free a framebuffer of previous sequence
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			JpgDecSeqMemInfo* memInfo = Queue_Peek(ctx->seqMemQ);
			if (memInfo != NULL) {
				// release linear fb
				freeFrameBuffer(com->coreIdx, result->indexFrameDisplay, memInfo);
				if (memInfo->remainingCount == 0U) {
					JLOG(WARN, "%s[core%02d]%02d <%s:%d> RemainingCout must be greater than zero\n",
						FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
				} else {
					memInfo->remainingCount--;
				}
				if (memInfo->remainingCount == 0U) {
					Queue_Dequeue(ctx->seqMemQ);
				}
			}
		}
	}
	osal_mutex_unlock(ctx->lock);
}

static JpgRet setParamfreeFrameBuffers(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	Uint32 idx;
	BOOL remainingFbs[MAX_REG_FRAME] = { FALSE };
	JpgDecSeqMemInfo seqMem = { 0 };

	osal_mutex_lock(ctx->lock);
	for (idx = 0; idx < ctx->fbCount; idx++) {
		// here we should check the fb that will change the remainingFbs flag
		if (ctx->remainingFbs[idx]) {
			seqMem.remainingCount++;
			ctx->remainingFbs[idx] = FALSE;
			remainingFbs[idx] = TRUE;
		}
	}

	seqMem.linearNum = ctx->fbCount;
	osal_memcpy((void *)seqMem.pVbBase, ctx->pVbBase, sizeof(jpu_buffer_t) * ctx->fbCount);

	for (idx = 0; idx < MAX_REG_FRAME; idx++) {
		if (remainingFbs[idx] == FALSE) {
			freeFrameBuffer(com->coreIdx, (int32_t)idx, &seqMem);
		}
	}

	if (seqMem.remainingCount > 0U) {
		Queue_Enqueue(ctx->seqMemQ, (void *)&seqMem);
	}

	ctx->fbAllocated = FALSE;
	osal_mutex_unlock(ctx->lock);
	JLOG(INFO, "%s[core%02d]%02d Sequence changed and remain buffer count %d(total=%d).\n",
		FILE_TAG, com->coreIdx, com->instIdx, seqMem.remainingCount, seqMem.linearNum);

	return JPG_RET_SUCCESS;
}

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
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	JpgDecOpenParam *decOpenParam = &ctx->decOpenParam;
	JpgDecConfig *decConfig = &ctx->decConfig;
	JpgDecInitialInfo *initialInfo = ctx->initialInfo;
	JpgFrameFormat subsample = (decConfig->subsample == JPG_FORMAT_MAX) ?
			initialInfo->sourceFormat : decConfig->subsample;
	JpgCbCrInterLeave cbcrIntlv = decOpenParam->chromaInterleave;
	PackedFormat packed = decOpenParam->packedFormat;
	Uint32 rotation = decOpenParam->rotation;
	BOOL scalerOn = (decConfig->iHorScaleMode != 0U || decConfig->iVerScaleMode != 0U) ?
						TRUE : FALSE;
	Uint32 decodingWidth, decodingHeight, tempWidth;
	Uint32 bitDepth = initialInfo->bitDepth;
	Uint32 framebufWidth = 0, framebufHeight = 0;
	Uint32 fbLumaStride, fbLumaHeight, fbChromaStride, fbChromaHeight;
	Uint32 fbLumaSize, fbChromaSize, fbSize;
	Uint32 i, j;
	Uint32 bytePerPixel = (bitDepth + 7U)/8U;
	Uint32 fbPreLumaStride, fbPreChromaStride;

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return JPG_RET_FAILURE;
	}

	if ((initialInfo->sourceFormat == JPG_FORMAT_420) ||
		(initialInfo->sourceFormat == JPG_FORMAT_422)) {
		framebufWidth = JPU_CEIL(16U, (Uint32)initialInfo->picWidth);
	} else {
		framebufWidth = JPU_CEIL(8U, (Uint32)initialInfo->picWidth);
	}

	if ((initialInfo->sourceFormat == JPG_FORMAT_420) ||
		(initialInfo->sourceFormat == JPG_FORMAT_440)) {
		framebufHeight = JPU_CEIL(16U, (Uint32)initialInfo->picHeight);
	} else {
		framebufHeight = JPU_CEIL(8U, (Uint32)initialInfo->picHeight);
	}

	decodingWidth = framebufWidth >> decConfig->iHorScaleMode;
	decodingHeight = framebufHeight >> decConfig->iVerScaleMode;

	if ((decOpenParam->packedFormat != PACKED_JPG_FORMAT_NONE) &&
		(decOpenParam->packedFormat != PACKED_JPG_FORMAT_444)) {
		/* When packed format, scale-down resolution should be multiple of 2 */
		decodingWidth = JPU_CEIL(2U, decodingWidth);
	}

	/* allocate frame buffer */
	tempWidth = decodingWidth;
	decodingWidth = (decConfig->rotation == 90U || decConfig->rotation == 270U) ?
		decodingHeight : decodingWidth;
	decodingHeight = (decConfig->rotation == 90U || decConfig->rotation == 270U) ?
		tempWidth : decodingHeight;
	if (decConfig->roiEnable != 0U) {
		decodingWidth = (Uint32)initialInfo->roiFrameWidth;
		//framebufWidth = decodingWidth;
		decodingHeight = (Uint32)initialInfo->roiFrameHeight;
		//framebufHeight = decodingHeight;
	}

	// Check restrictions
	if (decOpenParam->rotation != 0U || decOpenParam->mirror != JPG_MIRDIR_NONE) {
		if (decOpenParam->outputFormat != JPG_FORMAT_MAX &&
			decOpenParam->outputFormat != initialInfo->sourceFormat) {
			if ((decOpenParam->rotation == 90U ||
				decOpenParam->rotation == 270U) &&
				(initialInfo->sourceFormat == JPG_FORMAT_422) &&
				(decOpenParam->outputFormat == JPG_FORMAT_440)) {
				// Do nothing
			} else {
				JLOG(ERR, "%s[core%02d]%02d The rotator cannot work with the format converter "
					"together. Source format = %d, Dst format = %d.\n",
					FILE_TAG, com->coreIdx, com->instIdx,
					initialInfo->sourceFormat, decOpenParam->outputFormat);
				ctx->errCode = JPG_RET_INVALID_PARAM;
				return JPG_RET_FAILURE;
			}
		}
	}

	if ((decOpenParam->rotation == 90U ||
		decOpenParam->rotation == 270U) &&
		(initialInfo->sourceFormat == JPG_FORMAT_422) &&
		(decOpenParam->packedFormat == PACKED_JPG_FORMAT_NONE) &&
		(decOpenParam->outputFormat != JPG_FORMAT_440) &&
		(decOpenParam->outputFormat != JPG_FORMAT_MAX)) {
		JLOG(ERR, "%s[core%02d]%02d The output format must be 440p or yuyv/yvyu/uyvy/vyuy "
			"for 422 rotation 90/270.(output format %d)\n",
			FILE_TAG, com->coreIdx, com->instIdx, decOpenParam->outputFormat);
		ctx->errCode = JPG_RET_INVALID_PARAM;
		return JPG_RET_FAILURE;
	}

	if (decConfig->subsample == JPG_FORMAT_MAX) {
		if (rotation == 90U || rotation == 270U) {
			if (subsample == JPG_FORMAT_422) {
				subsample = JPG_FORMAT_440;
			} else if (subsample == JPG_FORMAT_440) {
				subsample = JPG_FORMAT_422;
			} else {
				JLOG(TRACE, "%s[core%02d]%02d Subsample is %d.\n",
					FILE_TAG, com->coreIdx, com->instIdx, subsample);
			}
		}
	}
	JLOG(INFO, "%s[core%02d]%02d AllocateFrameBuffer subsample %d cbcrIntlv %d packed %d.\n",
		FILE_TAG, com->coreIdx, com->instIdx, subsample, cbcrIntlv, packed);

	GetJpgFrameBufStride(subsample, cbcrIntlv, packed, scalerOn, decodingWidth,
		decodingHeight, bytePerPixel, &fbLumaStride, &fbLumaHeight,
		&fbChromaStride, &fbChromaHeight, &fbPreLumaStride, &fbPreChromaStride);

	JLOG(INFO, "%s[core%02d]%02d FbLumaStride %d fbLumaHeight %d fbChromaStride %d "
		"fbChromaHeight %d fbPreLumaStride %d fbPreChromaStride %d\n",
		FILE_TAG, com->coreIdx, com->instIdx,
		fbLumaStride, fbLumaHeight, fbChromaStride, fbChromaHeight,
		fbPreLumaStride, fbPreChromaStride);
	if (fbPreLumaStride != fbLumaStride || fbPreChromaStride != fbChromaStride) {
		fbLumaSize = fbPreLumaStride * fbLumaHeight;
		fbChromaSize = fbPreChromaStride * fbChromaHeight;
	} else {
		fbLumaSize = fbLumaStride * fbLumaHeight;
		fbChromaSize = fbChromaStride * fbChromaHeight;
	}

	if (cbcrIntlv == JPG_CBCR_SEPARATED) {
		/* fbChromaSize MUST be zero when format is packed mode */
		fbSize = fbLumaSize + 2U * fbChromaSize;
	} else {
		/* Semi-planar */
		fbSize = fbLumaSize + fbChromaSize;
	}

	for (i = 0; i < ctx->fbCount; i++) {
		ctx->pVbBase[i].size = fbSize;
		if (jdi_allocate_dma_memory(com->coreIdx, &ctx->pVbBase[i], DEC_FB_LINEAR, taskCtx->instIdx) < 0) {
			JLOG(ERR, "%s[core%02d]%02d Fail to allocate frame buffer size=%d\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->pVbBase[i].size);
			for (j = 0; j < i; j++) {
				jdi_free_dma_memory(com->coreIdx, &ctx->pVbBase[j]);
				osal_memset(&ctx->pVbBase[j], 0x00, sizeof(jpu_buffer_t));
			}
			ctx->pVbBase[i].size = 0;
			ctx->errCode = JPG_RET_INSUFFICIENT_RESOURCE;
			return JPG_RET_FAILURE;
		}
	}

	for (i = 0; i < ctx->fbCount; i++) {
		setFrameBuffer(&ctx->pFbSrcMem[i], &ctx->pVbBase[i],
			subsample, cbcrIntlv, fbLumaSize, fbChromaSize,
			(fbPreLumaStride != fbLumaStride) ? fbPreLumaStride : fbLumaStride,
			(fbPreChromaStride != fbChromaStride) ? fbPreChromaStride : fbChromaStride,
			decodingWidth, decodingHeight, i);
	}

	if ((fbPreLumaStride != fbLumaStride) || (fbPreChromaStride != fbChromaStride)) {
		fbLumaSize = fbLumaStride * fbLumaHeight;
		fbChromaSize = fbChromaStride * fbChromaHeight;
		if (cbcrIntlv == JPG_CBCR_SEPARATED) {
			/* fbChromaSize MUST be zero when format is packed mode */
			fbSize = fbLumaSize + 2U * fbChromaSize;
		} else {
			/* Semi-planar */
			fbSize = fbLumaSize + fbChromaSize;
		}
		ctx->backVbBase.size = fbSize;
		if (jdi_allocate_dma_memory(com->coreIdx, &(ctx->backVbBase), DEC_TASK,
			taskCtx->instIdx) < 0) {
			JLOG(ERR, "%s[core%02d]%02d Fail to allocate frame buffer size=%d\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->backVbBase.size);
			ctx->backVbBase.size = 0;
			for (i = 0; i < ctx->fbCount; i++) {
				jdi_free_dma_memory(com->coreIdx, &(ctx->pVbBase[i]));
				osal_memset(&(ctx->pVbBase[i]), 0x00, sizeof(jpu_buffer_t));
			}
			ctx->errCode = JPG_RET_INSUFFICIENT_RESOURCE;
			return JPG_RET_FAILURE;
		}

		setFrameBuffer(&ctx->backFbSrcMem, &ctx->backVbBase,
			subsample, cbcrIntlv, fbLumaSize, fbChromaSize,
			fbLumaStride, fbChromaStride,
			decodingWidth, decodingHeight, 0);
	}

	ctx->fbAllocated = TRUE;
	ctx->fbSize = fbSize;

	return JPG_RET_SUCCESS;
}

static JpgRet reallocateFrameBuffers(ComponentImpl * com,
				ParamJpegDecFrameBuf * param)
{
	JpgRet ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;

	// here we won't change the fb count
	if ((ctx->backVbBase.size > 0U) && (ctx->backVbBase.phys_addr != 0U)) {
		jdi_free_dma_memory(com->coreIdx, &ctx->backVbBase);
		osal_memset(&ctx->backVbBase, 0x00, sizeof(ctx->backVbBase));
	}

	/* request frame buffer from jpeg decoder */
	ret = allocateFrameBuffer(com);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d Fail to reallocate frame buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
	}

	return ret;
}

static CNMComponentParamRet JpgDecSetParamRenderer(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	BOOL ret = TRUE;
	Int32 idx;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case SET_PARAM_RENDERER_FREE_FRAMEBUFFERS:
		ret = (setParamfreeFrameBuffers(com) == JPG_RET_SUCCESS) ? TRUE : FALSE;
		break;
	case SET_PARAM_RENDERER_REALLOC_FRAMEBUFFER:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = (reallocateFrameBuffers(com, (ParamJpegDecFrameBuf *) data) ==
				JPG_RET_SUCCESS) ? TRUE : FALSE;
		break;
	case SET_PARAM_JPEG_DISP_FLAG:
		osal_mutex_lock(ctx->lock);
		if (data == NULL) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			ret = FALSE;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			idx = *(Int32 *)data;
			if (idx >= 0 && (uint32_t)idx < MAX_REG_FRAME) {
				ctx->remainingFbs[idx] = TRUE;
			} else {
				ret = FALSE;
			}
		}
		osal_mutex_unlock(ctx->lock);
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = FALSE;
		break;
	}

	return ret == FALSE ? CNM_COMPONENT_PARAM_FAILURE :
		CNM_COMPONENT_PARAM_SUCCESS;
}

/**
 * PrepareRenderer - prepare jpeg renderer
 * @com [in]: pointer to component object.
 * @done [out]: done or not done.
 *
 * prepare jpeg renderer
 * - request frame buffer from jpu
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecPrepareRenderer(ComponentImpl *com, BOOL *done) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	CNMComponentParamRet param_ret;
	BOOL success = FALSE;
	JpgRet jpg_ret;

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

	/* flush all sinkPort->inputQ default data, but let app enqueue buffer */
	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	/* get jpeg decoder handle & initial info */
	if (ctx->handle == NULL) {
		param_ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
							GET_PARAM_DEC_HANDLE, &ctx->handle);
		if (ComponentParamReturnTest(param_ret, &success) == FALSE) {
			return success;
		}
	}

	if (ctx->initialInfo == NULL) {
		param_ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
							GET_PARAM_INITIAL_INFO, &ctx->initialInfo);
		if (ComponentParamReturnTest(param_ret, &success) == FALSE) {
			return success;
		}
	}
	ctx->fbCount = (ctx->decConfig.frameBufCount > (Uint32)ctx->initialInfo->minFrameBufferCount) ?
		ctx->decConfig.frameBufCount : (Uint32)ctx->initialInfo->minFrameBufferCount;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pFbSrcMem = (JPG_FRAME_BUF *) osal_malloc(ctx->fbCount * sizeof(JPG_FRAME_BUF));
	if (ctx->pFbSrcMem == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate Fb buffer room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	osal_memset((void *)ctx->pFbSrcMem, 0x00, ctx->fbCount * sizeof(JPG_FRAME_BUF));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pVbBase = (jpu_buffer_t *) osal_malloc(ctx->fbCount * sizeof(jpu_buffer_t));
	if (ctx->pVbBase == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate VB buffer room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx->pFbSrcMem);
		ctx->pFbSrcMem = NULL;
		return FALSE;
	}
	osal_memset((void *)ctx->pVbBase, 0x00, ctx->fbCount * sizeof(jpu_buffer_t));

	/* request frame buffer from jpeg decoder */
	jpg_ret = allocateFrameBuffer(com);
	if (jpg_ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate frame buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}

	*done = TRUE;
	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/**
 * ExecuteRenderer - execute jpeg renderer
 * @com [in]: pointer to component object.
 * @in	[in]: in container
 * @out [out]: outcontainer
 *
 * execute jpeg renderer
 * - real render operation will be handled by app,
 *	 here just bypass data to sinkPort->outputQ(
 *	 which will be done in common Execute),
 *	 therefore, ownedByClient should be set as TRUE
 *	 but reuse set as FALSE;
 */
static BOOL JpgDecExecuteRenderer(ComponentImpl *com, PortContainer *in,
				PortContainer *out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	PortContainerFB *srcData = (PortContainerFB *) in;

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

	/* no data process, just bypass */
	srcData->ownedByClient = TRUE;
	srcData->reuse = FALSE;
#if 0
	jpg_ret = JPU_DecUpdateBitstreamBuffer(com->coreIdx, ctx->handle, 0);
	if (jpg_ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d JPU dec update bitstream buffer error.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
#endif
	if (srcData->last == TRUE) {
		JLOG(INFO, "%s[core%02d]%02d Component %s gets the last frame.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
	}

	return TRUE;
}

/* code review E1: No need to return value */
/**
 * ReleaseRenderer - release jpeg renderer
 * @com [in]: pointer to component object.
 *
 * release jpeg renderer's resource
 * - release jpu frame buffer
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void JpgDecReleaseRenderer(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *)com->context;
	Uint32 i = 0;

	if ((ctx != NULL) && (ctx->fbAllocated == TRUE)) {
		if (ctx->pVbBase != NULL) {
			for (i = 0; i < ctx->fbCount; i++) {
				if ((ctx->pVbBase[i].phys_addr != 0U) && (ctx->pVbBase[i].size != 0U)) {
					jdi_free_dma_memory(com->coreIdx, &ctx->pVbBase[i]);
					osal_memset(&ctx->pVbBase[i], 0x00, sizeof(jpu_buffer_t));
				}
			}
		}
		if ((ctx->backVbBase.size != 0U) && (ctx->backVbBase.phys_addr != 0U)) {
			jdi_free_dma_memory(com->coreIdx, &ctx->backVbBase);
			osal_memset(&ctx->backVbBase, 0x00, sizeof(jpu_buffer_t));
		}
	}
}

/**
 * DestroyRenderer - destroy jpeg renderer
 * @com [in]: pointer to component object.
 *
 * destroy jpeg renderer
 * - release renderer context
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecDestroyRenderer(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *)com->context;
	JpgDecSeqMemInfo* memInfo = NULL;
	Uint32 idx;

	if (ctx != NULL) {
		if (ctx->pFbSrcMem != NULL) {
			osal_free(ctx->pFbSrcMem);
		}
		if (ctx->pVbBase != NULL) {
			osal_free(ctx->pVbBase);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((memInfo = Queue_Peek(ctx->seqMemQ)) != NULL) {
			for (idx = 0; idx < MAX_REG_FRAME; idx++) {
				freeFrameBuffer(com->coreIdx, (int32_t)idx, memInfo);
			}
			Queue_Dequeue(ctx->seqMemQ);
		}

		if (ctx->seqMemQ != NULL) {
			Queue_Destroy(ctx->seqMemQ);
		}
		if (ctx->lock != NULL) {
			osal_mutex_destroy(ctx->lock);
		}
		if (ctx->lockAttr != NULL) {
			osal_mutex_attr_destroy(ctx->lockAttr);
		}
		JLOG(TRACE, "%s[core%02d]%02d Success to destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static mc_pixel_format_t getPixFmt(JpgDecRendererCtx *ctx,
		PortContainerFB *sinkData) {
	mc_pixel_format_t pix_fmt = MC_PIXEL_FORMAT_NONE;
	JpgDecConfig *config;
	JpgFrameFormat subSample;
	JpgCbCrInterLeave cbcrIntlv;
	PackedFormat packed;

	config = &ctx->decConfig;
	cbcrIntlv = config->cbcrInterleave;
	packed = config->packedFormat;

	if (ctx->decConfig.subsample != JPG_FORMAT_MAX) {
		return config->pix_fmt;
	}
	// no output format specified
	subSample = sinkData->decInfo.sourceFormat;
	if (packed == PACKED_JPG_FORMAT_422_YUYV) {
		pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	} else if (packed == PACKED_JPG_FORMAT_422_YVYU) {
		pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	} else if (packed == PACKED_JPG_FORMAT_422_UYVY) {
		pix_fmt = MC_PIXEL_FORMAT_UYVY422;
	} else if (packed == PACKED_JPG_FORMAT_422_VYUY) {
		pix_fmt = MC_PIXEL_FORMAT_VYUY422;
	} else if (packed == PACKED_JPG_FORMAT_444) {
		pix_fmt = MC_PIXEL_FORMAT_YUV444;
	} else if ((subSample == JPG_FORMAT_420) && (cbcrIntlv == JPG_CBCR_SEPARATED)) {
		pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	} else if ((subSample == JPG_FORMAT_420) && (cbcrIntlv == JPG_CBCR_INTERLEAVE)) {
		pix_fmt = MC_PIXEL_FORMAT_NV12;
	} else if ((subSample == JPG_FORMAT_420) && (cbcrIntlv == JPG_CRCB_INTERLEAVE)) {
		pix_fmt = MC_PIXEL_FORMAT_NV12;
	} else if ((subSample == JPG_FORMAT_422) && ((config->rotation == 90U) ||
		(config->rotation == 270U))) {
		pix_fmt = MC_PIXEL_FORMAT_YUV440P;
	} else if ((subSample == JPG_FORMAT_422) && (cbcrIntlv == JPG_CBCR_SEPARATED)) {
		pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	} else if ((subSample == JPG_FORMAT_422) && (cbcrIntlv == JPG_CBCR_INTERLEAVE)) {
		pix_fmt = MC_PIXEL_FORMAT_NV16;
	} else if ((subSample == JPG_FORMAT_422) && (cbcrIntlv == JPG_CRCB_INTERLEAVE)) {
		pix_fmt = MC_PIXEL_FORMAT_NV61;
	} else if ((subSample == JPG_FORMAT_444) && (cbcrIntlv == JPG_CBCR_SEPARATED)) {
		pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	} else if ((subSample == JPG_FORMAT_444) && (cbcrIntlv == JPG_CBCR_INTERLEAVE)) {
		pix_fmt = MC_PIXEL_FORMAT_NV24;
	} else if ((subSample == JPG_FORMAT_444) && (cbcrIntlv == JPG_CRCB_INTERLEAVE)) {
		pix_fmt = MC_PIXEL_FORMAT_NV42;
	} else if ((subSample == JPG_FORMAT_440) && (cbcrIntlv == JPG_CBCR_SEPARATED)) {
		pix_fmt = MC_PIXEL_FORMAT_YUV440P;
	} else if (subSample == JPG_FORMAT_400) {
		pix_fmt = MC_PIXEL_FORMAT_YUV400;
	} else {
		pix_fmt = MC_PIXEL_FORMAT_NONE;
	}

	return pix_fmt;
}

/**
 * GetBufferInfo - get buffer info
 * @com [in]: pointer to component object.
 * @data [in]: port container
 * @buffer [out]: buffer info
 * @extraInfo [out]: extra info
 *
 * get buffer info
 * - called by dequeue output buffer,
 *	 fill buffer info according to sinkPort->outputQ,
 *	 it is the frame buffer decoded by jpu.
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecGetBufInfoRenderer(ComponentImpl *com, PortContainer *data,
				media_codec_buffer_t *buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	PortContainerFB *sinkData = (PortContainerFB *) data;
	Int32 frameIndex = 0;
	uint32_t tmp = 0U;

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

	if (ctx->initialInfo == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Component %s initial information is NULL.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		return FALSE;
	}

	osal_memset(buffer, 0x00, sizeof(media_codec_buffer_t));

	frameIndex = sinkData->decInfo.indexFrameDisplay;
	buffer->type = MC_VIDEO_FRAME_BUFFER;
	buffer->vframe_buf.phy_ptr[0] = sinkData->buf.vbY.phys_addr;
	buffer->vframe_buf.phy_ptr[1] = sinkData->buf.vbCb.phys_addr;
	buffer->vframe_buf.phy_ptr[2] = sinkData->buf.vbCr.phys_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vframe_buf.vir_ptr[0] = (hb_u8*)sinkData->buf.vbY.virt_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vframe_buf.vir_ptr[1] = (hb_u8*)sinkData->buf.vbCb.virt_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buffer->vframe_buf.vir_ptr[2] = (hb_u8*)sinkData->buf.vbCr.virt_addr;
	buffer->vframe_buf.size = sinkData->decInfo.decodingSuccess != 0 ?
		(sinkData->buf.vbY.size + sinkData->buf.vbCb.size + sinkData->buf.vbCr.size) : 0U;
	buffer->vframe_buf.width = sinkData->decInfo.decPicWidth;
	buffer->vframe_buf.height = sinkData->decInfo.decPicHeight;
	buffer->vframe_buf.stride = (int32_t)sinkData->buf.strideY;
	buffer->vframe_buf.vstride = (int32_t)sinkData->buf.strideC;
	buffer->vframe_buf.fd[0] = sinkData->buf.vbY.fd;
	buffer->vframe_buf.fd[1] = 0;
	buffer->vframe_buf.fd[2] = 0;
	buffer->vframe_buf.compSize[0] = sinkData->buf.vbY.size;
	buffer->vframe_buf.compSize[1] = sinkData->buf.vbCb.size;
	buffer->vframe_buf.compSize[2] = sinkData->buf.vbCr.size;
	buffer->vframe_buf.pts = sinkData->pts;
	buffer->vframe_buf.frame_end = sinkData->last;
	buffer->vframe_buf.flags = 0;
	buffer->vframe_buf.src_idx = frameIndex;
	buffer->vframe_buf.pix_fmt = getPixFmt(ctx, sinkData);
	if (extraInfo != NULL) {
		media_codec_output_buffer_info_t *bufInfo =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(media_codec_output_buffer_info_t *) extraInfo;
		mc_mjpeg_jpeg_output_frame_info_t *info =
			&bufInfo->jpeg_frame_info;
		info->decode_result = sinkData->decInfo.decodingSuccess;
		info->frame_display_index = sinkData->decInfo.indexFrameDisplay;
		info->display_width = sinkData->decInfo.disPicWidth;
		info->display_height = sinkData->decInfo.disPicHeight;
		tmp = ((uint32_t)sinkData->decInfo.numOfErrMBs & 0x0F000000U) >> 24;
		info->err_rst_idx =(int32_t)tmp;
		tmp = ((uint32_t)sinkData->decInfo.numOfErrMBs & 0x00FFF000U) >> 12;
		info->err_pos_x = (int32_t)tmp;
		tmp = (uint32_t)sinkData->decInfo.numOfErrMBs & 0x00000FFFU;
		info->err_pos_y = (int32_t)tmp;
		info->extended_sequential = sinkData->decInfo.bitDepth > 8U ? TRUE : FALSE;
		info->stream_start_addr = sinkData->decInfo.streamStartAddr;
		info->stream_size = (int32_t)sinkData->decInfo.streamSize;
		info->sequence_no = sinkData->decInfo.sequenceNo;
	}
#ifdef USE_ION
	if ((osal_env_is_empty(com->cache_invalid_en)) && (buffer->vframe_buf.size > 0U)) {
		Uint32 inv_size = buffer->vframe_buf.size;
		if (inv_size > ctx->pVbBase[frameIndex].size) {
			inv_size = ctx->pVbBase[frameIndex].size;
		}
		// Invalide the cache buffer
		if (jdi_invalidate_dma_memory(com->coreIdx, &ctx->pVbBase[frameIndex], 0, inv_size) < 0) {
			JLOG(ERR, "%s[core%02d]%02d Component %s fails to invalidate buffer(phy=0x%llx, size=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->pVbBase[frameIndex].phys_addr,
				ctx->pVbBase[frameIndex].size);
		}
	}
#endif

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecCheckBufValidRenderer(ComponentImpl * com, PortContainer * data,
				 media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;
	PortContainerFB *sinkData = (PortContainerFB *) data;
	Int32 frameIndex = 0;
	Uint32 bufSize;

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

	frameIndex = sinkData->decInfo.indexFrameDisplay;
	bufSize = sinkData->buf.vbY.size + sinkData->buf.vbCb.size + sinkData->buf.vbCr.size;
	if ((buffer->type == MC_VIDEO_FRAME_BUFFER) &&
		(buffer->vframe_buf.phy_ptr[0] == sinkData->buf.vbY.phys_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->vframe_buf.vir_ptr[0] == (uint8_t *)sinkData->buf.vbY.virt_addr)) {
		osal_mutex_lock(ctx->lock);
		if (sinkData->decInfo.sequenceNo == ctx->initialInfo->sequenceNo) {
			if (frameIndex >= 0 && (uint32_t)frameIndex < MAX_REG_FRAME) {
				ctx->remainingFbs[frameIndex] = FALSE;
			}
		}
		osal_mutex_unlock(ctx->lock);
		if (frameIndex >= 0 && (uint32_t)frameIndex < MAX_REG_FRAME) {
			releaseFrame(com, &sinkData->decInfo);
		}

		return TRUE;
	}

	JLOG(INFO, "%s[core%02d]%02d Invalid output buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
		buffer->vframe_buf.phy_ptr[0], buffer->vframe_buf.size, MC_VIDEO_FRAME_BUFFER,
		sinkData->buf.vbY.virt_addr, sinkData->buf.vbY.phys_addr,
		bufSize);

	return FALSE;
}

static Uint32 JpgDecGetPortContainerSizeRenderer(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *) com->context;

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

	if (in || (ctx->pFbSrcMem == NULL)) {
		return 0;
	}

	return ctx->fbSize;
}

// return hb media error code
static Int32 JpgDecGetMediaErrorRenderer(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecRendererCtx *ctx = (JpgDecRendererCtx *)com->context;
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

ComponentImpl jpgYuvRendererComponentImpl = {
	"jdec_render",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerFB),
	JPG_DEC_RENDER_DEFAULT_SINK_PORT_NUM,
	JpgDecCreateRenderer,
	JpgDecGetParamRenderer,
	JpgDecSetParamRenderer,
	JpgDecPrepareRenderer,
	JpgDecExecuteRenderer,
	JpgDecReleaseRenderer,
	JpgDecDestroyRenderer,
	JpgDecGetBufInfoRenderer,
	JpgDecCheckBufValidRenderer,
	JpgDecGetPortContainerSizeRenderer,
	NULL,
	JpgDecGetMediaErrorRenderer,
};
