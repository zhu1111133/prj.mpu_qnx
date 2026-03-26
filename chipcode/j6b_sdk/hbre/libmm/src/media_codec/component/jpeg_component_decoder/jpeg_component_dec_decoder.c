/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <sys/time.h>
#include "hb_media_error.h"
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"
#include "misc/debug.h"

#define FILE_TAG "[JPGDecoder]"
#define JPG_DEC_DECODER_DEFAULT_SINK_PORT_NUM 5

typedef enum {
	JPG_DEC_STATE_NONE,
	JPG_DEC_STATE_OPEN_DECODER,
	JPG_DEC_STATE_INIT_SEQ,
	JPG_DEC_STATE_REGISTER_FB,
	JPG_DEC_STATE_DECODING,
	JPG_DEC_STATE_CLOSE,
} JpgDecState;

#define MAXMAPENCNUM 32
typedef struct {
	hb_jpu_ion_phys_map_t addr;
	BOOL hasMap;
} JpgMapDec;

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	JpgDecHandle handle;
	JpgDecConfig decConfig;
	JpgDecOpenParam decOpenParam;
	JpgDecInitialInfo initialInfo;
	Queue *decOutQ;
	ParamJpegDecFrameBuf paramFb;
	JpgProductInfo productInfo;

	JpgDecState state;
	BOOL stateDoing;
	Uint32 fbSize;
	BOOL last;
	Uint64 startTimeout;
	Int32 lastFps;
	Uint64 lastFpsUpdateTime;
	Uint32 lastNumDecoded;
	Uint32 numDecoded;	/*!<< The number of decoded frames */
	JpgRet errCode;
	JpgMapDec mapDec[MAXMAPENCNUM];
} JpgDecDecoderCtx;

/**
 * CreateDecoder - create jpeg decoder
 * @com [in]: pointer to component object.
 * @componentParam [in]: component param.
 *
 * create jpeg decoder
 * - JPU_Init
 * - init decoder context
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component JpgDecCreateDecoder(ComponentImpl *com,
					mc_component_config *componentParam)
{
	JpgDecDecoderCtx *ctx;
	JpgRet ret;
	Uint32 coreIdx = (Uint32)com->coreIdx;

	if (componentParam == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgDecDecoderCtx *)osal_malloc(sizeof(JpgDecDecoderCtx));
	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate JpgDecDecoderCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}

	ret = JPU_Init(coreIdx);
	if ((ret != JPG_RET_SUCCESS) && (ret != JPG_RET_CALLED_BEFORE)) {
		JLOG(ERR, "%s[core%02d]%02d JPU_Init failed(ret=0x%x)!\n", FILE_TAG, com->coreIdx, com->instIdx, ret);
		osal_free(ctx);
		return NULL;
	}

	JPU_GetVersionInfo(coreIdx,
				&ctx->productInfo.apiVersion,
				&ctx->productInfo.hwRevision,
				&ctx->productInfo.hwProductId);

	JLOG(INFO, "%s[core%02d]%02d JPU Version api_version(0x%x), "
			"hw_revision(0x%x), hw_product_id(0x%x)\n", FILE_TAG, com->coreIdx, com->instIdx,
			ctx->productInfo.apiVersion, ctx->productInfo.hwRevision,
			ctx->productInfo.hwProductId);

	if (ctx->productInfo.hwProductId != (uint32_t)PRODUCT_ID_CODAJ12) {
		JLOG(ERR, "%s[core%02d]%02d Error JPU hw_product_id(0x%x), expect(0x%x).\n",
			FILE_TAG, com->coreIdx, com->instIdx, ctx->productInfo.hwProductId, PRODUCT_ID_CODAJ12);
		JPU_DeInit(coreIdx);
		osal_free(ctx);
		return NULL;
	}

	osal_memset(ctx, 0x00, sizeof(JpgDecDecoderCtx));
	/* default decOpenParam got from app */
	ctx->decConfig = componentParam->jpgDecConfig;
	ctx->decOpenParam = componentParam->jpgDecOpenParam;
	ctx->state = JPG_DEC_STATE_NONE;
	ctx->instIdx = com->instIdx;
	ctx->component = com;

	com->context = ctx;
	com->numSinkPortQueue = ctx->decConfig.frameBufCount;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->jpgDecOpenParam.debug;

	JLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component)com;
}

static CNMComponentParamRet JpgDecGetParamDecoder(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	PortContainerES *container;
	JpgDecHandle *handle;
	JpgDecInitialInfo ** initial;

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
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainerES *) data;
		container->consumed = TRUE;
		break;
	case GET_PARAM_DEC_HANDLE:
		if (ctx->handle == NULL) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		handle = (JpgDecHandle *) data;
		*handle = ctx->handle;
		break;
	case GET_PARAM_INITIAL_INFO:
		if (ctx->state < JPG_DEC_STATE_REGISTER_FB) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		initial = (JpgDecInitialInfo **) data;
		*initial = &ctx->initialInfo;
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet JpgDecSetParamDecoder(ComponentImpl * from,
		ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	// Set Decoder Parameter

	return CNM_COMPONENT_PARAM_SUCCESS;
}

/**
 * PrepareDecoder - prepare jpeg decoder
 * @com [in]: pointer to component object.
 * @done [out]: done or not done.
 *
 * prepare jpeg decoder
 */
static BOOL JpgDecPrepareDecoder(ComponentImpl *com, BOOL *done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;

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

	*done = TRUE;
	ctx->state = JPG_DEC_STATE_OPEN_DECODER;

	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/**
 * registerFrameBuffers - register frame buffers
 * @com [in]: pointer to component object.
 *
 * register frame buffers to jpu decoder
 * -
 */
 //coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL registerFrameBuffers(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	BOOL success;
	CNMComponentParamRet param_ret;
	JpgRet ret;
	Uint32 i;

	ctx->stateDoing = TRUE;

	param_ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
					GET_PARAM_RENDERER_FRAME_BUF, (void *)&ctx->paramFb);
	if (ComponentParamReturnTest(param_ret, &success) == FALSE) {
		return success;
	}

	ctx->decOutQ = Queue_Create(ctx->paramFb.num, (uint32_t)sizeof(JPG_FRAME_BUF));
	if (ctx->decOutQ == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to create decoder output queue.\n", FILE_TAG, com->coreIdx, com->instIdx);
		ctx->errCode = JPG_RET_INSUFFICIENT_RESOURCE;
		return FALSE;
	}

	ret = JPU_DecRegisterFrameBuffer((Uint32)com->coreIdx, ctx->handle, ctx->paramFb.fb,
			(Int32)ctx->paramFb.num, (Int32)ctx->paramFb.stride);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d Fail to register decoder frame buffer(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, ret);
		Queue_Destroy(ctx->decOutQ);
		ctx->errCode = ret;
		return FALSE;
	}

	ctx->fbSize = ctx->paramFb.fbSize;

	for (i = 0; i < ctx->paramFb.num; i++) {
		Queue_Enqueue(ctx->decOutQ, (void *)&ctx->paramFb.fb[i]);
	}

	ctx->stateDoing = FALSE;

	return TRUE;
}

#if defined(J5) || defined(J6)

static Int32 getMapDecIdx(JpgDecDecoderCtx *ctx, PortContainerES *in, Uint32 *idx)
{
	Int32 i = 0;
	ComponentImpl *com = (ComponentImpl *)ctx->component;
	/* check buffer in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapDec[i].addr.phys_addr == in->buf.phys_addr) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	/* found the free idx in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapDec[i].hasMap == FALSE) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to get map idx!\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
	return -1;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet mapInPhysAddr(JpgDecDecoderCtx *ctx, PortContainerES *in)
{
	JpgRet ret;
	hb_jpu_ion_phys_map_t map = {0, };
	Int32 instIdx = ctx->component->instIdx;
	Int32 coreIdx = ctx->component->coreIdx;
	Uint32 idx = 0U;
	Int32 rets = getMapDecIdx(ctx, in, &idx);
	if (rets != 0) {
		return JPG_RET_FAILURE;
	}

	if (in->size) {
		if (ctx->mapDec[idx].addr.iova != 0ULL) {
			in->buf.iova = ctx->mapDec[idx].addr.iova;
		} else {
			map.phys_addr = in->buf.phys_addr;
			map.size = in->buf.size;
			ret = JPU_MapIONPhys((Uint32)coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, map.phys_addr, map.size);
				return ret;
			}
			in->buf.iova = map.iova;
			ctx->mapDec[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapDec[idx].addr, &map, sizeof(map));
		}
	}

	return JPG_RET_SUCCESS;
}

/* code review E1: No need to return value */
/*static void unmapInPhysAddr(Int32 instIdx, PortContainerES * in) {
	hb_jpu_ion_phys_map_t map = {0, };

	if (in->size) {
		map.phys_addr = in->buf.phys_addr;
		map.iova = in->buf.iova;
		map.size = in->buf.size;
		if (JPU_UnmapIONPhys(instIdx, &map) != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d Fail to unmap phys=0x%llx, iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, map.phys_addr, map.iova, map.size);
		}
		in->buf.iova = 0;
	}
}*/

static void unmapInAllPhysAddr(JpgDecDecoderCtx *ctx)
{
	Int32 idx;
	hb_jpu_ion_phys_map_t *map = NULL;
	Int32 instIdx = ctx->component->instIdx;
	Int32 coreIdx = ctx->component->coreIdx;
	if (!ctx->decConfig.externalBitstreamBuffer) {
		return ;
	}
	for (idx = 0; idx < MAXMAPENCNUM; idx++) {
		if (ctx->mapDec[idx].hasMap == FALSE) {
			continue;
		}
		map = &ctx->mapDec[idx].addr;
		if ((int32_t)JPU_UnmapIONPhys((Uint32)coreIdx, instIdx, map) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to unmap phys=0x%llx, iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, map->phys_addr, map->iova, map->size);
		}
		ctx->mapDec[idx].hasMap = FALSE;
		osal_memset(map, 0, sizeof(*map));
 	}
}

/*static JpgRet MapOutPhysAddr(Int32 instIdx, JPG_FRAME_BUF *out) {
	hb_jpu_ion_phys_map_t map = {0, };

	if (out->vbY.size) {
		map.phys_addr = out->vbY.phys_addr;
		map.size = out->vbY.size;
		if(JPU_MapIONPhys(instIdx, &map) != JPG_RET_SUCCESS) {
			return JPG_RET_FAILURE;
		}
		out->vbY.iova = map.size ? map.iova : 0;
	}

	if (out->vbCb.size) {
		map.phys_addr = out->vbCb.phys_addr;
		map.size = out->vbCb.size;
		if(JPU_MapIONPhys(instIdx, &map) != JPG_RET_SUCCESS) {
			return JPG_RET_FAILURE;
		}
		out->vbCb.iova = map.size ? map.iova : 0;
	}

	if (out->vbCr.size) {
		map.phys_addr = out->vbCr.phys_addr;
		map.size = out->vbCr.size;
		if(JPU_MapIONPhys(instIdx, &map) != JPG_RET_SUCCESS) {
			return JPG_RET_FAILURE;
		}
		out->vbCr.iova = map.size ? map.iova : 0;
	}

	return JPG_RET_SUCCESS;
}

static void UnmapOutPhysAddr(Int32 instIdx, JPG_FRAME_BUF *out) {
	hb_jpu_ion_phys_map_t map = {0, };
	if (out->vbY.size) {
		map.phys_addr = out->vbY.phys_addr;
		map.size = out->vbY.size;
		map.iova = out->vbY.iova;
		JPU_UnmapIONPhys(instIdx, &map);
		out->vbY.iova = 0;
	}

	if (out->vbCb.size) {
		map.phys_addr = out->vbCb.phys_addr;
		map.size = out->vbCb.size;
		map.iova = out->vbCb.iova;
		JPU_UnmapIONPhys(instIdx, &map);
		out->vbCb.iova = 0;
	}

	if (out->vbCr.size) {
		map.phys_addr = out->vbCr.phys_addr;
		map.size = out->vbCr.size;
		map.iova = out->vbCr.iova;
		JPU_UnmapIONPhys(instIdx, &map);
		out->vbCr.iova = 0;
	}
}*/
#endif

// only for decode process
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet processLastInputStream(ComponentImpl *com, PortContainerES *in,
			PortContainerFB *out, JPG_FRAME_BUF *outBuf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	CNMComListenerDecDone lsnpPicDone = {0};

	in->reuse = FALSE;
	out->reuse = FALSE;
	ctx->last = TRUE;
	out->last = TRUE;
	osal_memset(&out->decInfo, 0x00, sizeof(out->decInfo));
	Queue_Dequeue(ctx->decOutQ);
	out->decInfo.indexFrameDisplay = (int32_t)outBuf->Index;
	out->decInfo.sequenceNo = ctx->initialInfo.sequenceNo;
	out->decInfo.sourceFormat = ctx->initialInfo.sourceFormat;
	out->decInfo.bitDepth = ctx->initialInfo.bitDepth;
	out->buf = *outBuf;
	ctx->numDecoded++;
	com->terminate = TRUE;
	DisplayJpgDecodedInformation((Uint32)com->coreIdx, ctx->handle, ctx->numDecoded,
		&out->decInfo, in->srcBsIndex);
	ComponentSetParameter(com, com->sinkPort.connectedComponent,
		SET_PARAM_JPEG_DISP_FLAG, &out->buf.Index);
	lsnpPicDone.jpgHandle = ctx->handle;
	lsnpPicDone.jpgOutput = &out->decInfo;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_GET_OUTPUT_INFO, (void *)&lsnpPicDone);

	JLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream(in size = 0).\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return JPG_RET_SUCCESS;
}

// only for decode process
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet processDecodedStream(ComponentImpl *com, PortContainerES *in,
			PortContainerFB *out, JPG_FRAME_BUF *outBuf, JpgDecOutputInfo *decOutputInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	CNMComListenerDecDone lsnpPicDone = {0};

	decOutputInfo->streamStartAddr = in->buf.phys_addr;
	decOutputInfo->streamSize = in->size;

	in->reuse = FALSE;
	out->reuse = FALSE;
	Queue_Dequeue(ctx->decOutQ);
	if (in->size != 0U) {
		osal_memcpy((void *)&out->decInfo, (void *)decOutputInfo,
				sizeof(JpgDecOutputInfo));
		if ((ctx->paramFb.backFb != NULL) &&
			(ctx->paramFb.backFb->vbY.phys_addr != 0U) &&
			(outBuf->vbY.virt_addr != 0U)) {
			StoreYuvImageBurstFormat_V20((Uint32)com->coreIdx,
				(int32_t)ctx->paramFb.backFb->strideC,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(Uint8 *)outBuf->vbY.virt_addr,
				(int32_t)outBuf->width,
				(int32_t)outBuf->height,
				ctx->initialInfo.bitDepth,
				(int32_t)ctx->paramFb.backFb->vbY.phys_addr,
				(int32_t)ctx->paramFb.backFb->vbCb.phys_addr,
				(int32_t)ctx->paramFb.backFb->vbCr.phys_addr,
				(int32_t)ctx->paramFb.backFb->strideY,
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ctx->paramFb.backFb->Format,
				0, // little endian
				ctx->decOpenParam.chromaInterleave,
				ctx->decOpenParam.packedFormat);
		}
	} else {
		osal_memset(&out->decInfo, 0x00, sizeof(out->decInfo));
	}
	out->decInfo.indexFrameDisplay = (int32_t)outBuf->Index;
	out->decInfo.sequenceNo = ctx->initialInfo.sequenceNo;
	out->decInfo.sourceFormat = ctx->initialInfo.sourceFormat;
	out->decInfo.bitDepth = ctx->initialInfo.bitDepth;
	out->buf = *outBuf;
	out->last = ctx->last;
	out->pts = in->pts;
	ctx->numDecoded++;
	DisplayJpgDecodedInformation((Uint32)com->coreIdx, ctx->handle, ctx->numDecoded,
		&out->decInfo, in->srcBsIndex);
	ComponentSetParameter(com, com->sinkPort.connectedComponent,
			SET_PARAM_JPEG_DISP_FLAG, &out->buf.Index);
	lsnpPicDone.jpgHandle = ctx->handle;
	lsnpPicDone.jpgOutput = &out->decInfo;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_GET_OUTPUT_INFO, (void *)&lsnpPicDone);

	if (out->last) {
		JLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream(EOS).\n",
			 FILE_TAG, com->coreIdx, com->instIdx, com->name);
		com->terminate = TRUE;
	}

	return JPG_RET_SUCCESS;
}

/**
 * Decode - decode jpeg stream
 * @com [in]: pointer to component object.
 * @in	[in]: in container
 * @out [out]: outcontainer
 *
 * decode jpeg stream
 * -
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet decodeJpg(ComponentImpl *com, PortContainerES *in,
				PortContainerFB *out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	Uint32 coreIdx = (Uint32)com->coreIdx;
	JpgDecParam decParam = {0, };
	JpgDecOutputInfo decOutputInfo;
	CNMComListenerStartDecOneFrame lsnpPicStart = {0, };
	CNMComListenerDecReadyOneFrame lsnpReadyOneFrame = {0, };
	JpgRet ret = JPG_RET_SUCCESS;
	Int32 int_reason = 0;
	BOOL doDecode = FALSE;
	JPG_FRAME_BUF *outBuf = NULL;

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		com->terminate = TRUE;
		return JPG_RET_FAILURE;
	}

	if ((in == NULL) || (out == NULL)) {
		return JPG_RET_SUCCESS;
	}

	lsnpReadyOneFrame.jpgHandle = ctx->handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_READY_ONE_FRAME, (void *)&lsnpReadyOneFrame);

	// return output buffer to output queue
	if (out->buf.vbY.virt_addr != 0U) {
		if (out->decInfo.sequenceNo == ctx->initialInfo.sequenceNo) {
			Queue_Enqueue(ctx->decOutQ, (void *)&out->buf);
		}
		osal_memset(&out->buf, 0x00, sizeof(out->buf));
	}

	if (Queue_Get_Cnt(ctx->decOutQ) > 0U) {
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		outBuf = (JPG_FRAME_BUF *) Queue_Peek(ctx->decOutQ);
	} else {
		JLOG(ERR, "%s[core%02d]%02d No available output buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return JPG_RET_SUCCESS;
	}

	// check the last input stream
	if ((in->size == 0U) && (in->last == TRUE) && (ctx->stateDoing == FALSE)) {
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		return processLastInputStream(com, in, out, outBuf);
	}

	if (ctx->stateDoing == FALSE) {
		doDecode = TRUE;
		in->reuse = FALSE;
		out->reuse = FALSE;
		ctx->last = in->last;
	}

	// do decoding
	if (doDecode) {
		ctx->stateDoing = TRUE;
		JPU_DecUpdateBitstreamBuffer(coreIdx, ctx->handle, (int32_t)in->size);
		if ((ctx->paramFb.backFb != NULL) && (ctx->paramFb.backFb->vbY.phys_addr != 0U)) {
			decParam.fbBuf = ctx->paramFb.backFb;
		} else {
			decParam.fbBuf = outBuf;
		}
#ifdef J5
		/*if (MapOutPhysAddr(ctx->handle->instIndex, decParam.fbBuf) == FALSE) {
			ctx->stateDoing = FALSE;
			ctx->errCode = JPG_RET_NOT_SUPPORT;
			return FALSE;
		}*/
#endif
		if (ctx->decOpenParam.hangDetectEnable) {
			// 3044 comes from average cycle value of 1 mcu at worst case in cnm env.
			decParam.pic_co_val =  (Uint64)ctx->initialInfo.picWidth * (Uint64)ctx->initialInfo.picHeight/
				8UL / 8UL * 3044UL * 5UL / 2UL;
			// tc can not over this value in normal case.
			decParam.tc_co_val  =  20000000;
			// dma can not over this value in normal case.
			decParam.dma_co_val =  1000000;
			JLOG(VERBOSE, "Target Cycle Cnt !!! \n");
			JLOG(VERBOSE, "Picture : %lu, TC : %lu, DMA : %lu \n", decParam.pic_co_val, decParam.tc_co_val, decParam.dma_co_val);
		}
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		ret = JPU_DecStartOneFrame(coreIdx, ctx->handle, &decParam);
		if ((ret != JPG_RET_SUCCESS) && (ret != JPG_RET_EOS)) {
			ctx->stateDoing = FALSE;
			if (ret != JPG_RET_SEQ_CHANGE) {
				JLOG(INFO, "%s[core%02d]%02d JPU_DecStartOneFrame failed(ret=%d)!\n",
					FILE_TAG, com->coreIdx, com->instIdx, ret);
				ctx->errCode = ret;
			} else {
				in->reuse = TRUE;
				out->reuse = TRUE;
			}
			return ret;
		}
		lsnpPicStart.jpgHandle = ctx->handle;
		ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_START_ONE_FRAME, (void *)&lsnpPicStart);
		if (ret == JPG_RET_EOS) {
			JPU_DecGetOutputInfo(coreIdx, ctx->handle, &decOutputInfo);
			ctx->stateDoing = FALSE;
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
			return processDecodedStream(com, in, out, outBuf, &decOutputInfo);
		}
	}

	if (ctx->startTimeout == 0ULL) {
		ctx->startTimeout = osal_gettime();
	}
	/* wait for interrupt */
	int_reason = JPU_WaitInterrupt(coreIdx, ctx->handle, JPU_INTERRUPT_TIMEOUT_MS);
	if (int_reason == -1) {
		Uint64 currentTimeout = osal_gettime();
		if ((currentTimeout - ctx->startTimeout) > JPU_DEC_TIMEOUT) {
			JLOG(ERR, "%s[core%02d]%02d <<%s:%d>> StartTimeout(%lld) currentTime(%lld) diff(%lld)\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->startTimeout,
				currentTimeout, (currentTimeout - ctx->startTimeout));
			ret = JPG_RET_FAILURE;
		}
		in->reuse = TRUE;
		out->reuse = TRUE;
		if (taskCtx->status.cur_input_buf_cnt == 0U) {
			ctx->startTimeout = 0ULL;
		}
		if (ret != JPG_RET_SUCCESS) {
			JPU_DecGetOutputInfo(coreIdx, ctx->handle, &decOutputInfo);
			ctx->stateDoing = FALSE;
		}
		return ret;
	}

	ctx->startTimeout = 0ULL;

	if (int_reason == -2) {
		JLOG(ERR, "%s[core%02d]%02d Interrupt occured. but this interrupt is not for my instance.\n",
			FILE_TAG, com->coreIdx, com->instIdx);
		in->reuse = TRUE;
		out->reuse = TRUE;
		// just wait next interrupt
		return JPG_RET_SUCCESS;
	}
	if ((uint32_t)int_reason & (1U << INT_JPU_BIT_BUF_EMPTY)) {
		JLOG(INFO, "%s[core%02d]%02d INT_JPU_BIT_BUF_EMPTY interrupt issued INSTANCE %d.\n",
			FILE_TAG, com->coreIdx, com->instIdx, ctx->handle->instIndex);
		if (ctx->decConfig.feedingMode == FEEDING_METHOD_FRAME_SIZE) {
			JPU_DecUpdateBitstreamBuffer(coreIdx, ctx->handle, 1);
		}
		JPU_ClrStatus(coreIdx, ctx->handle, (1U << INT_JPU_BIT_BUF_EMPTY));
		in->reuse = TRUE;
		out->reuse = TRUE;
		return JPG_RET_SUCCESS;
	}

	if ((((uint32_t)int_reason & (1U << INT_JPU_DONE)) != 0U ? TRUE : FALSE) ||
		(((uint32_t)int_reason & (1U << INT_JPU_SLICE_DONE)) != 0U ? TRUE : FALSE) ||
		(((uint32_t)int_reason & (1U << INT_JPU_ERROR)) != 0U ? TRUE : FALSE)) {
		/* so decode done, let's get decode info */
		ret = JPU_DecGetOutputInfo(coreIdx, ctx->handle, &decOutputInfo);
		if (ret != JPG_RET_SUCCESS) {
			ctx->errCode = ret;
			JLOG(ERR, "%s[core%02d]%02d JPU_DecGetOutputInfo failed(ret=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, ret);
			return ret;
		}
// #if defined(J5) || defined(J6)
// 		//UnmapOutPhysAddr(ctx->handle->instIndex, decParam.fbBuf);
// 		if (ctx->decConfig.externalBitstreamBuffer) {
// 			unmapInPhysAddr(ctx->handle->instIndex, in);
// 		}
// #endif
		processDecodedStream(com, in, out, outBuf, &decOutputInfo);

		if ((uint32_t)int_reason & (1U << INT_JPU_ERROR)) {
			JLOG(ERR, "%s[core%02d]%02d JPU decoded error = %d and Dump Register.\n",
				FILE_TAG, com->coreIdx, com->instIdx, int_reason);
			ctx->stateDoing = FALSE;
			return JPG_RET_FAILURE;
		}
		ctx->stateDoing = FALSE;
	} else {
		JLOG(ERR, "%s[core%02d]%02d Unknown interrupt = %d.\n", FILE_TAG, com->coreIdx, com->instIdx, int_reason);
		in->reuse = TRUE;
		out->reuse = TRUE;
		ctx->stateDoing = FALSE;
		// reset stateDoing and leave the lock to decode again
		ret = JPU_DecGetOutputInfo(coreIdx, ctx->handle, &decOutputInfo);
		if (ret != JPG_RET_SUCCESS) {
			ctx->errCode = ret;
			JLOG(ERR, "%s[core%02d]%02d JPU_DecGetOutputInfo failed for unknow interrupt(ret=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, ret);
			return ret;
		}
		return ret;
	}

	return JPG_RET_SUCCESS;
}

/**
 * openDecoder - open jpeg decoder
 * @com [in]: pointer to component object.
 *
 * open jpeg decoder
 * - JPU_DecOpen, open jpeg decoder with
 *   decOpenParam. Such as bit stream buffer addr
 *   & size.
 */
static BOOL openDecoder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	Uint32 coreIdx = (Uint32)com->coreIdx;
	ParamDecBitstreamBuffer bsBuf;
	CNMComponentParamRet param_ret;
	BOOL success;
	JpgRet jpg_ret;

	ctx->stateDoing = TRUE;

	param_ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
					GET_PARAM_FEEDER_BITSTREAM_BUF, &bsBuf);
	if (ComponentParamReturnTest(param_ret, &success) == FALSE) {
		return success;
	}

	/* set bit stream buffer addr & size */
	ctx->decOpenParam.bitstreamBuffer = bsBuf.jpu_bs->phys_addr;
	ctx->decOpenParam.bitstreamBufferSize = bsBuf.jpu_bs->size;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ctx->decOpenParam.pBitStream = (BYTE *)bsBuf.jpu_bs->virt_addr;

	/* open jpeg decoder */
	jpg_ret = JPU_DecOpen(coreIdx, &ctx->handle, &ctx->decOpenParam, com->instIdx);
	if (jpg_ret != JPG_RET_SUCCESS) {
		ctx->errCode = jpg_ret;
		JLOG(ERR, "%s[core%02d]%02d JPU_DecOpen failed(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, jpg_ret);
		return FALSE;
	}

	JPU_DecGiveCommand(coreIdx, ctx->handle, SET_JPG_DEBUG_LOG, &ctx->decOpenParam.debug);
	if (com->debugLevel >= DEBUG_LEVEL5) {
		JPU_DecGiveCommand(coreIdx, ctx->handle, ENABLE_JPG_LOGGING, NULL);
	}

	ctx->stateDoing = FALSE;

	return TRUE;
}

static BOOL decodeJpgHeader(ComponentImpl * com, PortContainerES * in,
		BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	JpgRet jpg_ret;
	JpgInst*    pJpgInst;
	JpgDecInfo* pDecInfo;

	if (NULL == in) {
		return TRUE;
	}
	pJpgInst = (JpgInst*)ctx->handle;
	pDecInfo = &pJpgInst->JpgInfo->decInfo;

	ctx->stateDoing = TRUE;
	pDecInfo->streamWrPtr = ctx->decOpenParam.bitstreamBuffer + in->size;
	/* get jpu decoder initial info */
	jpg_ret = JPU_DecGetInitialInfo((Uint32)com->coreIdx, ctx->handle, &ctx->initialInfo);
	if (jpg_ret != JPG_RET_SUCCESS) {
		ctx->errCode = jpg_ret;
		JLOG(ERR, "%s[core%02d]%02d JPU_DecGetInitialInfo failed(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, jpg_ret);
		return FALSE;
	}

	JLOG(INFO, "%s[core%02d]%02d Component %s decoder initial info %dx%d\n", FILE_TAG, com->coreIdx, com->instIdx,
		com->name, ctx->initialInfo.picWidth, ctx->initialInfo.picHeight);

	ctx->stateDoing = FALSE;
	*done = TRUE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL updateJpgBitstream(ComponentImpl* com,
				JpgDecDecoderCtx * ctx, PortContainerES * in)
{
	JpgInst*    pJpgInst;
	JpgDecInfo* pDecInfo;
	BOOL update = FALSE;

	if (in == NULL) {
		return TRUE;
	}

	update = (ctx->stateDoing == FALSE) ? TRUE : FALSE;
	if (update) {
		pJpgInst = (JpgInst*)ctx->handle;
		pDecInfo = &pJpgInst->JpgInfo->decInfo;
#if defined(J5) || defined(J6)
		if ((ctx->state == JPG_DEC_STATE_DECODING) &&
			(ctx->decConfig.externalBitstreamBuffer != FALSE)) {
			if (mapInPhysAddr(ctx, in) != JPG_RET_SUCCESS) {
				JLOG(WARN, "%s[core%02d]%02d <%s:%d> Fail to map phsical address 0x%llx.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->buf.phys_addr);
				ctx->errCode = JPG_RET_INVALID_PARAM;
				return FALSE;
			}
		}
#endif
		ctx->decOpenParam.bitstreamBuffer = in->buf.iova;
		ctx->decOpenParam.bitstreamBufferSize = in->buf.size;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ctx->decOpenParam.pBitStream = (BYTE *)in->buf.virt_addr;

		pDecInfo->streamBufStartAddr = ctx->decOpenParam.bitstreamBuffer;
		pDecInfo->streamBufSize = (Int32)ctx->decOpenParam.bitstreamBufferSize;
		pDecInfo->streamBufEndAddr = ctx->decOpenParam.bitstreamBuffer +
			ctx->decOpenParam.bitstreamBufferSize;
		pDecInfo->pBitStream = ctx->decOpenParam.pBitStream;
		pDecInfo->streamRdPtr = ctx->decOpenParam.bitstreamBuffer;
		pDecInfo->streamWrPtr = ctx->decOpenParam.bitstreamBuffer;
		pDecInfo->frameOffset = 0;
		pDecInfo->consumeByte = 0;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL doSequenceChange(ComponentImpl * com, JpgDecDecoderCtx * ctx)
{
	JpgDecInfo* pDecInfo;
	JpgInst*    pJpgInst;
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	JpgRet jpgRet = JPG_RET_SUCCESS;

	pJpgInst = (JpgInst*)ctx->handle;
	pDecInfo = &pJpgInst->JpgInfo->decInfo;

	if (pDecInfo->sequence_change == (uint32_t)JPG_SEQ_CHG_NONE) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> No sequence change flag.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	JLOG(INFO, "%s[core%02d]%02d SequenceChanged : %x\n", FILE_TAG, com->coreIdx, com->instIdx,
		pDecInfo->sequence_change);
	JLOG(INFO, "%s[core%02d]%02d SEQUENCE NUM    : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
		pDecInfo->sequence_num);
	JLOG(INFO, "%s[core%02d]%02d WIDTH           : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
		pDecInfo->picWidth);
	JLOG(INFO, "%s[core%02d]%02d HEIGHT          : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
		pDecInfo->picHeight);
	JLOG(INFO, "%s[core%02d]%02d BITDEPTH        : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
		pDecInfo->bitDepth);
	JLOG(INFO, "%s[core%02d]%02d FORMAT          : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
		pDecInfo->format);

	jpgRet = JPU_DecGetInitialInfo((Uint32)com->coreIdx, ctx->handle, &ctx->initialInfo);
	if (jpgRet != JPG_RET_SUCCESS) {
		ctx->errCode = jpgRet;
		JLOG(ERR, "%s[core%02d]%02d JPU_DecGetInitialInfo(Seq) failed(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, jpgRet);
		return FALSE;
	}
	ctx->initialInfo.sequenceNo = pDecInfo->sequence_num;
	ret = ComponentSetParameter(com, com->sinkPort.connectedComponent,
		SET_PARAM_RENDERER_FREE_FRAMEBUFFERS, NULL);
	if (ret != CNM_COMPONENT_PARAM_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d Fail to free frame buffer(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, ret);
		return FALSE;
	}
	ret = ComponentSetParameter(com, com->sinkPort.connectedComponent,
		SET_PARAM_RENDERER_REALLOC_FRAMEBUFFER, NULL);
	if (ret != CNM_COMPONENT_PARAM_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d Fail to realloc frame buffer(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, ret);
		return FALSE;
	}

	ctx->state = JPG_DEC_STATE_REGISTER_FB;

	return TRUE;
}

/**
 * ExecuteDecoder - execute jpeg decoder
 * @com [in]: pointer to component object.
 * @in	[in]: in container
 * @out [out]: outcontainer
 *
 * execute jpeg decoder
 * - OPEN_DECODER state: open jpu decoder
 *	 register frame buffers
 * - DECODING state: decode jpeg stream
 */
 //coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecExecuteDecoder(ComponentImpl *com, PortContainer *in,
				PortContainer *out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	CNMComListenerDecRegisterFb lsnpRegisterFb = {0};
	BOOL ret = FALSE;
	JpgRet jpgRet = JPG_RET_SUCCESS;
	BOOL done = FALSE;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (TRUE == com->pause) {
		return TRUE;
	}

	if (in != NULL) {
		in->reuse = TRUE;
	}
	if (out != NULL) {
		out->reuse = TRUE;
	}
	if ((ctx->state == JPG_DEC_STATE_INIT_SEQ) ||
		(ctx->state == JPG_DEC_STATE_DECODING)) {
		if (updateJpgBitstream(com, ctx, (PortContainerES *)in) == FALSE) {
			return FALSE;
		}
	}

	switch (ctx->state) {
	case JPG_DEC_STATE_OPEN_DECODER:
		/* open jpeg decoder */
		ret = openDecoder(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = JPG_DEC_STATE_INIT_SEQ;
			JLOG(INFO, "%s[core%02d]%02d Component %s enters into JPG_DEC_STATE_INIT_SEQ.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case JPG_DEC_STATE_INIT_SEQ:
		ret = decodeJpgHeader(com, (PortContainerES *) in, &done);
		if (TRUE == done) {
			ctx->state = JPG_DEC_STATE_REGISTER_FB;
			JLOG(INFO, "%s[core%02d]%02d Component %s enters into JPG_DEC_STATE_REGISTER_FB.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case JPG_DEC_STATE_REGISTER_FB:
		/* register frame buffers requested by the decoder */
		ret = registerFrameBuffers(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = JPG_DEC_STATE_DECODING;
			JLOG(INFO, "%s[core%02d]%02d Component %s enters into JPG_DEC_STATE_DECODING.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
			DisplayJpgDecodedInformation((Uint32)com->coreIdx, ctx->handle, 0, NULL, 0);
			lsnpRegisterFb.jpgHandle = ctx->handle;
			ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_REGISTER_FB,
				(void *)&lsnpRegisterFb);
		}
		break;
	case JPG_DEC_STATE_DECODING:
		jpgRet = decodeJpg(com, (PortContainerES *)in, (PortContainerFB *)out);
		if ((jpgRet != JPG_RET_SUCCESS) && (jpgRet != JPG_RET_SEQ_CHANGE)) {
			ret = FALSE;
		} else if (jpgRet == JPG_RET_SEQ_CHANGE) {
			ret = doSequenceChange(com, ctx);
// #if defined(J5) || defined(J6)
// 			if (ctx->decConfig.externalBitstreamBuffer) {
// 				unmapInPhysAddr(ctx->handle->instIndex, (PortContainerES *)in);
// 			}
// #endif
		} else {
			ret = TRUE;
		}
		break;
	default:
		ret = FALSE;
		break;
	}

	if ((ret == FALSE) || (com->terminate == TRUE)) {
		if (out != NULL) {
			out->last = TRUE;
		}
	}

	return ret;
}

/* code review E1: No need to return value */
/**
 * ReleaseDecoder - release jpeg decoder
 * @com [in]: pointer to component object.
 *
 * release jpeg decoder's resource
 */
static void JpgDecReleaseDecoder(ComponentImpl *com)
{
	/* do nothing */
}

/**
 * DestroyDecoder - destroy jpeg decoder
 * @com [in]: pointer to component object.
 *
 * destroy jpeg decoder
 * - close&deinit jpu
 * - release decoder context
 */
static BOOL JpgDecDestroyDecoder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	Uint32 coreIdx = (Uint32)com->coreIdx;
	JpgRet ret = TRUE;

	if (ctx != NULL) {
		if (ctx->handle != NULL) {
			if ((ctx->stateDoing == TRUE) && (ctx->state == JPG_DEC_STATE_DECODING)) {
				JpgDecOutputInfo decOutputInfo = {0};
				JPU_DecGetOutputInfo(coreIdx, ctx->handle, &decOutputInfo);
			}
			ret = JPU_DecClose(coreIdx, ctx->handle);
			if (ret) {
				JLOG(ERR, "%s[core%02d]%02d JPG_DecClose failed(ret=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, ret);
			}
		}
		ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_CLOSE, NULL);
		JPU_DeInit(coreIdx);

		if (ctx->decOutQ != NULL) {
			Queue_Destroy(ctx->decOutQ);
		}

		JLOG(TRACE, "%s[core%02d]%02d Success to destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
#if defined(J5) || defined(J6)
		unmapInAllPhysAddr(ctx);
#endif
		osal_free(ctx);
		com->context = NULL;
	}

	return ret != JPG_RET_SUCCESS ? TRUE : FALSE;
}

static Uint32 JpgDecGetPortContainerSizeDecoder(struct ComponentImpl *com,
					PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *) com->context;;
	PortContainerES *inPort = (PortContainerES *) data;
	PortContainerFB *outPort = (PortContainerFB *) data;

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

	if (in) {
		return inPort->size;
	}

	if (outPort->decInfo.decodingSuccess) {
		return ctx->fbSize;
	}

	return 0;
}

static BOOL JpgDecSignalWaitQueueDecoder(ComponentImpl *com,
				Int32 instIdx, Int32 reason)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	JpgRet ret;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	ret = JPU_SignalPollFd((Uint32)com->coreIdx, instIdx, reason);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgDecSetComStatusDecoder(ComponentImpl *com, PortContainer *data,
				Int32 instIdx, mc_inter_status_t *status)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *) com->context;
	JpgRet ret;
	hb_jpu_status_info_t mc_status = {0, };
	PortContainerFB *sinkData = (PortContainerFB *) data;
	Uint64 curTime;
	Int64 intervalTime;
	uint32_t tmp = 0;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (status == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL status.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	curTime = osal_gettime_us();
	intervalTime = (int64_t)curTime - (int64_t)ctx->lastFpsUpdateTime;
	if (intervalTime >= ONE_SEC_TO_US) {
		tmp = (uint32_t)((((uint64_t)ctx->numDecoded - (uint64_t)ctx->lastNumDecoded) *
			(uint64_t)ONE_SEC_TO_US / (uint64_t)intervalTime) & 0xffffffffU);
		ctx->lastFps = (int32_t)tmp;
		ctx->lastFpsUpdateTime = curTime;
		ctx->lastNumDecoded = ctx->numDecoded;
	}
	mc_status.fps = ctx->lastFps;
	mc_status.inst_idx = (uint32_t)instIdx;
	mc_status.status = *status;
	if (sinkData != NULL) {
		mc_mjpeg_jpeg_output_frame_info_t *info = &mc_status.frame_info;
		info->decode_result = sinkData->decInfo.decodingSuccess;
		info->frame_display_index = sinkData->decInfo.indexFrameDisplay;
		info->display_width = ctx->initialInfo.picWidth;
		info->display_height = ctx->initialInfo.picHeight;
		tmp = ((uint32_t)sinkData->decInfo.numOfErrMBs & 0x0F000000U) >> 24;
		info->err_rst_idx = (int32_t)tmp;
		tmp = ((uint32_t)sinkData->decInfo.numOfErrMBs & 0x00FFF000U) >> 12;
		info->err_pos_x = (int32_t)tmp;
		tmp = (uint32_t)sinkData->decInfo.numOfErrMBs & 0x00000FFFU;
		info->err_pos_y = (int32_t)tmp;
		info->extended_sequential = ctx->initialInfo.bitDepth > 8U ? TRUE : FALSE;
		info->sequence_no = sinkData->decInfo.sequenceNo;
	}
	ret = JPU_SetMCStatus((Uint32)com->coreIdx, instIdx, &mc_status);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

// return hb media error code
static Int32 JpgDecGetMediaErrorDecoder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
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

static BOOL JpgDecGetPollIntFdDecoder(ComponentImpl *com, Int32 *fd) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;
	JpgRet ret;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (fd == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL fd ptr.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	ret = JPU_OpenPollFd((Uint32)com->coreIdx, com->instIdx, (int32_t)JPU_INST_INTERRUPT, fd);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

static BOOL JpgDecIsExecutableDecoder(struct ComponentImpl *com, PortContainer *in,
			PortContainer *out, Int32 *stateDoing) {
	BOOL ret = TRUE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	JpgDecDecoderCtx *ctx = (JpgDecDecoderCtx *)com->context;

	if ((ctx == NULL) || (stateDoing == NULL)) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (ctx->state != JPG_DEC_STATE_DECODING) {
		return TRUE;
	}

	if ((ctx->stateDoing == TRUE) || (in == NULL) || (out == NULL)) {
		ret = FALSE;
	}

	*stateDoing = ctx->stateDoing ? 1 : 0;

	return ret;
}

ComponentImpl codajDecoderComponentImpl = {
	"jpg_decoder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerFB),
	JPG_DEC_DECODER_DEFAULT_SINK_PORT_NUM,
	JpgDecCreateDecoder,
	JpgDecGetParamDecoder,
	JpgDecSetParamDecoder,
	JpgDecPrepareDecoder,
	JpgDecExecuteDecoder,
	JpgDecReleaseDecoder,
	JpgDecDestroyDecoder,
	NULL,
	NULL,
	JpgDecGetPortContainerSizeDecoder,
	JpgDecSignalWaitQueueDecoder,
	JpgDecGetMediaErrorDecoder,
	JpgDecSetComStatusDecoder,
	JpgDecGetPollIntFdDecoder,
	JpgDecIsExecutableDecoder,
};
