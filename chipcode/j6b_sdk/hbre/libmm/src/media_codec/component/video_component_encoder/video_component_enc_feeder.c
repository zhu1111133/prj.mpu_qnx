/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_task.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[VideoFeeder]"
#define VIDEO_ENC_FEEDER_DEFAULT_SINK_PORT_NUM 20

typedef enum {
	VIDEO_ENC_YUV_FEEDER_STATE_WAIT,
	VIDEO_ENC_YUV_FEEDER_STATE_FEEDING
} VideoEncYuvFeederState;

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	EncHandle handle;
	VideoEncConfig videoEncConfig;
	EncOpenParam encOpenParam;
	Int32 rotAngle;
	MirrorDirection mirDir;
	Int32 frameOutNum;
	Int32 yuvMode;
	FrameBufferAllocInfo srcFbAllocInfo;
	FrameBufferAllocInfo reconFbAllocInfo;
	BOOL fbAllocated;
	ParamEncNeedFrameBufferNum fbCount;
	FrameBuffer pFbRecon[MAX_REG_FRAME];
	vpu_buffer_t pFbReconMem[MAX_REG_FRAME];
	FrameBuffer *pFbSrc;
	vpu_buffer_t *pFbSrcMem;
	BOOL last;
	VideoEncYuvFeederState state;
	BOOL stateDoing;
	Int32 feedingNum;
	TiledMapConfig mapConfig;
	ProductId productID;
	BOOL subFrameSyncEn;
	Uint32 numBuffers;
	mc_pixel_format_t pix_fmt;
	char yuvFileName[MAX_FILE_PATH];
	const char *yuvFilePath;
	osal_file_t fp;
	BOOL debugLevel;
} VideoEncYuvFeederContext;

static CNMComponentParamRet VideoEncGetParamYuvFeeder(ComponentImpl * from,
								ComponentImpl * com,
								GetParameterCMD commandType,
								void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	ParamEncFrameBuffer *allocFb = NULL;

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
	case GET_PARAM_YUVFEEDER_FRAME_BUF:
		if (ctx->fbAllocated == FALSE) {
			ret = CNM_COMPONENT_PARAM_NOT_READY;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			allocFb = (ParamEncFrameBuffer *) data;
			allocFb->reconFb = ctx->pFbRecon;
			allocFb->srcFb = ctx->pFbSrc;
			allocFb->reconFbAllocInfo = ctx->reconFbAllocInfo;
			allocFb->srcFbAllocInfo = ctx->srcFbAllocInfo;
		}
		break;
	default:
		VLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet VideoEncSetParamYuvFeeder(ComponentImpl * from,
								ComponentImpl * com,
								SetParameterCMD commandType,
								void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case SET_PARAM_RECEIVE_NUMBER_PARAMS:
		if (data == NULL) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			ret = CNM_COMPONENT_PARAM_FAILURE;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			ctx->frameOutNum = *(Int32 *) data;
			ctx->videoEncConfig.start_info.video_enc_startup_params.receive_frame_number =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				*(Int32 *) data;
		}
		break;
	default:
		VLOG(ERR, "%s[core%02d]%02d Unknown SetParameterCMD Type : %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL allocateFrameBuffer(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	EncOpenParam encOpenParam = ctx->encOpenParam;
	Uint32 fbWidth = 0;
	Uint32 fbHeight = 0;
	Uint32 sourceFbHeight = 0;
	Uint32 fbStride = 0;
	Uint32 fbSize = 0;
	DRAMConfig *pDramConfig = NULL;
	TiledMapType mapType;
	FrameBufferAllocInfo fbAllocInfo;
	Int32 i;
	BOOL ret;

	osal_memset(&fbAllocInfo, 0x00, sizeof(FrameBufferAllocInfo));

	//Buffers for source frames
	if (PRODUCT_ID_W_SERIES((int32_t)ctx->productID)) {
		fbWidth = VPU_ALIGN8((Uint32)encOpenParam.picWidth);
		fbHeight = VPU_ALIGN8((Uint32)encOpenParam.picHeight);
		fbAllocInfo.endian = encOpenParam.sourceEndian;
	} else {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Unsupported product id %d!",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->productID);
		return FALSE;
	}

	mapType = LINEAR_FRAME_MAP;
	sourceFbHeight = fbHeight;
	fbStride = (uint32_t)CalcStride(fbWidth, sourceFbHeight,
			(FrameBufferFormat) encOpenParam.srcFormat,
			encOpenParam.cbcrInterleave != 0 ? TRUE : FALSE, mapType, FALSE);
	fbSize = (Uint32)VPU_GetFrameBufSize(ctx->handle, (int32_t)encOpenParam.coreIdx,
				(int32_t)fbStride, (Int32)sourceFbHeight, mapType,
				encOpenParam.srcFormat,
				encOpenParam.cbcrInterleave, pDramConfig);

	fbAllocInfo.format = (FrameBufferFormat) encOpenParam.srcFormat;
	fbAllocInfo.cbcrInterleave = encOpenParam.cbcrInterleave;
	fbAllocInfo.mapType = (Int32)mapType;
	fbAllocInfo.stride = (int32_t)fbStride;
	fbAllocInfo.height = (Int32)sourceFbHeight;
	fbAllocInfo.size = fbSize;
	fbAllocInfo.type = (Int32)FB_TYPE_PPU;
	fbAllocInfo.num = (Int32)ctx->fbCount.srcFbNum;
	fbAllocInfo.nv21 = encOpenParam.nv21;

	if (ctx->videoEncConfig.external_framebuffer != FALSE) {
		VLOG(INFO, "%s[core%02d]%02d Component %s use external input framebuffer.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		for (i = 0; i < (int32_t)ctx->fbCount.srcFbNum; i++) {
			osal_memset(&ctx->pFbSrcMem[i], 0x00, sizeof(vpu_buffer_t));
			ctx->pFbSrc[i].bufY = (~0UL);
			ctx->pFbSrc[i].bufYIova = (~0UL);
			ctx->pFbSrc[i].bufCb = (~0UL);
			ctx->pFbSrc[i].bufCbIova = (~0UL);
			ctx->pFbSrc[i].bufCr = (~0UL);
			ctx->pFbSrc[i].bufCrIova = (~0UL);
			ctx->pFbSrc[i].size = fbSize;
			ctx->pFbSrc[i].updateFbInfo = TRUE;
			ctx->pFbSrcMem[i].size = ctx->pFbSrc[i].size;
		}
	} else {
		Uint32 _fbHeight = 0;
		Uint32 _fbStride = 0;
		Uint32 _fbSize = 0;
		if (encOpenParam.bitstreamFormat == STD_AVC) {
			_fbHeight = VPU_ALIGN16((Uint32)encOpenParam.picHeight);
		} else {
			_fbHeight = VPU_ALIGN32((Uint32)encOpenParam.picHeight);
		}
		mapType = LINEAR_FRAME_MAP;
		_fbStride = (uint32_t)CalcStride(fbWidth, _fbHeight,
				(FrameBufferFormat) encOpenParam.srcFormat,
				encOpenParam.cbcrInterleave != 0, mapType, FALSE);
		_fbSize = (Uint32)VPU_GetFrameBufSize(ctx->handle, (int32_t)encOpenParam.coreIdx, (int32_t)_fbStride,
					(Int32)_fbHeight, mapType,
					encOpenParam.srcFormat,
					encOpenParam.cbcrInterleave, pDramConfig);
		ret = AllocFBMemory((int32_t)encOpenParam.coreIdx, ctx->pFbSrcMem, ctx->pFbSrc,
				_fbSize, ctx->fbCount.srcFbNum, ENC_SRC,
				ctx->handle->instIndex);
		if (ret == FALSE) {
			VLOG(ERR, "%s[core%02d]%02d fail to allocate source buffers.\n", FILE_TAG, com->coreIdx, com->instIdx);
			return FALSE;
		}
		for (i = 0; i < (int32_t)ctx->fbCount.srcFbNum; i++) {
			ctx->pFbSrc[i].size = fbSize;
		}
	}
	ctx->srcFbAllocInfo = fbAllocInfo;

	//Buffers for reconstructed frames
	osal_memset(&fbAllocInfo, 0x00, sizeof(FrameBufferAllocInfo));

	pDramConfig = NULL;
	if (ctx->encOpenParam.bitstreamFormat == STD_AVC) {
		fbWidth = VPU_ALIGN16((Uint32)encOpenParam.picWidth);
		fbHeight = VPU_ALIGN16((Uint32)encOpenParam.picHeight);
		if (((ctx->rotAngle != 0) || (ctx->mirDir != MIRDIR_NONE)) &&
			!((ctx->rotAngle == 180) && (ctx->mirDir == MIRDIR_HOR_VER))) {
			fbWidth  = VPU_ALIGN16((Uint32)encOpenParam.picWidth);
			fbHeight = VPU_ALIGN16((Uint32)encOpenParam.picHeight);
		}
		if ((ctx->rotAngle == 90) || (ctx->rotAngle == 270)) {
			fbWidth  = VPU_ALIGN16((Uint32)encOpenParam.picHeight);
			fbHeight = VPU_ALIGN16((Uint32)encOpenParam.picWidth);
		}
	} else {
		fbWidth = VPU_ALIGN8((Uint32)encOpenParam.picWidth);
		fbHeight = VPU_ALIGN8((Uint32)encOpenParam.picHeight);

		if (((ctx->rotAngle != 0) || (ctx->mirDir != MIRDIR_NONE)) &&
			!((ctx->rotAngle == 180) && (ctx->mirDir == MIRDIR_HOR_VER))) {
			fbWidth = VPU_ALIGN32((Uint32)encOpenParam.picWidth);
			fbHeight = VPU_ALIGN32((Uint32)encOpenParam.picHeight);
		}
		if ((ctx->rotAngle == 90) || (ctx->rotAngle == 270)) {
			fbWidth = VPU_ALIGN32((Uint32)encOpenParam.picHeight);
			fbHeight = VPU_ALIGN32((Uint32)encOpenParam.picWidth);
		}
	}

	if ((uint32_t)WAVE521C_DUAL_CODE == (VPU_HANDLE_TO_ENCINFO(ctx->handle)->productCode)) {
		mapType = encOpenParam.EncStdParam.waveParam.internalBitDepth ==
			8 ? COMPRESSED_FRAME_MAP_DUAL_CORE_8BIT :
			COMPRESSED_FRAME_MAP_DUAL_CORE_10BIT;
	} else {
		mapType = COMPRESSED_FRAME_MAP;
	}

	fbStride = (uint32_t)CalcStride(fbWidth, fbHeight, (FrameBufferFormat) encOpenParam.outputFormat,
			encOpenParam.cbcrInterleave != 0 ? TRUE : FALSE, mapType, FALSE);
	fbSize = (Uint32)VPU_GetFrameBufSize(ctx->handle, (int32_t)encOpenParam.coreIdx, (Int32)fbStride,
			(Int32)fbHeight, mapType, encOpenParam.outputFormat,
			encOpenParam.cbcrInterleave, pDramConfig);

	ret = AllocFBMemory((int32_t)encOpenParam.coreIdx, ctx->pFbReconMem, ctx->pFbRecon,
			fbSize, ctx->fbCount.reconFbNum, ENC_FBC,
			ctx->handle->instIndex);
	if (ret == FALSE) {
		VLOG(ERR, "%s[core%02d]%02d fail to allocate recon buffers.\n", FILE_TAG, com->coreIdx, com->instIdx);
		if (ctx->videoEncConfig.external_framebuffer == FALSE) {
			for (i = 0; i < (int32_t)ctx->fbCount.srcFbNum; i++) {
				if (ctx->pFbSrcMem[i].size) {
					vdi_free_dma_memory((int32_t)ctx->encOpenParam.coreIdx,
						&ctx->pFbSrcMem[i], ENC_SRC,
						ctx->handle->instIndex);
				}
			}
		}
		osal_memset(&ctx->srcFbAllocInfo, 0x00, sizeof(ctx->srcFbAllocInfo));
		return FALSE;
	}

	fbAllocInfo.stride = (int32_t)fbStride;
	fbAllocInfo.height = (Int32)fbHeight;
	fbAllocInfo.type = (Int32)FB_TYPE_CODEC;
	fbAllocInfo.num = (Int32)ctx->fbCount.reconFbNum;

	ctx->reconFbAllocInfo = fbAllocInfo;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncPrepareYuvFeeder(ComponentImpl * com, BOOL * done)
{
	CNMComponentParamRet ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *)com->context;
	BOOL success;
	Uint32 i;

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

	*done = FALSE;
	// wait signal GET_PARAM_ENC_FRAME_BUF_NUM
	ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
			GET_PARAM_ENC_FRAME_BUF_NUM, &ctx->fbCount);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

	ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
			GET_PARAM_ENC_HANDLE, &ctx->handle);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pFbSrc = (FrameBuffer *) osal_malloc(ctx->fbCount.srcFbNum * sizeof(FrameBuffer));
	if (ctx->pFbSrc == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate source FrameBuffer room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	osal_memset((void *)ctx->pFbSrc, 0x00, ctx->fbCount.srcFbNum * sizeof(FrameBuffer));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->pFbSrcMem = (vpu_buffer_t *) osal_malloc(ctx->fbCount.srcFbNum * sizeof(vpu_buffer_t));
	if (ctx->pFbSrcMem == NULL) {
		osal_free(ctx->pFbSrc);
		ctx->pFbSrc = NULL;
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate vpu buffer room.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	osal_memset((void *)ctx->pFbSrcMem, 0x00, ctx->fbCount.srcFbNum * sizeof(vpu_buffer_t));

	if (FALSE == allocateFrameBuffer(com)) {
		VLOG(ERR, "%s[core%02d]%02d AllocateFramBuffer() error\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx->pFbSrc);
		ctx->pFbSrc = NULL;
		osal_free(ctx->pFbSrcMem);
		ctx->pFbSrcMem = NULL;
		return FALSE;
	}
	// Fill data into the input queue of the sink port.
	// The empty input queue of the sink port occurs a hangup problem
	// in this example.
	while (Queue_Dequeue(com->sinkPort.inputQ) != NULL) {
	}

	for (i = 0; i < com->sinkPort.inputQ->size; i++) {
		PortContainerYuv defaultData;

		osal_memset(&defaultData, 0x00, sizeof(PortContainerYuv));
		if (i < ctx->fbCount.srcFbNum) {
			defaultData.srcFbIndex = (Int32)i;
			if (ctx->subFrameSyncEn == TRUE) {
				defaultData.type = (Uint32)SUB_FRAME_SYNC_SRC_ADDR_SEND;
			}
			Queue_Enqueue(com->sinkPort.inputQ, (void *)&defaultData);
			if (ctx->subFrameSyncEn == TRUE) {
				defaultData.type = (Uint32)SUB_FRAME_SYNC_DATA_FEED;
				Queue_Enqueue(com->sinkPort.inputQ, (void *)&defaultData);
			}
		} else {
			//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
			defaultData.srcFbIndex = -1;
		}
	}
	ctx->fbAllocated = TRUE;

	if ((ctx->yuvFilePath != NULL) && (strcmp(ctx->yuvFilePath, "") != 0)) {
		(void)snprintf(ctx->yuvFileName, sizeof(ctx->yuvFileName), "%s_%d.yuv",
			ctx->yuvFilePath, ctx->instIdx);
		ctx->fp = osal_fopen(ctx->yuvFileName, "wb");
		if (ctx->fp == NULL) {
			VLOG(INFO, "%s[core%02d]%02d Fail to open yuv file \"%s\"\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->yuvFileName);
		} else {
			VLOG(INFO, "%s[core%02d]%02d Success to open yuv file \"%s\"\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->yuvFileName);
		}
	}

	*done = TRUE;

	VLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncExecuteYuvFeeder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	PortContainerYuv *sinkData = (PortContainerYuv *) out;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (sinkData == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL out data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	out->reuse = FALSE;
	if (ctx->state == VIDEO_ENC_YUV_FEEDER_STATE_WAIT) {
		CNMComponentParamRet ParamRet;
		BOOL success, done = FALSE;

		out->reuse = TRUE;
		ParamRet = ComponentGetParameter(com, com->sinkPort.connectedComponent,
				GET_PARAM_ENC_FRAME_BUF_REGISTERED, &done);
		if (ComponentParamReturnTest(ParamRet, &success) == FALSE) {
			return success;
		}
		if (done == FALSE) {
			return TRUE;
		}
		ctx->state = VIDEO_ENC_YUV_FEEDER_STATE_FEEDING;
		VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_ENC_YUV_FEEDER_STATE_FEEDING.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		out->reuse = FALSE;
	}

	if (ctx->last) {
		out->reuse = TRUE;	// don't use the buffer again
		sinkData->last = TRUE;
		return TRUE;
	}

	sinkData->fb = ctx->pFbSrc[sinkData->srcFbIndex];

	ctx->feedingNum++;
	if ((ctx->feedingNum > ctx->frameOutNum) && (ctx->frameOutNum > 0)) {
		ctx->last = TRUE;
		sinkData->last = ctx->last;
	}
	out->ownedByClient = TRUE;

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void VideoEncReleaseYuvFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	Uint32 i = 0;

	if (ctx != NULL) {
		for (i = 0; i < ctx->fbCount.reconFbNum * 2U; i++) {
			if ((ctx->pFbReconMem[i].size > 0U) && (ctx->pFbReconMem[i].phys_addr != 0U)) {
				vdi_free_dma_memory((int32_t)ctx->encOpenParam.coreIdx,
					&ctx->pFbReconMem[i], ENC_FBC,
					ctx->handle->instIndex);
				osal_memset(&ctx->pFbReconMem[i], 0x00, sizeof(ctx->pFbReconMem[i]));
			}
		}
		if ((ctx->videoEncConfig.external_framebuffer == FALSE) && (ctx->pFbSrcMem != NULL)) {
			for (i = 0; i < ctx->fbCount.srcFbNum; i++) {
				if ((ctx->pFbSrcMem[i].size > 0U) && (ctx->pFbSrcMem[i].phys_addr != 0U)) {
					vdi_free_dma_memory((int32_t)ctx->encOpenParam.coreIdx,
						&ctx->pFbSrcMem[i], ENC_SRC,
						ctx->handle->instIndex);
					osal_memset(&ctx->pFbSrcMem[i], 0x00, sizeof(ctx->pFbSrcMem[i]));
				}
			}
		}
	}
}

static BOOL VideoEncDestroyYuvFeeder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;

	if (ctx != NULL) {
		if (ctx->pFbSrc != NULL) {
			osal_free(ctx->pFbSrc);
		}
		if (ctx->pFbSrcMem != NULL) {
			osal_free(ctx->pFbSrcMem);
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
static Component VideoEncCreateYuvFeeder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	VideoEncYuvFeederContext *ctx = NULL;

	if (componentParam == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = osal_malloc(sizeof(VideoEncYuvFeederContext));
	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate VideoEncYuvFeederContext.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}

	osal_memset((void *)ctx, 0, sizeof(VideoEncYuvFeederContext));
	ctx->fbAllocated = FALSE;
	ctx->encOpenParam = componentParam->encOpenParam;
	ctx->yuvMode = componentParam->videoEncConfig.yuv_mode;
	ctx->fbCount.reconFbNum = 0;
	ctx->fbCount.srcFbNum = 0;
	ctx->frameOutNum =
		componentParam->videoEncConfig.start_info.video_enc_startup_params.receive_frame_number;
	ctx->rotAngle = componentParam->videoEncConfig.rotAngle;
	ctx->mirDir = componentParam->videoEncConfig.mirDir;
	ctx->subFrameSyncEn = componentParam->videoEncConfig.subFrameSyncEn != 0U ? TRUE : FALSE;
	ctx->pix_fmt = componentParam->videoEncConfig.pix_fmt;

	if (ctx->encOpenParam.sourceBufCount > (Int32)com->numSinkPortQueue) {
		//set requested sourceBufCount
		ctx->numBuffers = (Uint32)ctx->encOpenParam.sourceBufCount;
	} else {
		ctx->numBuffers = com->numSinkPortQueue;
	}

	if (ctx->subFrameSyncEn == TRUE) {
		ctx->numBuffers *= 2U;
	}

	ctx->videoEncConfig = componentParam->videoEncConfig;
	ctx->productID = componentParam->videoEncConfig.productId;
	ctx->instIdx = com->instIdx;
	ctx->component = com;
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ctx->yuvFilePath = osal_getenv(ENV_VPU_ENC_INPUT_FILE_PATH);
	ctx->debugLevel = componentParam->encOpenParam.debug;

	com->context = ctx;
	com->numSinkPortQueue = ctx->numBuffers;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->encOpenParam.debug;

	VLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component) com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncGetBufInfoFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer, void *extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	PortContainerYuv *sinkData = (PortContainerYuv *) data;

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
	buffer->vframe_buf.phy_ptr[0] = sinkData->fb.bufY;
	buffer->vframe_buf.phy_ptr[1] = sinkData->fb.bufCb;
	buffer->vframe_buf.phy_ptr[2] = sinkData->fb.bufCr;
	buffer->vframe_buf.vir_ptr[0] =
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *) (ctx->pFbSrcMem[sinkData->srcFbIndex].virt_addr);
	buffer->vframe_buf.vir_ptr[1] =
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(uint8_t *) (buffer->vframe_buf.vir_ptr[0] + sinkData->fb.bufCb -
		sinkData->fb.bufY);
	buffer->vframe_buf.vir_ptr[2] =
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(uint8_t *) (buffer->vframe_buf.vir_ptr[0] + sinkData->fb.bufCr -
		sinkData->fb.bufY);
	buffer->vframe_buf.size = sinkData->fb.size;
	buffer->vframe_buf.width = sinkData->fb.width;
	buffer->vframe_buf.height = sinkData->fb.height;
	buffer->vframe_buf.pix_fmt = ctx->pix_fmt;
	buffer->vframe_buf.stride = sinkData->fb.stride;
	buffer->vframe_buf.vstride = ctx->videoEncConfig.cbcrInterleave != 0 ?
		buffer->vframe_buf.vstride : buffer->vframe_buf.stride/2;
	buffer->vframe_buf.fd[0] = ctx->pFbSrcMem[sinkData->srcFbIndex].fd;
	buffer->vframe_buf.fd[1] = 0;
	buffer->vframe_buf.fd[2] = 0;
	buffer->vframe_buf.compSize[0] = sinkData->fb.bufYSize;
	buffer->vframe_buf.compSize[1] = sinkData->fb.bufCbSize;
	buffer->vframe_buf.compSize[2] = sinkData->fb.bufCrSize;
	buffer->vframe_buf.pts = 0;
	buffer->vframe_buf.frame_end = FALSE;
	buffer->vframe_buf.flags = 0;
	buffer->vframe_buf.qp_map_valid = FALSE;
	buffer->vframe_buf.qp_map_array = NULL;
	buffer->vframe_buf.qp_map_array_count = 0;
	buffer->vframe_buf.src_idx = sinkData->srcFbIndex;

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void getSinkData(ComponentImpl * com, media_codec_buffer_t * buffer, PortContainerYuv *sinkData) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;

	// check the last frame
	if (buffer->vframe_buf.frame_end) {
		sinkData->last = TRUE;
		ctx->last = TRUE;
		VLOG(INFO, "%s[core%02d]%02d Component %s reaches the last.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
	}

	if ((buffer->vframe_buf.qp_map_valid != FALSE) &&
		(buffer->vframe_buf.qp_map_array != NULL) &&
		(buffer->vframe_buf.qp_map_array_count != 0U)) {
		sinkData->mapVirtAddr = buffer->vframe_buf.qp_map_array;
		sinkData->mapSize = (Int32)buffer->vframe_buf.qp_map_array_count;
	} else if (buffer->vframe_buf.qp_map_valid != FALSE) {
		VLOG(WARN, "%s[core%02d]%02d Component %s Invalid QP map values(qp_map_array=%p "
			"qp_map_array_count=%u).\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, buffer->vframe_buf.qp_map_array,
			buffer->vframe_buf.qp_map_array_count);
	} else {
		sinkData->mapVirtAddr = NULL;
		sinkData->mapSize = 0;
	}
}

/* code review E1: No need to return value */
static void readBufData(ComponentImpl * com, media_codec_buffer_t * buffer) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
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
static BOOL VideoEncCheckBufValidFeeder(ComponentImpl * com, PortContainer * data,
				media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	PortContainerYuv *sinkData = (PortContainerYuv *) data;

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
	if (ctx->videoEncConfig.external_framebuffer != FALSE) {
		if ((buffer->type == MC_VIDEO_FRAME_BUFFER) &&
			(buffer->vframe_buf.vir_ptr[0] != NULL) &&
			(buffer->vframe_buf.phy_ptr[0] != 0U)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ctx->debugLevel >= DEBUG_LEVEL3) {
				if (((ctx->pFbSrcMem[sinkData->srcFbIndex].virt_addr != 0U) &&
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
					((uint8_t *)ctx->pFbSrcMem[sinkData->srcFbIndex].virt_addr !=
					buffer->vframe_buf.vir_ptr[0])) ||
					((sinkData->fb.bufY != 0U && (sinkData->fb.bufY != (~0U))) &&
					(sinkData->fb.bufY != buffer->vframe_buf.phy_ptr[0]))) {
					VLOG(INFO, "%s[core%02d]%02d Invalid external input buffer information: "
						"Buffer type = %d, Virtual addr = %p, Physical addr "
						"= %llx. It's in using! \n",
						FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
						buffer->vframe_buf.phy_ptr[0]);
				}
			}
			sinkData->fb.bufY = buffer->vframe_buf.phy_ptr[0];
			sinkData->fb.bufCb = buffer->vframe_buf.phy_ptr[1];
			sinkData->fb.bufCr = buffer->vframe_buf.phy_ptr[2];
			sinkData->fb.bufYIova = sinkData->fb.bufY;
			sinkData->fb.bufCbIova = sinkData->fb.bufCb;
			sinkData->fb.bufCrIova = sinkData->fb.bufCr;
			sinkData->fb.bufYSize = buffer->vframe_buf.compSize[0];
			sinkData->fb.bufCbSize = buffer->vframe_buf.compSize[1];
			sinkData->fb.bufCrSize = buffer->vframe_buf.compSize[2];
			sinkData->fb.size = buffer->vframe_buf.size;
			if (buffer->vframe_buf.stride != 0 && buffer->vframe_buf.stride >= buffer->vframe_buf.width) {
				sinkData->fb.stride = buffer->vframe_buf.stride;
			}
			if (buffer->vframe_buf.stride != 0 && buffer->vframe_buf.stride < buffer->vframe_buf.width) {
				VLOG(WARN, "%s[core%02d]%02d Invalid input buffer information: "
						"buffer->vframe_buf.stride %d, stride must eq 0 or ge %d\n",
						FILE_TAG, com->coreIdx, com->instIdx, buffer->vframe_buf.stride, buffer->vframe_buf.width);
			}
			if (buffer->vframe_buf.vstride != 0) {
				sinkData->fb.strideC = buffer->vframe_buf.vstride;
			}
			// just for reader output information
			ctx->pFbSrc[sinkData->srcFbIndex].bufY = buffer->vframe_buf.phy_ptr[0];
			ctx->pFbSrc[sinkData->srcFbIndex].size = buffer->vframe_buf.size;
			sinkData->pts = buffer->vframe_buf.pts;
			getSinkData(com, buffer, sinkData);
			readBufData(com, buffer);
#ifdef CONFIG_HOBOT_CODEC_PAC
#ifdef USE_ION
			// Flush the cache buffer
			if (sinkData->fb.size > 0) {
				ctx->pFbSrcMem[sinkData->srcFbIndex].fd = buffer->vframe_buf.fd[0];
				if (vdi_flush_dma_memory(ctx->encOpenParam.coreIdx,
					&ctx->pFbSrcMem[sinkData->srcFbIndex], 0, sinkData->fb.size,
					ENC_SRC, ctx->handle->instIndex) < 0) {
					VLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name,
						ctx->pFbSrcMem[sinkData->srcFbIndex].phys_addr, sinkData->fb.size);
				}
			}
#endif
#endif
			return TRUE;
		}
		VLOG(WARN, "%s[core%02d]%02d Invalid external input buffer information: "
			"Buffer type=%d, Virtual addr=%p, Physical addr=0x%llx, Size=%u.\n"
			"The right buffer information should be Buffer type=%d, "
			"Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
			FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
			buffer->vframe_buf.phy_ptr[0], buffer->vframe_buf.size, MC_VIDEO_FRAME_BUFFER,
			ctx->pFbSrcMem[sinkData->srcFbIndex].virt_addr,
			sinkData->fb.bufY, ctx->pFbSrcMem[sinkData->srcFbIndex].size);

		return FALSE;
	}

	if ((buffer->type == MC_VIDEO_FRAME_BUFFER) &&
		(buffer->vframe_buf.phy_ptr[0] == sinkData->fb.bufY) &&
		(buffer->vframe_buf.vir_ptr[0] ==
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(uint8_t *) ctx->pFbSrcMem[sinkData->srcFbIndex].virt_addr) &&
		(buffer->vframe_buf.size <= ctx->pFbSrcMem[sinkData->srcFbIndex].size)) {
		sinkData->pts = buffer->vframe_buf.pts;
		sinkData->fb.size = buffer->vframe_buf.size;
		getSinkData(com, buffer, sinkData);
		readBufData(com, buffer);
#ifdef USE_ION
		// Flush the cache buffer
		if (sinkData->fb.size > 0U) {
			if (vdi_flush_dma_memory((int32_t)ctx->encOpenParam.coreIdx,
				&ctx->pFbSrcMem[sinkData->srcFbIndex], 0, sinkData->fb.size,
				ENC_SRC, ctx->handle->instIndex) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name,
					ctx->pFbSrcMem[sinkData->srcFbIndex].phys_addr, sinkData->fb.size);
			}
		}
#endif
		return TRUE;
	}

	VLOG(TRACE, "%s[core%02d]%02d Invalid input buffer information: Buffer type=%d, "
		"Virtual addr=%p, Physical addr=0x%llx, Size=%u.\nThe right buffer information "
		"should be Buffer type=%d, Virtual addr=0x%llx, Physical addr=0x%llx, Size=%u.\n",
		FILE_TAG, com->coreIdx, com->instIdx, buffer->type, buffer->vframe_buf.vir_ptr[0],
		buffer->vframe_buf.phy_ptr[0], buffer->vframe_buf.size, MC_VIDEO_FRAME_BUFFER,
		ctx->pFbSrcMem[sinkData->srcFbIndex].virt_addr, sinkData->fb.bufY,
		ctx->pFbSrcMem[sinkData->srcFbIndex].size);

	return FALSE;
}

static Uint32 VideoEncGetPortContainerSizeFeeder(struct ComponentImpl *com,
					PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncYuvFeederContext *ctx = (VideoEncYuvFeederContext *) com->context;
	PortContainerYuv *inPort = (PortContainerYuv *) data;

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

	return inPort->fb.size;
}

ComponentImpl yuvFeederComponentImpl = {
	"venc_feeder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerYuv),
	/* minimum feeder's numSinkPortQueue(relates to source buffer count) */
	VIDEO_ENC_FEEDER_DEFAULT_SINK_PORT_NUM,
	VideoEncCreateYuvFeeder,
	VideoEncGetParamYuvFeeder,
	VideoEncSetParamYuvFeeder,
	VideoEncPrepareYuvFeeder,
	VideoEncExecuteYuvFeeder,
	VideoEncReleaseYuvFeeder,
	VideoEncDestroyYuvFeeder,
	VideoEncGetBufInfoFeeder,
	VideoEncCheckBufValidFeeder,
	VideoEncGetPortContainerSizeFeeder,
};
