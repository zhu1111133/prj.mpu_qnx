/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[VideoYUVRenderer]"
#define VIDEO_DEC_RENDER_DEFAULT_SINK_PORT_NUM 5
#define MAX_VIDEO_SEQ_NUM 10

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	DecHandle handle;	/*!<< A decoder handle */
	osal_thread_t threadHandle;
	VideoDecConfig videoDecConfig;
	Uint32 framebufStride;
	Uint32 displayPeriodTime;
	FrameBuffer pFrame[MAX_REG_FRAME];
	vpu_buffer_t pFbMem[MAX_REG_FRAME];
	BOOL fbAllocated;
	ParamDecNeedFrameBufferNum fbCount;
	Queue *seqMemQ;
	osal_mutex_attr_t lockAttr;
	osal_mutex_t lock;
	char outputPath[256];
	FILE *fpOutput[OUTPUT_FP_NUMBER];
	mc_pixel_format_t pix_fmt;
	BOOL remainingFbs[MAX_REG_FRAME];
} VideoDecRendererCtx;

typedef struct VideoDecSeqMemInfo {
	Uint32 nonLinearNum;
	Uint32 linearNum;
	Uint32 remainingCount;
	Uint32 sequenceNo;
	vpu_buffer_t pFbMem[MAX_REG_FRAME];
	vpu_buffer_t vbFbcYTbl[MAX_REG_FRAME];
	vpu_buffer_t vbFbcCTbl[MAX_REG_FRAME];
	vpu_buffer_t vbTask;
} VideoDecSeqMemInfo;

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void freeFrameBuffer(DecHandle handle, Uint32 idx,
				VideoDecSeqMemInfo * info)
{
	Int32 coreIdx = handle->coreIdx;

	if (info->pFbMem[idx].size > 0U) {
		if (idx < info->nonLinearNum) {
			vdi_free_dma_memory(coreIdx, &info->pFbMem[idx],
				DEC_FBC, handle->instIndex);
		} else {
			vdi_free_dma_memory(coreIdx, &info->pFbMem[idx],
				DEC_FB_LINEAR, handle->instIndex);
		}

		osal_memset((void *)&info->pFbMem[idx], 0x00,
			sizeof(vpu_buffer_t));
	}

	if (info->vbFbcYTbl[idx].size > 0U) {
		vdi_free_dma_memory(coreIdx, &info->vbFbcYTbl[idx],
			DEC_FBCY_TBL, handle->instIndex);
		osal_memset((void *)&info->vbFbcYTbl[idx], 0x00,
			sizeof(vpu_buffer_t));
	}

	if (info->vbFbcCTbl[idx].size > 0U) {
		vdi_free_dma_memory(coreIdx, &info->vbFbcCTbl[idx],
			DEC_FBCC_TBL, handle->instIndex);
		osal_memset((void *)&info->vbFbcCTbl[idx], 0x00,
			sizeof(vpu_buffer_t));
	}
	if (info->vbTask.size > 0U) {
		vdi_free_dma_memory(coreIdx, &info->vbTask, DEC_TASK,
			handle->instIndex);
		osal_memset((void *)&info->vbTask, 0x00, sizeof(vpu_buffer_t));
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL setParamfreeFrameBuffers(ComponentImpl * com, Uint32 fbFlags)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	BOOL remainingFbs[MAX_REG_FRAME] = { FALSE };
	Uint32 idx, fbIndex;
	Int32 wtlIdx;
	BOOL wtlEnable = ctx->videoDecConfig.enableWTL;
	DecGetFramebufInfo curFbInfo;
	Int32 coreIdx = ctx->videoDecConfig.coreIdx;
	VideoDecSeqMemInfo seqMem = { 0 };

	osal_mutex_lock(ctx->lock);
	osal_memset(&curFbInfo, 0x00, sizeof(DecGetFramebufInfo));
	VPU_DecGiveCommand(ctx->handle, DEC_GET_FRAMEBUF_INFO, (void *)&curFbInfo);
	if (PRODUCT_ID_W_SERIES((int32_t)ctx->videoDecConfig.productId)) {
		for (idx = 0; idx < MAX_GDI_IDX; idx++) {
			fbIndex = idx;
			wtlIdx = VPU_CONVERT_WTL_INDEX(ctx->handle, (Int32)idx);
			if ((((fbFlags >> idx) & 0x01U) != 0U) ||
				(ctx->remainingFbs[wtlIdx] != FALSE)) {
				if (wtlEnable == TRUE) {
					fbIndex = (Uint32)wtlIdx;
				}
				seqMem.remainingCount++;
				remainingFbs[fbIndex] = TRUE;
				ctx->remainingFbs[fbIndex] = FALSE;
			}
		}
	}

	seqMem.nonLinearNum = ctx->fbCount.nonLinearNum;
	seqMem.linearNum = ctx->fbCount.linearNum;
	osal_memcpy((void *)seqMem.pFbMem, ctx->pFbMem, sizeof(ctx->pFbMem));
	osal_memcpy((void *)seqMem.vbFbcYTbl, curFbInfo.vbFbcYTbl,
		sizeof(curFbInfo.vbFbcYTbl));
	osal_memcpy((void *)seqMem.vbFbcCTbl, curFbInfo.vbFbcCTbl,
		sizeof(curFbInfo.vbFbcCTbl));
	osal_memcpy((void *)&seqMem.vbTask, &curFbInfo.vbTask,
		sizeof(curFbInfo.vbTask));

	for (idx = 0; idx < MAX_REG_FRAME; idx++) {
		if (remainingFbs[idx] == FALSE) {
			freeFrameBuffer(ctx->handle, idx, &seqMem);
		}
		// Free a mvcol buffer
		if (curFbInfo.vbMvCol[idx].size > 0U) {
			vdi_free_dma_memory(coreIdx, &curFbInfo.vbMvCol[idx],
				DEC_MV, ctx->handle->instIndex);
		}
	}

	if (seqMem.remainingCount > 0U) {
		Queue_Enqueue(ctx->seqMemQ, (void *)&seqMem);
	}

	ctx->fbAllocated = FALSE;
	osal_mutex_unlock(ctx->lock);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL intResChangedfreeFrameBuffers(ComponentImpl* com,
				ParamDecReallocFB* decParam)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx* ctx = (VideoDecRendererCtx*)com->context;
	Uint32 picWidth, picHeight;
	Int8 fbcIndex = 0;
	Int8 linearIndex = 0;
	Int8 mvColIndex;
	Int32 coreIdx = ctx->videoDecConfig.coreIdx;
	uint8_t tmp;

	osal_mutex_lock(ctx->lock);
	tmp = (uint8_t)((uint32_t)decParam->indexInterFrameDecoded & 0xffU);
	fbcIndex = (Int8)tmp;
	tmp = (uint8_t)(((uint32_t)decParam->indexInterFrameDecoded >> 8U) & 0xffU);
	linearIndex = (Int8)tmp;
	if (linearIndex >= 0) {
		linearIndex = (Int8)VPU_CONVERT_WTL_INDEX(ctx->handle, linearIndex);
	}
	tmp = (uint8_t)(((uint32_t)decParam->indexInterFrameDecoded >> 16U) & 0xffU);
	mvColIndex  = (Int8)tmp;

	picWidth  = decParam->width;
	picHeight = decParam->height;

	VLOG(INFO, "%s[core%02d]%02d FBC IDX  : %d\n", FILE_TAG, com->coreIdx, com->instIdx, fbcIndex);
	VLOG(INFO, "%s[core%02d]%02d LIN IDX  : %d\n", FILE_TAG, com->coreIdx, com->instIdx, linearIndex);
	VLOG(INFO, "%s[core%02d]%02d COL IDX  : %d\n", FILE_TAG, com->coreIdx, com->instIdx, mvColIndex);
	VLOG(INFO, "%s[core%02d]%02d SIZE     : WIDTH(%d), HEIGHT(%d)\n", FILE_TAG, com->coreIdx, com->instIdx,
		picWidth, picHeight);

	if (fbcIndex >= 0) {
		/* Release the FBC framebuffer */
		vdi_free_dma_memory(coreIdx, &ctx->pFbMem[fbcIndex], DEC_FBC,
			ctx->handle->instIndex);
		osal_memset((void*)(&ctx->pFbMem[fbcIndex]), 0x00, sizeof(vpu_buffer_t));
	}

	if (linearIndex >= 0) {
		/* Release the linear framebuffer */
		vdi_free_dma_memory(coreIdx, &ctx->pFbMem[linearIndex], DEC_FB_LINEAR,
			ctx->handle->instIndex);
		osal_memset((void*)(&ctx->pFbMem[linearIndex]), 0x00,
			sizeof(vpu_buffer_t));
	}

	ctx->fbAllocated = FALSE;
	osal_mutex_unlock(ctx->lock);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL reallocateFrameBuffers(ComponentImpl * com,
				ParamDecReallocFB * param)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	Int32 fbcIndex = param->compressedIdx;
	Int32 linearIndex = param->linearIdx;
	vpu_buffer_t *pFbMem = ctx->pFbMem;
	FrameBuffer *pFrame = ctx->pFrame;
	FrameBuffer *newFbs = param->newFbs;

	if (fbcIndex >= 0) {
		/* Release the FBC framebuffer */
		vdi_free_dma_memory(ctx->videoDecConfig.coreIdx,
			&pFbMem[fbcIndex], DEC_FBC,
			ctx->handle->instIndex);
		osal_memset((void *)&pFbMem[fbcIndex], 0x00,
			sizeof(vpu_buffer_t));
	}

	if (linearIndex >= 0) {
		/* Release the linear framebuffer */
		vdi_free_dma_memory(ctx->videoDecConfig.coreIdx,
			&pFbMem[linearIndex], DEC_FB_LINEAR,
			ctx->handle->instIndex);
		osal_memset((void *)&pFbMem[linearIndex], 0x00,
			sizeof(vpu_buffer_t));
	}

	if (fbcIndex >= 0) {
		newFbs[0].myIndex = fbcIndex;
		newFbs[0].width = (Int32)param->width;
		newFbs[0].height = (Int32)param->height;
		pFrame[fbcIndex] = newFbs[0];
	}

	if (linearIndex >= 0) {
		newFbs[1].myIndex = linearIndex;
		newFbs[1].width = (Int32)param->width;
		newFbs[1].height = (Int32)param->height;
		pFrame[linearIndex] = newFbs[1];
	}

	return TRUE;
}

/* code review E1: No need to return value */
static void releaseFrame(VideoDecRendererCtx* ctx, DecOutputInfo* result)
{
	ProductId productID = ctx->videoDecConfig.productId;
	ComponentImpl *com = ctx->component;

	osal_mutex_lock(ctx->lock);
	if (result->indexFrameDisplay >= 0) {
		DecInitialInfo  initialInfo;
		osal_memset(&initialInfo, 0x00, sizeof(DecInitialInfo));
		VPU_DecGiveCommand(ctx->handle, DEC_GET_SEQ_INFO, &initialInfo);

		// No renderer device
		if (PRODUCT_ID_W_SERIES((int32_t)productID) && (initialInfo.sequenceNo != result->sequenceNo)) {
			// Free a framebuffer of previous sequence
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			VideoDecSeqMemInfo* memInfo = (VideoDecSeqMemInfo *)Queue_Peek(ctx->seqMemQ);
			if (memInfo != NULL) {
				// release linear fb
				//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
				freeFrameBuffer(ctx->handle, memInfo->nonLinearNum +
					(Uint32)result->indexFrameDisplay, memInfo);
				if (memInfo->remainingCount == 0U) {
					VLOG(ERR, "%s[core%02d]%02d <%s:%d> remainingCout must be greater than zero.\n",
						FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
				}
				memInfo->remainingCount--;
				if (memInfo->remainingCount == 0U) {
					Queue_Dequeue(ctx->seqMemQ);
				}
			}
		}
	}
	osal_mutex_unlock(ctx->lock);
}

static BOOL flushFrameBuffers(ComponentImpl * com, Uint32 * flushedIndexes)
{
	PortContainerDisplay *srcData;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	Int32 idx = 0;

	osal_mutex_lock(ctx->lock);
	if (flushedIndexes != NULL) {
		*flushedIndexes = 0;
	}
	while ((srcData = (PortContainerDisplay *)ComponentPortGetData(&com->srcPort)) != NULL) {
		idx = srcData->decInfo.indexFrameDisplay;
		if (0 <= idx) {
			VPU_DecClrDispFlag(ctx->handle, idx);
			if (flushedIndexes != NULL) {
				*flushedIndexes |= ((uint32_t)1 << (uint32_t)idx);
			}
		}
		ComponentPortSetData(&com->srcPort, (PortContainer *) srcData);
	}
	osal_mutex_unlock(ctx->lock);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL allocateFrameBuffer(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	BOOL success;
	Uint32 compressedNum;
	Uint32 linearNum;
	CNMComponentParamRet ret;

	ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
			GET_PARAM_DEC_FRAME_BUF_NUM, &ctx->fbCount);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

	osal_memset((void *)ctx->pFbMem, 0x00, sizeof(ctx->pFbMem));
	osal_memset((void *)ctx->pFrame, 0x00, sizeof(ctx->pFrame));

	compressedNum = ctx->fbCount.nonLinearNum;
	linearNum = ctx->fbCount.linearNum;

	if ((compressedNum == 0U) && (linearNum == 0U)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> The number of framebuffers are zero, compressed %d, "
			"linear: %d.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, compressedNum, linearNum);
		return FALSE;
	}
	if (ctx->videoDecConfig.frameBufCount > linearNum) {
		linearNum = ctx->videoDecConfig.frameBufCount;
		ctx->fbCount.linearNum = linearNum;
	}
	VLOG(INFO, "%s[core%02d]%02d Component %s required linearNum=%d, nonLinearNum=%d.\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->fbCount.linearNum, ctx->fbCount.nonLinearNum);

	if (AllocateDecFrameBuffer(ctx->handle,
		&ctx->videoDecConfig, compressedNum, linearNum,
		ctx->pFrame, ctx->pFbMem, &ctx->framebufStride) == FALSE) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to AllocateDecFrameBuffer()\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	ctx->fbAllocated = TRUE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL allocateIntResChangedFrameBuffer(ComponentImpl* com,
				ParamDecReallocFB* decParam)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx*    ctx = (VideoDecRendererCtx*)com->context;
	Int8                fbcIndex = 0, linearIndex = 0, mvColIndex = 0;
	FrameBuffer*        pFbcFb = NULL;
	FrameBuffer*        pLinearFb = NULL;
	FrameBuffer         intResChangedFbs[2];
	vpu_buffer_t        intResChangedMem[2];
	Uint32              intResChangedStride = 0, picWidth = 0, picHeight = 0;
	RetCode             ret;
	uint8_t             tmp;

	tmp = (uint8_t)((uint32_t)decParam->indexInterFrameDecoded & 0xffU);
	fbcIndex    = (Int8)tmp;
	tmp = (uint8_t)(((uint32_t)decParam->indexInterFrameDecoded >> 8U) & 0xffU);
	linearIndex = (Int8)tmp;
	if (linearIndex >= 0)
		linearIndex = (Int8)VPU_CONVERT_WTL_INDEX(ctx->handle, linearIndex);
	tmp = (uint8_t)(((uint32_t)decParam->indexInterFrameDecoded >> 16U) & 0xffU);
	mvColIndex  = (Int8)tmp;
	picWidth  = decParam->width;
	picHeight = decParam->height;

	VLOG(INFO, "%s[core%02d]%02d <%s:%d> Inter res channged framebuffer idx fbcIndex %d,"
		"linearIndex: %d\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, fbcIndex, linearIndex);

	if (AllocateDecFrameBuffer(ctx->handle, &ctx->videoDecConfig,
		(fbcIndex >= 0 ? 1U : 0U), (linearIndex >= 0 ? 1U : 0U), intResChangedFbs,
		intResChangedMem, &intResChangedStride) == FALSE) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to AllocateDecFrameBuffer().\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (fbcIndex >= 0) {
		pFbcFb = &ctx->pFrame[fbcIndex];
		*pFbcFb = intResChangedFbs[0];
		pFbcFb->myIndex = fbcIndex;
		pFbcFb->width  = (Int32)picWidth;
		pFbcFb->height = (Int32)picHeight;
		ctx->pFbMem[fbcIndex] = intResChangedMem[0];
	}
	if (linearIndex >= 0) {
		pLinearFb = &ctx->pFrame[linearIndex];
		*pLinearFb = intResChangedFbs[1];
		pLinearFb->myIndex = linearIndex;
		pLinearFb->width = (Int32)picWidth;
		pLinearFb->height = (Int32)picHeight;
		ctx->pFbMem[linearIndex] = intResChangedMem[1];
	}

	ret = VPU_DecUpdateFrameBuffer(ctx->handle, pFbcFb, pLinearFb,
		(Int32)mvColIndex, (Int32)picWidth, (Int32)picHeight);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to INST(%02d) VPU_DecUpdateFrameBuffer(err: %08x)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->handle->instIndex, ret);
		if (fbcIndex >= 0) {
			vdi_free_dma_memory(ctx->videoDecConfig.coreIdx, &intResChangedMem[0],
				DEC_FBC, ctx->handle->instIndex);
		}
		if (linearIndex >= 0) {
			vdi_free_dma_memory(ctx->videoDecConfig.coreIdx, &intResChangedMem[1],
				DEC_FB_LINEAR, ctx->handle->instIndex);
		}

		return FALSE;
	}

	ctx->fbAllocated = TRUE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static CNMComponentParamRet VideoDecGetParamRenderer(ComponentImpl * from,
								ComponentImpl * com,
								GetParameterCMD commandType,
								void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	ParamDecFrameBuffer *allocFb = NULL;
	PortContainer *container = NULL;
	PortContainerDisplay *srcData = NULL;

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

	if (ctx->fbAllocated == FALSE) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		// This query command is sent from the comonponent core.
		// If input data are consumed in sequence, it should return TRUE through PortContainer::consumed.
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainer *) data;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		srcData = (PortContainerDisplay *) data;
		container->consumed = srcData->consumed;
		break;
	case GET_PARAM_RENDERER_FRAME_BUF:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		allocFb = (ParamDecFrameBuffer *) data;
		allocFb->stride = ctx->framebufStride;
		allocFb->linearNum = ctx->fbCount.linearNum;
		allocFb->nonLinearNum = ctx->fbCount.nonLinearNum;
		allocFb->fb = ctx->pFrame;
		allocFb->vpuBuf = ctx->pFbMem;
		break;
	default:
		VLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet VideoDecSetParamRenderer(ComponentImpl * from,
								ComponentImpl * com,
								SetParameterCMD commandType,
								void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	BOOL result = TRUE;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case SET_PARAM_RENDERER_REALLOC_FRAMEBUFFER:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = reallocateFrameBuffers(com, (ParamDecReallocFB *) data);
		break;
	case SET_PARAM_RENDERER_FREE_FRAMEBUFFERS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = setParamfreeFrameBuffers(com, *(Uint32 *) data);
		break;
	case SET_PARAM_RENDERER_FLUSH:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = flushFrameBuffers(com, (Uint32 *) data);
		break;
	case SET_PARAM_RENDERER_ALLOC_FRAMEBUFFERS:
		result = allocateFrameBuffer(com);
		break;
	case SET_PARAM_RENDERER_INTRES_CHANGED_ALLOC_FRAMEBUFFERS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = allocateIntResChangedFrameBuffer(com, (ParamDecReallocFB*)
					data);
		break;
	case SET_PARAM_RENDERER_CHANGE_COM_STATE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = ComponentChangeState(com, *(Uint32 *) data);
		break;
	case SET_PARAM_RENDERER_INTRES_CHANGED_FREE_FRAMEBUFFERS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = intResChangedfreeFrameBuffers(com, (ParamDecReallocFB*)data);
		break;
	default:
		return CNM_COMPONENT_PARAM_NOT_FOUND;
	}

	return (result == TRUE) ? CNM_COMPONENT_PARAM_SUCCESS : CNM_COMPONENT_PARAM_FAILURE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecExecuteRenderer(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	PortContainerDisplay *srcData = (PortContainerDisplay *) in;
	Int32 indexFrameDisplay;
	RendererOutInfo rendererOutInfo;
	Int32 fbIdx;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (srcData == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL in data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	srcData->reuse = TRUE;
	srcData->ownedByClient = FALSE;

	indexFrameDisplay = srcData->decInfo.indexFrameDisplay;

	osal_memset(&rendererOutInfo, 0x0, sizeof(RendererOutInfo));

	if (indexFrameDisplay == DISPLAY_IDX_FLAG_SEQ_END) {
		//com->terminate = TRUE;
		srcData->ownedByClient = TRUE;
		srcData->reuse = FALSE;
		VLOG(INFO, "%s[core%02d]%02d Component %s gets the last frame %d.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, srcData->last);
	} else if (indexFrameDisplay >= 0) {
		if (strlen((const char *)ctx->videoDecConfig.outputPath) > 0U) {
			VpuRect rcDisplay = { 0, };
			TiledMapType mapType = srcData->decInfo.dispFrame.mapType;

			rcDisplay.right = srcData->decInfo.rcDisplay.right;
			rcDisplay.left	= srcData->decInfo.rcDisplay.left;
			rcDisplay.top	= srcData->decInfo.rcDisplay.top;
			rcDisplay.bottom= srcData->decInfo.rcDisplay.bottom;

			if (ctx->fpOutput[0] == NULL) {
				if (OpenDisplayBufferFile(ctx->videoDecConfig.bitFormat,
					ctx->videoDecConfig.outputPath, rcDisplay, mapType,
					ctx->fpOutput) == FALSE) {
					return FALSE;
				}
			}
			SaveDisplayBufferToFile(ctx->handle,
						ctx->videoDecConfig.bitFormat,
						&rendererOutInfo,
						&srcData->decInfo.dispFrame,
						rcDisplay, ctx->fpOutput);
		}
		srcData->ownedByClient = TRUE;
		srcData->reuse = FALSE;
		osal_mutex_lock(ctx->lock);
		fbIdx = VPU_CONVERT_WTL_INDEX(ctx->handle, indexFrameDisplay);
		if ((fbIdx >= 0) && ((Uint32)fbIdx < MAX_REG_FRAME)) {
			ctx->remainingFbs[fbIdx] = TRUE;
		}
		osal_mutex_unlock(ctx->lock);
	} else {
		VLOG(INFO, "%s[core%02d]%02d The index of display frame is %d."
			"It happened picture reordering or skip option.\n",
			FILE_TAG, com->coreIdx, com->instIdx, indexFrameDisplay);
		srcData->reuse = FALSE;
		srcData->consumed = TRUE;
	}

	if (srcData->last == TRUE) {
		VLOG(INFO, "%s[core%02d]%02d Component %s gets the last frame.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
	}

	return TRUE;
}

static BOOL VideoDecPrepareRenderer(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	BOOL ret;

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

	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	if (ctx->handle == NULL) {
		CNMComponentParamRet paramRet;
		BOOL success;
		paramRet =
			ComponentGetParameter(com, com->srcPort.connectedComponent,
				GET_PARAM_DEC_HANDLE, &ctx->handle);
		if (ComponentParamReturnTest(paramRet, &success) == FALSE) {
			return success;
		}
	}

	ret = allocateFrameBuffer(com);
	if ((ret == FALSE) || (ctx->fbAllocated == FALSE)) {
		return ret;
	}

	// Nothing to do
	*done = TRUE;

	VLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void VideoDecReleaseRenderer(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	Int32 coreIdx;
	Uint32 i;

	if (ctx != NULL) {
		coreIdx = ctx->videoDecConfig.coreIdx;
		for (i = 0; i < MAX_REG_FRAME; i++) {
			if ((ctx->pFbMem[i].size > 0U) && (ctx->pFbMem[i].phys_addr != 0U)) {
				if (i < ctx->fbCount.nonLinearNum) {
					vdi_free_dma_memory(coreIdx, &ctx->pFbMem[i],
						DEC_FBC, ctx->handle->instIndex);
				} else {
					vdi_free_dma_memory(coreIdx, &ctx->pFbMem[i],
						DEC_FB_LINEAR, ctx->handle->instIndex);
				}
				osal_memset(&ctx->pFbMem[i], 0x00, sizeof(ctx->pFbMem[i]));
			}
		}
	}
}

static BOOL VideoDecDestroyRenderer(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	VideoDecSeqMemInfo* memInfo = NULL;
	Uint32 idx;

	if (ctx != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((memInfo = Queue_Peek(ctx->seqMemQ)) != NULL) {
			for (idx = 0; idx < MAX_REG_FRAME; idx++) {
				freeFrameBuffer(ctx->handle, idx, memInfo);
			}
			Queue_Dequeue(ctx->seqMemQ);
		}

		CloseDisplayBufferFile(ctx->fpOutput);
		if (ctx->seqMemQ != NULL) {
			Queue_Destroy(ctx->seqMemQ);
		}
		if (ctx->lock != NULL) {
			osal_mutex_destroy(ctx->lock);
		}
		if (ctx->lockAttr != NULL) {
			osal_mutex_attr_destroy(ctx->lockAttr);
		}
		VLOG(TRACE, "%s[core%02d]%02d Success to destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component VideoDecCreateRenderer(ComponentImpl * com,
					mc_component_config * componentParam)
{
	VideoDecRendererCtx *ctx;

	if (componentParam == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (VideoDecRendererCtx *) osal_malloc(sizeof(VideoDecRendererCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate VideoDecRendererCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset(ctx, 0, sizeof(VideoDecRendererCtx));

	osal_memcpy((void *)&ctx->videoDecConfig,
		(void *)&componentParam->videoDecConfig,
		sizeof(VideoDecConfig));
	if (componentParam->videoDecConfig.fps > 0U) {
		ctx->displayPeriodTime =
			(1000U / componentParam->videoDecConfig.fps);
	} else {
		ctx->displayPeriodTime = 1000U / 30U;
	}

	ctx->fbAllocated = FALSE;
	ctx->seqMemQ = Queue_Create(MAX_VIDEO_SEQ_NUM, (uint32_t)sizeof(VideoDecSeqMemInfo));
	if (ctx->seqMemQ == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to create seq queue.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx);
		return NULL;
	}

	ctx->lockAttr = osal_mutex_attr_create();
	if (ctx->lockAttr == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to create lock attr.\n", FILE_TAG, com->coreIdx, com->instIdx);
		Queue_Destroy(ctx->seqMemQ);
		osal_free(ctx);
		return NULL;
	}

	ctx->lock = osal_mutex_create_with_attr(ctx->lockAttr);
	if (ctx->lock == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to create lock.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_mutex_attr_destroy(ctx->lockAttr);
		Queue_Destroy(ctx->seqMemQ);
		osal_free(ctx);
		return NULL;
	}
	ctx->pix_fmt = componentParam->videoDecConfig.pix_fmt;
	ctx->instIdx = com->instIdx;
	ctx->component = com;


	com->context = ctx;
	com->numSinkPortQueue = (Uint32)ctx->videoDecConfig.frameBufCount;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	com->cache_invalid_en = osal_getenv(ENV_VPU_DEC_OUT_CACHE_NO_INVALIDATE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->decOpenParam.debug;

	VLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
	
	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecGetBufInfoRenderer(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;
	PortContainerDisplay *sinkData = (PortContainerDisplay *) data;
	uint32_t tmp = 0U;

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
	buffer->type = MC_VIDEO_FRAME_BUFFER;
	buffer->vframe_buf.phy_ptr[0] = sinkData->decInfo.dispFrame.bufY;
	buffer->vframe_buf.phy_ptr[1] = sinkData->decInfo.dispFrame.bufCb;
	buffer->vframe_buf.phy_ptr[2] = sinkData->decInfo.dispFrame.bufCr;
	buffer->vframe_buf.vir_ptr[0] =
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *) (sinkData->srcBuf.virt_addr);
	buffer->vframe_buf.vir_ptr[1] =
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(uint8_t *) (buffer->vframe_buf.vir_ptr[0] +
		sinkData->decInfo.dispFrame.bufCb -
		sinkData->decInfo.dispFrame.bufY);
	buffer->vframe_buf.vir_ptr[2] =
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(uint8_t *) (buffer->vframe_buf.vir_ptr[0] +
		sinkData->decInfo.dispFrame.bufCr -
		sinkData->decInfo.dispFrame.bufY);
	buffer->vframe_buf.fd[0] = sinkData->srcBuf.fd;
	buffer->vframe_buf.fd[1] = 0;
	buffer->vframe_buf.fd[2] = 0;
	buffer->vframe_buf.compSize[0] = sinkData->decInfo.dispFrame.bufYSize;
	buffer->vframe_buf.compSize[1] = sinkData->decInfo.dispFrame.bufCbSize;
	buffer->vframe_buf.compSize[2] = sinkData->decInfo.dispFrame.bufCrSize;
	buffer->vframe_buf.size = sinkData->decInfo.dispFrame.size;
	buffer->vframe_buf.width = sinkData->decInfo.dispPicWidth;
	buffer->vframe_buf.height = sinkData->decInfo.dispPicHeight;
	buffer->vframe_buf.pix_fmt = ctx->pix_fmt;
	buffer->vframe_buf.stride = sinkData->decInfo.dispFrame.stride;
	buffer->vframe_buf.vstride = ctx->videoDecConfig.cbcrInterleave ?
		buffer->vframe_buf.stride : buffer->vframe_buf.stride/2;
	buffer->vframe_buf.pts = sinkData->pts;
	buffer->vframe_buf.frame_end = sinkData->last;
	buffer->vframe_buf.flags = 0;
	buffer->vframe_buf.src_idx = sinkData->decInfo.indexFrameDisplay;
	if (extraInfo != NULL) {
		media_codec_output_buffer_info_t *bufInfo =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(media_codec_output_buffer_info_t *) extraInfo;
		mc_h264_h265_output_frame_info_t *info =
			&bufInfo->video_frame_info;
		info->decode_result = (Int32)sinkData->decInfo.decodingSuccess;
		info->frame_display_index = sinkData->decInfo.indexFrameDisplay;
		info->frame_decoded_index = sinkData->decInfo.indexFrameDecoded;
		info->stream_start_addr = sinkData->decInfo.bytePosFrameStart;
		tmp = (Uint32)((sinkData->decInfo.bytePosFrameEnd -
			sinkData->decInfo.bytePosFrameStart) & 0xffffffffU);
		info->stream_size = (int32_t)tmp;
		// TODO update this nalu type
		info->nalu_type = sinkData->decInfo.picType;
		info->err_mb_in_frame_decoded = sinkData->decInfo.numOfErrMBs;
		info->total_mb_in_frame_decoded = sinkData->decInfo.numOfTotMBs;
		info->err_mb_in_frame_display =
			sinkData->decInfo.numOfErrMBsInDisplay;
		info->total_mb_in_frame_display =
			sinkData->decInfo.numOfTotMBsInDisplay;

		info->display_width = sinkData->decInfo.dispPicWidth;
		info->display_height = sinkData->decInfo.dispPicHeight;
		info->display_rect.x_pos = sinkData->decInfo.rcDisplay.left;
		info->display_rect.y_pos = sinkData->decInfo.rcDisplay.top;
		info->display_rect.width = (hb_u32)info->display_width;
		info->display_rect.height = (hb_u32)info->display_height;
		info->decoded_rect.x_pos = sinkData->decInfo.rcDecoded.left;
		info->decoded_rect.y_pos = sinkData->decInfo.rcDecoded.top;
		info->decoded_rect.width = (hb_u32)sinkData->decInfo.decPicWidth;
		info->decoded_rect.height = (hb_u32)sinkData->decInfo.decPicHeight;
		info->aspect_rate_info = sinkData->decInfo.aspectRateInfo;
		info->frame_rate_numerator = sinkData->decInfo.fRateNumerator;
		info->frame_rate_denominator =
			sinkData->decInfo.fRateDenominator;
		info->display_poc = sinkData->decInfo.displayPOC;
		info->decoded_poc = sinkData->decInfo.decodedPOC;
		info->error_reason = sinkData->decInfo.errorReason;
		info->warn_info = sinkData->decInfo.warnInfo;
		info->output_flag = sinkData->decInfo.outputFlag;
		info->ctu_size = sinkData->decInfo.ctuSize;
		info->sequence_no = sinkData->decInfo.sequenceNo;
		info->temporal_id = sinkData->decInfo.temporalId;
	}

#ifdef USE_ION
	if (osal_env_is_empty(com->cache_invalid_en)) {
		// Invalide the cache buffer
		if (buffer->vframe_buf.size > 0U && (uint32_t)buffer->vframe_buf.src_idx < MAX_REG_FRAME &&
			buffer->vframe_buf.src_idx >= 0) {
			Uint32 inv_size = buffer->vframe_buf.size;
			if (inv_size > sinkData->srcBuf.size) {
				inv_size = sinkData->srcBuf.size;
			}
			if(vdi_invalidate_dma_memory(ctx->videoDecConfig.coreIdx,
				&sinkData->srcBuf, 0, inv_size, DEC_FB_LINEAR,
				ctx->handle->instIndex) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Component %s fails to invalidate buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, sinkData->srcBuf.phys_addr,
					inv_size);
			}
		}
	}
#endif

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecCheckBufValidRenderer(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;;
	DecInitialInfo initialInfo;
	PortContainerDisplay *sinkData = (PortContainerDisplay *) data;;
	Int32 fbIdex;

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

	osal_memset(&initialInfo, 0x00, sizeof(DecInitialInfo));
	VPU_DecGiveCommand(ctx->handle, DEC_GET_SEQ_INFO, &initialInfo);

	// TODO update
	if ((buffer->type == MC_VIDEO_FRAME_BUFFER) &&
		(buffer->vframe_buf.phy_ptr[0] == sinkData->decInfo.dispFrame.bufY) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(buffer->vframe_buf.vir_ptr[0] == (uint8_t *) sinkData->srcBuf.virt_addr)) {
		osal_mutex_lock(ctx->lock);
		if (sinkData->decInfo.sequenceNo == initialInfo.sequenceNo) {
			if (!((sinkData->decInfo.indexFrameDisplay == 0) && (sinkData->srcBuf.virt_addr == 0U))) {
				VPU_DecClrDispFlag(ctx->handle, sinkData->decInfo.indexFrameDisplay);
				fbIdex = VPU_CONVERT_WTL_INDEX(ctx->handle,
					sinkData->decInfo.indexFrameDisplay);
				if (fbIdex >= 0 && (Uint32)fbIdex < MAX_REG_FRAME) {
					ctx->remainingFbs[fbIdex] = FALSE;
				}
			}
		}
		osal_mutex_unlock(ctx->lock);
		if (sinkData->decInfo.indexFrameDisplay >= 0) {
			releaseFrame(ctx, &sinkData->decInfo);
		}
		return TRUE;
	}

	VLOG(TRACE, "%s[core%02d]%02d Invalid output buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
		buffer->vframe_buf.phy_ptr[0], buffer->vframe_buf.size, MC_VIDEO_FRAME_BUFFER,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *) sinkData->srcBuf.virt_addr, sinkData->decInfo.dispFrame.bufY,
		sinkData->srcBuf.size);

	return FALSE;
}

static Uint32 VideoDecGetPortContainerSizeRenderer(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecRendererCtx *ctx = (VideoDecRendererCtx *) com->context;;
	PortContainerDisplay *outPort = (PortContainerDisplay *) data;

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

	if (outPort->decInfo.indexFrameDisplay < 0) {
		return 0;
	}

	return outPort->decInfo.dispFrame.size;
}

ComponentImpl yuvRendererComponentImpl = {
	"vdec_render",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerDisplay),	/* No output */
	VIDEO_DEC_RENDER_DEFAULT_SINK_PORT_NUM,
	VideoDecCreateRenderer,
	VideoDecGetParamRenderer,
	VideoDecSetParamRenderer,
	VideoDecPrepareRenderer,
	VideoDecExecuteRenderer,
	VideoDecReleaseRenderer,
	VideoDecDestroyRenderer,
	VideoDecGetBufInfoRenderer,
	VideoDecCheckBufValidRenderer,
	VideoDecGetPortContainerSizeRenderer,
};
