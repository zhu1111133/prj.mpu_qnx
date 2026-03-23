/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <unistd.h>
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "misc/debug.h"
#include "media_codec/component/media_codec_component_list.h"

#define FILE_TAG "[VideoDecoder]"
#define VIDEO_DEC_DECODER_DEFAULT_SINK_PORT_NUM 5

#define EXTRA_FRAME_BUFFER_NUM 1U
#define MAX_CNT_INT_TIMEOUT 2
#define USERDATA_BUFFER_SIZE (512*1024)

typedef enum {
	VIDEO_DEC_INT_STATUS_NONE,	// Interrupt not asserted yet
	VIDEO_DEC_INT_STATUS_EMPTY,	// Need more es
	VIDEO_DEC_INT_STATUS_DONE,	// Interrupt asserted
	VIDEO_DEC_INT_STATUS_TIMEOUT,	// Interrupt not asserted during given time.
} VideoDecIntStatus;

typedef enum {
	VIDEO_DEC_STATE_NONE,
	VIDEO_DEC_STATE_OPEN_DECODER,
	VIDEO_DEC_STATE_INIT_SEQ,
	VIDEO_DEC_STATE_REGISTER_FB,
	VIDEO_DEC_STATE_DECODING,
	VIDEO_DEC_STATE_CLOSE,
} VideoDecDecoderState;

typedef struct {
	vpu_buffer_t *userDataPtr;
	Uint32 userDataHeader;
	Uint32 userDataNum;
	Uint32 userDataSize;
	Uint32 userDataBufFull;
	PhysicalAddress userDataBufAddr;
	Int32 userDataPocIdx;
} VideoDecUserDataCtx;

typedef struct {
	vpu_buffer_t buf;
	Uint32 size;
	Uint64 pts;
} VideoDecBsPtsMap;

typedef struct {
	DecOutputInfo pDecOutInfo;
	vpu_buffer_t srcBuf;
} VideoDecDisplayInfo;

#define MAXMAPENCNUM 32
typedef struct {
	hb_vpu_ion_phys_map_t addr;
	BOOL hasMap;
	Int32 refCnt;
} MapDec;

#define USERDATA_QUEUE_DEPTH   6
typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	VideoDecConfig videoDecConfig;
	DecOpenParam decOpenParam;
	DecParam decParam;
	FrameBufferFormat wtlFormat;
	DecHandle handle;
	Uint64 startTimeout;
	BOOL doFlush;
	BOOL stateDoing;
	VideoDecDecoderState state;
	DecInitialInfo initialInfo;
	Int32 lastFps;
	Uint64 lastFpsUpdateTime;
	Uint32 lastNumDecoded;
	Uint32 numDecoded;	/*!<< The number of decoded frames */
	Uint32 numOutput;
	PhysicalAddress decodedAddr;
	Uint32 frameNumToStop;
	BOOL doingReset;
	Uint32 cyclePerTick;
	VpuAttr attr;
	struct {
		BOOL enable;
		Uint32 skipCmd;	/*!<< a skip command to be restored */
	} autoErrorRecovery;
	Uint32 fbSize;
	Queue *userDataInputQ;  // avalibable vbUserDataBuf
	Queue *userDataUsingQ;	// hardware using vbUserDataBuf
	vpu_buffer_t vbUserDataPool;
	vpu_buffer_t vbUserData[USERDATA_QUEUE_DEPTH];
	Queue *userdataQ;	// mc_user_data_buffer_t，independent data fifo for user.
	Uint32 userdataCacheSize;
	VideoDecBsPtsMap *esMap;
	Uint32 bsBufNum;
	ProductId productId;
	ParamDecFrameBuffer paramFb;
	BOOL emptyInterrupt; // only for BS_MODE_INTERRUPT
	BOOL emptyTimeout; // only for BS_MODE_INTERRUPT
	PhysicalAddress bsBufPhyAddr;
	Queue* displayQ;
	Int32 debugLevel;
	Uint16 *firmware;
	Uint32 firmwareSize;
	char * fwPath;
	MapDec mapDec[MAXMAPENCNUM];
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	BOOL wait_cmd_intr_long;
#endif
} VideoDecDecoderCtx;

static BOOL getDecUserData(ComponentImpl *com,
				VideoDecUserDataCtx *userDataCtx, mc_user_data_buffer_t *data);
static BOOL freeDecUserData(ComponentImpl *com,
				mc_user_data_buffer_t *data);

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL registerFrameBuffers(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	FrameBuffer *pFrame = NULL;
	Uint32 framebufStride = 0;
	ParamDecFrameBuffer *paramFb = &ctx->paramFb;
	RetCode result;
	DecInitialInfo *codecInfo = &ctx->initialInfo;
	BOOL success;
	CNMComponentParamRet ret;
	CNMComListenerDecRegisterFb lsnpRegisterFb;

	ctx->stateDoing = TRUE;
	ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
			GET_PARAM_RENDERER_FRAME_BUF,
			(void *)paramFb);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}
	pFrame = paramFb->fb;
	ctx->fbSize = pFrame[0].size;
	framebufStride = paramFb->stride;

	VLOG(TRACE, "%s[core%02d]%02d Component %s needs COMPRESSED: %d, LINEAR: %d\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name,
		paramFb->nonLinearNum, paramFb->linearNum);

	if ((ctx->attr.productId == (uint32_t)PRODUCT_ID_521) &&
		(ctx->attr.supportDualCore == TRUE)) {
		if ((ctx->initialInfo.lumaBitdepth == 8) &&
			(ctx->initialInfo.chromaBitdepth == 8)) {
			result = VPU_DecRegisterFrameBufferEx(ctx->handle, pFrame,
					(Int32)paramFb->nonLinearNum,
					(Int32)paramFb->linearNum,
					(Int32)framebufStride,
					codecInfo->picHeight,
					(Int32)COMPRESSED_FRAME_MAP_DUAL_CORE_8BIT);
		} else {
			result = VPU_DecRegisterFrameBufferEx(ctx->handle, pFrame,
					(Int32)paramFb->nonLinearNum,
					(Int32)paramFb->linearNum,
					(Int32)framebufStride,
					codecInfo->picHeight,
					(Int32)COMPRESSED_FRAME_MAP_DUAL_CORE_10BIT);
		}
	} else {
		result = VPU_DecRegisterFrameBufferEx(ctx->handle, pFrame,
				(Int32)paramFb->nonLinearNum,
				(Int32)paramFb->linearNum,
				(Int32)framebufStride,
				codecInfo->picHeight,
				(Int32)COMPRESSED_FRAME_MAP);
	}

	lsnpRegisterFb.handle = ctx->handle;
	lsnpRegisterFb.numNonLinearFb = paramFb->nonLinearNum;
	lsnpRegisterFb.numLinearFb = paramFb->linearNum;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_REGISTER_FB,
		(void *)&lsnpRegisterFb);

	if (result != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_DecRegisterFrameBufferEx(%d)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, result);
		if (ctx->productId == PRODUCT_ID_521) {
			ChekcAndPrintDebugInfo(ctx->handle, FALSE, result);
		}
		if (ctx->productId == PRODUCT_ID_420) {
			PrintMemoryAccessViolationReason((Uint32)ctx->handle->coreIdx, NULL);
		}
		return FALSE;
	}
	if (ctx->productId == PRODUCT_ID_420) {
		Uint32 val = SEQ_CHANGE_ENABLE_ALL_HEVC;
		VPU_DecGiveCommand(ctx->handle, DEC_SET_SEQ_CHANGE_MASK, (void*)&val);
	}
	ctx->stateDoing = FALSE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL sequenceChange(ComponentImpl * com, DecOutputInfo * outputInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	DecInitialInfo  initialInfo;
	BOOL dpbChanged, sizeChanged, bitDepthChanged, chromaIDChanged = FALSE;
	BOOL intReschanged = FALSE;
	Uint32 sequenceChangeFlag = (Uint32)outputInfo->sequenceChanged;
	ParamDecReallocFB decReallocFB;

	dpbChanged =
		(sequenceChangeFlag & SEQ_CHANGE_ENABLE_DPB_COUNT) != 0U ? TRUE : FALSE;
	sizeChanged =
		(sequenceChangeFlag & SEQ_CHANGE_ENABLE_SIZE) != 0U ? TRUE : FALSE;
	bitDepthChanged =
		(sequenceChangeFlag & SEQ_CHANGE_ENABLE_BITDEPTH) != 0U ? TRUE : FALSE;
	chromaIDChanged =
		(sequenceChangeFlag& SEQ_CHANGE_CHROMA_FORMAT_IDC) != 0U ? TRUE : FALSE;
	if (chromaIDChanged == (sequenceChangeFlag != 0U ? TRUE : FALSE)) {
		VLOG(INFO, "Only CHROMA IDC Changed \n");
		return TRUE;
	}

	if (STD_VP9 == ctx->decOpenParam.bitstreamFormat) {
		intReschanged = (sequenceChangeFlag & SEQ_CHANGE_INTER_RES_CHANGE) != 0U ?
			TRUE : FALSE;
	}

	if ((dpbChanged != FALSE) || (sizeChanged != FALSE) || (bitDepthChanged != FALSE) ||
		(intReschanged != FALSE) || (chromaIDChanged != FALSE)) {
		Uint32 retNum = 0;
		int info_index, fbIndex;
		uint32_t fbDispFlag = 0;

		osal_memset(&initialInfo, 0x00, sizeof(DecInitialInfo));
		VPU_DecGiveCommand(ctx->handle, DEC_GET_SEQ_INFO, &initialInfo);
		if (ctx->productId == PRODUCT_ID_420) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			DecOutputInfo* pDecOutInfo = (DecOutputInfo*)osal_malloc(sizeof(DecOutputInfo)*MAX_GDI_IDX);
			if (pDecOutInfo == NULL) {
				VLOG(ERR, "%s[core%02d]%02d Fail to allocate output info.\n", FILE_TAG, com->coreIdx, com->instIdx);
				return FALSE;
			}
			VPU_DecFrameBufferFlush(ctx->handle, pDecOutInfo, &retNum);

			// here we only consider wtlEnable=TRUE
			// Free allocated framebuffers except ones to be displayed.
			for (info_index = 0; info_index < (int32_t)retNum; info_index++) {
				VideoDecDisplayInfo tmp;
				osal_memset(&tmp, 0x00, sizeof(tmp));
				fbIndex = pDecOutInfo[info_index].indexFrameDisplay;
				if (fbIndex >= 0) {
					fbDispFlag |= ((uint32_t)1 << (uint32_t)fbIndex);
					tmp.pDecOutInfo = pDecOutInfo[info_index];
					if ((pDecOutInfo[info_index].indexFrameDisplay >= 0) ||
						(pDecOutInfo[info_index].indexFrameDisplay < (int32_t)ctx->paramFb.linearNum)) {
						uint32_t totalCnt = ctx->paramFb.nonLinearNum + ctx->paramFb.linearNum;
						uint32_t idx;
						for (idx = ctx->paramFb.nonLinearNum; idx < totalCnt; idx++) {
							if (pDecOutInfo[info_index].dispFrame.bufY ==
								ctx->paramFb.vpuBuf[idx].phys_addr) {
								break;
							}
						}
						if (idx < totalCnt) {
							tmp.srcBuf = ctx->paramFb.vpuBuf[idx];
						}
					}
					tmp.pDecOutInfo.sequenceChanged = (int32_t)sequenceChangeFlag;
					Queue_Enqueue(ctx->displayQ, (void*)&tmp);
					VLOG(INFO, "%s[core%02d]%02d PUSH SEQ[%02d] LINEAR(%02d) COMPRESSED(%02d) "
						"fbdispFlag=0x%x\n", FILE_TAG, com->coreIdx, com->instIdx,
						pDecOutInfo[info_index].sequenceNo, pDecOutInfo[info_index].indexFrameDisplay,
						pDecOutInfo[info_index].indexFrameDisplayForTiled,
						fbDispFlag);
				}
			}
			osal_free(pDecOutInfo);
		}
		if (FALSE == intReschanged) {
			VLOG(INFO, "%s[core%02d]%02d ----- SEQUENCE CHANGED -----\n", FILE_TAG, com->coreIdx, com->instIdx);
		} else {
			VLOG(INFO, "%s[core%02d]%02d ----- INTER RESOLUTION CHANGED -----\n", FILE_TAG, com->coreIdx, com->instIdx);
			decReallocFB.indexInterFrameDecoded = outputInfo->indexInterFrameDecoded;
			decReallocFB.width = (Uint32)initialInfo.picWidth;
			decReallocFB.height = (Uint32)initialInfo.picHeight;
		}
		// Get current(changed) sequence information.
		// Flush all remaining framebuffers of previous sequence.

		VLOG(INFO, "%s[core%02d]%02d sequenceChanged : %x\n", FILE_TAG, com->coreIdx, com->instIdx,
			sequenceChangeFlag);
		VLOG(INFO, "%s[core%02d]%02d SEQUENCE NO     : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
			initialInfo.sequenceNo);
		VLOG(INFO, "%s[core%02d]%02d DPB COUNT       : %d\n", FILE_TAG, com->coreIdx, com->instIdx,
			initialInfo.minFrameBufferCount);
		VLOG(INFO, "%s[core%02d]%02d BITDEPTH        : LUMA(%d), CHROMA(%d)\n", FILE_TAG, com->coreIdx, com->instIdx,
			initialInfo.lumaBitdepth, initialInfo.chromaBitdepth);
		VLOG(INFO, "%s[core%02d]%02d SIZE            : WIDTH(%d), HEIGHT(%d)\n", FILE_TAG, com->coreIdx, com->instIdx,
			initialInfo.picWidth, initialInfo.picHeight);

		if (FALSE == intReschanged) {
			if (ctx->productId == PRODUCT_ID_420) {
				ComponentSetParameter(com, com->sinkPort.connectedComponent,
					SET_PARAM_RENDERER_FREE_FRAMEBUFFERS,
					(void*)&fbDispFlag);
			} else {
				ComponentSetParameter(com, com->sinkPort.connectedComponent,
					SET_PARAM_RENDERER_FREE_FRAMEBUFFERS,
					(void*)&outputInfo->frameDisplayFlag);
			}
			VPU_DecGiveCommand(ctx->handle, DEC_RESET_FRAMEBUF_INFO, NULL);
		} else {
			ComponentSetParameter(com, com->sinkPort.connectedComponent,
				SET_PARAM_RENDERER_INTRES_CHANGED_FREE_FRAMEBUFFERS,
				(void*)&decReallocFB);
		}

		osal_memcpy((void *)&ctx->initialInfo, (void *)&initialInfo,
			sizeof(DecInitialInfo));

		if (FALSE == intReschanged) {
			ComponentSetParameter(com, com->sinkPort.connectedComponent,
				SET_PARAM_RENDERER_ALLOC_FRAMEBUFFERS, NULL);
			ctx->state = VIDEO_DEC_STATE_REGISTER_FB;
		} else {
			ComponentSetParameter(com, com->sinkPort.connectedComponent,
				SET_PARAM_RENDERER_INTRES_CHANGED_ALLOC_FRAMEBUFFERS,
				(void*)&decReallocFB);
		}

		VLOG(INFO, "%s[core%02d]%02d ----------------------------\n", FILE_TAG, com->coreIdx, com->instIdx);
	}

	return TRUE;
}

static Int32 checkChromaFormatFlag(ComponentImpl* com,
				DecOutputInfo* const outputInfo)
{
	DecInfo* pDecInfo       = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx* ctx     = (VideoDecDecoderCtx*)com->context;
	Int32 chromaIDCFlag     = 0;

	pDecInfo = VPU_HANDLE_TO_DECINFO(ctx->handle);

	Uint32 sequenceChangeFlag = (Uint32)outputInfo->sequenceChanged;

	if (0U != sequenceChangeFlag) {
		chromaIDCFlag = pDecInfo->newSeqInfo.chromaFormatIDC;
	} else {
		chromaIDCFlag = pDecInfo->initialInfo.chromaFormatIDC;
	}

	return chromaIDCFlag;
}

static BOOL checkAndDosequenceChange(ComponentImpl * com,
				DecOutputInfo * outputInfo)
{
	if (outputInfo->sequenceChanged == 0) {
		return TRUE;
	}

	return sequenceChange(com, outputInfo);
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void clearDpb(ComponentImpl * com, BOOL backupDpb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	Uint32 timeoutCount;
	Int32 intReason;
	DecOutputInfo outputInfo;
	BOOL pause_flag;
	Uint32 idx;
	Uint32 flushedFbs = 0;
	QueueStatusInfo cqInfo;
	const Uint32 flushTimeout = 100;

	if (TRUE == backupDpb) {
		pause_flag = TRUE;
		ComponentSetParameter(com, com->sinkPort.connectedComponent,
			SET_PARAM_COM_PAUSE, (void *)&pause_flag);
	}

	/* Send the renderer the signal to drop all frames.
	 * VPU_DecClrDispFlag() is called in SE_PARAM_RENDERER_FLUSH.
	 */
	ComponentSetParameter(com, com->sinkPort.connectedComponent,
		SET_PARAM_RENDERER_FLUSH, (void *)&flushedFbs);

	while (RETCODE_SUCCESS ==
		VPU_DecGetOutputInfo(ctx->handle, &outputInfo)) {
		if (0 <= outputInfo.indexFrameDisplay) {
			flushedFbs |= (Uint32)outputInfo.indexFrameDisplay;
			VPU_DecClrDispFlag(ctx->handle,
				outputInfo.indexFrameDisplay);
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> FLUSH DPB INDEX: %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, outputInfo.indexFrameDisplay);
		}
		osal_msleep(1);
	}

	VLOG(INFO, "%s[core%02d]%02d ========== FLUSH FRAMEBUFFER & CMDs ========== \n",
		FILE_TAG, com->coreIdx, com->instIdx);
	timeoutCount = 0;
	while (VPU_DecFrameBufferFlush(ctx->handle, NULL, NULL) ==
		RETCODE_VPU_STILL_RUNNING) {
		/* Clear an interrupt */
		intReason = VPU_WaitInterruptEx(ctx->handle, (int32_t)VPU_WAIT_TIME_OUT_CQ);
		if (0 < intReason) {
			VPU_ClearInterruptEx(ctx->handle, intReason);
			VPU_DecGetOutputInfo(ctx->handle, &outputInfo);	// ignore the return value and outputinfo
			if (0 <= outputInfo.indexFrameDisplay) {
				flushedFbs |= (Uint32)outputInfo.indexFrameDisplay;
				VPU_DecClrDispFlag(ctx->handle,
					outputInfo.indexFrameDisplay);
			}
		}

		if (timeoutCount >= flushTimeout) {
			VLOG(ERR,
				"%s[core%02d]%02d NO RESPONSE FROM VPU_DecFrameBufferFlush()\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			return;
		}
		timeoutCount++;
		osal_msleep(1);
	}

	VPU_DecGetOutputInfo(ctx->handle, &outputInfo);
	VPU_DecGiveCommand(ctx->handle, DEC_GET_QUEUE_STATUS, &cqInfo);
	VLOG(INFO, "%s[core%02d]%02d <%s:%d> REPORT_QUEUE(%d), INSTANCE_QUEUE(%d)\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
		cqInfo.reportQueueCount, cqInfo.instanceQueueCount);

	if (TRUE == backupDpb) {
		for (idx = 0; idx < 32U; idx++) {
			if (flushedFbs & ((uint32_t)1 << idx)) {
				VLOG(INFO, "%s[core%02d]%02d SET DISPLAY FLAG : %d\n", FILE_TAG, com->coreIdx, com->instIdx, idx);
				VPU_DecGiveCommand(ctx->handle,
					DEC_SET_DISPLAY_FLAG, (void *)&idx);
			}
		}
		pause_flag = FALSE;
		ComponentSetParameter(com, com->sinkPort.connectedComponent,
			SET_PARAM_COM_PAUSE, (void *)&pause_flag);
	}
}

/* code review E1: No need to return value */
static void clearCpb(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	PhysicalAddress curRdPtr = 0, curWrPtr = 0;

	if (BS_MODE_INTERRUPT == ctx->decOpenParam.bitstreamMode) {
		/* Clear CPB */
		// In order to stop processing bitstream.
		VPU_DecUpdateBitstreamBuffer(ctx->handle, EXPLICIT_END_SET_FLAG, 1);
		VPU_DecGetBitstreamBuffer(ctx->handle, &curRdPtr, &curWrPtr,
			NULL);
		VPU_DecSetRdPtr(ctx->handle, curWrPtr, 1);
		VLOG(INFO, "%s[core%02d]%02d CLEAR CPB(RD_PTR: %016llx, WR_PTR: %016llx)\n",
			FILE_TAG, com->coreIdx, com->instIdx, curRdPtr, curWrPtr);
	}
}

static BOOL prepareSkip(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;

	// Flush the decoder
	if (ctx->doFlush == TRUE) {
		clearDpb(com, FALSE);
		clearCpb(com);
		ctx->doFlush = FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static VideoDecIntStatus handlingInterruptFlag(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	DecHandle handle = ctx->handle;
	Uint32 i, interruptFlag = 0;
	Uint32 interruptWaitTime = VPU_WAIT_TIME_OUT_CQ;
	Uint32 interruptTimeout = VPU_DEC_TIMEOUT;
	VideoDecIntStatus status = VIDEO_DEC_INT_STATUS_NONE;
	CNMComListenerDecInt lsn;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (ctx->decOpenParam.bitstreamMode == BS_MODE_INTERRUPT) {
		interruptTimeout = ctx->emptyInterrupt ? VPU_DEC_TIMEOUT/2U :
				VPU_DEC_TIMEOUT;
	}
	/*if (1 < vdi_get_instance_num(VPU_HANDLE_CORE_INDEX(ctx->handle))) {
		interruptWaitTime = VPU_WAIT_TIME_OUT_LONG;
	}*/

#ifdef SUPPORT_GDB
	if (__VPU_BUSY_TIMEOUT == 0)
		interruptTimeout = 0;
#endif
	if (ctx->startTimeout == 0ULL) {
		ctx->startTimeout = osal_gettime();
	}
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	if (ctx->wait_cmd_intr_long == TRUE) {
		ctx->wait_cmd_intr_long = FALSE;
		interruptWaitTime = VPU_WAIT_TIME_OUT_LONG;
	}
#endif
	do {
		interruptFlag = (Uint32)VPU_WaitInterruptEx(handle, (Int32)interruptWaitTime);
		if (INTERRUPT_TIMEOUT_VALUE == interruptFlag) {
			Uint64 currentTimeout = osal_gettime();
			if ((0U < interruptTimeout) &&
				((currentTimeout - ctx->startTimeout) >
				interruptTimeout)) {
				VLOG(ERR, "%s[core%02d]%02d INSNTANCE #%d INTERRUPT TIMEOUT.\n",
					FILE_TAG, com->coreIdx, com->instIdx, handle->instIndex);
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> startTimeout(%llu) currentTime(%llu) diff(%llu)\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->startTimeout,
					currentTimeout, (currentTimeout - ctx->startTimeout));
				VLOG(ERR, "%s[core%02d]%02d Status: curIn=%d, curOut=%d, totalIn=%d, totalOut=%d.\n",
					FILE_TAG, com->coreIdx, com->instIdx, taskCtx->status.cur_input_buf_cnt,
					taskCtx->status.cur_output_buf_cnt,
					taskCtx->status.total_input_buf_cnt,
					taskCtx->status.total_output_buf_cnt);
				QueueStatusInfo qStatus;
				osal_memset(&qStatus, 0x00, sizeof(QueueStatusInfo));
				VPU_DecGiveCommand(ctx->handle, DEC_GET_QUEUE_STATUS, &qStatus);
				VLOG(ERR, "%s[core%02d]%02d Reset VPU InstanceQueue: cmd=%d, report=%d.\n",
					FILE_TAG, com->coreIdx, com->instIdx, qStatus.instanceQueueCount, qStatus.reportQueueCount);
				for (i = 0; i < qStatus.instanceQueueCount; i++) {
					DecOutputInfo outputInfo;
					VPU_DecGetOutputInfo(ctx->handle, &outputInfo);
					VPU_DecGiveCommand(ctx->handle, DEC_GET_QUEUE_STATUS, &qStatus);
					VLOG(WARN, "%s[core%02d]%02d Clear VPU InstanceQueue: cmd=%d, report=%d.\n",
						FILE_TAG, com->coreIdx, com->instIdx, qStatus.instanceQueueCount, qStatus.reportQueueCount);
				}
				ctx->startTimeout = 0ULL;
				status = VIDEO_DEC_INT_STATUS_TIMEOUT;
				PrintDecVpuStatus(ctx->handle);
				break;
			}
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
			if (interruptWaitTime == VPU_WAIT_TIME_OUT_LONG) {
				VLOG(WARN, "%s[core%02d]%02d Timeout to wait intr flag long(%dms).\n",
						FILE_TAG, com->coreIdx, com->instIdx, interruptWaitTime);
			}
#endif
			interruptFlag = 0;
		}

		if (interruptFlag > 0U) {
			VPU_ClearInterruptEx(handle, (Int32)interruptFlag);
			ctx->startTimeout = 0ULL;
			status = VIDEO_DEC_INT_STATUS_DONE;
			if (ctx->productId == PRODUCT_ID_521) {
				if (interruptFlag & (1U << INT_WAVE5_INIT_SEQ)) {
					break;
				}
				if (interruptFlag & (1U << INT_WAVE5_DEC_PIC)) {
					break;
				}
				if (interruptFlag & (1U << INT_WAVE5_BSBUF_EMPTY)) {
					status = VIDEO_DEC_INT_STATUS_EMPTY;
					break;
				}
			} else if (ctx->productId == PRODUCT_ID_420) {
				if (interruptFlag & (1U << INT_WAVE_DEC_PIC_HDR)) {
					break;
				}
				if (interruptFlag & (1U << INT_WAVE_DEC_PIC)) {
					break;
				}
				if (interruptFlag & (1U << INT_WAVE_BIT_BUF_EMPTY)) {
					status = VIDEO_DEC_INT_STATUS_EMPTY;
					break;
				}
			} else {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid product ID %d\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->productId);
				status = VIDEO_DEC_INT_STATUS_NONE;
			}
		}
		if (taskCtx->status.cur_input_buf_cnt == 0U) {
			if (ctx->decOpenParam.bitstreamMode == BS_MODE_INTERRUPT) {
				if (ctx->emptyInterrupt == FALSE) {
					ctx->startTimeout = 0ULL;
				}
			} else {
				ctx->startTimeout = 0ULL;
			}
		}
	} while (FALSE);

	if (interruptFlag > 0U) {
		lsn.handle = handle;
		lsn.flag = (Int32)interruptFlag;
		lsn.decIndex = ctx->numDecoded;
		ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_INTERRUPT,
			(void *)&lsn);
	}

	return status;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL doReset(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	DecOutputInfo outputInfo;
	RetCode ret;
	BOOL pause_flag  = TRUE;
	PhysicalAddress curRdPtr, curWrPtr;
	Uint32 timeout = VPU_DEC_TIMEOUT;
	Uint64 currentTimeout = 0;

#ifdef SUPPORT_GDB
	extern Uint32 __VPU_BUSY_TIMEOUT;
	if (__VPU_BUSY_TIMEOUT == 0)
		return TRUE;
#endif /* SUPPORT_GDB */

	VLOG(INFO, "%s[core%02d]%02d ========== %s ==========\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__);

	ComponentSetParameter(com, com->srcPort.connectedComponent,
		SET_PARAM_COM_PAUSE, (void *)&pause_flag);
	ComponentSetParameter(com, com->srcPort.connectedComponent,
		SET_PARAM_FEEDER_RESET, (void *)&pause_flag);

	VPU_DecUpdateBitstreamBuffer(ctx->handle, EXPLICIT_END_SET_FLAG, 0);

	//clearDpb(com, FALSE);

	while (RETCODE_SUCCESS == VPU_DecGetOutputInfo(ctx->handle, &outputInfo)) {
		if (0 <= outputInfo.indexFrameDisplay) {
			VPU_DecClrDispFlag(ctx->handle, outputInfo.indexFrameDisplay);
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> FLUSH DPB INDEX: %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
				outputInfo.indexFrameDisplay);
		}
		osal_msleep(1);
	}

	VLOG(INFO, "%s[core%02d]%02d > Reset VPU\n", FILE_TAG, com->coreIdx, com->instIdx);
	if (0ULL == ctx->startTimeout) {
		ctx->startTimeout = osal_gettime();
	}

	ret = VPU_SWReset((Uint32)ctx->handle->coreIdx, SW_RESET_SAFETY, ctx->handle);
	currentTimeout = osal_gettime();
	if (RETCODE_SUCCESS != ret) {
		if (RETCODE_VPU_STILL_RUNNING == ret) {
			if ((currentTimeout - ctx->startTimeout) > timeout) {
				VLOG(ERR, "%s[core%02d]%02d \n INSNTANCE #%d VPU SWRest TIMEOUT.\n",
					FILE_TAG, com->coreIdx, com->instIdx, ctx->handle->instIndex);
				return FALSE;
			}
			return TRUE;
		}

		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_SWReset() ret(%d)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
		return FALSE;
	}

	//clearCpb(com);
	if (BS_MODE_INTERRUPT == ctx->decOpenParam.bitstreamMode) {
		VPU_DecGetBitstreamBuffer(ctx->handle, &curRdPtr, &curWrPtr, NULL);
		VPU_DecSetRdPtr(ctx->handle, curWrPtr, 1);
	}

	VLOG(INFO, "%s[core%02d]%02d ========== %s ==========\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__);

	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_RESET_DONE, NULL);

	VLOG(INFO, "%s[core%02d]%02d > FLUSH INPUT PORT\n", FILE_TAG, com->coreIdx, com->instIdx);
	ComponentPortFlush(com);

	pause_flag = FALSE;
	ComponentSetParameter(com, com->srcPort.connectedComponent,
		SET_PARAM_COM_PAUSE, (void *)&pause_flag);

	ctx->doingReset = FALSE;
	ctx->startTimeout = 0ULL;
	ctx->autoErrorRecovery.enable = TRUE;
	ctx->autoErrorRecovery.skipCmd = (Uint32)ctx->decParam.skipframeMode;
	ctx->decParam.skipframeMode = WAVE_SKIPMODE_NON_IRAP;
	VLOG(INFO, "%s[core%02d]%02d ========== %s Finished==========\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__);

	return TRUE;
}

#if defined(J5) || defined(J6)
static Int32 findMapDecIdx(VideoDecDecoderCtx *ctx, PortContainerES * in, Uint32 *idx)
{
	Int32 i = 0;
	/* check buffer in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapDec[i].hasMap == FALSE)
			continue;
		if (ctx->mapDec[i].addr.phys_addr == in->buf.phys_addr) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	return -1;
}
static void unmapInPhysAddr(VideoDecDecoderCtx *ctx, MapDec *mapCtx);
static Int32 getAvaliableMapDecIdx(VideoDecDecoderCtx *ctx, Uint32 *idx)
{
	Int32 i = 0;
	/* found the free idx in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapDec[i].hasMap == FALSE) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	/* Notes: Map idx was exhausted, reclaim an idx.
		It means previous module buffer pool is too large. */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if ((ctx->mapDec[i].hasMap == TRUE) &&
			(ctx->mapDec[i].refCnt == 0)) {
			unmapInPhysAddr(ctx, &ctx->mapDec[i]);
			*idx = (uint32_t)i;
			return 0;
		}
	}
	// Should never arrive here.
	return -1;
}

static void unmapInPhysAddr(VideoDecDecoderCtx *ctx, MapDec *mapCtx)
{
	hb_vpu_ion_phys_map_t *map = NULL;
	ComponentImpl *com = ctx->component;
	Int32 coreIdx = com->coreIdx;
	Int32 instIdx = com->instIdx;
	if (mapCtx == NULL || mapCtx->hasMap == FALSE) {
		return ;
	}

	map = &mapCtx->addr;
	if ((int32_t)Vpu_UnmapIONPhys((uint32_t)coreIdx, map) < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to unmap phys=0x%llx, iova=0x%llx, size=%d.\n",
			FILE_TAG, coreIdx, instIdx, map->phys_addr, map->iova, map->size);
	}
	osal_memset(map, 0, sizeof(*map));
	mapCtx->hasMap = FALSE;
	mapCtx->refCnt = 0;
}
static void mapInPhysAddrUnref(VideoDecDecoderCtx *ctx, PortContainerES *in)
{
	Uint32 idx = 0;
	ComponentImpl *com = ctx->component;
	if (findMapDecIdx(ctx, in, &idx) == 0) {
		if (ctx->mapDec[idx].addr.iova != 0ULL) {
			ctx->mapDec[idx].refCnt--;
			// VLOG(TRACE, "%s[core%02d]%02d <%s:%d> Unref map idx %d, ref_cnt=%d.\n",
			// 	FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, idx, ctx->mapDec[idx].refCnt);
		}
	} else {
		VLOG(TRACE, "%s[core%02d]%02d <%s:%d> Warning: findMapDecIdx phys=0x%llx fail.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->buf.phys_addr);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL mapInPhysAddr(VideoDecDecoderCtx * ctx, PortContainerES * in) {
	Uint32 idx = 0U;
 	hb_vpu_ion_phys_map_t map = {0, };
	ComponentImpl *com = ctx->component;
	Int32 coreIdx = com->coreIdx;
	Int32 instIdx = com->instIdx;
	if ((findMapDecIdx(ctx, in, &idx) != 0) &&
		(getAvaliableMapDecIdx(ctx, &idx) != 0)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Get map idx fail.\n",
			FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (in->size != 0U) {
		if (ctx->mapDec[idx].addr.iova != 0ULL) {
			in->buf.iova = ctx->mapDec[idx].addr.iova;
			ctx->mapDec[idx].refCnt++;
		} else {
			map.phys_addr = in->buf.phys_addr;
			map.size = in->buf.size;
			if (Vpu_MapIONPhys((uint32_t)coreIdx, instIdx, &map) != RETCODE_SUCCESS) {
				VLOG(ERR, "%s[core%02d]%02d Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, map.phys_addr, map.size);
				return FALSE;
			}
			in->buf.iova = map.iova;
			ctx->mapDec[idx].hasMap = TRUE;
			ctx->mapDec[idx].refCnt = 1;
			osal_memcpy(&ctx->mapDec[idx].addr, &map, sizeof(map));
		}
	}

	return TRUE;
}

/* code review E1: No need to return value */
/*static void unmapInPhysAddr(Int32 coreIdx, Int32 instIdx,
				PortContainerES * in) {
	hb_vpu_ion_phys_map_t map = {0, };
	if (in->size) {
		map.phys_addr = in->buf.phys_addr;
		map.iova = in->buf.iova;
		map.size = in->buf.size;
		if ((int32_t)Vpu_UnmapIONPhys((uint32_t)coreIdx, &map) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to unmap phys=0x%llx, iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, map.phys_addr, map.iova, map.size);
		}
		in->buf.iova = 0;
	}
}*/

static void unmapInAllPhysAddr(VideoDecDecoderCtx *ctx)
{
	Int32 idx;
	if (!ctx->videoDecConfig.externalBitstreamBuffer) {
		return ;
	}
	for (idx = 0; idx < MAXMAPENCNUM; idx++) {
		if (ctx->mapDec[idx].hasMap == FALSE) {
			continue;
		}
		unmapInPhysAddr(ctx, &ctx->mapDec[idx]);
 	}
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL outputDisplayQ(ComponentImpl * com, PortContainerES * in,
				PortContainerDisplay * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	DecOutputInfo decOutputInfo;

	if (Queue_Peek(ctx->displayQ) != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		VideoDecDisplayInfo *tmp = (VideoDecDisplayInfo*)Queue_Dequeue(ctx->displayQ);
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		decOutputInfo = tmp->pDecOutInfo;
		out->srcBuf = tmp->srcBuf;
		DisplayDecodedInformation(ctx->handle,
			ctx->decOpenParam.bitstreamFormat,
			ctx->numDecoded, &decOutputInfo,
			ctx->videoDecConfig.performance,
			ctx->cyclePerTick);
		if ((decOutputInfo.indexFrameDisplay >= 0) ||
			(decOutputInfo.indexFrameDisplay == DISPLAY_IDX_FLAG_SEQ_END)) {
			ctx->numOutput++;
			out->last = (decOutputInfo.indexFrameDisplay ==
				DISPLAY_IDX_FLAG_SEQ_END) ? TRUE : FALSE;
			out->reuse = FALSE;
			out->chromaIDCFlag = checkChromaFormatFlag(com, &decOutputInfo);
		}
		if (decOutputInfo.indexFrameDisplay == DISPLAY_IDX_FLAG_SEQ_END) {
			ctx->stateDoing = FALSE;
			com->terminate = TRUE;
		}
		osal_memcpy((void *)&out->decInfo, (void *)&decOutputInfo,
			sizeof(DecOutputInfo));
		in->reuse = TRUE;

		return TRUE;
	}

	return FALSE;
}

static void prepareUserdataBuf(ComponentImpl *com)
{
	VideoDecUserDataCtx* p_userData = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if ((p_userData = Queue_Dequeue(ctx->userDataInputQ)) != NULL) {
		Queue_Enqueue(ctx->userDataUsingQ, p_userData);
	} else {
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
		VLOG(INFO, "%s[core%02d]%02d <%s:%d> Warning: Empty Input Queue. In(%d), Using(%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
			Queue_Get_Cnt(ctx->userDataInputQ), Queue_Get_Cnt(ctx->userDataUsingQ));
	}
}

static void reclaimUserdataBuf(ComponentImpl *com)
{
	VideoDecUserDataCtx* p_userData = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if ((p_userData = Queue_Dequeue(ctx->userDataUsingQ)) != NULL) {
		Queue_Enqueue(ctx->userDataInputQ, p_userData);
	} else {
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
		VLOG(INFO, "%s[core%02d]%02d <%s:%d> Warning: Empty Using Queue. In(%d), Using(%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
			Queue_Get_Cnt(ctx->userDataInputQ), Queue_Get_Cnt(ctx->userDataUsingQ));
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void processUserdata(ComponentImpl * com, PortContainerES * in,
				PortContainerDisplay * out, DecOutputInfo *decOutputInfo)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mc_user_data_buffer_t userdata = {0}, dqUserdata = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecUserDataCtx *userDataCtx = Queue_Dequeue(ctx->userDataUsingQ);
	if (userDataCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to dequeue userDataUsingQ.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return ;
	}

	userDataCtx->userDataBufFull = decOutputInfo->decOutputExtData.userDataBufFull;
	userDataCtx->userDataHeader = decOutputInfo->decOutputExtData.userDataHeader;
	userDataCtx->userDataNum = decOutputInfo->decOutputExtData.userDataNum;
	userDataCtx->userDataSize = decOutputInfo->decOutputExtData.userDataSize;
	userDataCtx->userDataPocIdx = decOutputInfo->decodedPOC;
	userDataCtx->userDataBufAddr = decOutputInfo->decOutputExtData.userDataBufAddr;
	if ((userDataCtx->userDataNum != 0U) &&
		(getDecUserData(com, userDataCtx, &userdata) == TRUE)) {
		Int32 ret;
		do {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			ret = pthread_mutex_trylock(taskCtx->mutexLock);
			if ((ret == 0) || (com->terminate == TRUE) || (com->portFlush == TRUE)) {
				VLOG(TRACE, "%s[core%02d]%02d <%s:%d> Enqueue userdata(size=%d) to userdataQ.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, userdata.size);
				Queue_Enqueue_With_Dequeue_Lock(ctx->userdataQ, &userdata, &dqUserdata);
				if ((dqUserdata.virt_addr != NULL) && (dqUserdata.size != 0U)) {
					freeDecUserData(com, &dqUserdata);
				}
				pthread_cond_signal(&taskCtx->userDataCond);
				if (ret == 0) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					pthread_mutex_unlock(taskCtx->mutexLock);
				}
				break;
			} else {
				usleep(SLEEP_TIME);
			}
		} while (ret != 0);
	}
	Queue_Enqueue(ctx->userDataInputQ, userDataCtx);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL decodeVideo(ComponentImpl * com, PortContainerES * in,
				PortContainerDisplay * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	DecOutputInfo decOutputInfo;
	VideoDecIntStatus intStatus;
	CNMComListenerStartDecOneFrame lsnpPicStart;
	BitStreamMode bsMode = ctx->decOpenParam.bitstreamMode;
	RetCode result;
	CNMComListenerDecDone lsnpPicDone;
	CNMComListenerDecReadyOneFrame lsnpReadyOneFrame = { 0, };
	BOOL doDecode;
	QueueStatusInfo qStatus;
	PhysicalAddress startAddr, endAddr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	int bsIdx = 0;
	VideoDecUserDataCtx* p_userData = NULL;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		com->terminate = TRUE;
		return FALSE;
	}

	if ((ctx->productId == PRODUCT_ID_420) &&
		(((bsMode == BS_MODE_PIC_END) && (in == NULL)) || (out == NULL))) {
		return TRUE;
	}

	if (ctx->productId == PRODUCT_ID_420) {
		if (outputDisplayQ(com, in, out) == TRUE) {
			return TRUE;
		}
	}

	lsnpReadyOneFrame.handle = ctx->handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_READY_ONE_FRAME,
		(void *)&lsnpReadyOneFrame);

	if (ctx->productId != PRODUCT_ID_420) {
		ctx->stateDoing = TRUE;
	}

	if (ctx->productId == PRODUCT_ID_521) {
		if (prepareSkip(com) == FALSE) {
			ctx->stateDoing = FALSE;
			return FALSE;
		}
	}

	/* decode a frame except when the bitstream mode is PIC_END and no data */
	doDecode = ((bsMode == BS_MODE_PIC_END) && (in == NULL)) ? FALSE : TRUE;
	if ((ctx->productId == PRODUCT_ID_420) && (ctx->stateDoing == TRUE)) {
		doDecode = FALSE;
	}
	if (com->pause == TRUE) {
		doDecode = FALSE;
	}

	if (ctx->productId == PRODUCT_ID_521) {
		osal_memset(&qStatus, 0x00, sizeof(QueueStatusInfo));
		VPU_DecGiveCommand(ctx->handle, DEC_GET_QUEUE_STATUS, &qStatus);
		if ((COMMAND_QUEUE_DEPTH == qStatus.instanceQueueCount)
				|| (in != NULL && in->size == 0U && qStatus.instanceQueueCount > 0U)) {
			doDecode = FALSE;
		}
	}
	/* The simple load balancer : To use this function, call InitLoadBalancer() before decoding process. */
	if (TRUE == doDecode) {
		doDecode = LoadBalancerGetMyTurn((Uint32)ctx->handle->instIndex);
		if ((ctx->stateDoing == TRUE) && (ctx->productId == PRODUCT_ID_420)) {
			doDecode = FALSE;
		}
	}

	if (TRUE == doDecode) {
		if (ctx->productId == PRODUCT_ID_420) {
			ctx->stateDoing = TRUE;
		}

		if (ctx->videoDecConfig.enableUserData != 0U) {
			/* prepare an vbUserDataBuf for DEC_USERDATA_BASE */
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			if ((p_userData = Queue_Peek(ctx->userDataInputQ)) != NULL) {
				VPU_DecGiveCommand(ctx->handle, SET_ADDR_REP_USERDATA,
								(void*)&(p_userData->userDataPtr->iova));
				VPU_DecGiveCommand(ctx->handle, SET_SIZE_REP_USERDATA,
								(void*)&(p_userData->userDataPtr->size));
			}
		}

		result = VPU_DecStartOneFrame(ctx->handle, &ctx->decParam);

		lsnpPicStart.handle = ctx->handle;
		lsnpPicStart.result = result;
		lsnpPicStart.decParam = ctx->decParam;
		ComponentNotifyListeners(com,
			COMPONENT_EVENT_DEC_START_ONE_FRAME,
			(void *)&lsnpPicStart);

		if (result == RETCODE_SUCCESS) {
			if (in != NULL) {
				if (bsMode == BS_MODE_PIC_END &&
					in->srcBsIndex >= 0 && in->srcBsIndex < (Int32)ctx->bsBufNum) {
					ctx->esMap[in->srcBsIndex].buf = in->buf;
					ctx->esMap[in->srcBsIndex].size = in->size;
					ctx->esMap[in->srcBsIndex].pts = in->pts;
				} else if (bsMode == BS_MODE_INTERRUPT) {
					ctx->esMap[0].buf = in->buf;
					ctx->esMap[0].size = in->size;
					ctx->esMap[0].pts = in->pts;
				} else {
					VLOG(INFO, "%s[core%02d]%02d Invalid src bs index(%d). Should be "
						"[%d, %d)\n", FILE_TAG, com->coreIdx, com->instIdx,
						in->srcBsIndex, 0, ctx->bsBufNum);
				}
			}
			/* The simple load balancer : pass its turn */
			LoadBalancerSetNextTurn();
			/* push the vbUserDataBuf to userDataUsingQ */
			if (ctx->videoDecConfig.enableUserData != 0U) {
				prepareUserdataBuf(com);
			}
		}
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
		else if (result == RETCODE_CMD_IN_PROCESS) {
			/*
				Some DEC_PIC commands of instance already queued,
				Don't need queue next command, Wait the interrupt firstly.
			*/
			ctx->wait_cmd_intr_long = TRUE;
		}
		else if ((result == RETCODE_QUEUEING_FAILURE) || (result == RETCODE_CMD_QUEUE_NOT_READY)) {
#else
		else if (result == RETCODE_QUEUEING_FAILURE) {
#endif
			// Just retry
			if (in != NULL) {
				if (bsMode == BS_MODE_PIC_END) {
					in->reuse = TRUE;
				} else {
					in->reuse = (in->rdPtr - in->buf.phys_addr) < in->size ?
							TRUE : FALSE;
				}
			}
		}

		else if (result == RETCODE_VPU_RESPONSE_TIMEOUT) {
			VLOG(ERR,
				"%s[core%02d]%02d <%s:%d> Fail to VPU_DecStartOneFrame() ret(%d)\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, result);
			//MCErrorSet(MC_ERROR_HANGUP);
			CheckAndPrintDebugInfo2(ctx->handle, FALSE, result);
			HandleDecoderError(ctx->handle, ctx->numDecoded, NULL);
			ctx->stateDoing = FALSE;
			return FALSE;
		} else {
			VLOG(ERR,
				"%s[core%02d]%02d VPU_DecStartOneFrame failed Error code is 0x%x \n",
				FILE_TAG, com->coreIdx, com->instIdx, result);
			ChekcAndPrintDebugInfo(ctx->handle, FALSE, result);
			ctx->stateDoing = FALSE;
			return FALSE;
		}
	} else {
		if (in != NULL) {
			if (bsMode == BS_MODE_PIC_END) {
				in->reuse = TRUE;
			} else {
				in->reuse = (in->rdPtr - in->buf.phys_addr) < in->size ?
						TRUE : FALSE;
			}
		}
	}

	intStatus = handlingInterruptFlag(com);
	switch (intStatus) {
	case VIDEO_DEC_INT_STATUS_TIMEOUT:
		if (ctx->productId == PRODUCT_ID_521) {
			if ((bsMode == BS_MODE_INTERRUPT) && (ctx->emptyTimeout == FALSE)) {
				ctx->emptyTimeout = TRUE;
				return TRUE;
			}
			doReset(com);
		}
		if (ctx->productId == PRODUCT_ID_420) {
			PrintVpuStatus((Uint32)ctx->handle->coreIdx, (uint32_t)ctx->productId);
			VLOG(WARN, "%s[core%02d]%02d VPU interrupt wait timeout\n", FILE_TAG, com->coreIdx, com->instIdx);
			VPU_SWReset((Uint32)ctx->handle->coreIdx, SW_RESET_SAFETY, ctx->handle);
		}
		return (TRUE == ctx->videoDecConfig.ignoreHangup) ? TRUE : FALSE;
	case VIDEO_DEC_INT_STATUS_EMPTY:
		VLOG(INFO, "%s[core%02d]%02d VPU needs more stream.\n", FILE_TAG, com->coreIdx, com->instIdx);
		if (bsMode == BS_MODE_INTERRUPT) {
			ctx->emptyInterrupt = TRUE;
		}
		do {} while (0);  /* fallthrough */
	case VIDEO_DEC_INT_STATUS_NONE:
		if ((ctx->productId == PRODUCT_ID_420) && (in != NULL) &&
			(bsMode == BS_MODE_PIC_END)) {
			in->reuse = TRUE;
		}
		return TRUE;
	default:
		//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
		break;
	}

	// Get data from the sink component.
	result = VPU_DecGetOutputInfo(ctx->handle, &decOutputInfo);
	if (result == RETCODE_SUCCESS) {
		DisplayDecodedInformation(ctx->handle,
			ctx->decOpenParam.bitstreamFormat,
			ctx->numDecoded, &decOutputInfo,
			ctx->videoDecConfig.performance,
			ctx->cyclePerTick);
	}

	lsnpPicDone.handle = ctx->handle;
	lsnpPicDone.ret = result;
	lsnpPicDone.decParam = &ctx->decParam;
	lsnpPicDone.output = &decOutputInfo;
	lsnpPicDone.numDecoded = ctx->numDecoded;
	// lsnpPicDone.vbUser = ctx->vbUserData;
	lsnpPicDone.bitstreamFormat = ctx->decOpenParam.bitstreamFormat;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_GET_OUTPUT_INFO,
		(void *)&lsnpPicDone);

	if (result == RETCODE_REPORT_NOT_READY) {
		return TRUE;	// Not decoded yet. Try again
	}
	if (result != RETCODE_SUCCESS) {
		/* ERROR */
		VLOG(ERR, "%s[core%02d]%02d Fail to decode error %d\n", FILE_TAG, com->coreIdx, com->instIdx, result);
		if (ctx->productId == PRODUCT_ID_521) {
			ChekcAndPrintDebugInfo(ctx->handle, FALSE, result);
		}
		if (ctx->productId == PRODUCT_ID_420) {
			EnterLock((Uint32)ctx->handle->coreIdx);
			PrintMemoryAccessViolationReason((Uint32)ctx->handle->coreIdx,
				(void*)&decOutputInfo);
			PrintVpuStatus((Uint32)ctx->handle->coreIdx, (uint32_t)ctx->productId);
			LeaveLock((Uint32)ctx->handle->coreIdx);
		}
		ctx->stateDoing = FALSE;
		return FALSE;
	}

	if ((decOutputInfo.decodingSuccess & 0x01U) != 0U) {
		if (TRUE == ctx->autoErrorRecovery.enable) {
			ctx->decParam.skipframeMode =
				(int32_t)ctx->autoErrorRecovery.skipCmd;
			ctx->autoErrorRecovery.enable = FALSE;
			ctx->autoErrorRecovery.skipCmd = WAVE_SKIPMODE_WAVE_NONE;
		}
		if (ctx->productId == PRODUCT_ID_420) {
			ctx->stateDoing = FALSE;
		}
	}

	osal_memset(&out->srcBuf, 0x00, sizeof(out->srcBuf));
	if (checkAndDosequenceChange(com, &decOutputInfo) == FALSE) {
		ctx->stateDoing = FALSE;
		return FALSE;
	}
	if (ctx->productId == PRODUCT_ID_420) {
		if (Queue_Peek(ctx->displayQ) != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			VideoDecDisplayInfo *tmp = (VideoDecDisplayInfo*)Queue_Dequeue(ctx->displayQ);
			//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
			decOutputInfo = tmp->pDecOutInfo;
			out->srcBuf = tmp->srcBuf;
			DisplayDecodedInformation(ctx->handle,
				ctx->decOpenParam.bitstreamFormat,
				ctx->numDecoded, &decOutputInfo,
				ctx->videoDecConfig.performance,
				ctx->cyclePerTick);
		}
	}

	if ((decOutputInfo.indexFrameDecoded >= 0) ||
		(decOutputInfo.indexFrameDecoded == DECODED_IDX_FLAG_SKIP)) {
		// Return a used data to a source port.
		ctx->numDecoded++;
		ctx->decodedAddr = decOutputInfo.bytePosFrameStart;
		out->reuse = FALSE;
		out->pts = 0;
		for (bsIdx = 0; bsIdx < (int32_t)ctx->bsBufNum; bsIdx++) {
			startAddr = ctx->esMap[bsIdx].buf.iova;
			endAddr = ctx->esMap[bsIdx].buf.iova +
				ctx->esMap[bsIdx].size;
			if ((decOutputInfo.bytePosFrameEnd >= startAddr)
				&& (decOutputInfo.bytePosFrameEnd <= endAddr)) {
				out->pts = ctx->esMap[bsIdx].pts;
				if (ctx->decodedAddr < startAddr || ctx->decodedAddr >= endAddr) {
					ctx->decodedAddr = startAddr;
				}
#if defined(J5) || defined(J6)
				if ((bsMode == BS_MODE_PIC_END) &&
					(ctx->videoDecConfig.externalBitstreamBuffer != FALSE) &&
					(ctx->esMap[bsIdx].size != 0U)) {
					PortContainerES tmpIn;
					tmpIn.buf = ctx->esMap[bsIdx].buf;
					tmpIn.size = ctx->esMap[bsIdx].size;
					mapInPhysAddrUnref(ctx, &tmpIn);
					// unmapInPhysAddr(ctx->videoDecConfig.coreIdx,
					// 	ctx->handle->instIndex, &tmpIn);
				}
#endif
				// Empty frame not clean
				if (decOutputInfo.bytePosFrameStart != decOutputInfo.bytePosFrameEnd) {
					osal_memset(&ctx->esMap[bsIdx], 0x00, sizeof(ctx->esMap[bsIdx]));
				}
				break;
			}
			if (decOutputInfo.sequenceChanged > 0 && startAddr > 0U) {
#if defined(J5) || defined(J6)
				if ((bsMode == BS_MODE_PIC_END) &&
					(ctx->videoDecConfig.externalBitstreamBuffer != FALSE) &&
					(ctx->esMap[bsIdx].size != 0U)) {
					PortContainerES tmpIn;
					tmpIn.buf = ctx->esMap[bsIdx].buf;
					tmpIn.size = ctx->esMap[bsIdx].size;
					mapInPhysAddrUnref(ctx, &tmpIn);
					// unmapInPhysAddr(ctx->videoDecConfig.coreIdx,
					// 	ctx->handle->instIndex, &tmpIn);
				}
#endif
			}
		}
		if ((ctx->productId == PRODUCT_ID_420) && (in != NULL) &&
			(bsMode == BS_MODE_PIC_END)) {
			if (decOutputInfo.sequenceChanged != 0 ||
				decOutputInfo.indexFramePrescan == -1) {
					in->reuse = TRUE;
			} else {
				in->reuse = FALSE;
			}
		}
	}

	//osal_memset(&out->srcBuf, 0x00, sizeof(out->srcBuf));
	if ((decOutputInfo.indexFrameDisplay >= 0) ||
		(decOutputInfo.indexFrameDisplay < (Int32)ctx->paramFb.linearNum)) {
		Uint32 totalCnt = ctx->paramFb.nonLinearNum + ctx->paramFb.linearNum;
		Uint32 idx;
		for (idx = ctx->paramFb.nonLinearNum; idx < totalCnt; idx++) {
			if (decOutputInfo.dispFrame.bufY ==
				ctx->paramFb.vpuBuf[idx].phys_addr) {
				break;
			}
		}
		if (idx < totalCnt) {
			out->srcBuf = ctx->paramFb.vpuBuf[idx];
		}
	}
	if ((decOutputInfo.indexFrameDisplay >= 0) ||
		(decOutputInfo.indexFrameDisplay == DISPLAY_IDX_FLAG_SEQ_END)) {
		ctx->numOutput++;
		out->last = (decOutputInfo.indexFrameDisplay ==
			DISPLAY_IDX_FLAG_SEQ_END) ? TRUE : FALSE;
		out->reuse = FALSE;
		out->chromaIDCFlag = checkChromaFormatFlag(com, &decOutputInfo);
	}
	if (decOutputInfo.indexFrameDisplay == DISPLAY_IDX_FLAG_SEQ_END) {
		ctx->stateDoing = FALSE;
		com->terminate = TRUE;
	}

	if (((decOutputInfo.decodingSuccess & 0x01U) == 0x01U) && (out->reuse == FALSE)) {
		if ((ctx->videoDecConfig.enableUserData != 0U) &&
			(decOutputInfo.indexFrameDecoded >= 0)) {
			processUserdata(com, in, out, &decOutputInfo);
		}
		osal_memcpy((void *)&out->decInfo, (void *)&decOutputInfo,
			sizeof(DecOutputInfo));
	} else {
		if ((ctx->videoDecConfig.enableUserData != 0U) &&
			(decOutputInfo.indexFrameDecoded >= 0)) {
			reclaimUserdataBuf(com);
		}
	}

	if (ctx->frameNumToStop > 0U) {
		if (ctx->frameNumToStop == ctx->numOutput) {
			com->terminate = TRUE;
		}
	}

	if (ctx->decOpenParam.bitstreamMode == BS_MODE_PIC_END && ctx->attr.supportCommandQueue == FALSE) {
        if(in != NULL && in->reuse == FALSE) {
            if (decOutputInfo.indexFrameDecoded == DECODED_IDX_FLAG_SKIP) {
                in->consumed = TRUE;
            }
        }
    }

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL getDecUserData(ComponentImpl *com,
				VideoDecUserDataCtx *userDataCtx, mc_user_data_buffer_t *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = NULL;
	user_data_entry_t *pEntry = NULL;
	user_data_entry_t *item = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (VideoDecDecoderCtx *)com->context;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((userDataCtx->userDataPtr == NULL) || (userDataCtx->userDataPtr->virt_addr == 0ULL) || (data == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d %s invalid param\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__);
		return FALSE;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	pEntry = (user_data_entry_t *)userDataCtx->userDataPtr->virt_addr;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((ctx->decOpenParam.bitstreamFormat == STD_AVC) &&
				(userDataCtx->userDataHeader & (1UL << H264_USERDATA_FLAG_UNREGISTERED))) {
		item = &pEntry[H264_USERDATA_FLAG_UNREGISTERED];
		VLOG(TRACE, "%s[core%02d]%02d found [AVC::SEI::USER_DATA_UNREGISTERED]\n", FILE_TAG, com->coreIdx, com->instIdx);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	} else if ((ctx->decOpenParam.bitstreamFormat == STD_HEVC) &&
			   (userDataCtx->userDataHeader & (1UL << H265_USERDATA_FLAG_UNREGISTERED_PRE))) {
		item = &pEntry[H265_USERDATA_FLAG_UNREGISTERED_PRE];
		VLOG(TRACE, "%s[core%02d]%02d found [H265::SEI::USER_DATA_UNREGISTERED (PREFIX)]\n", FILE_TAG, com->coreIdx, com->instIdx);
	} else {
		// Not USER_DATA_UNREGISTERED, Skip.
		return FALSE;
	}
	VLOG(TRACE, "%s[core%02d]%02d <%s:%d> Status(flag=0x%x, decodedPOC=%d, iova=0x%llx), report=0x%llx\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
		userDataCtx->userDataHeader, userDataCtx->userDataPocIdx,
		userDataCtx->userDataPtr->iova, userDataCtx->userDataBufAddr);

	if ((item != NULL) && (item->size != 0U) &&
		(item->offset + item->size < userDataCtx->userDataPtr->size)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		data->virt_addr = osal_malloc(item->size);
		if (data->virt_addr == NULL) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate user data memory.\n", FILE_TAG, com->coreIdx, com->instIdx);
			data->user_data_valid = FALSE;
			return FALSE;
		}
		osal_memcpy((void *)data->virt_addr,
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			(void *)(userDataCtx->userDataPtr->virt_addr + item->offset), item->size);
		data->user_data_valid = TRUE;
		data->phys_addr = 0;
		data->size = item->size;
	} else {
		data->virt_addr = NULL;
		data->user_data_valid = FALSE;
		return FALSE;
	}

	return TRUE;
}

static BOOL freeDecUserData(ComponentImpl *com,
				mc_user_data_buffer_t *data)
{
	if (data == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}
	if ((data->size != 0U) && (data->virt_addr != NULL)) {
		osal_free(data->virt_addr);
		data->virt_addr = NULL;
		return TRUE;
	}

	VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid data size %d or virt addr %p.\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, data->size, data->virt_addr);
	return FALSE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static CNMComponentParamRet VideoDecGetParamDecoder(ComponentImpl * from,
								ComponentImpl * com,
								GetParameterCMD commandType,
								void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	BOOL result = TRUE;
	PhysicalAddress rdPtr = 0U, wrPtr = 0U;
	Uint32 room = 0U;
	ParamDecBitstreamBufPos *bsPos = NULL;
	ParamDecNeedFrameBufferNum *fbNum;
	ParamVpuStatus *status;
	QueueStatusInfo cqInfo;
	PortContainerES *container;
	vpu_buffer_t vb;
	mc_user_data_buffer_t *userDataBuf;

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

	if ((ctx->handle == NULL) || (ctx->doingReset == TRUE)) {
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		// This query command is sent from the comonponent core.
		// If input data are consumed in sequence, it should return TRUE through PortContainer::consumed.
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainerES *) data;
		vb = container->buf;
		/*VLOG(ERR, "vb.phys_addr %p ctx->decodedAddr %p vb.phys_addr+vb.size %p "
		"container->size %d container->consumed %d\n",
		    vb.phys_addr, ctx->decodedAddr, vb.phys_addr+vb.size,
		    container->size, container->consumed);*/
		if (((vb.iova <= ctx->decodedAddr) &&
			(ctx->decodedAddr < (vb.iova + vb.size))) ||
			(container->size == 0U)) {
			container->consumed = TRUE;
			ctx->decodedAddr = 0;
		}
		break;
	case GET_PARAM_DEC_HANDLE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(DecHandle *) data = ctx->handle;
		break;
	case GET_PARAM_DEC_FRAME_BUF_NUM:
		if (ctx->state <= VIDEO_DEC_STATE_INIT_SEQ) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		fbNum = (ParamDecNeedFrameBufferNum *) data;
		fbNum->nonLinearNum = (Uint32)ctx->initialInfo.minFrameBufferCount + EXTRA_FRAME_BUFFER_NUM;	// max_dec_pic_buffering
		if (ctx->decOpenParam.wtlEnable != 0) {
			if (ctx->productId == PRODUCT_ID_420) {
				fbNum->linearNum = fbNum->nonLinearNum;
			} else {
				fbNum->linearNum = ((Uint32)ctx->initialInfo.frameBufDelay + 1U)
					+ EXTRA_FRAME_BUFFER_NUM;	// The frameBufDelay can be zero.
			}
			if ((ctx->decOpenParam.bitstreamFormat == STD_VP9)
				|| (ctx->decOpenParam.bitstreamFormat == STD_AVS2)
				|| (ctx->decOpenParam.bitstreamFormat == STD_AV1)) {
				fbNum->linearNum = fbNum->nonLinearNum;
			}
			if (ctx->videoDecConfig.performance == TRUE) {
				if ((ctx->decOpenParam.bitstreamFormat == STD_VP9) ||
					(ctx->decOpenParam.bitstreamFormat == STD_AVS2)) {
					fbNum->linearNum++;
					fbNum->nonLinearNum++;
				} else if (ctx->decOpenParam.bitstreamFormat == STD_AV1) {
					fbNum->linearNum++;
					fbNum->nonLinearNum++;
				} else {
					fbNum->linearNum += 3U;
				}
			}

		} else {
			fbNum->linearNum = 0;
		}
		if (TRUE == ctx->videoDecConfig.thumbnailMode) {
			fbNum->linearNum    = (ctx->decOpenParam.wtlEnable != 0) ? 1U : 0U;
			fbNum->nonLinearNum = 1;
		}
		VLOG(INFO, "%s[core%02d]%02d Decoder needs linearNum=%d, nonLinearNum=%d, frameBufDelay=%d\n",
			FILE_TAG, com->coreIdx, com->instIdx, fbNum->linearNum, fbNum->nonLinearNum,
			ctx->initialInfo.frameBufDelay);
		break;
	case GET_PARAM_DEC_BITSTREAM_BUF_POS:
		if (ctx->state < VIDEO_DEC_STATE_INIT_SEQ) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		VPU_DecGetBitstreamBuffer(ctx->handle, &rdPtr, &wrPtr, &room);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		bsPos = (ParamDecBitstreamBufPos *) data;
		bsPos->rdPtr = rdPtr;
		bsPos->wrPtr = wrPtr;
		bsPos->avail = room;
		break;
	case GET_PARAM_DEC_CODEC_INFO:
		if (ctx->state <= VIDEO_DEC_STATE_INIT_SEQ) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		VPU_DecGiveCommand(ctx->handle, DEC_GET_SEQ_INFO, data);
		break;
	case GET_PARAM_VPU_STATUS:
		if (ctx->state != VIDEO_DEC_STATE_DECODING) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		osal_memset(&cqInfo, 0x00, sizeof(QueueStatusInfo));
		VPU_DecGiveCommand(ctx->handle, DEC_GET_QUEUE_STATUS, &cqInfo);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		status = (ParamVpuStatus *) data;
		status->cq = cqInfo;
		break;
	case GET_PARAM_USER_DATA_PARAMS: {
		mc_user_data_buffer_t *userdata = NULL;
		if (ctx->state <= VIDEO_DEC_STATE_INIT_SEQ) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		userDataBuf = (mc_user_data_buffer_t *)data;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		userdata = (mc_user_data_buffer_t *)Queue_Dequeue(ctx->userdataQ);
		if (userdata != NULL) {
			osal_memcpy(userDataBuf, userdata, sizeof(mc_user_data_buffer_t));
		} else {
			result = FALSE;
		}
		break;
	}
	case GET_PARAM_FREE_USER_DATA_PARAMS:
		if (ctx->state <= VIDEO_DEC_STATE_INIT_SEQ) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		userDataBuf = (mc_user_data_buffer_t *)data;
		result = freeDecUserData(com, userDataBuf);
		break;
	default:
		VLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		result = FALSE;
		break;
	}

	return (result == TRUE) ? CNM_COMPONENT_PARAM_SUCCESS :
			CNM_COMPONENT_PARAM_FAILURE;
}

static CNMComponentParamRet VideoDecSetParamDecoder(ComponentImpl * from,
								ComponentImpl * com,
								SetParameterCMD commandType,
								void *data)
{
	BOOL result = TRUE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	Int32 skipCmd;
	ParamDecTargetTid *tid = NULL;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	if (data == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	switch (commandType) {
	case SET_PARAM_COM_PAUSE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		com->pause = *(BOOL *) data;
		break;
	case SET_PARAM_DEC_SKIP_COMMAND:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		skipCmd = *(Int32 *) data;
		ctx->decParam.skipframeMode = skipCmd;
		if (skipCmd == WAVE_SKIPMODE_NON_IRAP) {
			Uint32 userDataMask =
				(1U << (uint32_t)H265_USERDATA_FLAG_RECOVERY_POINT);
			ctx->decParam.craAsBlaFlag = TRUE;
			/* For finding recovery point */
			VPU_DecGiveCommand(ctx->handle, ENABLE_REP_USERDATA,
				&userDataMask);
		} else {
			ctx->decParam.craAsBlaFlag = FALSE;
		}
		if (ctx->numDecoded > 0U) {
			if (STD_AV1 != ctx->decOpenParam.bitstreamFormat) {
				ctx->doFlush =
					(ctx->decParam.skipframeMode ==
					WAVE_SKIPMODE_NON_IRAP) ? TRUE : FALSE;
			}
		}
		break;
	case SET_PARAM_DEC_RESET:
		ctx->doingReset = TRUE;
		break;
	case SET_PARAM_DEC_TARGET_TID:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		tid = (ParamDecTargetTid *) data;
		/*! NOTE: DO NOT CHANGE THE ORDER OF COMMANDS BELOW. */
		VPU_DecGiveCommand(ctx->handle, DEC_SET_TEMPORAL_ID_MODE,
			(void *)&tid->tidMode);
		VPU_DecGiveCommand(ctx->handle, DEC_SET_TARGET_TEMPORAL_ID,
			(void *)&tid->targetTid);
		break;
	case SET_PARAM_DEC_FLUSH:
		clearDpb(com, TRUE);
		break;
	default:
		VLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		result = FALSE;
		break;
	}

	return (result == TRUE) ? CNM_COMPONENT_PARAM_SUCCESS :
			CNM_COMPONENT_PARAM_FAILURE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL updateDecoderBitstream(ComponentImpl* com,
				VideoDecDecoderCtx * ctx, PortContainerES * in)
{
	RetCode ret = RETCODE_SUCCESS;
	BitStreamMode bsMode = ctx->decOpenParam.bitstreamMode;
	BOOL update = TRUE;
	Uint32 updateSize;
	Uint32 feedingSizeOfIntMode = 0;

	if (in == NULL) {
		if (bsMode == BS_MODE_INTERRUPT) {
			if (ctx->emptyTimeout != FALSE) {
				VLOG(INFO, "%s[core%02d]%02d Empty interrupt timeout and send explicit end.\n",
					FILE_TAG, com->coreIdx, com->instIdx);
				ctx->emptyInterrupt = FALSE;
				ctx->emptyTimeout = FALSE;
				VPU_DecUpdateBitstreamBuffer(ctx->handle, EXPLICIT_END_SET_FLAG, 1);
			}
		}
		return TRUE;
	}

	if ((ctx->productId == PRODUCT_ID_420) && (ctx->stateDoing == TRUE) &&
		(bsMode == BS_MODE_PIC_END)) {
		return TRUE;
	}

	if (bsMode == BS_MODE_PIC_END) {
#if defined(J5) || defined(J6)
		if ((ctx->videoDecConfig.externalBitstreamBuffer != FALSE) &&
			(in->size != 0U) &&
			(mapInPhysAddr(ctx, in) == FALSE)) {
			VLOG(WARN, "%s[core%02d]%02d <%s:%d> Fail to map phsical address 0x%llx.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->buf.phys_addr);
			return FALSE;
		}
#endif
		if (ctx->debugLevel >= DEBUG_LEVEL6) {
			VLOG(TRACE, "%s[core%02d]%02d <%s:%d> feeding size = %u in phy 0x%llx in rdptr 0x%llx\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->size,
				in->buf.phys_addr, in->rdPtr);
		}
		VPU_DecSetRdPtr(ctx->handle, in->buf.iova, 1);
	} else {
		if ((in->size > 0U) && ((in->rdPtr - in->buf.phys_addr) < in->size)) {
			PhysicalAddress rdPtr = 0U, wrPtr = 0U;
			Uint32 room = 0U;
			Uint32 totalFeedingSize = in->size - (Uint32)(in->rdPtr - in->buf.phys_addr);
			Uint32 rightSize = 0, leftSize = 0;
			PhysicalAddress base = ctx->decOpenParam.bitstreamBuffer;
			Uint32 bufSize = ctx->decOpenParam.bitstreamBufferSize;
			if (ctx->debugLevel >= DEBUG_LEVEL6) {
				VLOG(TRACE, "%s[core%02d]%02d <%s:%d> feeding size = %d in phy 0x%llx in rdptr %llx\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, totalFeedingSize,
					in->buf.phys_addr, in->rdPtr);
			}
			VPU_DecGetBitstreamBuffer(ctx->handle, &rdPtr, &wrPtr,
						  &room);
			if (ctx->debugLevel >= DEBUG_LEVEL6) {
				VLOG(TRACE, "%s[core%02d]%02d <%s:%d> WRPTR: %llx RDPTR: %llx ROOM: %u\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, wrPtr, rdPtr, room);
			}
			feedingSizeOfIntMode = (totalFeedingSize > room) ? room : totalFeedingSize;
			leftSize = feedingSizeOfIntMode;
			if (leftSize > 0U) {
				if ((wrPtr + feedingSizeOfIntMode) >= (base + bufSize)) {
					PhysicalAddress endAddr = base + bufSize;
					rightSize = (Uint32)(endAddr - wrPtr);
					leftSize = (Uint32)(wrPtr - endAddr) + feedingSizeOfIntMode;
					if (rightSize > 0U) {
						//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
						VpuWriteMem((Int32)ctx->decOpenParam.coreIdx,
							(wrPtr - base + ctx->bsBufPhyAddr),
							(Uint8 *)(in->buf.virt_addr + in->rdPtr
							- in->buf.phys_addr), (Int32)rightSize,
							(Int32)ctx->decOpenParam.streamEndian);
						in->rdPtr += rightSize;
						if (ctx->debugLevel >= DEBUG_LEVEL6) {
							VLOG(TRACE, "%s[core%02d]%02d <%s:%d> RDPTR: %llx right SIZE: %d\n",
								FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->rdPtr, rightSize);
						}
					}
					wrPtr = base;
				}
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				VpuWriteMem((Int32)ctx->decOpenParam.coreIdx,
					(wrPtr - base + ctx->bsBufPhyAddr),
					(Uint8*)(in->buf.virt_addr + in->rdPtr
					- in->buf.phys_addr), (Int32)leftSize,
					(Int32)ctx->decOpenParam.streamEndian);
				in->rdPtr += leftSize;
				if (ctx->debugLevel >= DEBUG_LEVEL6) {
					VLOG(TRACE, "%s[core%02d]%02d <%s:%d> RDPTR: 0x%llx left SIZE: %d\n",
						FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->rdPtr, leftSize);
				}
			}
		}
	}

	if (in->last == TRUE) {
		updateSize = (in->size == 0U) ? STREAM_END_SET_FLAG : in->size;
	} else {
		updateSize = in->size;
		update = (in->size > 0U && in->last == FALSE) ? TRUE : FALSE;
	}
	if (bsMode == BS_MODE_INTERRUPT) {
		if (in->last == TRUE) {
			updateSize = (feedingSizeOfIntMode == 0U) ?
				STREAM_END_SET_FLAG : feedingSizeOfIntMode;
		} else {
			updateSize = feedingSizeOfIntMode;
			update = (feedingSizeOfIntMode > 0U) ? TRUE : FALSE;
		}
	}

	if (update == TRUE) {
		ret = VPU_DecUpdateBitstreamBuffer(ctx->handle,	(Int32)updateSize, 1);
		if (ret != RETCODE_SUCCESS) {
			VLOG(ERR,
				"%s[core%02d]%02d <%s:%d> Fail to VPU_DecUpdateBitstreamBuffer() ret(%d)\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
			ChekcAndPrintDebugInfo(ctx->handle, FALSE, ret);
			return FALSE;
		}
		if (in->last == TRUE) {
			if ((bsMode != BS_MODE_INTERRUPT) ||
				((in->rdPtr - in->buf.phys_addr) >= in->size)) {
				VPU_DecUpdateBitstreamBuffer(ctx->handle, (Int32)STREAM_END_SET_FLAG, 1);
			}
		}
	}

	in->reuse = FALSE;
	if (bsMode == BS_MODE_INTERRUPT) {
		if ((in->rdPtr - in->buf.phys_addr) < in->size) {
			in->reuse = TRUE;
		}
		ctx->emptyInterrupt = FALSE;
		ctx->emptyTimeout = FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL openDecoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	ParamDecBitstreamBuffer bsBuf;
	CNMComponentParamRet ret;
	CNMComListenerDecOpen lspn = { 0 };
	BOOL success = FALSE;
	BitStreamMode bsMode = ctx->decOpenParam.bitstreamMode;
	RetCode retCode;

	ctx->stateDoing = TRUE;
	ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
			GET_PARAM_FEEDER_BITSTREAM_BUF, &bsBuf);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->esMap = osal_malloc(bsBuf.num * sizeof(VideoDecBsPtsMap));
	if (ctx->esMap == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate pts map.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	osal_memset(ctx->esMap, 0x00, bsBuf.num * sizeof(VideoDecBsPtsMap));
	ctx->bsBufNum = bsBuf.num;

	if (ctx->productId == PRODUCT_ID_420) {
		ctx->decOpenParam.bitstreamBuffer =
			(bsMode == BS_MODE_PIC_END) ? bsBuf.bs[0].iova : bsBuf.bs->iova;
		ctx->decOpenParam.bitstreamBufferSize =
			(bsMode == BS_MODE_PIC_END) ? bsBuf.bs[0].size : bsBuf.bs->size;
	} else {
		ctx->decOpenParam.bitstreamBuffer =
			(bsMode == BS_MODE_PIC_END) ? 0U : bsBuf.bs->iova;
		ctx->decOpenParam.bitstreamBufferSize =
			(bsMode == BS_MODE_PIC_END) ? 0U : bsBuf.bs->size;
	}
	ctx->bsBufPhyAddr = bsBuf.bs->phys_addr;
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->decOpenParam.cmd_prio = ((MCTaskContext *)(com->taskCtx))->priority;
#endif
	retCode = VPU_DecOpen(&ctx->handle, &ctx->decOpenParam, com->instIdx);

	if (retCode != RETCODE_SUCCESS) {
		if (retCode == RETCODE_VPU_RESPONSE_TIMEOUT) {
			VLOG(INFO, "%s <%s:%d> Timeout to VPU_DecOpen(ret:%d)\n", FILE_TAG,
				__FUNCTION__, __LINE__, retCode);
			VPU_InitWithBitcode((uint32_t)ctx->videoDecConfig.coreIdx, ctx->firmware,
				ctx->firmwareSize, ctx->fwPath);
			osal_free(ctx->esMap);
			ctx->esMap = NULL;
			return TRUE;
		}
		VLOG(ERR, "%s <%s:%d> Fail to VPU_DecOpen(ret:%d)\n", FILE_TAG,
			__FUNCTION__, __LINE__, retCode);

		osal_free(ctx->esMap);
		ctx->esMap = NULL;
		return FALSE;
	}

	LoadBalancerAddInstance((Uint32)ctx->handle->instIndex);
	if (com->debugLevel >= DEBUG_LEVEL5) {
		VPU_DecGiveCommand(ctx->handle, ENABLE_LOGGING, NULL);
	}

	if (ctx->productId == PRODUCT_ID_420) {
		PrintVpuVersionInfo((Uint32)ctx->videoDecConfig.coreIdx);
	}

	lspn.handle = ctx->handle;
	lspn.ret = retCode;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_OPEN, (void *)&lspn);

	if (ctx->videoDecConfig.enableUserData) {
		Uint32 idx, userdata_size = 0;
		if (ctx->productId == PRODUCT_ID_521) {
			/* 40KB * (queue_depth + report_queue_depth+1) = 40KB * (16 + 16 +1) */
			userdata_size = (1320 * 1024);
		} else {
			userdata_size = USERDATA_BUFFER_SIZE;
		}

		ctx->vbUserDataPool.size = userdata_size * (Uint32)USERDATA_QUEUE_DEPTH;
		if (vdi_allocate_dma_memory(ctx->videoDecConfig.coreIdx,
				&ctx->vbUserDataPool, DEC_ETC, ctx->handle->instIndex) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate userdata buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
			VPU_DecClose(ctx->handle);
			osal_free(ctx->esMap);
			ctx->esMap = NULL;
			return FALSE;
		}

		for (idx = 0; idx < (Uint32)USERDATA_QUEUE_DEPTH; idx++) {
			VideoDecUserDataCtx userDataCtx = {0};
			ctx->vbUserData[idx].size = userdata_size;
			ctx->vbUserData[idx].iova = ctx->vbUserDataPool.iova + (Uint64)userdata_size * (Uint64)idx;
			ctx->vbUserData[idx].virt_addr = ctx->vbUserDataPool.virt_addr +  (Uint64)userdata_size * (Uint64)idx;
			userDataCtx.userDataPtr = &ctx->vbUserData[idx];
			Queue_Enqueue(ctx->userDataInputQ, &userDataCtx);
        }
		VPU_DecGiveCommand(ctx->handle, SET_ADDR_REP_USERDATA, (void*)&ctx->vbUserData[0].iova);
		VPU_DecGiveCommand(ctx->handle, SET_SIZE_REP_USERDATA, (void*)&ctx->vbUserData[0].size);
		VPU_DecGiveCommand(ctx->handle, ENABLE_REP_USERDATA,   (void*)&ctx->videoDecConfig.enableUserData);
	}

	VPU_DecGiveCommand(ctx->handle, SET_CYCLE_PER_TICK,
		(void *)&ctx->cyclePerTick);
	if (ctx->videoDecConfig.thumbnailMode == TRUE) {
		VPU_DecGiveCommand(ctx->handle, ENABLE_DEC_THUMBNAIL_MODE, NULL);
	}
	if (ctx->videoDecConfig.reorder) {
		VPU_DecGiveCommand(ctx->handle, DEC_ENABLE_REORDER, NULL);
	} else {
		VPU_DecGiveCommand(ctx->handle, DEC_DISABLE_REORDER, NULL);
	}

	if (ctx->videoDecConfig.thumbnailMode == TRUE) {
		VPU_DecGiveCommand(ctx->handle, ENABLE_DEC_THUMBNAIL_MODE, NULL);
	}

	VPU_DecGiveCommand(ctx->handle, DEC_SET_TEMPORAL_ID_MODE,
		&ctx->videoDecConfig.tempIdSelectMode);

	if (ctx->videoDecConfig.tempIdSelectMode == 0) {
		VPU_DecGiveCommand(ctx->handle, DEC_SET_TARGET_TEMPORAL_ID,
			&ctx->videoDecConfig.targetSubLayerId);
	} else {
		VPU_DecGiveCommand(ctx->handle, DEC_SET_TARGET_TEMPORAL_ID,
			&ctx->videoDecConfig.relTargetLayerId);
	}
	ctx->decParam.skipframeMode = ctx->videoDecConfig.skipMode;
	ctx->decParam.craAsBlaFlag = ctx->videoDecConfig.wave.craAsBla;

	ctx->stateDoing = FALSE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL decodeHeader(ComponentImpl * com, PortContainerES * in, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	DecHandle handle = ctx->handle;
	Uint32 coreIdx = (Uint32)ctx->videoDecConfig.coreIdx;
	RetCode ret = RETCODE_SUCCESS;
	VideoDecIntStatus status;
	DecInitialInfo *initialInfo = &ctx->initialInfo;
	SecAxiUse secAxiUse;
	CNMComListenerDecCompleteSeq lsnpCompleteSeq;
	DecInfo *pDecInfo = VPU_HANDLE_TO_DECINFO(ctx->handle);

	*done = FALSE;

	if ((BS_MODE_PIC_END == ctx->decOpenParam.bitstreamMode) && (NULL == in)) {
		return TRUE;
	}

	if (ctx->stateDoing == FALSE) {
		/* previous state done */
		ret = VPU_DecIssueSeqInit(handle);
		if (RETCODE_QUEUEING_FAILURE == ret) {
			return TRUE;	// Try again
		}
		ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_ISSUE_SEQ, NULL);
		if (ret != RETCODE_SUCCESS) {
			ChekcAndPrintDebugInfo(ctx->handle, FALSE, ret);
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_DecIssueSeqInit() ret(%d)\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
			return FALSE;
		}
	}

	ctx->stateDoing = TRUE;

	while (com->terminate == FALSE) {
		status = handlingInterruptFlag(com);
		if (status == VIDEO_DEC_INT_STATUS_DONE) {
			break;
		}
		if (status == VIDEO_DEC_INT_STATUS_TIMEOUT) {
			HandleDecoderError(ctx->handle, 0, NULL);
			/* To finish bitstream empty status */
			VPU_DecUpdateBitstreamBuffer(handle, (int32_t)STREAM_END_SIZE, 0);
			VPU_SWReset(coreIdx, SW_RESET_SAFETY, handle);
			/* To finish bitstream empty status */
			VPU_DecUpdateBitstreamBuffer(handle, STREAM_END_CLEAR_FLAG, 0);
			return FALSE;
		}
		if (status == VIDEO_DEC_INT_STATUS_EMPTY) {
			return TRUE;
		}
		if (status == VIDEO_DEC_INT_STATUS_NONE) {
			return TRUE;
		}

		VLOG(INFO, "%s[core%02d]%02d <%s:%d> Unknown interrupt status: %d\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, status);
		return FALSE;
	}

	ret = VPU_DecCompleteSeqInit(handle, initialInfo);
	if (pDecInfo->productCode == (uint32_t)WAVE521C_DUAL_CODE) {
		if ((initialInfo->lumaBitdepth == 8) &&
			(initialInfo->chromaBitdepth == 8)) {
			ctx->videoDecConfig.mapType =
				COMPRESSED_FRAME_MAP_DUAL_CORE_8BIT;
		} else {
			ctx->videoDecConfig.mapType =
				COMPRESSED_FRAME_MAP_DUAL_CORE_10BIT;
		}
	}

	(void)snprintf(lsnpCompleteSeq.refYuvPath, sizeof(lsnpCompleteSeq.refYuvPath),
		"%s", ctx->videoDecConfig.refYuvPath);
	lsnpCompleteSeq.ret = ret;
	lsnpCompleteSeq.initialInfo = initialInfo;
	lsnpCompleteSeq.wtlFormat = ctx->wtlFormat;
	lsnpCompleteSeq.cbcrInterleave = (Uint32)ctx->decOpenParam.cbcrInterleave;
	lsnpCompleteSeq.bitstreamFormat = ctx->decOpenParam.bitstreamFormat;
	ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_COMPLETE_SEQ,
		(void *)&lsnpCompleteSeq);

	if (ret != RETCODE_SUCCESS) {
		if (ret == RETCODE_REPORT_NOT_READY){
			ctx->stateDoing = FALSE;
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> Decoder not ready, try again.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			return TRUE;
		}
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to DEC_PIC_HDR: ret(%d), SEQERR(%08x)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret,
			initialInfo->seqInitErrReason);
		if (ctx->productId == PRODUCT_ID_521) {
			ChekcAndPrintDebugInfo(ctx->handle, FALSE, ret);
			if (initialInfo->seqInitErrReason) {
				VLOG(INFO, "%s[core%02d]%02d HEADER PARSIGN PROGRESS ERR \n", FILE_TAG, com->coreIdx, com->instIdx);
				com->terminate = TRUE;
				return FALSE;
			}
		}
		if (ctx->productId == PRODUCT_ID_420) {
			HandleDecInitSequenceError(handle, (Uint32)ctx->productId,
				&ctx->decOpenParam,
				initialInfo, ret);
		}

		return FALSE;
	}

	if (ctx->decOpenParam.wtlEnable != 0) {
		VPU_DecGiveCommand(ctx->handle, DEC_SET_WTL_FRAME_FORMAT,
			&ctx->wtlFormat);
	}

	/* Set up the secondary AXI is depending on H/W configuration.
	 * Note that turn off all the secondary AXI configuration
	 * if target ASIC has no memory only for IP, LF and BIT.
	 */
	secAxiUse.u.wave.useIpEnable =
		(ctx->videoDecConfig.secondaryAXI & 0x01U) != 0U ? 1 : 0;
	secAxiUse.u.wave.useLfRowEnable =
		(ctx->videoDecConfig.secondaryAXI & 0x02U) != 0U ? 1 : 0;
	secAxiUse.u.wave.useBitEnable =
		(ctx->videoDecConfig.secondaryAXI & 0x04U) != 0U ? 1 : 0;
	VPU_DecGiveCommand(ctx->handle, SET_SEC_AXI, &secAxiUse);

	if (ctx->productId == PRODUCT_ID_420 && in != NULL) {
		if (ctx->decOpenParam.bitstreamMode == BS_MODE_INTERRUPT) {
			if ((in->rdPtr - in->buf.phys_addr) < in->size) {
				in->reuse = TRUE;
			}
		} else {
			if (initialInfo->rdPtr - in->buf.iova < in->size) {
				in->reuse = TRUE;
			} else {
				in->reuse = FALSE;
			}
			if (ctx->videoDecConfig.externalBitstreamBuffer) {
				mapInPhysAddrUnref(ctx, in);
				// unmapInPhysAddr(ctx->videoDecConfig.coreIdx,
				// 	ctx->handle->instIndex, in);
			}
		}
	}
	if ((ctx->decOpenParam.bitstreamMode == BS_MODE_PIC_END) &&
		(ctx->videoDecConfig.externalBitstreamBuffer) && (in != NULL)) {
			mapInPhysAddrUnref(ctx, in);
			// unmapInPhysAddr(ctx->videoDecConfig.coreIdx,
			// 	ctx->handle->instIndex, in);
	}

	ctx->stateDoing = FALSE;
	*done = TRUE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecExecuteDecoder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	BOOL ret = FALSE;
	BitStreamMode bsMode;
	BOOL done = FALSE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}
	bsMode = ctx->decOpenParam.bitstreamMode;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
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
	if ((ctx->state == VIDEO_DEC_STATE_INIT_SEQ) ||
		(ctx->state == VIDEO_DEC_STATE_DECODING)) {
		if (updateDecoderBitstream(com, ctx, (PortContainerES *) in) == FALSE) {
			return FALSE;
		}
		if (in != NULL) {
			// In ring-buffer mode, it has to return back a container immediately.
			if (bsMode == BS_MODE_PIC_END) {
				if (ctx->state == VIDEO_DEC_STATE_INIT_SEQ) {
					in->reuse = TRUE;
				}
				in->consumed = FALSE;
			} else {
				in->consumed = (in->reuse == FALSE);
			}
		}
	}

	if (ctx->doingReset == TRUE) {
		if (in != NULL) {
			in->reuse = FALSE;
		}
		ctx->startTimeout = 0ULL;
		return doReset(com);
	}

	switch (ctx->state) {
	case VIDEO_DEC_STATE_OPEN_DECODER:
		ret = openDecoder(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = VIDEO_DEC_STATE_INIT_SEQ;
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_DEC_STATE_INIT_SEQ.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case VIDEO_DEC_STATE_INIT_SEQ:
		ret = decodeHeader(com, (PortContainerES *) in, &done);
		if (TRUE == done) {
			ctx->state = VIDEO_DEC_STATE_REGISTER_FB;
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_DEC_STATE_REGISTER_FB.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
			if (taskCtx->vlcBufCallback.on_vlc_buffer_message != NULL) {
				DecInfo *pDecInfo = VPU_HANDLE_TO_DECINFO(ctx->handle);
				hb_u32 vlcBufSize = pDecInfo->vlcBufSize;
				taskCtx->vlcBufCallback.on_vlc_buffer_message(
					taskCtx->vlcUserdata, (hb_s32 *)&vlcBufSize);
				if (vlcBufSize > 0U) {
					pDecInfo->vlcBufSize = vlcBufSize;
				} else {
					VLOG(ERR, "%s[core%02d]%02d Invalid User VLC buffer size %d!\n",
						FILE_TAG, com->coreIdx, com->instIdx, vlcBufSize);
				}
			}
			if ((ret == TRUE) && (taskCtx->chip_id == CHIP_ID_X3E)) {
				if ((ctx->initialInfo.picWidth * ctx->initialInfo.picHeight >
					MAX_X3E_H2645_RESOLUTION) ||
					(ctx->initialInfo.picWidth > MAX_X3E_H2645_WIDTH) ||
					(ctx->initialInfo.picHeight > MAX_X3E_H2645_HEIGHT_ROT)) {
					VLOG(ERR, "%s[core%02d]%02d Invalid decode width(%d) and height(%d). "
						"MAX resolution is %d(%d*%d).\n",
						FILE_TAG, com->coreIdx, com->instIdx, ctx->initialInfo.picWidth,
						ctx->initialInfo.picHeight, MAX_X3E_H2645_RESOLUTION,
						MAX_X3E_H2645_WIDTH, MAX_X3E_H2645_HEIGHT);
					ret = FALSE;
				}
			}
		}
		break;
	case VIDEO_DEC_STATE_REGISTER_FB:
		ret = registerFrameBuffers(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = VIDEO_DEC_STATE_DECODING;
			DisplayDecodedInformation(ctx->handle,
				ctx->decOpenParam.bitstreamFormat, 0, NULL,
				ctx->videoDecConfig.performance, 0);
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_DEC_STATE_DECODING.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case VIDEO_DEC_STATE_DECODING:
		ret = decodeVideo(com, (PortContainerES *) in,
			(PortContainerDisplay *) out);
		break;
	default:
		ret = FALSE;
		break;
	}
	if ((ret == FALSE) || (com->terminate == TRUE)) {
		ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_DECODED_ALL,
			(void *)ctx->handle);
		if (out != NULL) {
			out->reuse = FALSE;
			out->last = TRUE;
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecPrepareDecoder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;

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
	ctx->userDataInputQ = Queue_Create_With_Lock(USERDATA_QUEUE_DEPTH,
		(uint32_t)sizeof(VideoDecUserDataCtx));
	if (ctx->userDataInputQ == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate userdata input queue!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	ctx->userDataUsingQ = Queue_Create_With_Lock(USERDATA_QUEUE_DEPTH,
		(uint32_t)sizeof(VideoDecUserDataCtx));
	if (ctx->userDataUsingQ == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate userdata using queue!\n", FILE_TAG, com->coreIdx, com->instIdx);
		Queue_Destroy(ctx->userDataInputQ);
		ctx->userDataInputQ = NULL;
		return FALSE;
	}
	ctx->userdataQ = Queue_Create_With_Lock(ctx->userdataCacheSize,
		(uint32_t)sizeof(mc_user_data_buffer_t));
	if (ctx->userdataQ == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate userdata queue!\n", FILE_TAG, com->coreIdx, com->instIdx);
		Queue_Destroy(ctx->userDataInputQ);
		Queue_Destroy(ctx->userDataUsingQ);
		ctx->userDataInputQ = ctx->userDataUsingQ = NULL;
		return FALSE;
	}
	if (ctx->productId == PRODUCT_ID_420) {
		ctx->displayQ = Queue_Create_With_Lock(MAX_REG_FRAME,
			(uint32_t)sizeof(VideoDecDisplayInfo));
		if (ctx->displayQ == NULL) {
			Queue_Destroy(ctx->userDataInputQ);
			Queue_Destroy(ctx->userDataUsingQ);
			Queue_Destroy(ctx->userdataQ);
			ctx->userDataInputQ = ctx->userDataUsingQ = ctx->userdataQ =NULL;
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate display queue!\n", FILE_TAG, com->coreIdx, com->instIdx);
			return FALSE;
		}
	}

	*done = TRUE;

	VLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void VideoDecReleaseDecoder(ComponentImpl * com)
{
	// Nothing to do
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecDestroyDecoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	VideoDecIntStatus intStatus;
	BOOL success = TRUE;
	Uint32 timeout = 0;
	Uint32 i = 0;
	DecOutputInfo outputInfo;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (ctx == NULL) {
		return TRUE;
	}
	if (NULL != ctx->handle) {
		LoadBalancerRemoveInstance((uint32_t)ctx->handle->instIndex);

		if ((ctx->productId == PRODUCT_ID_420) && (ctx->stateDoing == TRUE) &&
			(ctx->state == VIDEO_DEC_STATE_DECODING)) {
			do {
				intStatus = handlingInterruptFlag(com);
			} while (intStatus == VIDEO_DEC_INT_STATUS_NONE);
			if (intStatus == VIDEO_DEC_INT_STATUS_DONE) {
				VLOG(INFO, "%s[core%02d]%02d VideoDecDestroyDecoder() : CLEAR REMAIN INTERRUPT\n",
					FILE_TAG, com->coreIdx, com->instIdx);
			}
			VPU_DecGetOutputInfo(ctx->handle, &outputInfo);
		}
		VPU_DecUpdateBitstreamBuffer(ctx->handle, (int32_t)STREAM_END_SET_FLAG, 1);
		while (VPU_DecClose(ctx->handle) == RETCODE_VPU_STILL_RUNNING) {
			do {
				intStatus = handlingInterruptFlag(com);
				if (++timeout >= VPU_STILL_RUNNING_CHECK_TIMEOUT) {
					timeout = 0;
					VLOG(INFO, "%s[core%02d]%02d VPU decoder is still running without interrupt\n",
						FILE_TAG, com->coreIdx, com->instIdx);
					VLOG(INFO, "%s[core%02d]%02d VPU current status: curIn=%d, curOut=%d, totalIn=%d, totalOut=%d.\n",
						FILE_TAG, com->coreIdx, com->instIdx, taskCtx->status.cur_input_buf_cnt,
						taskCtx->status.cur_output_buf_cnt,
						taskCtx->status.total_input_buf_cnt,
						taskCtx->status.total_output_buf_cnt);
					break;
				}
			} while ((ctx->stateDoing == TRUE) && (intStatus == VIDEO_DEC_INT_STATUS_NONE));
			//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
			if (intStatus == VIDEO_DEC_INT_STATUS_TIMEOUT) {
				HandleDecoderError(ctx->handle, ctx->numDecoded, NULL);
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> NO RESPONSE FROM VPU_DecClose()\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
				success = FALSE;
				break;
			} else if (intStatus == VIDEO_DEC_INT_STATUS_DONE) {
				VLOG(INFO, "%s[core%02d]%02d VPU_DecClose() : CLEAR REMAIN INTERRUPT\n",
					FILE_TAG, com->coreIdx, com->instIdx);
				VPU_DecGetOutputInfo(ctx->handle, &outputInfo);
				continue;
			}

			for (i = 0; i < MAX_REG_FRAME; i++) {
				VPU_DecClrDispFlag(ctx->handle, (Int32)i);
			}

			osal_msleep(10);
		}
		ComponentNotifyListeners(com, COMPONENT_EVENT_DEC_CLOSE, NULL);
	}

	if ((ctx->vbUserDataPool.size > 0U) && (ctx->vbUserDataPool.phys_addr != 0U)) {
		vdi_free_dma_memory(ctx->videoDecConfig.coreIdx,
			&ctx->vbUserDataPool, DEC_ETC, ctx->instIdx);
		for (i = 0; i < (Uint32)USERDATA_QUEUE_DEPTH; i++) {
			memset(&ctx->vbUserData[i], 0, sizeof(ctx->vbUserData[i]));
		}
	}

	if (ctx->userDataInputQ != NULL) {
		Queue_Flush(ctx->userDataInputQ);
		Queue_Destroy(ctx->userDataInputQ);
		ctx->userDataInputQ = NULL;
	}
	if (ctx->userDataUsingQ != NULL) {
		Queue_Flush(ctx->userDataUsingQ);
		Queue_Destroy(ctx->userDataUsingQ);
		ctx->userDataUsingQ = NULL;
	}
	if (ctx->userdataQ != NULL) {
		mc_user_data_buffer_t *userdata = NULL;
		while (Queue_Get_Cnt(ctx->userdataQ) > 0U) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			userdata = (mc_user_data_buffer_t *)Queue_Dequeue(ctx->userdataQ);
			freeDecUserData(com, userdata);
		}
		Queue_Destroy(ctx->userdataQ);
		ctx->userdataQ = NULL;
	}
	if (ctx->displayQ != NULL) {
		Queue_Destroy(ctx->displayQ);
	}

	if (ctx->esMap != NULL) {
		osal_free(ctx->esMap);
		ctx->esMap = NULL;
	}

	VPU_DeInit(ctx->decOpenParam.coreIdx);

	VLOG(TRACE, "%s[core%02d]%02d Success to Destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
#if defined(J5) || defined(J6)
	if (ctx->handle != NULL) {
		unmapInAllPhysAddr(ctx);
	}
#endif
	osal_free(ctx);
	com->context = NULL;

	return success;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component VideoDecCreateDecoder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	VideoDecDecoderCtx *ctx;
	Uint32 coreIdx;
	Uint16 *firmware;
	Uint32 firmwareSize;
	RetCode retCode;

	if (componentParam == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	coreIdx = (Uint32)componentParam->videoDecConfig.coreIdx;
	firmware = (Uint16 *) componentParam->bitcode;
	firmwareSize = componentParam->sizeOfBitcodeInWord;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (VideoDecDecoderCtx *) osal_malloc(sizeof(VideoDecDecoderCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate VideoDecDecoderCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset(ctx, 0x00, sizeof(VideoDecDecoderCtx));

	retCode = VPU_InitWithBitcode(coreIdx, firmware, firmwareSize,
				componentParam->fwPath);
	if ((retCode != RETCODE_SUCCESS) && (retCode != RETCODE_CALLED_BEFORE)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_InitiWithBitcode, ret(%08x)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, retCode);
		osal_free(ctx);
		return NULL;
	}

	retCode = PrintVpuProductInfo(coreIdx, &ctx->attr);
	if (retCode == RETCODE_VPU_RESPONSE_TIMEOUT) {
		//MCErrorSet(MC_ERROR_HANGUP);
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to PrintVpuProductInfo()\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		HandleDecoderError(ctx->handle, ctx->numDecoded, NULL);
		VideoDecDestroyDecoder(com);
		return NULL;
	}

	ctx->cyclePerTick = 32768;
	if (TRUE == ctx->attr.supportNewTimer) {
		ctx->cyclePerTick = 256;
	}

	ctx->instIdx = com->instIdx;
	ctx->component = com;
	ctx->userdataCacheSize = 16;
	ctx->decOpenParam = componentParam->decOpenParam;
	ctx->wtlFormat = componentParam->videoDecConfig.wtlFormat;
	ctx->frameNumToStop = (Uint32)componentParam->videoDecConfig.forceOutNum;
	ctx->videoDecConfig = componentParam->videoDecConfig;
	ctx->state = VIDEO_DEC_STATE_OPEN_DECODER;
	ctx->productId = ctx->videoDecConfig.productId;
	ctx->firmware = firmware;
	ctx->firmwareSize = componentParam->sizeOfBitcodeInWord;
	ctx->fwPath = componentParam->fwPath;
	ctx->stateDoing = FALSE;
	ctx->debugLevel = com->debugLevel;

	VLOG(INFO, "%s[core%02d]%02d Component %s bitstream mode: %d PRODUCT ID: %d\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->decOpenParam.bitstreamMode,
		ctx->attr.productId);

	com->context = ctx;
	com->numSinkPortQueue = ctx->videoDecConfig.frameBufCount;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->decOpenParam.debug;

	VLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component) com;
}

static Uint32 VideoDecGetPortContainerSizeDecoder(struct ComponentImpl *com,
					PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	PortContainerES *inPort = (PortContainerES *) data;
	PortContainerDisplay *outPort = (PortContainerDisplay *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (data == NULL) {
		return 0;
	}

	if (in != FALSE) {
		return inPort->size;
	}

	if (outPort->decInfo.indexFrameDisplay < 0) {
		return 0;
	}

	return outPort->decInfo.dispFrame.size;
}

static BOOL VideoDecSignalWaitQueueDecoder(ComponentImpl *com,
				Int32 instIdx, Int32 reason)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	RetCode ret;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	ret = VPU_SignalPollFd((uint32_t)ctx->videoDecConfig.coreIdx, instIdx, reason);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoDecSetComStatusDecoder(ComponentImpl *com, PortContainer *data,
				Int32 instIdx, mc_inter_status_t *status)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *) com->context;
	RetCode ret;
	hb_vpu_status_info_t mc_status = {0, };
	PortContainerDisplay *sinkData = (PortContainerDisplay *) data;
	Uint64 curTime;
	Int64 intervalTime;
	uint32_t tmp;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (status == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL status.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	curTime = osal_gettime_us();
	intervalTime = (int64_t)curTime - (int64_t)ctx->lastFpsUpdateTime;
	if (intervalTime >= ONE_SEC_TO_US) {
		tmp = (uint32_t)((((uint64_t)ctx->numDecoded -
			(uint64_t)ctx->lastNumDecoded) *
			(uint64_t)ONE_SEC_TO_US / (uint64_t)intervalTime) & 0xffffffffU);
		ctx->lastFps = (int32_t)tmp;
		ctx->lastFpsUpdateTime = curTime;
		ctx->lastNumDecoded = ctx->numDecoded;
	}
	mc_status.fps = ctx->lastFps;
	mc_status.inst_idx = (uint32_t)instIdx;
	mc_status.status = *status;
	if (sinkData != NULL) {
		mc_h264_h265_output_frame_info_t *info = &mc_status.frame_info;
		info->decode_result = (hb_s32)sinkData->decInfo.decodingSuccess;
		info->frame_display_index = sinkData->decInfo.indexFrameDisplay;
		info->frame_decoded_index = sinkData->decInfo.indexFrameDecoded;
		info->nalu_type = sinkData->decInfo.nalType;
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
	ret = VPU_SetMCStatus((uint32_t)ctx->videoDecConfig.coreIdx, instIdx, &mc_status);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

static BOOL VideoDecGetPollIntFdDecoder(ComponentImpl *com, Int32 *fd) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *)com->context;
	RetCode ret;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (fd == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL fd ptr.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	ret = VPU_OpenPollFd((uint32_t)ctx->videoDecConfig.coreIdx,
			com->instIdx, (int32_t)VPU_INST_INTERRUPT, fd);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d Fail to get poll intfd(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, ret);
		return FALSE;
	}

	return TRUE;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static BOOL VideoDecIsExecutableDecoder(struct ComponentImpl *com, PortContainer *in,
			PortContainer *out, Int32 *stateDoing) {
	BOOL ret = TRUE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoDecDecoderCtx *ctx = (VideoDecDecoderCtx *)com->context;
	BitStreamMode bsMode;
	QueueStatusInfo qStatus;

	if ((ctx == NULL) || (stateDoing == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	bsMode = ctx->decOpenParam.bitstreamMode;

	if (ctx->state != VIDEO_DEC_STATE_DECODING) {
		return TRUE;
	}

	if (ctx->productId != PRODUCT_ID_420) {
		osal_memset(&qStatus, 0x00, sizeof(QueueStatusInfo));
		VPU_DecGiveCommand(ctx->handle, DEC_GET_QUEUE_STATUS, &qStatus);
		if (COMMAND_QUEUE_DEPTH == qStatus.instanceQueueCount) {
			/* when report emptyInterrupt, cannot block here. need update bs */
			ret = ((bsMode == BS_MODE_INTERRUPT && ctx->emptyInterrupt == TRUE))? TRUE:FALSE;
		}
		if ((out == NULL) || ((in == NULL) && (bsMode == BS_MODE_PIC_END))) {
			ret = FALSE;
		}
	} else {
		if (bsMode == BS_MODE_PIC_END) {
			if ((ctx->stateDoing == TRUE) || (in == NULL) || (out == NULL)) {
				ret = FALSE;
			}
		} else {
			if (out == NULL) {
				ret = FALSE;
			}
		}
	}
	*stateDoing = ctx->stateDoing ? 1 : 0;

	return ret;
}

ComponentImpl waveDecoderComponentImpl = {
	"video_decoder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerDisplay),
	VIDEO_DEC_DECODER_DEFAULT_SINK_PORT_NUM,
	VideoDecCreateDecoder,
	VideoDecGetParamDecoder,
	VideoDecSetParamDecoder,
	VideoDecPrepareDecoder,
	VideoDecExecuteDecoder,
	VideoDecReleaseDecoder,
	VideoDecDestroyDecoder,
	NULL,
	NULL,
	VideoDecGetPortContainerSizeDecoder,
	VideoDecSignalWaitQueueDecoder,
	NULL,
	VideoDecSetComStatusDecoder,
	VideoDecGetPollIntFdDecoder,
	VideoDecIsExecutableDecoder,
};
