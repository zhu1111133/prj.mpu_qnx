/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include "hb_media_error.h"
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"
#include "misc/debug.h"
#include "misc/header_struct.h"
#include "misc/pbu.h"

#define FILE_TAG "[VideoEncoder]"
#define VIDEO_ENC_ENCODER_DEFAULT_SINK_PORT_NUM 5

#define START_CODE 0x00010000 // start_code_prefix_one_3bytes
#define MAX_SCALING_LIST_SIZE 0x1000
#define MAX_USERDATA_SIZE 0x420

typedef enum {
	VIDEO_ENC_INT_STATUS_NONE,	// Interrupt not asserted yet
	VIDEO_ENC_INT_STATUS_FULL,	// Need more buffer
	VIDEO_ENC_INT_STATUS_DONE,	// Interrupt asserted
	VIDEO_ENC_INT_STATUS_LOW_LATENCY,
	VIDEO_ENC_INT_STATUS_TIMEOUT,	// Interrupt not asserted during given time.
	VIDEO_ENC_INT_STATUS_SRC_RELEASED,
	VIDEO_ENC_INT_STATUS_SLICE,	// Slice interrupt
} VideoEncIntStatus;

typedef enum {
	VIDEO_ENCODER_STATE_OPEN,
	VIDEO_ENCODER_STATE_INIT_SEQ,
	VIDEO_ENCODER_STATE_REGISTER_FB,
	VIDEO_ENCODER_STATE_ENCODE_HEADER,
	VIDEO_ENCODER_STATE_ENCODING,
} VideoEncEncoderState;

#define MAXMAPENCNUM 32
typedef struct {
	hb_vpu_ion_phys_map_t addr[3];
	BOOL hasMap;
	Int32 refCnt;
} MapEnc;

typedef struct {
	EncHandle handle;
	Int32 instIdx;
	ComponentImpl *component;
	VideoEncConfig videoEncConfig;
	EncOpenParam encOpenParam;
	ParamEncNeedFrameBufferNum fbCount;
	Int32 fbCountValid;
	Uint32 frameIdx;
	vpu_buffer_t vbCustomLambda;
	vpu_buffer_t vbScalingList;
	Uint32 customLambda[NUM_CUSTOM_LAMBDA];
	UserScalingList scalingList;
	vpu_buffer_t vbPrefixSeiNal[MAX_EXTERNAL_USER_DATA];
	mc_external_user_data_info_t *vbPrefixSeiNalInfo[MAX_REG_FRAME];
	Queue *seiNALQ;
	Uint32 seiNALIndex; // for circle using buffer
	vpu_buffer_t vbSuffixSeiNal[MAX_REG_FRAME];
	vpu_buffer_t vbHrdRbsp;
	vpu_buffer_t vbVuiRbsp;
	// TODO need to check this, shouled use array? (encoding B frame may access
	// the map at the same time)
	vpu_buffer_t vbCustomMap;
	vpu_buffer_t vbRoiImportantLevel;
	VideoEncEncoderState state;
	BOOL stateDoing;
	EncInitialInfo initialInfo;
	Queue *encOutQ;
	EncParam encParam;
	Int32 *encodedSrcFrmIdxArr;
	ParamEncBitstreamBuffer bsBuf;
	BOOL fullInterrupt;
	Uint32 changedCount;
	Uint64 startTimeout;
	EncSubFrameSyncConfig subFrameSyncCfg;
	Uint32 cyclePerTick;
	EncChangeParam changeParam;
	BOOL prevMapReuse;
	Uint64 *ptsMap;
#ifdef SUPPORT_TESTCASE_CQ_16
	BOOL firstQueueFullFlag;
#endif
	ProductId productID;
	RetCode errCode;
	FrameBuffer *srcFb;
	FrameBufferAllocInfo srcFbAllocInfo;
	BOOL headerFinished;
	Uint32 longtermFlag[MAX_REG_FRAME];
	VideoEncIntStatus curIntStatus;
	PhysicalAddress slicePaWrPtr;
	vpu_buffer_t sliceBuffer;
	Int32 sliceBufTrigger;
	Int32 lastFps;
	Uint64 lastFpsUpdateTime;
	Uint32 lastNumEncoded;
	Uint32 numEncoded;	/*!<< The number of encoded frames */
	Uint32 numReadyEncode;	/**< The number of queued frames */
	Uint16 *firmware;
	Uint32 firmwareSize;
	char * fwPath;
	MapEnc mapEnc[MAXMAPENCNUM];
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	BOOL wait_cmd_intr_long;
#endif
} VideoEncEncoderCtx;

typedef struct H2645RawSEIUserDataUnregistered {
	uint8_t uuid_iso_iec_11578[16];
} H2645RawSEIUserDataUnregistered;

typedef struct H2645RawSEIPayload {
	uint32_t payload_type;
	uint32_t payload_size;
	union {
		H2645RawSEIUserDataUnregistered user_data_unregistered;
	} payload;
} H2645RawSEIPayload;

typedef struct H264RawSEI {
	uint32_t start_code;
	uint8_t nal_unit_header;

	H2645RawSEIPayload payload;
} H264RawSEI;

typedef struct H2645RawSEI {
	uint32_t start_code;
	uint16_t nal_unit_header;

	H2645RawSEIPayload payload;
} H2645RawSEI;

static BOOL writeUserVuiRbsp(VideoEncEncoderCtx * ctx);

static inline Int32 isDigit(char c)
{
	return (c >= '0' && c <= '9') ? 1 : 0;
}

static inline char toLower(char c)
{
	uint8_t tmp = (uint8_t)c;
	if (tmp >= (uint8_t)'A' && tmp <= (uint8_t)'Z')
		tmp ^= 0x20U;

	return (char)tmp;
}

static inline Int32 isXDigit(char c)
{
	c = toLower(c);

	return (isDigit(c) != 0 || (c >= 'a' && c <= 'f')) ? 1 : 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL addRawSEI(VideoEncEncoderCtx * ctx,
				mc_external_user_data_info_t *info, Int32 idx, Int32 *outlen)
{
	char c;
	Uint32 i = 0, v, j = 0;
	Uint32 uuidSize = 16;
	H2645RawSEI sei;
	H2645RawSEIUserDataUnregistered *udu =
		&sei.payload.payload.user_data_unregistered;
	ComponentImpl *com = (ComponentImpl *)ctx->component;

	if ((idx < 0) || (idx >= MAX_EXTERNAL_USER_DATA)) {
		VLOG(ERR, "%s[core%02d]%02d Fail to add sei data!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}


	osal_memset(&sei, 0x00, sizeof(sei));
	*outlen = 0;
	if (ctx->videoEncConfig.stdMode == STD_AVC) {
		sei.start_code = START_CODE;
		sei.nal_unit_header = (uint16_t)MC_H264_NALU_TYPE_SEI;
		sei.payload.payload_type = (uint32_t)USER_DATA_UNREGISTERED;
	} else if (ctx->videoEncConfig.stdMode == STD_HEVC) {
		sei.start_code = START_CODE;
		sei.nal_unit_header = ((uint32_t)MC_H265_NALU_TYPE_SEI << 1U) | (0x01U << 8U);
		sei.payload.payload_type = (uint32_t)USER_DATA_UNREGISTERED;
	} else {
		VLOG(ERR, "%s[core%02d]%02d Fail to add sei data for unsupported codec id %d!\n",
			FILE_TAG, com->coreIdx, com->instIdx, ctx->videoEncConfig.stdMode);
		return FALSE;
	}
	for (i = 0; j < 32U && (info->virt_addr[i] != 0U); i++) {
		c = (char)info->virt_addr[i];
		if (c == '-') {
			continue;
		} else if (isXDigit(c)) {
			c = toLower(c);
			v = (c <= '9' ? (uint32_t)c - (uint32_t)'0' :
				(uint32_t)c - (uint32_t)'a' + 10U);
		} else {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid user UUID: must be \"UUID+string\".\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			return FALSE;
		}
		if (j & 1U) {
			udu->uuid_iso_iec_11578[j / 2U] |= (uint8_t)(v & 0xffU);
		} else {
			udu->uuid_iso_iec_11578[j / 2U] = (uint8_t)((v << 4) & 0xffU);
		}
		++j;
	}
	if ((j == 32U) && (info->virt_addr[i] == (uint8_t)'+')) {
		uint8_t terminal = 0x80; // Add rbsp trailing bits
		uint8_t header[7];
		Uint32 count;
		uint8_t userdatas[MAX_USERDATA_SIZE];
		uint32_t userdatas_len = 0;
		sei.payload.payload_size = uuidSize + info->size - i - 1U;
		if (ctx->videoEncConfig.stdMode == STD_AVC) {
			header[0] = (uint8_t)(sei.start_code & 0xffU);
			header[1] = (uint8_t)((sei.start_code >> 8) & 0xffU);
			header[2] = (uint8_t)((sei.start_code >> 16) & 0xffU);
			header[3] = (uint8_t)(sei.nal_unit_header & 0xffU);
			header[4] = (uint8_t)(sei.payload.payload_type & 0xffU);
			header[5] = (uint8_t)(sei.payload.payload_size & 0xffU);
			count = 6;
		} else {
			header[0] = (uint8_t)(sei.start_code & 0xffU);
			header[1] = (uint8_t)((sei.start_code >> 8) & 0xffU);
			header[2] = (uint8_t)((sei.start_code >> 16) & 0xffU);
			header[3] = (uint8_t)(sei.nal_unit_header & 0xffU);
			header[4] = (uint8_t)((sei.nal_unit_header >> 8) & 0xffU);
			header[5] = (uint8_t)(sei.payload.payload_type & 0xffU);
			header[6] = (uint8_t)(sei.payload.payload_size & 0xffU);
			count = 7;
		}

		memcpy(&userdatas[userdatas_len], header, count);
		userdatas_len += count;
		memcpy(&userdatas[userdatas_len], sei.payload.payload.user_data_unregistered.uuid_iso_iec_11578, (size_t)uuidSize);
		userdatas_len += uuidSize;
		memcpy(&userdatas[userdatas_len], (Uint8 *)(&info->virt_addr[i + 1U]),
			(size_t)info->size - (size_t)i - (size_t)1);
		userdatas_len += info->size - i -1U;
		memcpy(&userdatas[userdatas_len], &terminal, 1);
		userdatas_len += 1U;
		vdi_write_memory(ctx->videoEncConfig.coreIdx, ctx->vbPrefixSeiNal[idx].phys_addr,
		 	userdatas, (int32_t)userdatas_len, (int32_t)VDI_128BIT_BIG_ENDIAN);
		*outlen = (int32_t)userdatas_len;
	} else {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid user data: must be \"UUID+string\".\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	return TRUE;
}

static BOOL findEsBuffer(VideoEncEncoderCtx * ctx, PhysicalAddress addr,
				vpu_buffer_t * bs)
{
	Uint32 i;

	for (i = 0; i < ctx->bsBuf.num; i++) {
		if (addr == ctx->bsBuf.bs[i].iova) {
			*bs = ctx->bsBuf.bs[i];
			return TRUE;
		}
	}

	return FALSE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL setSeiNALData(VideoEncEncoderCtx * ctx,
				mc_external_user_data_info_t * params) {
	Uint32 i, idx, num;
	Uint32 outlen;
	HevcSEIDataEnc seiDataEnc;
	mc_external_user_data_info_t *info;
	ComponentImpl *com;

	if ((ctx == NULL) || (params == NULL)) {
		VLOG(ERR, "%s Fail to set sei data!\n", FILE_TAG);
		return FALSE;
	}

	com = (ComponentImpl *)ctx->component;
	if (Queue_IsFull(ctx->seiNALQ) == TRUE) {
		VLOG(ERR, "%s[core%02d]%02d User data buffer is full!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}

	num = (Uint32)(sizeof(ctx->vbPrefixSeiNal)/sizeof(ctx->vbPrefixSeiNal[0]));
	info = ctx->videoEncConfig.external_user_data;

	for (i=0; i < num; i++) {
		idx = (i + ctx->seiNALIndex) % num;
		if (info[idx].user_data_valid == FALSE) {
			osal_memset(&seiDataEnc, 0x00, sizeof(HevcSEIDataEnc));
			if (addRawSEI(ctx, params, (Int32)idx, (Int32 *)&outlen) == TRUE) {
				info[idx].user_data_valid = TRUE;
				info[idx].virt_addr = params->virt_addr;
				info[idx].size = params->size;
				seiDataEnc.prefixSeiNalEnable = 1;
				seiDataEnc.prefixSeiNalAddr =
					ctx->vbPrefixSeiNal[idx].iova;
				seiDataEnc.prefixSeiDataSize = outlen;
				seiDataEnc.prefixSeiDataIndex = idx;
				Queue_Enqueue(ctx->seiNALQ, &seiDataEnc);
				ctx->seiNALIndex = (idx+1U)%num;
			} else {
				return FALSE;
			}
			break;
		 }
	}
	if (i == num) {
		VLOG(ERR, "%s[core%02d]%02d User data cache(%d) is full!\n", FILE_TAG, com->coreIdx, com->instIdx, num);
		return FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL SetRoiMapBuf(VideoEncEncoderCtx * ctx, Uint8 * mapVirtAddr, Int32 mapSize,
				Int32 forceUpdate) {
	Uint8 *mapVir = NULL;
	Uint32 count = 0;
	BOOL retVal = FALSE;
	Uint8 *ctuQpMapBuf = NULL;
	Int32 i;
	Uint32 ctuQpMapCount = 0, roiNum = 0, x, y, mapStride, roiDeltaQp;
	mc_video_roi_params_ex_t *tmp_params = NULL;
	Uint32 roiMode = ROI_CTU_DISABE_MODE;
	roiDeltaQp = ROI_CTU_DEFAULT_DELTA_QP;
	mc_video_rate_control_mode_t rcMode = ctx->videoEncConfig.rc_params.mode;
	BOOL mapDataValid = (mapVirtAddr != NULL) && (mapSize > 0) ? TRUE : FALSE;
	ComponentImpl *com = (ComponentImpl *)ctx->component;

	if ((rcMode == MC_AV_RC_MODE_H264QPMAP) ||
		(rcMode == MC_AV_RC_MODE_H265QPMAP) ||
		(ctx->videoEncConfig.roi_params.roi_enable != 0U) ||
		((ctx->productID == PRODUCT_ID_420) &&
		(ctx->videoEncConfig.roi_mode != ROI_CTU_DISABE_MODE) &&
		(ctx->videoEncConfig.roi_ex_mode != ROI_CTU_DISABE_MODE)) ||
		(forceUpdate != 0)) {
		ctx->encParam.customMapOpt.customRoiMapEnable = 1;
		mapVir = mapVirtAddr;
		count = (uint32_t)mapSize;
		roiMode = ctx->videoEncConfig.roi_mode;
		if (ctx->videoEncConfig.roi_params.roi_enable) {
			if (mapDataValid == FALSE) {
				mapVir = ctx->videoEncConfig.roi_params.roi_map_array;
				count = ctx->videoEncConfig.roi_params.roi_map_array_count;
			}
			roiMode = ROI_CTU_ROI_QP_MODE;
		} else if ((ctx->productID == PRODUCT_ID_420) &&
			(ctx->videoEncConfig.roi_mode != ROI_CTU_DISABE_MODE) &&
			(ctx->videoEncConfig.roi_ex_mode != ROI_CTU_DISABE_MODE)) {
			if (mapDataValid != TRUE) {
				mapStride = VPU_ALIGN64((uint32_t)ctx->videoEncConfig.picWidth) >> 6;
				ctuQpMapCount = mapStride *
					(VPU_ALIGN64((Uint32)ctx->videoEncConfig.picHeight) >> 6);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				ctuQpMapBuf = (Uint8 *)osal_malloc(ctuQpMapCount * sizeof(Uint8));
				if (ctuQpMapBuf == NULL) {
					VLOG(ERR, "%s[core%02d]%02d Fail to alloc CTU QP map buf.\n", FILE_TAG, com->coreIdx, com->instIdx);
					return FALSE;
				}
				osal_memset(ctuQpMapBuf, 0x00, ctuQpMapCount);
				for (i = (int32_t)MAX_ROI_NUMBER - 1; i >= 0; i--) {
					tmp_params = &ctx->videoEncConfig.roi_params_ex[i];
					if (tmp_params->roi_enable) {
						roiNum++;
						for (y = tmp_params->crop_rect.y_pos; y <
							(tmp_params->crop_rect.y_pos +
							tmp_params->crop_rect.height); y++) {
							for (x = tmp_params->crop_rect.x_pos; x <
								(tmp_params->crop_rect.x_pos +
								tmp_params->crop_rect.width); x++) {
								ctuQpMapBuf[y * mapStride + x] =
									tmp_params->roi_val;
							}
						}
						roiDeltaQp = tmp_params->roi_delta_qp;
					}
				}
				mapVir = ctuQpMapBuf;
				count = ctuQpMapCount;
			}
		} else if ((rcMode == MC_AV_RC_MODE_H264QPMAP) ||
			(rcMode == MC_AV_RC_MODE_H265QPMAP)) {
			if (mapDataValid != TRUE) {
				mapVir = (rcMode == MC_AV_RC_MODE_H264QPMAP)
					? ctx->videoEncConfig.rc_params.h264_qpmap_params.qp_map_array
					: ctx->videoEncConfig.rc_params.h265_qpmap_params.qp_map_array;
				count = (rcMode == MC_AV_RC_MODE_H264QPMAP)
					? ctx->videoEncConfig.rc_params.h264_qpmap_params.qp_map_array_count
					: ctx->videoEncConfig.rc_params.h265_qpmap_params.qp_map_array_count;
			}
			roiMode = ROI_CTU_ROI_QP_MODE;
		} else {
			VLOG(ERR, "%s[core%02d]%02d Invalid rcMode.\n", FILE_TAG, com->coreIdx, com->instIdx);
		}

		if (ctx->productID == PRODUCT_ID_420) {
			retVal = SetRoiMap(ctx->videoEncConfig.coreIdx, &ctx->videoEncConfig,
			&ctx->encOpenParam, &ctx->encParam, ctx->videoEncConfig.picWidth,
			ctx->videoEncConfig.picHeight, &ctx->vbCustomMap, mapVir,
			(int32_t)count, (int32_t)roiDeltaQp, (int32_t)roiMode) != 0 ? TRUE : FALSE;
			VLOG(INFO, "%s[core%02d]%02d Finish ROI map parameters setting(mapVir=%p, count=%d, "
				"roiDeltaQp=%d, roiMode=%d), retVal=%d.\n",
				FILE_TAG, com->coreIdx, com->instIdx,
				mapVir, count, roiDeltaQp, roiMode, retVal);
			if (ctuQpMapBuf != NULL) {
				osal_free(ctuQpMapBuf);
			}
		} else {
			retVal = SetMapData(ctx->videoEncConfig.coreIdx, &ctx->videoEncConfig,
				&ctx->encOpenParam, &ctx->encParam, ctx->videoEncConfig.picWidth,
				ctx->videoEncConfig.picHeight, &ctx->vbCustomMap,
				mapVir, (int32_t)count) != FALSE ? TRUE : FALSE;
		}
		if (retVal) {
			ctx->prevMapReuse = TRUE;
		}
	}

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void setEncPicParam(ComponentImpl * com, PortContainerYuv * in,
				EncParam * encParam)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	VideoEncConfig *videoEncConfig = &ctx->videoEncConfig;
	Uint32 frameIdx = ctx->frameIdx;
	Uint32 srcFbWidth = VPU_ALIGN8((Uint32)ctx->encOpenParam.picWidth);
	Uint32 srcFbHeight = VPU_ALIGN8((Uint32)ctx->encOpenParam.picHeight);
	ProductId productId;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vpu_buffer_t *buf = (vpu_buffer_t *) Queue_Peek(ctx->encOutQ);
	HevcSEIDataEnc *seiDataEnc;
	Uint32 i, num;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	productId = VPU_GetProductId(ctx->encOpenParam.coreIdx);

	//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
	encParam->picStreamBufferAddr = buf->iova;
	encParam->picStreamBufferSize = (Int32)buf->size;
	encParam->srcIdx = in->srcFbIndex;
	encParam->srcEndFlag = in->last ? 1 : 0;
	encParam->sourceFrame = &in->fb;
	encParam->sourceFrame->sourceLBurstEn = 0;
	encParam->pts = in->pts;
	if ((videoEncConfig->ref_mode.use_longterm != 0U) &&
		(videoEncConfig->ref_mode.longterm_pic_using_period > 0U) &&
		(videoEncConfig->ref_mode.longterm_pic_period > 0U)) {
		encParam->useCurSrcAsLongtermPic =
			(frameIdx % videoEncConfig->ref_mode.longterm_pic_period) ==
			0U ? 1U : 0U;
		encParam->useLongtermRef = (frameIdx %
			videoEncConfig->ref_mode.longterm_pic_using_period) ==
			0U ? 1U : 0U;
	} else {
		encParam->useCurSrcAsLongtermPic = 0;
		encParam->useLongtermRef = 0;
	}
	if ((encParam->srcIdx >= 0) && ((Uint32)encParam->srcIdx < MAX_REG_FRAME)) {
		ctx->longtermFlag[encParam->srcIdx] = (encParam->useLongtermRef << 1) |
			(encParam->useCurSrcAsLongtermPic);
	}
	if ((videoEncConfig->skip_pic.skip_pic_enable != 0U) &&
		(videoEncConfig->skip_pic.src_idx == in->srcFbIndex)) {
		encParam->skipPicture = 1;
		videoEncConfig->skip_pic.skip_pic_enable = 0;
		if (ctx->productID == PRODUCT_ID_420) {
			EncInfo *pEncInfo;
			EncOpenParam *pOpenParam;
			EncWaveParam *pParam;

			pEncInfo = &ctx->handle->CodecInfo->encInfo;
			pOpenParam = &pEncInfo->openParam;
			pParam = &pOpenParam->EncStdParam.waveParam;
			// TODO(lei.zhu) How to handle the changed intra period
			if ((int32_t)ctx->frameIdx % pParam->intraPeriod == 0) {
				VLOG(ERR, "%s IDR frame can't be skipped!\n", FILE_TAG);
				encParam->skipPicture = 0;
			}
		}
	} else {
		encParam->skipPicture = 0;
	}
	encParam->forceAllCtuCoefDropEnable = 0;

#ifdef SUPPORT_RESET_GOP_INTRA_PERIOD
	if (ctx->productID == PRODUCT_ID_420) {
		encParam->gopReset			= 0;
		encParam->intraPeriodReset	= 0;
	}
#endif

	encParam->forcePicQpEnable = 0;
	encParam->forcePicQpI = 0;
	encParam->forcePicQpP = 0;
	encParam->forcePicQpB = 0;

	encParam->forcePicTypeEnable =
		(Int32)videoEncConfig->force_pic_type.force_pic_type_enable;
	if (encParam->forcePicTypeEnable) {
		encParam->forcePicType =
			(Int32)videoEncConfig->force_pic_type.force_pic_type;
	}
	videoEncConfig->force_pic_type.force_pic_type_enable = 0;
	if ((encParam->forcePicTypeEnable == 0) &&
		(videoEncConfig->forceIdrPicIdx == frameIdx) && (frameIdx != 0U)) {
		encParam->forcePicTypeEnable = 1;
		encParam->forcePicType = 3;	// IDR
	}

	// FW will encode header data implicitly when changing the header syntaxes
	encParam->codeOption.implicitHeaderEncode =
		(ctx->videoEncConfig.explicit_header == 0 || ctx->headerFinished == TRUE) ? 1 : 0;
	if (encParam->codeOption.implicitHeaderEncode == 0) {
		encParam->codeOption.encodeVCL = 1;
		encParam->codeOption.encodePPS = 1;
		encParam->codeOption.encodeSPS = 1;
		encParam->codeOption.encodeVPS = 1;
		ctx->headerFinished = TRUE;
	} else {
		encParam->codeOption.encodeVCL = 0;
		encParam->codeOption.encodePPS = 0;
		encParam->codeOption.encodeSPS = 0;
		encParam->codeOption.encodeVPS = 0;
		encParam->codeOption.encodeAUD = 0;
		encParam->codeOption.encodeEOS = 0;
		encParam->codeOption.encodeEOB = 0;
		encParam->codeOption.encodeVUI = 0;
		encParam->codeOption.encodeFiller = 0;
	}
	ctx->videoEncConfig.explicit_header = 0;

	encParam->codeOption.encodeAUD = videoEncConfig->encAUD;
	if (frameIdx ==
		((uint32_t)videoEncConfig->start_info.video_enc_startup_params.receive_frame_number - 1U)) { // last frame
		encParam->codeOption.encodeEOS = videoEncConfig->encEOS;
		encParam->codeOption.encodeEOB = videoEncConfig->encEOB;
	} else {
		encParam->codeOption.encodeEOS = 0;
		encParam->codeOption.encodeEOB = 0;
	}
	// set custom map param
	if (productId != PRODUCT_ID_521) {
		encParam->customMapOpt.roiAvgQp = (Int32)videoEncConfig->roi_avg_qp;
	}

	encParam->customMapOpt.customLambdaMapEnable =
		(Int32)videoEncConfig->lambda_map_enable;
	encParam->customMapOpt.customModeMapEnable =
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		(Int32)(videoEncConfig->mode_map_flag & 0x1U);
	encParam->customMapOpt.customCoefDropEnable =
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		(Int32)((videoEncConfig->mode_map_flag & 0x2U) >> 1U);
	switch (videoEncConfig->rc_params.mode) {
	case MC_AV_RC_MODE_H264CBR:
		if (videoEncConfig->rc_params.h264_cbr_params.qp_map_enable) {
			encParam->customMapOpt.customRoiMapEnable = 1;
		}
		break;
	case MC_AV_RC_MODE_H264VBR:
		if (videoEncConfig->rc_params.h264_vbr_params.qp_map_enable) {
			encParam->customMapOpt.customRoiMapEnable = 1;
		}
		break;
	case MC_AV_RC_MODE_H264AVBR:
		if (videoEncConfig->rc_params.h264_avbr_params.qp_map_enable) {
			encParam->customMapOpt.customRoiMapEnable = 1;
		}
		break;
	case MC_AV_RC_MODE_H264QPMAP:
		// don't set again if map has been set.
		if (ctx->prevMapReuse == FALSE)
			encParam->customMapOpt.customRoiMapEnable = 1;
		break;
	case MC_AV_RC_MODE_H264FIXQP:
		encParam->forcePicQpEnable = 1;
		encParam->forcePicQpI =
			(Int32)videoEncConfig->rc_params.h264_fixqp_params.force_qp_I;
		encParam->forcePicQpP =
			(Int32)videoEncConfig->rc_params.h264_fixqp_params.force_qp_P;
		encParam->forcePicQpB =
			(Int32)videoEncConfig->rc_params.h264_fixqp_params.force_qp_B;
		encParam->customMapOpt.customRoiMapEnable = 0;
		break;
	case MC_AV_RC_MODE_H265CBR:
		if (videoEncConfig->rc_params.h265_cbr_params.qp_map_enable) {
			encParam->customMapOpt.customRoiMapEnable = 1;
		}
		break;
	case MC_AV_RC_MODE_H265VBR:
		if (videoEncConfig->rc_params.h265_vbr_params.qp_map_enable) {
			encParam->customMapOpt.customRoiMapEnable = 1;
		}
		break;
	case MC_AV_RC_MODE_H265AVBR:
		if (videoEncConfig->rc_params.h265_avbr_params.qp_map_enable) {
			encParam->customMapOpt.customRoiMapEnable = 1;
		}
		break;
	case MC_AV_RC_MODE_H265QPMAP:
		// don't set again if map has been set.
		if (ctx->prevMapReuse == FALSE)
			encParam->customMapOpt.customRoiMapEnable = 1;
		break;
	case MC_AV_RC_MODE_H265FIXQP:
		encParam->forcePicQpEnable = 1;
		encParam->forcePicQpI =
			(Int32)videoEncConfig->rc_params.h265_fixqp_params.force_qp_I;
		encParam->forcePicQpP =
			(Int32)videoEncConfig->rc_params.h265_fixqp_params.force_qp_P;
		encParam->forcePicQpB =
			(Int32)videoEncConfig->rc_params.h265_fixqp_params.force_qp_B;
		encParam->customMapOpt.customRoiMapEnable = 0;
		break;
	default:
		encParam->customMapOpt.customRoiMapEnable = 0;
		break;
	}

	if (ctx->prevMapReuse == FALSE && (videoEncConfig->roi_params.roi_enable != 0U ||
		videoEncConfig->roi_ex_mode != ROI_CTU_DISABE_MODE)) {
		encParam->customMapOpt.customRoiMapEnable = 1;
	}
	if ((encParam->customMapOpt.customRoiMapEnable != 0) &&
		((in->mapVirtAddr == NULL) || (in->mapSize <= 0))) {
		// Try to update qp map address. only for wave521
		if (ctx->productID == PRODUCT_ID_521) {
			if (videoEncConfig->roi_params.roi_enable) {
				in->mapVirtAddr = videoEncConfig->roi_params.roi_map_array;
				in->mapSize = (int32_t)videoEncConfig->roi_params.roi_map_array_count;
			} else {
				in->mapVirtAddr = (videoEncConfig->rc_params.mode
					== MC_AV_RC_MODE_H264QPMAP)
					? videoEncConfig->rc_params.h264_qpmap_params.qp_map_array
					: videoEncConfig->rc_params.h265_qpmap_params.qp_map_array;
				in->mapSize = (videoEncConfig->rc_params.mode
					== MC_AV_RC_MODE_H264QPMAP)
					? (int32_t)videoEncConfig->rc_params.h264_qpmap_params.qp_map_array_count
					: (int32_t)videoEncConfig->rc_params.h265_qpmap_params.qp_map_array_count;
			}
		}
	} else {
		ctx->prevMapReuse = FALSE;
	}
	if (ctx->prevMapReuse == FALSE) {
		if (ctx->productID == PRODUCT_ID_420) {
			if (encParam->customMapOpt.customRoiMapEnable) {
				VLOG(INFO, "%s[core%02d]%02d Set ROI map parameters.\n", FILE_TAG, com->coreIdx, com->instIdx);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				SetRoiMapBuf(ctx, in->mapVirtAddr, in->mapSize, 1);
			}
		} else {
			// packaging roi/lambda/mode data to custom map buffer.
			if ((encParam->customMapOpt.customRoiMapEnable != 0) ||
				(encParam->customMapOpt.customLambdaMapEnable != 0) ||
				(encParam->customMapOpt.customModeMapEnable != 0) ||
				(encParam->customMapOpt.customCoefDropEnable != 0)) {
				BOOL retVal = SetMapData(videoEncConfig->coreIdx, videoEncConfig,
						&ctx->encOpenParam, encParam, (Int32)srcFbWidth,
						(Int32)srcFbHeight, &ctx->vbCustomMap,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						(Uint8 *) in->mapVirtAddr, in->mapSize);
				if (retVal) {
					ctx->prevMapReuse = TRUE;
				}
			}
		}
		// host should set proper value.
		// set weighted prediction param.
		if ((videoEncConfig->wp_param_flag & 0x1U)) {
			char lineStr[256] = { 0, };
			Uint32 meanY = 0, meanCb = 0, meanCr = 0, sigmaY = 0, sigmaCb = 0, sigmaCr = 0;
			Uint32 maxMean =
				(ctx->encOpenParam.bitstreamFormat ==
				STD_AVC) ? (uint32_t)0xffff : (((uint32_t)1U <<
				(uint32_t)ctx->encOpenParam.EncStdParam.waveParam.internalBitDepth) - 1U);
			Uint32 maxSigma =
				(ctx->encOpenParam.bitstreamFormat ==
				STD_AVC) ? (uint32_t)0xffff : (((uint32_t)1U <<
				((Uint32)ctx->encOpenParam.EncStdParam.waveParam.internalBitDepth +
				6U)) - 1U);
			if (NULL != fgets(lineStr, 256, videoEncConfig->wp_param_file)) {
				(void)sscanf(lineStr, "%d %d %d %d %d %d\n", &meanY, &meanCb,
					&meanCr, &sigmaY, &sigmaCb, &sigmaCr);
			}

			meanY = MAX(MIN(maxMean, meanY), 0U);
			meanCb = MAX(MIN(maxMean, meanCb), 0U);
			meanCr = MAX(MIN(maxMean, meanCr), 0U);
			sigmaY = MAX(MIN(maxSigma, sigmaY), 0U);
			sigmaCb = MAX(MIN(maxSigma, sigmaCb), 0U);
			sigmaCr = MAX(MIN(maxSigma, sigmaCr), 0U);

			// set weighted prediction param.
			encParam->wpPixSigmaY = sigmaY;
			encParam->wpPixSigmaCb = sigmaCb;
			encParam->wpPixSigmaCr = sigmaCr;
			encParam->wpPixMeanY = meanY;
			encParam->wpPixMeanCb = meanCb;
			encParam->wpPixMeanCr = meanCr;
		}
	}

	if (videoEncConfig->roi_avg_qp != 0U) {
		if (videoEncConfig->productId == PRODUCT_ID_420) {
			encParam->ctuOptParam.roiDeltaQp = (Int32)videoEncConfig->roi_avg_qp;
		} else {
			encParam->customMapOpt.roiAvgQp = (Int32)videoEncConfig->roi_avg_qp;
		}
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	seiDataEnc = (HevcSEIDataEnc *)Queue_Dequeue(ctx->seiNALQ);
	if (seiDataEnc != NULL) {
		VPU_EncGiveCommand(ctx->handle, ENC_SET_SEI_NAL_DATA,
			seiDataEnc);
		num = (Uint32)(sizeof(ctx->vbPrefixSeiNal)/sizeof(ctx->vbPrefixSeiNal[0]));
		i = seiDataEnc->prefixSeiDataIndex;
		if ((i < num) && (encParam->srcIdx >= 0) && ((Uint32)encParam->srcIdx < MAX_REG_FRAME)) {
			ctx->vbPrefixSeiNalInfo[encParam->srcIdx] =
				&ctx->videoEncConfig.external_user_data[i];
		}
	} else {
		HevcSEIDataEnc tmpSeiData;
		osal_memset(&tmpSeiData, 0x00, sizeof(HevcSEIDataEnc));
		VPU_EncGiveCommand(ctx->handle, ENC_SET_SEI_NAL_DATA,
			&tmpSeiData);
		if ((encParam->srcIdx >= 0) && ((Uint32)encParam->srcIdx < MAX_REG_FRAME)) {
			ctx->vbPrefixSeiNalInfo[encParam->srcIdx] = NULL;
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL registerFrameBuffers(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	FrameBuffer *pReconFb = NULL;
	FrameBuffer *pSrcFb = NULL;
	FrameBufferAllocInfo srcFbAllocInfo;
	Int32 reconFbStride = 0;
	Int32 reconFbHeight = 0;
	ParamEncFrameBuffer paramFb;
	RetCode result;
	CNMComponentParamRet ret;
	BOOL success;
	EncInfo *pEncInfo = VPU_HANDLE_TO_ENCINFO(ctx->handle);
	TiledMapType mapType;

	ctx->stateDoing = TRUE;
	ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
			GET_PARAM_YUVFEEDER_FRAME_BUF,
			(void *)&paramFb);
	if (ComponentParamReturnTest(ret, &success) == FALSE)
		return success;

	pReconFb = paramFb.reconFb;
	reconFbStride = paramFb.reconFbAllocInfo.stride;
	reconFbHeight = paramFb.reconFbAllocInfo.height;

	mapType = COMPRESSED_FRAME_MAP;
	result = VPU_EncRegisterFrameBuffer(ctx->handle, pReconFb,
				(Int32)ctx->fbCount.reconFbNum,
				reconFbStride, reconFbHeight,
				mapType);
	if (result != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_EncRegisterFrameBuffer(%d)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, result);
		ChekcAndPrintDebugInfo(ctx->handle, TRUE, result);
		return FALSE;
	}
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_REGISTER_FB, NULL);

	pSrcFb = paramFb.srcFb;
	srcFbAllocInfo = paramFb.srcFbAllocInfo;
	result = VPU_EncAllocateFrameBuffer(ctx->handle, srcFbAllocInfo, pSrcFb);
	if (result != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d VPU_EncAllocateFrameBuffer fail to allocate source frame "
			"buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
		ChekcAndPrintDebugInfo(ctx->handle, TRUE, result);
		return FALSE;
	}
	ctx->srcFb = paramFb.srcFb;
	ctx->srcFbAllocInfo = paramFb.srcFbAllocInfo;

	if (ctx->fbCount.srcFbNum > 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ctx->encodedSrcFrmIdxArr = osal_malloc(ctx->fbCount.srcFbNum * sizeof(Int32));
		if (ctx->encodedSrcFrmIdxArr == NULL) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate encoded src idx addr.\n", FILE_TAG, com->coreIdx, com->instIdx);
			return FALSE;
		}
		osal_memset(ctx->encodedSrcFrmIdxArr, 0x00, ctx->fbCount.srcFbNum * sizeof(Int32));

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ctx->ptsMap = osal_malloc(ctx->fbCount.srcFbNum * sizeof(Uint64));
		if (ctx->ptsMap == NULL) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate pts map.\n", FILE_TAG, com->coreIdx, com->instIdx);
			osal_free(ctx->encodedSrcFrmIdxArr);
			return FALSE;
		}
		if (ctx->videoEncConfig.subFrameSyncEn) {
			osal_memset(ctx->ptsMap, 0x01,
				ctx->fbCount.srcFbNum * sizeof(Uint64));
		} else {
			osal_memset(ctx->ptsMap, 0x00,
				ctx->fbCount.srcFbNum * sizeof(Uint64));
		}
		pEncInfo->ptsMap = ctx->ptsMap;
	}
	ctx->stateDoing = FALSE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static CNMComponentParamRet VideoEncGetParamEncoder(ComponentImpl * from,
								ComponentImpl * com,
								GetParameterCMD commandType,
								void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	ParamEncNeedFrameBufferNum *fbCount;
	PortContainerYuv *container;
	Uint32 i, num;
	ParamVpuStatus *status;
	QueueStatusInfo cqInfo;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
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
		container = (PortContainerYuv *) data;
		if (ctx->subFrameSyncCfg.subFrameSyncOn != 0U) {
			container->consumed = TRUE;
		} else {
			if ((ctx->encodedSrcFrmIdxArr[container->srcFbIndex] != 0) ||
				(com->terminate != FALSE)) {
				ctx->encodedSrcFrmIdxArr[container->srcFbIndex] = 0;
				container->consumed = TRUE;
			}
		}
		break;
	case GET_PARAM_SRC_FRAME_INFO:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		container = (PortContainerYuv *) data;
		if (container->type == (uint32_t)SUB_FRAME_SYNC_SRC_ADDR_SEND) {
			container->srcCanBeWritten =
				ctx->encodedSrcFrmIdxArr[container->srcFbIndex] != 0 ?
				TRUE : FALSE;
			break;
		}
		container->srcCanBeWritten =
			ctx->encodedSrcFrmIdxArr[container->srcFbIndex] != 0 ?
			TRUE : FALSE;
		ctx->encodedSrcFrmIdxArr[container->srcFbIndex] = 0;
		break;
	case GET_PARAM_ENC_HANDLE:
		if (ctx->handle == NULL) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(EncHandle *) data = ctx->handle;
		break;
	case GET_PARAM_ENC_FRAME_BUF_NUM:
		if (ctx->fbCountValid == 0) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		fbCount = (ParamEncNeedFrameBufferNum *) data;
		fbCount->reconFbNum = ctx->fbCount.reconFbNum;
		fbCount->srcFbNum = ctx->fbCount.srcFbNum;
		break;
	case GET_PARAM_ENC_FRAME_BUF_REGISTERED:
		if (ctx->state <= VIDEO_ENCODER_STATE_REGISTER_FB) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(BOOL *) data = TRUE;
		break;
	case GET_PARAM_VPU_STATUS:
		if (ctx->state != VIDEO_ENCODER_STATE_ENCODING) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		VPU_EncGiveCommand(ctx->handle, ENC_GET_QUEUE_STATUS, &cqInfo);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		status = (ParamVpuStatus *) data;
		status->cq = cqInfo;
		break;
	case GET_PARAM_LONGTERM_REF_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_longterm_ref_mode_t *) data =
			ctx->videoEncConfig.ref_mode;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_RATE_CONTROL_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_rate_control_params_t *) data = ctx->videoEncConfig.rc_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_TRANS_RATE_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(hb_u32 *) data = ctx->videoEncConfig.trans_rate;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_DEBLK_FILTER_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_deblk_filter_params_t *) data =
			ctx->videoEncConfig.deblk_filter;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_ENTROPY_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_h264_entropy_params_t *) data =
			ctx->videoEncConfig.entropy_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_SLICE_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_slice_params_t *) data =
			ctx->videoEncConfig.slice_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_INSERT_USER_DATA_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		num = (Uint32)(sizeof(ctx->videoEncConfig.external_user_data)/
			sizeof(ctx->videoEncConfig.external_user_data[0]));
		mc_external_user_data_info_t *tmp =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(mc_external_user_data_info_t *) data;
		for (i=0; i < num; i++) {
			tmp[i] = ctx->videoEncConfig.external_user_data[i];
		}
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_FORCE_PIC_TYPE_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_force_pic_type_t *) data =
			ctx->videoEncConfig.force_pic_type;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_FORCE_IDR_HEADER_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(hb_u32*) data = ctx->videoEncConfig.force_idr_header;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_ENABLE_IDR_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(hb_s32*) data = ctx->videoEncConfig.enable_idr;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_SKIP_PIC_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_skip_pic_info_t *) data = ctx->videoEncConfig.skip_pic;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_3DNR_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_3dnr_enc_params_t *) data =
			ctx->videoEncConfig.noise_rd;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_SMART_BG_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_smart_bg_enc_params_t *) data =
			ctx->videoEncConfig.smart_bg;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_PRED_UNIT_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_pred_unit_params_t *) data =
			ctx->videoEncConfig.pred_unit;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_TRANSFORM_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_transform_params_t *) data =
			ctx->videoEncConfig.transform_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_VUI_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_vui_params_t *) data = ctx->videoEncConfig.vui_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_ROI_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_roi_params_t *) data = ctx->videoEncConfig.roi_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_ROI_AVGQP_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(hb_u32 *) data = ctx->videoEncConfig.roi_avg_qp;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_ROI_PARAMS_EX: {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			mc_video_roi_params_ex_t *roi_params_ex = (mc_video_roi_params_ex_t *) data;
			pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
			*roi_params_ex =
				ctx->videoEncConfig.roi_params_ex[roi_params_ex->roi_idx];
			pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		}
		break;
	case GET_PARAM_MODE_DECISION_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		*(mc_video_mode_decision_params_t *) data =
			ctx->videoEncConfig.mode_decision;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	default:
		VLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static CNMComponentParamRet VideoEncSetParamEncoder(ComponentImpl * from,
								ComponentImpl * com,
								SetParameterCMD commandType,
								void *data)
{
	BOOL result = TRUE;
	mc_rate_control_params_t *rc_params;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	if (data == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
	switch (commandType) {
	case SET_PARAM_COM_PAUSE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		com->pause = *(BOOL *) data;
		break;
	case SET_PARAM_LONGTERM_REF_PARAMS:
		result = mc_video_set_dynamic_longtermRef_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_longterm_ref_mode_t *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_RATE_CONTROL_PARAMS:
		result = mc_video_set_dynamic_rate_control_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_rate_control_params_t *) data) != 0 ? FALSE : TRUE;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		rc_params = (mc_rate_control_params_t *) data;
		if (result == TRUE) {
			if ((ctx->videoEncConfig.paramChanged == TRUE) &&
				((rc_params->mode == MC_AV_RC_MODE_H264QPMAP) ||
				(rc_params->mode == MC_AV_RC_MODE_H265QPMAP))) {
				ctx->prevMapReuse = FALSE;
			}
		}
		break;
	case SET_PARAM_TRANS_RATE_PARAMS:
		mc_video_set_dynamic_transrate_params(&ctx->changeParam,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					&ctx->videoEncConfig, (hb_u32 *) data);
		result = TRUE;
		break;
	case SET_PARAM_DEBLK_FILTER_PARAMS:
		result = mc_video_set_dynamic_deblkFilter_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_deblk_filter_params_t*) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_ENTROPY_PARAMS:
		result = mc_video_set_dynamic_entropy_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_h264_entropy_params_t *)data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_SLICE_PARAMS:
		result = mc_video_set_dynamic_slice_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_slice_params_t *)data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_USER_DATA_PARAMS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		result = setSeiNALData(ctx, (mc_external_user_data_info_t *)data);
		if (result == TRUE) {
			result = mc_video_set_dynamic_userdata_params(&ctx->changeParam,
						&ctx->videoEncConfig,
						//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						(mc_external_user_data_info_t *) data) != 0? FALSE : TRUE;
		}
		break;
	case SET_PARAM_FORCE_PIC_TYPE_PARAMS:
		result = mc_video_set_dynamic_forcePicType_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_force_pic_type_t *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_ENABLE_IDR_PARAMS:
		result = mc_video_set_dynamic_enableIdr_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					*(Int32 *)data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_FORCE_IDR_HEADER_PARAMS:
		result = mc_video_set_dynamic_forceIdrHeader_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(hb_u32 *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_SKIP_PIC_PARAMS:
		ctx->videoEncConfig.skip_pic.skip_pic_enable = 1;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ctx->videoEncConfig.skip_pic.src_idx = *((Int32*)data);
		break;
	case SET_PARAM_3DNR_PARAMS:
		result = mc_video_set_dynamic_3dnr_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_3dnr_enc_params_t*) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_SMART_BG_PARAMS:
		result = mc_video_set_dynamic_smartBG_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_smart_bg_enc_params_t *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_PRED_UNIT_PARAMS:
		result = mc_video_set_dynamic_predUnit_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_pred_unit_params_t *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_TRANSFORM_PARAMS:
		result = mc_video_set_dynamic_transform_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_transform_params_t *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_VUI_PARAMS: {
		mc_video_vui_params_t tmp = ctx->videoEncConfig.vui_params;
		result = mc_video_set_dynamic_vui_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_vui_params_t*) data) != 0 ? FALSE : TRUE;
		if (result == TRUE) {
			result = writeUserVuiRbsp(ctx);
			if (result == TRUE) {
				ctx->changeParam.vuiRbspDataAddr =
					ctx->encOpenParam.vuiRbspDataAddr;
				ctx->changeParam.vuiRbspDataSize =
					ctx->encOpenParam.vuiRbspDataSize;
			} else {
				ctx->changeParam.enable_option &=
					(~(uint32_t)ENC_SET_CHANGE_PARAM_VUI_HRD_PARAM);
				ctx->videoEncConfig.vui_params = tmp;
				ctx->videoEncConfig.paramChanged = FALSE;
				ctx->videoEncConfig.dynamicParamChanged = FALSE;
			}
		} else {
			ctx->videoEncConfig.vui_params = tmp;
		}
		break;
	}
	case SET_PARAM_ROI_PARAMS:
		result = mc_video_set_dynamic_roi_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_roi_params_t *) data) != 0 ? FALSE : TRUE;
		// Try to update roi map buffer
		if (result == TRUE) {
			VLOG(INFO, "%s[core%02d]%02d Set ROI map Buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
			result = SetRoiMapBuf(ctx, NULL, 0, 0);
		}
		break;
	case SET_PARAM_ROI_AVGQP_PARAMS:
		result = mc_video_set_dynamic_roi_avgQP_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(hb_u32 *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_ROI_PARAMS_EX:
		result = mc_video_set_dynamic_roi_params_ex(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_roi_params_ex_t *) data) != 0 ? FALSE : TRUE;
		// Try to update roi map buffer
		if (result == TRUE) {
			VLOG(INFO, "%s[core%02d]%02d Set ROI ex map Buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
			result = SetRoiMapBuf(ctx, NULL, 0, 0);
		}
		break;
	case SET_PARAM_MODE_DECISION_PARAMS:
		result = mc_video_set_dynamic_modeDecision_params(&ctx->changeParam,
					&ctx->videoEncConfig,
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					(mc_video_mode_decision_params_t *) data) != 0 ? FALSE : TRUE;
		break;
	case SET_PARAM_RECEIVE_NUMBER_PARAMS:
		ctx->videoEncConfig.start_info.video_enc_startup_params.receive_frame_number =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			*(Int32 *) data;
		break;
	default:
		VLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		result = FALSE;
		break;
	}
	pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);

	return (result == TRUE) ? CNM_COMPONENT_PARAM_SUCCESS : CNM_COMPONENT_PARAM_FAILURE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static VideoEncIntStatus handlingInterruptFlag(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	EncHandle handle = ctx->handle;
	Uint32 i, interruptFlag = 0;
	Uint32 interruptWaitTime = VPU_WAIT_TIME_OUT_CQ;
	Uint32 interruptTimeout = VPU_ENC_TIMEOUT;
	VideoEncIntStatus status = VIDEO_ENC_INT_STATUS_NONE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	/*if (1 < vdi_get_instance_num(VPU_HANDLE_CORE_INDEX(ctx->handle))) {
		interruptWaitTime = VPU_WAIT_TIME_OUT_LONG;
	}*/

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

			if ((currentTimeout - ctx->startTimeout) > interruptTimeout) {
				VLOG(ERR, "%s[core%02d]%02d INSNTANCE #%d INTERRUPT TIMEOUT.\n",
					FILE_TAG, com->coreIdx, com->instIdx, handle->instIndex);
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> startTimeout(%llu) currentTime(%llu) diff(%llu).\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->startTimeout,
					currentTimeout, (currentTimeout - ctx->startTimeout));
				if (taskCtx != NULL) {
					VLOG(ERR, "%s[core%02d]%02d Status: curIn=%d, curOut=%d, totalIn=%d, totalOut=%d.\n",
						FILE_TAG, com->coreIdx, com->instIdx, taskCtx->status.cur_input_buf_cnt,
						taskCtx->status.cur_output_buf_cnt,
						taskCtx->status.total_input_buf_cnt,
						taskCtx->status.total_output_buf_cnt);
				}
				//MCErrorSet(MC_ERROR_HANGUP);
				QueueStatusInfo qStatus;
				osal_memset(&qStatus, 0x00, sizeof(QueueStatusInfo));
				VPU_EncGiveCommand(ctx->handle, ENC_GET_QUEUE_STATUS, (void *)&qStatus);
				VLOG(ERR, "%s[core%02d]%02d Reset VPU InstanceQueue: cmd=%d, report=%d.\n",
					FILE_TAG, com->coreIdx, com->instIdx, qStatus.instanceQueueCount, qStatus.reportQueueCount);
				for (i = 0; i < qStatus.instanceQueueCount; i++) {
					EncOutputInfo outputInfo;
					VPU_EncGetOutputInfo(ctx->handle, &outputInfo);
					VPU_EncGiveCommand(ctx->handle, ENC_GET_QUEUE_STATUS, (void *)&qStatus);
					VLOG(WARN, "%s[core%02d]%02d Clear VPU InstanceQueue: cmd=%d, report=%d.\n",
						FILE_TAG, com->coreIdx, com->instIdx, qStatus.instanceQueueCount, qStatus.reportQueueCount);
				}
				ctx->startTimeout = 0ULL;
				status = VIDEO_ENC_INT_STATUS_TIMEOUT;
				PrintEncVpuStatus(ctx->handle);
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
			if ((ctx->productID != PRODUCT_ID_420) ||
				((interruptFlag & (1U << INT_WAVE_ENC_SLICE_INT)) == 0U)) {
				VPU_ClearInterruptEx(handle, (Int32)interruptFlag);
			}
			ctx->startTimeout = 0ULL;

			if (ctx->productID == PRODUCT_ID_521) {
				if (interruptFlag & (1U << INT_WAVE5_ENC_SET_PARAM)) {
					status = VIDEO_ENC_INT_STATUS_DONE;
					break;
				}
				if (interruptFlag & (1U << INT_WAVE5_ENC_PIC)) {
					status = VIDEO_ENC_INT_STATUS_DONE;
					break;
				}
				if (interruptFlag & (1U << INT_WAVE5_BSBUF_FULL)) {
					status = VIDEO_ENC_INT_STATUS_FULL;
					break;
				}
#ifdef SUPPORT_SOURCE_RELEASE_INTERRUPT
				if (interruptFlag & (1U << INT_WAVE5_ENC_SRC_RELEASE)) {
					status = VIDEO_ENC_INT_STATUS_SRC_RELEASED;
					break;
				}
#endif
			} else if (ctx->productID == PRODUCT_ID_420) {
				if (interruptFlag & (1U << INT_WAVE_ENC_SETPARAM)) {
					status = VIDEO_ENC_INT_STATUS_DONE;
					break;
				}
				if (interruptFlag & (1U << INT_WAVE_ENC_PIC)) {
					status = VIDEO_ENC_INT_STATUS_DONE;
					break;
				}
				if (interruptFlag & (1U << INT_WAVE_BIT_BUF_FULL)) {
					status = VIDEO_ENC_INT_STATUS_FULL;
					break;
				}
				if (interruptFlag & (1U << INT_WAVE_ENC_SLICE_INT)) {
					status = VIDEO_ENC_INT_STATUS_SLICE;
					break;
				}
			} else {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid product ID %d\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->productID);
				status = VIDEO_ENC_INT_STATUS_NONE;
			}
		}
		// if (taskCtx->status.cur_input_buf_cnt == 0U) {
		// 	ctx->startTimeout = 0ULL;
		// }
	} while (FALSE);

	return status;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL setSequenceInfo(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	EncHandle handle = ctx->handle;
	RetCode ret = RETCODE_SUCCESS;
	VideoEncIntStatus status;
	EncInitialInfo *initialInfo = &ctx->initialInfo;
	CNMComListenerEncCompleteSeq lsnpCompleteSeq = { 0 };

	if (ctx->productID == PRODUCT_ID_521) {
		if (ctx->stateDoing == FALSE) {
			do {
				ret = VPU_EncIssueSeqInit(handle);
			} while ((ret == RETCODE_QUEUEING_FAILURE) && (com->terminate == FALSE));

			if (ret != RETCODE_SUCCESS) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_EncIssueSeqInit() ret(%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
				ChekcAndPrintDebugInfo(ctx->handle, TRUE, ret);
				return FALSE;
			}
			ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_ISSUE_SEQ, NULL);
		}
		ctx->stateDoing = TRUE;

		while (com->terminate == FALSE) {
			status = handlingInterruptFlag(com);
			if (status == VIDEO_ENC_INT_STATUS_DONE) {
				break;
			}
			if (status == VIDEO_ENC_INT_STATUS_NONE) {
				return TRUE;
			}
			if (status == VIDEO_ENC_INT_STATUS_TIMEOUT) {
				VLOG(INFO, "%s[core%02d]%02d <%s:%d> INSTANCE #%d INTERRUPT TIMEOUT.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, handle->instIndex);
				HandleEncoderError(ctx->handle, ctx->frameIdx, NULL);
				return FALSE;
			}
			VLOG(INFO, "%s[core%02d]%02d <%s:%d> Unknown interrupt status: %d.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, status);
			return FALSE;
		}

		ret = VPU_EncCompleteSeqInit(handle, initialInfo);
		if (ret != RETCODE_SUCCESS) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> FAILED TO ENC_PIC_HDR: ret(%d), SEQERR(%08x).\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret,
				initialInfo->seqInitErrReason);
			ChekcAndPrintDebugInfo(ctx->handle, TRUE, ret);
			return FALSE;
		}
	} else if (ctx->productID == PRODUCT_ID_420) {
		ret = VPU_EncGetInitialInfo(handle, initialInfo);
		if (ret != RETCODE_SUCCESS) {
			VLOG(ERR, "%s[core%02d]%02d VPU_EncGetInitialInfo failed Error code is 0x%x.\n",
				FILE_TAG, com->coreIdx, com->instIdx, ret);
			return FALSE;
		}
	} else {
		VLOG(INFO, "%s[core%02d]%02d <%s:%d> Unknown PRODUCT ID: %d\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->productID);
		return FALSE;
	}
	lsnpCompleteSeq.handle = handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_COMPLETE_SEQ,
		(void *)&lsnpCompleteSeq);

	ctx->fbCount.reconFbNum = (Uint32)initialInfo->minFrameBufferCount;
	// COMMAND_QUEUE_DEPTH
	ctx->fbCount.srcFbNum = (Uint32)initialInfo->minSrcFrameCount + EXTRA_SRC_BUFFER_NUM;
	VLOG(INFO, "%s[core%02d]%02d Component %s encoder needs %d reconfb and %d fb.\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->fbCount.reconFbNum, ctx->fbCount.srcFbNum);

	if ((Uint32)ctx->encOpenParam.sourceBufCount > ctx->fbCount.srcFbNum) {
		ctx->fbCount.srcFbNum = (Uint32)ctx->encOpenParam.sourceBufCount;
	}

	if (ctx->subFrameSyncCfg.subFrameSyncOn == 1U) {
		if (ctx->fbCount.srcFbNum > 5U) {
			ctx->fbCount.srcFbNum = 5U;
			VLOG(TRACE, "%s[core%02d]%02d Set src frame buffer number to 5 if subFrameSync is "
				"enabled(constraint)\n", FILE_TAG, com->coreIdx, com->instIdx);
		}
	}
	ctx->fbCountValid = 1;

	VLOG(INFO, "%s[core%02d]%02d Component %s required reconFbCount=%d, srcFbCount=%d, outNum=%d, %dx%d\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->fbCount.reconFbNum, ctx->fbCount.srcFbNum,
		ctx->videoEncConfig.outNum, ctx->encOpenParam.picWidth,
		ctx->encOpenParam.picHeight);
	ctx->stateDoing = FALSE;

	return TRUE;
}

static BOOL encodeHeader(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	EncHandle handle = ctx->handle;
	RetCode ret = RETCODE_SUCCESS;
	EncHeaderParam encHeaderParam;
	vpu_buffer_t *buf;

	ctx->stateDoing = TRUE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	buf = Queue_Dequeue(ctx->encOutQ);
	osal_memset(&encHeaderParam, 0x00, sizeof(EncHeaderParam));

	//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
	encHeaderParam.buf = buf->iova;
	encHeaderParam.size = buf->size;
	encHeaderParam.encodeAUD = ctx->videoEncConfig.encAUD != 0 ? TRUE : FALSE;

	if (ctx->encOpenParam.bitstreamFormat == STD_HEVC) {
		encHeaderParam.headerType =	(int32_t)((uint32_t)CODEOPT_ENC_VPS |
			(uint32_t)CODEOPT_ENC_SPS | (uint32_t)CODEOPT_ENC_PPS);
	} else {
		// H.264
		encHeaderParam.headerType = (int32_t)((uint32_t)CODEOPT_ENC_SPS |
			(uint32_t)CODEOPT_ENC_PPS);
	}

	while (com->terminate == FALSE) {
		ret = VPU_EncGiveCommand(handle, ENC_PUT_VIDEO_HEADER,
				&encHeaderParam);
		if (ret != RETCODE_QUEUEING_FAILURE) {
			ctx->numReadyEncode++;
			break;
		}
#if defined(HAPS_SIM) || defined(CNM_SIM_DPI_INTERFACE)
		osal_msleep(1);
#endif
	}

	DisplayEncodedInformation(ctx->handle,
		ctx->encOpenParam.bitstreamFormat, 0, NULL, 0,
		0, ctx->videoEncConfig.performance);

	ctx->stateDoing = FALSE;
	ctx->headerFinished = TRUE;

	return TRUE;
}
#if defined(J5) || defined(J6)
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 getYUVSize(VideoEncEncoderCtx *ctx,
	Uint32 stride,	Uint32 *bufYSize, Uint32 *bufCbSize, Uint32 *bufCrSize)
{
	Uint32	sizeLuma, sizeChroma, height;
	CodecInst*  pCodecInst;
	pCodecInst = ctx->handle;
	FrameBufferAllocInfo *info = &ctx->srcFbAllocInfo;

	if (ctx->encOpenParam.bitstreamFormat == STD_AVC) {
		height = VPU_ALIGN16((uint32_t)info->height);
	} else {
		height = VPU_ALIGN32((uint32_t)info->height);
	}
	sizeLuma   = (uint32_t)CalcLumaSize(pCodecInst, pCodecInst->productId,
		stride == 0U ? info->stride : (int32_t)stride, (int32_t)height, info->format,
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		info->cbcrInterleave != 0, info->mapType, NULL);
	sizeChroma = (uint32_t)CalcChromaSize(pCodecInst, pCodecInst->productId,
		stride == 0U ? info->stride : (int32_t)stride, (int32_t)height, info->format,
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		info->cbcrInterleave != 0, info->mapType, NULL);

	*bufYSize       = sizeLuma;
	*bufCbSize      = (info->mapType < (int32_t)COMPRESSED_FRAME_MAP && info->cbcrInterleave == 1) ?
						sizeChroma * 2U : sizeChroma;
	*bufCrSize      = (info->cbcrInterleave == 1) ? 0U : sizeChroma;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 findMapEncIdx(VideoEncEncoderCtx *ctx, FrameBuffer* fb, Uint32 *idx)
{
	Int32 i = 0;
	/* check buffer in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapEnc[i].hasMap == FALSE)
			continue;
		if ((ctx->mapEnc[i].addr[0].phys_addr == fb->bufY)
			// && (ctx->mapEnc[i].addr[1].phys_addr == fb->bufCb || fb->bufCbSize == 0U)
			// && (ctx->mapEnc[i].addr[2].phys_addr == fb->bufCr || fb->bufCrSize == 0U)
			) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	return -1;
}
static void unmapInPhysAddr(VideoEncEncoderCtx *ctx, MapEnc *mapCtx);
static Int32 getAvaliableMapEncIdx(VideoEncEncoderCtx *ctx, Uint32 *idx)
{
	Int32 i = 0;
	/* found the free idx in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapEnc[i].hasMap == FALSE) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	/* Notes: Map idx was exhausted, reclaim an idx.
		It means previous module buffer pool is too large. */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapEnc[i].hasMap == TRUE && ctx->mapEnc[i].refCnt == 0) {
			unmapInPhysAddr(ctx, &ctx->mapEnc[i]);
			*idx = (uint32_t)i;
			return 0;
		}
	}
	// Should never arrive here.
	return -1;
}

static void unmapInPhysAddr(VideoEncEncoderCtx *ctx, MapEnc *mapCtx)
{
	Int32 plane;
	hb_vpu_ion_phys_map_t *map = NULL;
	Int32 coreIdx = ctx->handle->coreIdx;
	Int32 instIdx = ctx->handle->instIndex;
	if (mapCtx == NULL || mapCtx->hasMap == FALSE) {
		return ;
	}

	for (plane = 0; plane < 3; plane++) {
		map = &mapCtx->addr[plane];
		if (map->size == 0U) {
			continue;
		}
		if ((int32_t)Vpu_UnmapIONPhys((uint32_t)coreIdx, map) < 0) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map->iova, map->size);
		}
		osal_memset(map, 0, sizeof(*map));
	}
	mapCtx->hasMap = FALSE;
	mapCtx->refCnt = 0;
}

static void mapInPhysAddrUnref(VideoEncEncoderCtx *ctx, FrameBuffer* fb)
{
	Uint32 idx = 0;
	ComponentImpl *com = ctx->component;
	if (findMapEncIdx(ctx, fb, &idx) == 0) {
		if (ctx->mapEnc[idx].addr[0].iova != 0ULL) {
			ctx->mapEnc[idx].refCnt--;
			// VLOG(TRACE, "%s[core%02d]%02d <%s:%d> [-]Unref map idx[%d] "
			// 	"fb.bufY = 0x%llx, iova=0x%llx, ref_cnt=%d.\n",
			// 	FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
			// 	idx, fb->bufY, ctx->mapEnc[idx].addr[0].iova, ctx->mapEnc[idx].refCnt);
		}
	} else {
		VLOG(TRACE, "%s[core%02d]%02d <%s:%d> Warning: findMapDecIdx phys=0x%llx fail.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, fb->bufY);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL mapInPhysAddr(VideoEncEncoderCtx *ctx, PortContainerYuv* in) 
{
	RetCode ret;
	hb_vpu_ion_phys_map_t map = {0, };
	Uint32 bufYSize = 0, bufCbSize = 0, bufCrSize = 0;
	ComponentImpl *com = ctx->component;
	Int32 coreIdx = com->coreIdx;
	Int32 instIdx = com->instIdx;
	Uint32 idx = 0;
	if ((findMapEncIdx(ctx, &in->fb, &idx) != 0) &&
		(getAvaliableMapEncIdx(ctx, &idx) != 0)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Get map idx fail.\n",
			FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (ctx->mapEnc[idx].addr[0].iova == 0ULL) {
		(void)getYUVSize(ctx, (uint32_t)in->fb.stride, &bufYSize, &bufCbSize, &bufCrSize);
	}

	if (in->fb.bufYSize) {
		if (ctx->mapEnc[idx].addr[0].iova != 0ULL) {
			in->fb.bufYIova = ctx->mapEnc[idx].addr[0].iova;
			ctx->mapEnc[idx].refCnt++;
		} else {
			map.phys_addr = in->fb.bufY;
			map.size = bufYSize;
			ret = Vpu_MapIONPhys((uint32_t)coreIdx, instIdx, &map);
			if (ret != RETCODE_SUCCESS) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				return FALSE;
			}
			ctx->mapEnc[idx].hasMap = TRUE;
			ctx->mapEnc[idx].refCnt = 1;
			in->fb.bufYIova = map.iova;
			osal_memcpy(&ctx->mapEnc[idx].addr[0], &map, sizeof(map));
			// VLOG(TRACE, "%s[core%02d]%02d <%s:%d> [+]map[%d] phys=0x%llx, iova=0x%llx.\n",
			// 		FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, idx, map.phys_addr, map.iova);
		}
	}
	if (in->fb.bufCbSize) {
		if (ctx->mapEnc[idx].addr[1].iova != 0ULL) {
			in->fb.bufCbIova = ctx->mapEnc[idx].addr[1].iova;
		} else {
			map.phys_addr = in->fb.bufCb;
			map.size = bufCbSize;
			ret = Vpu_MapIONPhys((uint32_t)coreIdx, instIdx, &map);
			if (ret != RETCODE_SUCCESS) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			in->fb.bufCbIova = map.iova;
			osal_memcpy(&ctx->mapEnc[idx].addr[1], &map, sizeof(map));
		}
	}

	if (in->fb.bufCrSize) {
		if (ctx->mapEnc[idx].addr[2].iova != 0ULL) {
			in->fb.bufCrIova = ctx->mapEnc[idx].addr[2].iova;
		} else {
			map.phys_addr = in->fb.bufCr;
			map.size = bufCrSize;
			ret = Vpu_MapIONPhys((uint32_t)coreIdx, instIdx, &map);
			if (ret != RETCODE_SUCCESS) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			in->fb.bufCrIova = map.iova;
			osal_memcpy(&ctx->mapEnc[idx].addr[2], &map, sizeof(map));
		}
	}
	return TRUE;

err_map:
	unmapInPhysAddr(ctx, &ctx->mapEnc[idx]);
	return FALSE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
/*static void unmapInPhysAddr(VideoEncEncoderCtx *ctx, Int32 coreIdx, Int32 instIdx, FrameBuffer *fb) {
				// PortContainerYuv *in) {
	hb_vpu_ion_phys_map_t map = {0, };
	Uint32 bufYSize, bufCbSize, bufCrSize;

	(void)getYUVSize(ctx, (uint32_t)fb->stride, &bufYSize, &bufCbSize, &bufCrSize);

	if (fb->bufYSize) {
		map.size = bufYSize;
		map.iova = fb->bufYIova;
		if ((int32_t)Vpu_UnmapIONPhys((uint32_t)coreIdx, &map) < 0) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.iova, map.size);
		}
	}

	if (fb->bufCbSize) {
		map.size = bufCbSize;
		map.iova = fb->bufCbIova;
		if ((int32_t)Vpu_UnmapIONPhys((uint32_t)coreIdx, &map) < 0) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.iova, map.size);
		}
	}

	if (fb->bufCrSize) {
		map.size = bufCrSize;
		map.iova = fb->bufCrIova;
		if ((int32_t)Vpu_UnmapIONPhys((uint32_t)coreIdx, &map) < 0) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.iova, map.size);
		}
	}
}*/
static void unmapInAllPhysAddr(VideoEncEncoderCtx *ctx)
{
	Int32 idx;
	if (!ctx->videoEncConfig.external_framebuffer) {
		return ;
	}

	for (idx = 0; idx < MAXMAPENCNUM; idx++) {
		if (ctx->mapEnc[idx].hasMap == FALSE) {
			continue;
 		}
		unmapInPhysAddr(ctx, &ctx->mapEnc[idx]);
 	}
}
#endif

static BOOL setEncodeParam(ComponentImpl * com, PortContainerYuv * in,
				PortContainerES * out, EncParam *encParam)
{
	BOOL doEncode = FALSE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if ((in != NULL) && ((ctx->productID != PRODUCT_ID_420) ||
		(ctx->stateDoing == FALSE))) {
		if (Queue_Get_Cnt(ctx->encOutQ) > 0U) {
			pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
			setEncPicParam(com, in, encParam);
			ctx->videoEncConfig.paramChanged = FALSE;
			if (ctx->videoEncConfig.dynamicParamChanged == FALSE) {
				pthread_cond_signal(&taskCtx->dynamicParamsConfiguredCond);
			}
			pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
			doEncode = TRUE;
		}
	}

	return doEncode;
}

static RetCode changeDynamicParam(ComponentImpl * com, PortContainerYuv * in,
				PortContainerES * out)
{
	RetCode result = RETCODE_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
	if ((ctx->videoEncConfig.dynamicParamChanged == TRUE) &&
		((ctx->productID != PRODUCT_ID_420) || (ctx->stateDoing == FALSE))) {
		result = SetChangeParam(ctx->handle, &ctx->videoEncConfig,
					&ctx->encOpenParam, &ctx->changeParam);
		if (result == RETCODE_SUCCESS) {
			VLOG(TRACE, "%s[core%02d]%02d ENC_SET_PARA_CHANGE queue success\n", FILE_TAG, com->coreIdx, com->instIdx);
			ctx->changedCount++;
			ctx->videoEncConfig.dynamicParamChanged = FALSE;
			ctx->changeParam.enable_option = 0;
		} else if (result == RETCODE_QUEUEING_FAILURE) {	// Just retry
			VLOG(INFO, "%s[core%02d]%02d ENC_SET_PARA_CHANGE Queue Full\n", FILE_TAG, com->coreIdx, com->instIdx);
		} else {	// Error
			VLOG(ERR, "%s[core%02d]%02d VPU_EncGiveCommand[ENC_SET_PARA_CHANGE] failed Error "
				"code is 0x%x \n",
				FILE_TAG, com->coreIdx, com->instIdx, result);
			ChekcAndPrintDebugInfo(ctx->handle, TRUE, result);
		}
	}
	pthread_cond_signal(&taskCtx->dynamicParamsConfiguredCond);
	pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);

	return result;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL DoEncodeVideo(ComponentImpl * com, PortContainerYuv * in,
				PortContainerES * out, EncParam *encParam)
{
	RetCode result = RETCODE_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	CNMComListenerEncStartOneFrame lsn;
	QueueStatusInfo qStatus;

#if defined(J5) || defined(J6)
	if (((ctx->videoEncConfig.external_framebuffer != FALSE) && (in != NULL)) &&
			 ((in->srcFbIndex >= 0) && (in->srcFbIndex < (Int32)ctx->fbCount.srcFbNum))) {
			if(mapInPhysAddr(ctx, in) != TRUE) {
				VLOG(WARN, "%s[core%02d]%02d <%s:%d> Fail to map phsical address 0x%llx.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->fb.bufY);
				ctx->stateDoing = FALSE;
				return FALSE;
			}
	}
#endif
	ctx->stateDoing = TRUE;
	if (ctx->productID == PRODUCT_ID_420) {
		if (ctx->sliceBufTrigger != 0) {
			ctx->sliceBufTrigger = 0;
			out->sliceBufEnable = (Int32)ctx->sliceBufTrigger;
			osal_memset(&ctx->sliceBuffer, 0x00, sizeof(ctx->sliceBuffer));
			ctx->slicePaWrPtr = 0;
		}
	}
	result = VPU_EncStartOneFrame(ctx->handle, encParam);
	if (result == RETCODE_SUCCESS) {
		/* The simple load balancer : pass its turn */
		LoadBalancerSetNextTurn();

		Queue_Dequeue(ctx->encOutQ);
		ctx->frameIdx++;
		if (in != NULL) {
			in->reuse = FALSE;
			ctx->numReadyEncode++;
			if (ctx->productID == PRODUCT_ID_420) {
				if ((in->srcFbIndex >= 0) && (in->srcFbIndex <
					(Int32)ctx->fbCount.srcFbNum)) {
					ctx->encodedSrcFrmIdxArr[in->srcFbIndex] = 1;
				}
			}
		}
		out->reuse = FALSE;
	} else if (result == RETCODE_QUEUEING_FAILURE) {
		// Just retry
		VPU_EncGiveCommand(ctx->handle, ENC_GET_QUEUE_STATUS, (void *)&qStatus);
		if (qStatus.instanceQueueCount == 0U) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> The queue is empty but it can't add a command\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
			ctx->stateDoing = FALSE;
			return FALSE;
		}
	}
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	else if (result == RETCODE_CMD_QUEUE_NOT_READY) {
		// Just retry
		return TRUE;
	} else if (result == RETCODE_CMD_IN_PROCESS) {
		/*
			Some ENC_PIC commands of instance already queued,
			Don't need queue next command, Wait the interrupt firstly.
		*/
		ctx->wait_cmd_intr_long = TRUE;
		return TRUE;
	}
#endif
	else {	// Error
		VLOG(ERR, "%s[core%02d]%02d VPU_EncStartOneFrame failed Error code is 0x%x.\n",
			FILE_TAG, com->coreIdx, com->instIdx, result);
		CheckAndPrintDebugInfo2(ctx->handle, TRUE, result);
		//MCErrorSet(MC_ERROR_HANGUP);
		HandleEncoderError(ctx->handle, ctx->frameIdx, NULL);
		ctx->stateDoing = FALSE;
		return FALSE;
	}
	lsn.handle = ctx->handle;
	lsn.result = result;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_START_ONE_FRAME, (void *)&lsn);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL processSliceBuf(ComponentImpl * com, PortContainerYuv * in,
				PortContainerES * out, EncParam *encParam)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	PhysicalAddress paRdPtr = 0;
	PhysicalAddress paWrPtr = 0;
	Int32 sliceSize;

	VPU_EncGetBitstreamBuffer(ctx->handle, &paRdPtr, &paWrPtr, &sliceSize);
	VLOG(TRACE, "%s[core%02d]%02d <%s:%d> W4_INT_ENC_SLICE_INT inst=%d, paRdPtr=0x%llx, "
		"paWrPtr=0x%llx, sliceSize=%d.\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->handle->instIndex, paRdPtr,
		paWrPtr, sliceSize);
	VPU_ClearInterrupt((Uint32)ctx->videoEncConfig.coreIdx);
	if (in != NULL) {
		in->reuse = TRUE;
		if ((in->srcFbIndex >= 0) && (in->srcFbIndex <
			(Int32)ctx->fbCount.srcFbNum)) {
			ctx->encodedSrcFrmIdxArr[in->srcFbIndex] = 0;
		}
	}
	ctx->sliceBufTrigger = out->sliceBufEnable = 1;
	out->streamBufFull = 0U;
	out->rdPtr = ctx->slicePaWrPtr != 0U ? ctx->slicePaWrPtr : paRdPtr;
	out->wrPtr = paWrPtr;
	if (ctx->slicePaWrPtr == 0U) {
		osal_memcpy(&ctx->sliceBuffer, &out->buf,
			sizeof(ctx->sliceBuffer));
	}
	out->size = (uint32_t)out->wrPtr - (uint32_t)out->rdPtr;
	if (out->size) {
		out->reuse = FALSE;
	} else {
		out->reuse = TRUE;
	}
	if (findEsBuffer(ctx, paRdPtr, &ctx->sliceBuffer) == FALSE) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to find buffer(0x%llx)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, paRdPtr);
		ctx->stateDoing = FALSE;
		return FALSE;
	}
	osal_memcpy(&out->newBsBuf, &ctx->sliceBuffer, sizeof(out->newBsBuf));
	osal_memset(&out->info, 0x00, sizeof(out->info));
	out->info.encSrcIdx = encParam->srcIdx;
	out->pts = encParam->pts;
	ctx->slicePaWrPtr = paWrPtr;
	// here the out->buf.phy_addr is NULL, so the slice out buf won't be
	// enqueued back to the encOutQ

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL processBufFull(ComponentImpl * com, PortContainerYuv * in,
				PortContainerES * out, VideoEncIntStatus intStatus)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	EncOutputInfo encOutputInfo;
	CNMComListenerEncFull lsnpFull;
	PhysicalAddress paRdPtr = 0;
	PhysicalAddress paWrPtr = 0;
	Int32 size = 0;

	VPU_EncGetBitstreamBuffer(ctx->handle, &paRdPtr, &paWrPtr, &size);
	VLOG(TRACE, "%s[core%02d]%02d <%s:%d> INT_BSBUF_FULL inst=%d, paRdPtr=0x%llx, paWrPtr=0x%llx, size=%d.\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ctx->handle->instIndex, paRdPtr,
		paWrPtr, size);

	lsnpFull.handle = ctx->handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_FULL_INTERRUPT,
		(void *)&lsnpFull);

	if (intStatus == VIDEO_ENC_INT_STATUS_FULL) {
		VLOG(ERR, "%s[core%02d]%02d Bitstream buffer is too small!\n", FILE_TAG, com->coreIdx, com->instIdx);
		ctx->errCode = RETCODE_STREAM_BUF_FULL;
		encOutputInfo.result =
			VPU_EncGetOutputInfo(ctx->handle, &encOutputInfo);
		ctx->stateDoing = FALSE;
		return FALSE;
	}

	if (ctx->encOpenParam.ringBufferEnable != 0) {
		out->buf.phys_addr = paRdPtr;
		out->buf.size = (Uint32)size;
		out->size = (Uint32)size;
		out->reuse = FALSE;
		out->streamBufFull = 1U;
		out->rdPtr = paRdPtr;
		out->wrPtr = paWrPtr;
		out->paBsBufStart =
			ctx->encOpenParam.bitstreamBuffer;
		out->paBsBufEnd =
			ctx->encOpenParam.bitstreamBuffer +
			ctx->encOpenParam.bitstreamBufferSize;
	} else {
		if (findEsBuffer(ctx, paRdPtr, &out->buf) == FALSE) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to find buffer(0x%llx)\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, paRdPtr);
			ctx->stateDoing = FALSE;
			return FALSE;
		}
		out->size = (Uint32)size;
		out->reuse = FALSE;
		out->streamBufFull = 1U;
	}

	ctx->fullInterrupt = TRUE;

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL encodeVideo(ComponentImpl * com, PortContainerYuv * in,
				PortContainerES * out)
{
	Uint32 i = 0;
	Int32 gop_size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	BOOL doEncode = FALSE;
	EncParam *encParam = &ctx->encParam;
	EncOutputInfo encOutputInfo;
	VideoEncIntStatus intStatus;
	RetCode result;
	CNMComListenerHandlingInt lsnpHandlingInt = { 0 };
	CNMComListenerEncDone lsnpPicDone = { 0 };
	CNMComListenerEncReadyOneFrame lsnpReadyOneFrame = { 0, };
	ENC_QUERY_WRPTR_SEL encWrPtrSel = GET_ENC_PIC_DONE_WRPTR;
	QueueStatusInfo qStatus;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		com->terminate = TRUE;
		return FALSE;
	}

	if (out == NULL) {
		return TRUE;
	}

	if ((ctx->productID == PRODUCT_ID_420) && (in == NULL)) {
		return TRUE;
	}

	lsnpReadyOneFrame.handle = ctx->handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_READY_ONE_FRAME,
		&lsnpReadyOneFrame);

	// if (ctx->productID != PRODUCT_ID_420) {
	// 	ctx->stateDoing = TRUE;
	// }
	if ((in != NULL) && (in->type == (uint32_t)SUB_FRAME_SYNC_DATA_FEED)) {
		in->reuse = FALSE;
		in->consumed = TRUE;
		return TRUE;
	}
	// return output buffer
	if (out->buf.phys_addr != 0U) {
		Queue_Enqueue(ctx->encOutQ, (void *)&out->buf);
		out->buf.phys_addr = 0;
		out->buf.size = 0;
	}
	if (encParam->srcEndFlag != 0) {
		doEncode = (Queue_Get_Cnt(ctx->encOutQ) > 0U) ? TRUE : FALSE;
	}

	// set encoding parameters
	doEncode = (doEncode || setEncodeParam(com, in, out, encParam));

	if (TRUE == com->pause) {
		doEncode = FALSE;
	}

	if (ctx->productID != PRODUCT_ID_420) {
		VPU_EncGiveCommand(ctx->handle, ENC_GET_QUEUE_STATUS, &qStatus);
		if (COMMAND_QUEUE_DEPTH == qStatus.instanceQueueCount) {
			doEncode = FALSE;
		}
		if ((in == NULL) && encParam->srcEndFlag != 0 && ctx->numReadyEncode == 0U) {
			doEncode = FALSE;
		}
	}

	result = changeDynamicParam(com, in, out);
	if (result != RETCODE_SUCCESS) {
		if (result == RETCODE_QUEUEING_FAILURE) {	// Just retry
			doEncode = FALSE;
		} else {
			ctx->stateDoing = FALSE;
			return FALSE;
		}
	}

	// The simple load balancer : To use this function,
	// call InitLoadBalancer() before decoding process.
	if (TRUE == doEncode) {
		if (in != NULL) {
			in->reuse = TRUE;
		}
		doEncode = LoadBalancerGetMyTurn((Uint32)ctx->handle->instIndex);
		if ((ctx->stateDoing == TRUE) && (ctx->productID == PRODUCT_ID_420)) {
			doEncode = FALSE;
		}
	}
	if (doEncode == TRUE) {
		if (in == NULL || in->last != (BOOL)0) {
			VLOG(TRACE, "%s[core%02d]%02d in->last = (%d)\n",
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
						FILE_TAG, com->coreIdx, com->instIdx, (in != NULL)? (Int32)in->last:-1);
		}
		if (DoEncodeVideo(com, in, out, encParam) == FALSE) {
			return FALSE;
		}
	}

	if (ctx->numReadyEncode == 0U) {
		/* all commonds done! will skip waitinterrupt and getoutput */
		VLOG(TRACE, "%s[core%02d]%02d doEncode=%d, srcEndFlag=%d, InstanceQueue: cmd=%d, report=%d.\n",
					FILE_TAG, com->coreIdx, com->instIdx,
					doEncode, encParam->srcEndFlag, qStatus.instanceQueueCount, qStatus.reportQueueCount);
		return TRUE;
	}

	ctx->curIntStatus = handlingInterruptFlag(com);
	intStatus = ctx->curIntStatus;
	if (intStatus == VIDEO_ENC_INT_STATUS_TIMEOUT) {
		if (ctx->productID == PRODUCT_ID_521) {
			HandleEncoderError(ctx->handle, ctx->frameIdx, NULL);
			VPU_SWReset((uint32_t)ctx->videoEncConfig.coreIdx, SW_RESET_SAFETY,
				ctx->handle);
		}
		if (ctx->productID == PRODUCT_ID_420) {
			PrintVpuStatus((uint32_t)ctx->videoEncConfig.coreIdx, (uint32_t)ctx->productID);
			VLOG(WARN, "%s[core%02d]%02d VPU interrupt wait timeout.\n", FILE_TAG, com->coreIdx, com->instIdx);
			VPU_SWReset((uint32_t)ctx->videoEncConfig.coreIdx, SW_RESET_SAFETY, ctx->handle);
		}
		ctx->stateDoing = FALSE;
		return FALSE;
	}
	if ((intStatus == VIDEO_ENC_INT_STATUS_FULL) ||
		(intStatus == VIDEO_ENC_INT_STATUS_LOW_LATENCY)) {
		encWrPtrSel = (intStatus ==
			VIDEO_ENC_INT_STATUS_FULL) ? GET_ENC_BSBUF_FULL_WRPTR :
			GET_ENC_LOW_LATENCY_WRPTR;
		VPU_EncGiveCommand(ctx->handle, ENC_WRPTR_SEL, &encWrPtrSel);

		return processBufFull(com, in, out, intStatus);
	}
#ifdef SUPPORT_SOURCE_RELEASE_INTERRUPT
	if (intStatus == VIDEO_ENC_INT_STATUS_SRC_RELEASED) {
		Uint32 srcBufFlag = 0;
		VPU_EncGiveCommand(ctx->handle, ENC_GET_SRC_BUF_FLAG,
			&srcBufFlag);
		for (i = 0; i < ctx->fbCount.srcFbNum; i++) {
			if ((srcBufFlag >> i) & 0x01) {
				ctx->encodedSrcFrmIdxArr[i] = 1;
			}
		}
		return TRUE;
	}
#endif
	if ((intStatus == VIDEO_ENC_INT_STATUS_SLICE) &&
		(ctx->productID == PRODUCT_ID_420)) {
		return processSliceBuf(com, in, out, encParam);
	}
	if (intStatus == VIDEO_ENC_INT_STATUS_NONE) {
		if ((in != NULL) && (ctx->productID == PRODUCT_ID_420)) {
			in->reuse = TRUE;
			out->reuse = TRUE;
		} else {
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
			out->reuse = (BOOL)PORT_CONTAINER_REUSE_WITHOUT_READER;
		}
		out->size = 0;
		// TODO check this //out->reuse = FALSE;
		// out->reuse = TRUE;
		return TRUE;	/* Try again */
	}

	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_HANDLING_INT,
		(void *)&lsnpHandlingInt);

	VPU_EncGiveCommand(ctx->handle, ENC_WRPTR_SEL, &encWrPtrSel);
	osal_memset(&encOutputInfo, 0x00, sizeof(EncOutputInfo));
	encOutputInfo.result = VPU_EncGetOutputInfo(ctx->handle, &encOutputInfo);
	if (ctx->productID == PRODUCT_ID_521) {
		if (encOutputInfo.result == RETCODE_REPORT_NOT_READY) {
			VLOG(INFO, "%s[core%02d]%02d Encoding is not completed!!!\n", FILE_TAG, com->coreIdx, com->instIdx);
			out->size = 0;
			out->reuse = TRUE;
			return TRUE;	/* Not encoded yet */
		}
		if (encOutputInfo.result == RETCODE_VLC_BUF_FULL) {
			VLOG(ERR, "%s[core%02d]%02d VLC BUFFER FULL!!! ALLOCATE MORE TASK BUFFER(%d)!!!\n",
				FILE_TAG, com->coreIdx, com->instIdx, ONE_TASKBUF_SIZE_FOR_CQ);
			return FALSE;
		}
		if (encOutputInfo.result != RETCODE_SUCCESS) {
			// Notes: if watchdog timeout, drop this frame.
			if (encOutputInfo.errorReason == WAVE5_SYSERR_WATCHDOG_TIMEOUT) {
				VLOG(WARN, "%s[core%02d]%02d Fail to encode error = %d, 0x%x\n",
					FILE_TAG, com->coreIdx, com->instIdx,
					encOutputInfo.result, encOutputInfo.errorReason);
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				result = RETCODE_SUCCESS;
			} else {
				/* ERROR */
				VLOG(ERR, "%s[core%02d]%02d Fail to encode error = %d, 0x%x\n", FILE_TAG, com->coreIdx, com->instIdx,
					encOutputInfo.result, encOutputInfo.errorReason);
				ChekcAndPrintDebugInfo(ctx->handle, TRUE, encOutputInfo.result);
				HandleEncoderError(ctx->handle, (Uint32)encOutputInfo.encPicCnt,
					&encOutputInfo);
				VPU_SWReset((Uint32)ctx->videoEncConfig.coreIdx, SW_RESET_SAFETY,
					ctx->handle);
				ctx->stateDoing = FALSE;
				return FALSE;
			}
		}
	}
	if (ctx->productID == PRODUCT_ID_420) {
		if (encOutputInfo.result != RETCODE_SUCCESS) {
			VLOG(ERR, "%s[core%02d]%02d VPU_EncGetOutputInfo failed Error code is 0x%x.\n",
				FILE_TAG, com->coreIdx, com->instIdx, encOutputInfo.result);
			if (encOutputInfo.result == RETCODE_STREAM_BUF_FULL) {
				VLOG(ERR, "%s[core%02d]%02d RETCODE_STREAM_BUF_FULL\n", FILE_TAG, com->coreIdx, com->instIdx);
			} else if (encOutputInfo.result ==
				RETCODE_MEMORY_ACCESS_VIOLATION ||
				encOutputInfo.result == RETCODE_CP0_EXCEPTION ||
				encOutputInfo.result == RETCODE_ACCESS_VIOLATION_HW) {
				PrintMemoryAccessViolationReason((Uint32)ctx->videoEncConfig.coreIdx,
					(void*)&encOutputInfo);
				PrintVpuStatus((Uint32)ctx->videoEncConfig.coreIdx, (Uint32)ctx->productID);
				VPU_SWReset((Uint32)ctx->videoEncConfig.coreIdx, SW_RESET_SAFETY,
					ctx->handle);
			} else {
				PrintVpuStatus((Uint32)ctx->videoEncConfig.coreIdx, (Uint32)ctx->productID);
				VPU_SWReset((Uint32)ctx->videoEncConfig.coreIdx, SW_RESET_SAFETY,
					ctx->handle);
			}
			ctx->stateDoing = FALSE;
			return FALSE;
		} else {
			ctx->stateDoing = FALSE;
		}
	}

	if (encOutputInfo.reconFrameIndex == RECON_IDX_FLAG_CHANGE_PARAM) {
		VLOG(TRACE, "%s[core%02d]%02d CHANGE PARAMETER!\n", FILE_TAG, com->coreIdx, com->instIdx);
		if ((in != NULL) && (ctx->productID == PRODUCT_ID_420)) {
			in->reuse = TRUE;
		}
		out->size = 0;
		out->reuse = TRUE;
		return TRUE;	/* Try again */
	} else {
		DisplayEncodedInformation(ctx->handle,
			ctx->encOpenParam.bitstreamFormat,
			ctx->frameIdx, &encOutputInfo,
			encParam->srcEndFlag,
			encParam->srcIdx,
			ctx->videoEncConfig.performance);
	}
	lsnpPicDone.handle = ctx->handle;
	lsnpPicDone.output = &encOutputInfo;
	lsnpPicDone.fullInterrupted = ctx->fullInterrupt;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_GET_OUTPUT_INFO,
		(void *)&lsnpPicDone);
	if (encOutputInfo.result != RETCODE_SUCCESS) {
		ctx->stateDoing = FALSE;
		return FALSE;
	}

	if (ctx->productID == PRODUCT_ID_521) {
		for (i = 0; i < ctx->fbCount.srcFbNum; i++) {
			if ((encOutputInfo.releaseSrcFlag >> i) & 0x01U) {
				ctx->encodedSrcFrmIdxArr[i] = 1;
			}
		}
	}
#if defined(J5) || defined(J6)
	if ((ctx->videoEncConfig.external_framebuffer != FALSE) &&
		(encParam->sourceFrame != NULL) &&
		(encOutputInfo.encSrcIdx >= 0) && (encOutputInfo.encSrcIdx < (Int32)ctx->fbCount.srcFbNum)) {
		mapInPhysAddrUnref(ctx, &ctx->srcFb[encOutputInfo.encSrcIdx]);
	// 	unmapInPhysAddr(ctx, ctx->videoEncConfig.coreIdx,
	// 		ctx->handle->instIndex, &ctx->srcFb[encOutputInfo.encSrcIdx]);
	}
#endif

	ctx->fullInterrupt = FALSE;

	if ((in != NULL) && (ctx->productID == PRODUCT_ID_420)) {
		in->reuse = FALSE;
		if ((in->srcFbIndex >= 0) && (in->srcFbIndex <
			(Int32)ctx->fbCount.srcFbNum)) {
			ctx->encodedSrcFrmIdxArr[in->srcFbIndex] = 1;
		}
	}

	if (ctx->encOpenParam.ringBufferEnable != 0) {
		out->buf.phys_addr = (PhysicalAddress)encOutputInfo.rdPtr;
		out->size = encOutputInfo.bitstreamSize;
		if (encOutputInfo.errorReason == WAVE5_SYSERR_WATCHDOG_TIMEOUT) {
			out->reuse = FALSE;
		} else {
			out->reuse = (out->size == 0U) ? TRUE : FALSE;
		}
	} else {
		if (findEsBuffer(ctx, encOutputInfo.bitstreamBuffer, &out->buf) == FALSE) {
			VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to find buffer(0x%llx)\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__,
				encOutputInfo.bitstreamBuffer);
			ctx->stateDoing = FALSE;
			return FALSE;
		}
		if ((encOutputInfo.encSrcIdx >= 0) &&
			(encOutputInfo.encSrcIdx < (Int32)ctx->fbCount.srcFbNum)) {
			encOutputInfo.frameStartAddr =
				ctx->srcFb[encOutputInfo.encSrcIdx].bufY;
			encOutputInfo.frameSize =
				ctx->srcFb[encOutputInfo.encSrcIdx].size;
			encOutputInfo.longterm_ref_type =
				(Uint32)ctx->longtermFlag[encOutputInfo.encSrcIdx];
			if (ctx->vbPrefixSeiNalInfo[encOutputInfo.encSrcIdx] != NULL) {
				osal_memset(ctx->vbPrefixSeiNalInfo[encOutputInfo.encSrcIdx],
					0x00, sizeof(mc_external_user_data_info_t));
			}
		} else {
			encOutputInfo.longterm_ref_type = 0;
		}
		gop_size =
			ctx->videoEncConfig.codec_ctx.video_enc_params.gop_params.custom_gop_size;
		if ((gop_size == 0) || (encOutputInfo.encVclNut == (int32_t)MC_H264_NALU_TYPE_IDR)
			|| (encOutputInfo.encVclNut == (int32_t)MC_H265_NALU_TYPE_IDR)
			|| ((encOutputInfo.encGopPicIdx == 0) && (ctx->productID == PRODUCT_ID_420))) {
			encOutputInfo.temporal_id = 0;
		} else {
			if ((ctx->productID == PRODUCT_ID_420) && (encOutputInfo.encGopPicIdx > 0) &&
				(encOutputInfo.encGopPicIdx <= gop_size)) {
				encOutputInfo.temporal_id =
					ctx->videoEncConfig.codec_ctx.video_enc_params.gop_params.
					custom_gop_pic_param[encOutputInfo.encGopPicIdx - 1].temporal_id;
			} else if ((ctx->productID == PRODUCT_ID_521) && (encOutputInfo.encGopPicIdx >= 0) &&
				(encOutputInfo.encGopPicIdx < gop_size)) {
				encOutputInfo.temporal_id =
					ctx->videoEncConfig.codec_ctx.video_enc_params.gop_params.
					custom_gop_pic_param[encOutputInfo.encGopPicIdx].temporal_id;
			} else {
				encOutputInfo.temporal_id = 0;
			}
		}
		out->size = encOutputInfo.bitstreamSize;
		if (encOutputInfo.errorReason == WAVE5_SYSERR_WATCHDOG_TIMEOUT) {
			out->reuse = FALSE;
		} else {
			out->reuse = (out->size == 0U) ? TRUE : FALSE;
		}
		if (ctx->productID == PRODUCT_ID_420 &&
			ctx->sliceBufTrigger != 0) {
			out->rdPtr = ctx->slicePaWrPtr;
			out->wrPtr = (PhysicalAddress)encOutputInfo.wrPtr;
			out->size = (uint32_t)encOutputInfo.wrPtr - (uint32_t)ctx->slicePaWrPtr;
			out->reuse = FALSE;
			osal_memcpy(&out->newBsBuf, &ctx->sliceBuffer, sizeof(out->newBsBuf));
		}
		out->info = encOutputInfo;
		ctx->numEncoded++;
		if (encOutputInfo.reconFrameIndex != RECON_IDX_FLAG_ENC_DELAY) {
			ctx->numReadyEncode--;
		}
	}

	// Finished encoding a frame
	if (encOutputInfo.reconFrameIndex == RECON_IDX_FLAG_ENC_END) {
		if ((ctx->videoEncConfig.outNum != encOutputInfo.encPicCnt) &&
			(ctx->videoEncConfig.outNum != -1)) {
			VLOG(ERR, "%s[core%02d]%02d outnum(%d) != encoded cnt(%d)\n",
				FILE_TAG, com->coreIdx, com->instIdx, ctx->videoEncConfig.outNum,
				encOutputInfo.encPicCnt);
			ctx->stateDoing = FALSE;
			return FALSE;
		}
		out->last = TRUE;	// Send finish signal
		out->reuse = FALSE;
		VLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream(size=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, out->size);
		ctx->stateDoing = FALSE;
		com->terminate = TRUE;
		//to read remain data
		if (ctx->encOpenParam.ringBufferEnable != 0 &&
			ctx->encOpenParam.ringBufferWrapEnable == 0) {
			if (out != NULL) {
				out->rdPtr = (PhysicalAddress)encOutputInfo.rdPtr;
				out->wrPtr = (PhysicalAddress)encOutputInfo.wrPtr;
				out->size = (uint32_t)encOutputInfo.wrPtr -
					(uint32_t)encOutputInfo.rdPtr;
			}
		}
	}

	if (ctx->productID == PRODUCT_ID_420) {
		osal_memset(&ctx->sliceBuffer, 0x00, sizeof(ctx->sliceBuffer));
		ctx->slicePaWrPtr = 0;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL writeUserVuiRbsp(VideoEncEncoderCtx * ctx) {
	avc_vui_info_t h264_vui;
	h265_vui_param_t h265_vui;
	Uint32 rbspCnt = 0, rbspBitCnt = 0;
	int32_t i;
	Uint8 *pVuiRbspBuf = NULL;
	spp_enc_context context = NULL;
	mc_video_vui_params_t *params = NULL;
	ComponentImpl *com = (ComponentImpl *)ctx->component;

	if ((ctx->encOpenParam.encodeVuiRbsp == 0U) &&
		(ctx->changeParam.encodeVuiRbsp == 0U)) {
		VLOG(ERR, "%s[core%02d]%02d Fail to write vui data due to disabled vui setting!\n",
			FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	params = &ctx->videoEncConfig.vui_params;

	if (ctx->videoEncConfig.stdMode == STD_AVC) {
		osal_memset(&h264_vui, 0x00, sizeof(h264_vui));
		h264_vui.aspect_ratio_info_present_flag =
			params->h264_vui.aspect_ratio_info_present_flag;
		h264_vui.aspect_ratio_idc =
			params->h264_vui.aspect_ratio_idc;
		h264_vui.sar_height = params->h264_vui.sar_height;
		h264_vui.sar_width = params->h264_vui.sar_width;
		h264_vui.overscan_info_present_flag =
			params->h264_vui.overscan_info_present_flag;
		h264_vui.overscan_appropriate_flag =
			params->h264_vui.overscan_appropriate_flag;
		h264_vui.video_signal_type_present_flag =
			params->h264_vui.video_signal_type_present_flag;
		h264_vui.video_format = params->h264_vui.video_format;
		h264_vui.video_full_range_flag = params->h264_vui.video_full_range_flag;
		h264_vui.colour_description_present_flag =
			params->h264_vui.colour_description_present_flag;
		h264_vui.colour_primaries = params->h264_vui.colour_primaries;
		h264_vui.transfer_characteristics =
			params->h264_vui.transfer_characteristics;
		h264_vui.matrix_coefficients = params->h264_vui.matrix_coefficients;
		h264_vui.vui_timing_info_present_flag =
			params->h264_vui.vui_timing_info_present_flag;
		h264_vui.vui_num_units_in_tick =
			params->h264_vui.vui_num_units_in_tick;
		h264_vui.vui_time_scale =
			params->h264_vui.vui_time_scale;
		h264_vui.vui_fixed_frame_rate_flag =
			params->h264_vui.vui_fixed_frame_rate_flag;
		h264_vui.bitstream_restriction_flag =
			params->h264_vui.bitstream_restriction_flag;
	} else if (ctx->videoEncConfig.stdMode == STD_HEVC) {
		osal_memset(&h265_vui, 0x00, sizeof(h265_vui));
		h265_vui.aspect_ratio_info_present_flag =
			params->h265_vui.aspect_ratio_info_present_flag;
		h265_vui.aspect_ratio_idc =
			params->h265_vui.aspect_ratio_idc;
		h265_vui.sar_height = params->h265_vui.sar_height;
		h265_vui.sar_width = params->h265_vui.sar_width;
		h265_vui.overscan_info_present_flag =
			params->h265_vui.overscan_info_present_flag;
		h265_vui.overscan_appropriate_flag =
			params->h265_vui.overscan_appropriate_flag;
		h265_vui.video_signal_type_present_flag =
			params->h265_vui.video_signal_type_present_flag;
		h265_vui.video_format = params->h265_vui.video_format;
		h265_vui.video_full_range_flag = params->h265_vui.video_full_range_flag;
		h265_vui.colour_description_present_flag =
			params->h265_vui.colour_description_present_flag;
		h265_vui.colour_primaries = params->h265_vui.colour_primaries;
		h265_vui.transfer_characteristics =
			params->h265_vui.transfer_characteristics;
		h265_vui.matrix_coefficients = params->h265_vui.matrix_coefficients;
		h265_vui.vui_timing_info_present_flag =
			params->h265_vui.vui_timing_info_present_flag;
		h265_vui.vui_num_units_in_tick =
			params->h265_vui.vui_num_units_in_tick;
		h265_vui.vui_time_scale =
			params->h265_vui.vui_time_scale;
		h265_vui.vui_poc_proportional_to_timing_flag =
			params->h265_vui.vui_poc_proportional_to_timing_flag;
		h265_vui.vui_num_ticks_poc_diff_one_minus1 =
			(int32_t)params->h265_vui.vui_num_ticks_poc_diff_one_minus1;
		h265_vui.bitstream_restriction_flag =
			params->h265_vui.bitstream_restriction_flag;
	} else {
		VLOG(ERR, "%s[core%02d]%02d Fail to write sei data!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pVuiRbspBuf = (Uint8*)osal_malloc(VUI_HRD_RBSP_BUF_SIZE);
	if (pVuiRbspBuf == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate vui temp buffer!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	osal_memset(pVuiRbspBuf, 0, VUI_HRD_RBSP_BUF_SIZE);

	context = spp_enc_init(pVuiRbspBuf, VUI_HRD_RBSP_BUF_SIZE, 0);
	if (context == NULL) {
		osal_free(pVuiRbspBuf);
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate spp enc context!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	spp_enc_init_rbsp(context);
	if (ctx->videoEncConfig.stdMode == STD_AVC) {
		spp_enc_put_bits(context, h264_vui.aspect_ratio_info_present_flag, 1);
		if (h264_vui.aspect_ratio_info_present_flag) {
			spp_enc_put_bits(context, h264_vui.aspect_ratio_idc, 8);
			if (h264_vui.aspect_ratio_idc == (uint32_t)EXTENDED_SAR) {
				spp_enc_put_bits(context, h264_vui.sar_width, 16);
				spp_enc_put_bits(context, h264_vui.sar_height, 16);
			}
		}
		spp_enc_put_bits(context, h264_vui.overscan_info_present_flag, 1);
		if (h264_vui.overscan_info_present_flag) {
			spp_enc_put_bits(context, h264_vui.overscan_appropriate_flag, 1);
		}
		spp_enc_put_bits(context, h264_vui.video_signal_type_present_flag, 1);
		if (h264_vui.video_signal_type_present_flag) {
			spp_enc_put_bits(context, h264_vui.video_format, 3);
			spp_enc_put_bits(context, h264_vui.video_full_range_flag, 1);
			spp_enc_put_bits(context, h264_vui.colour_description_present_flag, 1);
			if (h264_vui.colour_description_present_flag) {
				spp_enc_put_bits(context, h264_vui.colour_primaries, 8);
				spp_enc_put_bits(context, h264_vui.transfer_characteristics, 8);
				spp_enc_put_bits(context, h264_vui.matrix_coefficients, 8);
			}
		}
		spp_enc_put_bits(context, h264_vui.chroma_loc_info_present_flag, 1);
		if (h264_vui.chroma_loc_info_present_flag) {
			spp_enc_put_ue(context, (uint32_t)h264_vui.chroma_sample_loc_type_bottom_field);
			spp_enc_put_ue(context, (uint32_t)h264_vui.chroma_sample_loc_type_top_field);
		}
		spp_enc_put_bits(context, h264_vui.vui_timing_info_present_flag, 1);
		if (h264_vui.vui_timing_info_present_flag) {
			spp_enc_put_bits(context, h264_vui.vui_num_units_in_tick, 32);
			spp_enc_put_bits(context, h264_vui.vui_time_scale, 32);
			spp_enc_put_bits(context, h264_vui.vui_fixed_frame_rate_flag, 1);
		}
		spp_enc_put_bits(context, h264_vui.nal_hrd_parameters_present_flag, 1);
		if (h264_vui.nal_hrd_parameters_present_flag) {
			spp_enc_put_ue(context, ((Uint32)h264_vui.nal_hrd.cpb_cnt - 1U));
			spp_enc_put_bits(context, h264_vui.nal_hrd.bit_rate_scale, 4);
			spp_enc_put_bits(context, h264_vui.nal_hrd.cbp_size_scale, 4);
			for (i = 0; i < h264_vui.nal_hrd.cpb_cnt; i++) {
				spp_enc_put_ue(context, h264_vui.nal_hrd.bit_rate_value[i] - 1U);
				spp_enc_put_ue(context, h264_vui.nal_hrd.cpb_size_value[i] - 1U);
				spp_enc_put_bits(context, ((Uint32)h264_vui.nal_hrd.cbr_flag[i] - 1U), 1);
			}
			spp_enc_put_bits(context, (uint32_t)h264_vui.nal_hrd.initial_cpb_removal_delay_length, 5);
			spp_enc_put_bits(context, (uint32_t)h264_vui.nal_hrd.cpb_removal_delay_length, 5);
			spp_enc_put_bits(context, (uint32_t)h264_vui.nal_hrd.dpb_output_delay_length, 5);
			spp_enc_put_bits(context, (uint32_t)h264_vui.nal_hrd.time_offset_length, 5);
		}
		spp_enc_put_bits(context, h264_vui.vcl_hrd_parameters_present_flag, 1);
		if (h264_vui.vcl_hrd_parameters_present_flag) {
			spp_enc_put_ue(context, ((Uint32)h264_vui.vcl_hrd.cpb_cnt - 1U));
			spp_enc_put_bits(context, h264_vui.vcl_hrd.bit_rate_scale, 4);
			spp_enc_put_bits(context, h264_vui.vcl_hrd.cbp_size_scale, 4);
			for (i = 0; i < h264_vui.vcl_hrd.cpb_cnt; i++) {
				spp_enc_put_ue(context, h264_vui.vcl_hrd.bit_rate_value[i] - 1U);
				spp_enc_put_ue(context, h264_vui.vcl_hrd.cpb_size_value[i] - 1U);
				spp_enc_put_bits(context, ((Uint32)h264_vui.vcl_hrd.cbr_flag[i] - 1U), 1);
			}
			spp_enc_put_bits(context, (uint32_t)h264_vui.vcl_hrd.initial_cpb_removal_delay_length, 5);
			spp_enc_put_bits(context, (uint32_t)h264_vui.vcl_hrd.cpb_removal_delay_length, 5);
			spp_enc_put_bits(context, (uint32_t)h264_vui.vcl_hrd.dpb_output_delay_length, 5);
			spp_enc_put_bits(context, (uint32_t)h264_vui.vcl_hrd.time_offset_length, 5);
		}
		if (h264_vui.nal_hrd_parameters_present_flag != 0U ||
			h264_vui.vcl_hrd_parameters_present_flag != 0U) {
			spp_enc_put_bits(context, h264_vui.low_delay_hrd_flag, 1);
		}
		spp_enc_put_bits(context, h264_vui.pic_struct_present_flag, 1);
		spp_enc_put_bits(context, h264_vui.bitstream_restriction_flag, 1);
		if (h264_vui.bitstream_restriction_flag) {
			spp_enc_put_bits(context,
				h264_vui.motion_vectors_over_pic_boundaries_flag, 1);
			spp_enc_put_ue(context, (uint32_t)h264_vui.max_bytes_per_pic_denom);
			spp_enc_put_ue(context, (uint32_t)h264_vui.max_bits_per_mincu_denom);
			spp_enc_put_ue(context, (uint32_t)h264_vui.log2_max_mv_length_horizontal);
			spp_enc_put_ue(context, (uint32_t)h264_vui.log2_max_mv_length_vertical);
			spp_enc_put_ue(context, (uint32_t)h264_vui.max_num_reorder_frames);
			spp_enc_put_ue(context, (uint32_t)h264_vui.max_dec_frame_buffering);
		}
	} else {
		spp_enc_put_bits(context, h265_vui.aspect_ratio_info_present_flag, 1);
		if (h265_vui.aspect_ratio_info_present_flag) {
			spp_enc_put_bits(context, h265_vui.aspect_ratio_idc, 8);
			if (h265_vui.aspect_ratio_idc == (uint32_t)EXTENDED_SAR) {
				spp_enc_put_bits(context, h265_vui.sar_width, 16);
				spp_enc_put_bits(context, h265_vui.sar_height, 16);
			}
		}
		spp_enc_put_bits(context, h265_vui.overscan_info_present_flag, 1);
		if (h265_vui.overscan_info_present_flag) {
			spp_enc_put_bits(context, h265_vui.overscan_appropriate_flag, 1);
		}
		spp_enc_put_bits(context, h265_vui.video_signal_type_present_flag, 1);
		if (h265_vui.video_signal_type_present_flag) {
			spp_enc_put_bits(context, h265_vui.video_format, 3);
			spp_enc_put_bits(context, h265_vui.video_full_range_flag, 1);
			spp_enc_put_bits(context, h265_vui.colour_description_present_flag, 1);
			if (h265_vui.colour_description_present_flag) {
				spp_enc_put_bits(context, h265_vui.colour_primaries, 8);
				spp_enc_put_bits(context, h265_vui.transfer_characteristics, 8);
				spp_enc_put_bits(context, h265_vui.matrix_coefficients, 8);
			}
		}
		spp_enc_put_bits(context, h265_vui.chroma_loc_info_present_flag, 1);
		if (h265_vui.chroma_loc_info_present_flag) {
			spp_enc_put_ue(context, (uint32_t)h265_vui.chroma_sample_loc_type_bottom_field);
			spp_enc_put_ue(context, (uint32_t)h265_vui.chroma_sample_loc_type_top_field);
		}
		spp_enc_put_bits(context, h265_vui.neutral_chroma_indication_flag, 1);
		spp_enc_put_bits(context, h265_vui.field_seq_flag, 1);
		spp_enc_put_bits(context, h265_vui.frame_field_info_present_flag, 1);
		spp_enc_put_bits(context, h265_vui.default_display_window_flag, 1);
		if (h265_vui.default_display_window_flag) {
			spp_enc_put_ue(context, (Uint32)h265_vui.def_disp_win.left);
			spp_enc_put_ue(context, (Uint32)h265_vui.def_disp_win.right);
			spp_enc_put_ue(context, (Uint32)h265_vui.def_disp_win.top);
			spp_enc_put_ue(context, (Uint32)h265_vui.def_disp_win.bottom);
		}
		spp_enc_put_bits(context, h265_vui.vui_timing_info_present_flag, 1);
		if (h265_vui.vui_timing_info_present_flag) {
			spp_enc_put_bits(context, h265_vui.vui_num_units_in_tick, 32);
			spp_enc_put_bits(context, h265_vui.vui_time_scale, 32);
			spp_enc_put_bits(context, h265_vui.vui_poc_proportional_to_timing_flag, 1);
			if (h265_vui.vui_poc_proportional_to_timing_flag) {
				spp_enc_put_ue(context, (uint32_t)h265_vui.vui_num_ticks_poc_diff_one_minus1);
			}
			h265_vui.vui_hrd_parameters_present_flag = 0;
			spp_enc_put_bits(context, h265_vui.vui_hrd_parameters_present_flag, 1);
			if (h265_vui.vui_hrd_parameters_present_flag) {
				// TODO(lei.zhu) add the hrd
			}
		}
		spp_enc_put_bits(context, h265_vui.bitstream_restriction_flag, 1);
		if (h265_vui.bitstream_restriction_flag) {
			spp_enc_put_bits(context, h265_vui.tiles_fixed_structure_flag, 1);
			spp_enc_put_bits(context,
				h265_vui.motion_vectors_over_pic_boundaries_flag, 1);
			spp_enc_put_bits(context, h265_vui.restricted_ref_pic_lists_flag, 1);
			spp_enc_put_ue(context, h265_vui.min_spatial_segmentation_idc);
			spp_enc_put_ue(context, h265_vui.max_bytes_per_pic_denom);
			spp_enc_put_ue(context, h265_vui.max_bits_per_mincu_denom);
			spp_enc_put_ue(context, h265_vui.log2_max_mv_length_horizontal);
			spp_enc_put_ue(context, h265_vui.log2_max_mv_length_vertical);
		}
	}
	spp_enc_flush(context);

	rbspCnt = spp_enc_get_nal_cnt(context);
	rbspBitCnt = spp_enc_get_rbsp_bit(context);

	vdi_write_memory(ctx->videoEncConfig.coreIdx, ctx->vbVuiRbsp.phys_addr,
		pVuiRbspBuf, (Int32)rbspCnt, (int32_t)VDI_128BIT_BIG_ENDIAN);
#ifdef CONFIG_HOBOT_CODEC_PAC
if (vdi_flush_dma_memory(ctx->videoEncConfig.coreIdx, &ctx->vbVuiRbsp, 0, ctx->vbVuiRbsp.size, 0, 0) < 0) {
	VLOG(ERR, "%s  %d  fails to flush buffer(phy=0x%llx, size=%d).\n",
		FILE_TAG, __LINE__, ctx->vbVuiRbsp.phys_addr, ctx->vbVuiRbsp.size);
	return RETCODE_FAILURE;
}
#endif

	ctx->encOpenParam.vuiRbspDataAddr = ctx->vbVuiRbsp.iova;
	ctx->encOpenParam.vuiRbspDataSize = rbspBitCnt;
	osal_free(pVuiRbspBuf);
	spp_enc_deinit(context);

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL getScalingList(UserScalingList * sl, CodStd stdMode,
				mc_video_transform_params_t * trans)
{
	const Uint32 scaling_list_size[SCALING_LIST_SIZE_NUM] = { 16, 64, 64, 64 };
	Uint32 i = 0;
	Uint32 mat_id, num_coef = 0;
	int32_t size_id;
	Uint8 *src = NULL;
	Uint8 *ref = NULL;
	Uint8 *sclaing_list_array = NULL;

	if (stdMode == STD_AVC) {
		for (size_id = (int32_t)SCALING_LIST_4x4; size_id < (int32_t)SCALING_LIST_16x16; size_id++) {	// for 4, 8
			num_coef = scaling_list_size[size_id];	//lint !e644
			for (mat_id = 0; mat_id < SL_NUM_MATRIX; mat_id++) {	// for intra_y, intra_cb, intra_cr, inter_y, inter_cb, inter_cr
				if ((size_id == (int32_t)SCALING_LIST_8x8) && (mat_id % 3U != 0U)) {
					continue;
				}
				if (size_id == (int32_t)SCALING_LIST_4x4) {
					sclaing_list_array = trans->h264_transform.scaling_list_4x4[mat_id];
				} else {	//SCALING_LIST_8x8
					sclaing_list_array = trans->h264_transform.scaling_list_8x8[mat_id/3U];
				}
				src = GetSLAddr(sl, (Uint32)size_id, mat_id);
				for (i = 0; i < num_coef; i++) {
					if ((stdMode == STD_AVC) && (sclaing_list_array[i] < 4U)) {
						VLOG(ERR, "%s Error: invald value in scaling list "
							"matrix(%d %d), And value should greater equal "
							"to 4\n", FILE_TAG, size_id, sclaing_list_array[i]);
						return FALSE;
					}
					//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
					src[i] = sclaing_list_array[i];
				}
			}
		}
	} else {
		for (size_id = (int32_t)SCALING_LIST_4x4; size_id < (int32_t)SCALING_LIST_SIZE_NUM; size_id++) {	// for 4, 8, 16, 32
			num_coef = scaling_list_size[size_id];	//lint !e644
			for (mat_id = 0; mat_id < SL_NUM_MATRIX; mat_id++) {	// for intra_y, intra_cb, intra_cr, inter_y, inter_cb, inter_cr
				if (size_id == (int32_t)SCALING_LIST_4x4) {
					sclaing_list_array = trans->h265_transform.scaling_list_4x4[mat_id];
				} else if (size_id == (int32_t)SCALING_LIST_8x8) {
					sclaing_list_array = trans->h265_transform.scaling_list_8x8[mat_id];
				} else if (size_id == (int32_t)SCALING_LIST_16x16) {
					sclaing_list_array = trans->h265_transform.scaling_list_16x16[mat_id];
				} else {	// SCALING_LIST_32x32
					sclaing_list_array = trans->h265_transform.scaling_list_32x32[mat_id/3U];
				}
				src = GetSLAddr(sl, (Uint32)size_id, mat_id);
				if (size_id == (int32_t)SCALING_LIST_32x32 && (mat_id % 3U != 0U)) {	// derive scaling list of chroma32x32 from that of chrom16x16
					ref = GetSLAddr(sl, (Uint32)SCALING_LIST_16x16, mat_id);
					for (i = 0; i < num_coef; i++) {
						//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
						src[i] = ref[i];
					}
				} else {
					for (i = 0; i < num_coef; i++) {
						//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
						src[i] = sclaing_list_array[i];
					}
					if (size_id == (int32_t)SCALING_LIST_16x16) {
						sl->s16dc[mat_id] = trans->h265_transform.scaling_list_dc_16x16[mat_id];
					} else if (size_id == (int32_t)SCALING_LIST_32x32) {
						sl->s32dc[mat_id / 3U] = trans->h265_transform.scaling_list_dc_32x32[mat_id / 3U];
					} else {
						VLOG(ERR, "%sError: Invalid size_id %d.\n", FILE_TAG, size_id);
					}
				}
			}
		}
	}

	return TRUE;
}

static BOOL allocateCustomBuffer(EncHandle handle, ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	VideoEncConfig videoEncConfig = ctx->videoEncConfig;
	EncInfo *pEncInfo;
	EncOpenParam *pOpenParam;
	EncWaveParam *pParam;

	pEncInfo = &handle->CodecInfo->encInfo;
	pOpenParam = &pEncInfo->openParam;
	pParam = &pOpenParam->EncStdParam.waveParam;

	/* Allocate Buffer and Set Data */
	if (pParam->customLambdaEnable) {
		ctx->vbCustomLambda.size = 0x200;
		if (vdi_allocate_dma_memory
			(videoEncConfig.coreIdx, &ctx->vbCustomLambda, ENC_ETC,
			ctx->handle->instIndex) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate Lambda map buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
			return FALSE;
		}
		pParam->customLambdaAddr = ctx->vbCustomLambda.iova;

		ParseCustomLambda(ctx->customLambda, videoEncConfig.custom_lambda_file);
		vdi_write_memory(videoEncConfig.coreIdx,
			ctx->vbCustomLambda.phys_addr,
			(Uint8 *)&ctx->customLambda[0],
			(int32_t)sizeof(ctx->customLambda), (int32_t)VDI_LITTLE_ENDIAN);
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL openEncoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	SecAxiUse secAxiUse;
	MirrorDirection mirrorDirection;
	RetCode result;
	CNMComListenerEncOpen lspn = { 0 };

	ctx->stateDoing = TRUE;

	ctx->encOpenParam.bitstreamBuffer = ctx->bsBuf.bs[0].iova;
	ctx->encOpenParam.bitstreamBufferSize = ctx->bsBuf.bs[0].size;
	//mc_video_print_videoEnc_params(&ctx->encOpenParam, &ctx->videoEncConfig);
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx->encOpenParam.cmd_prio = ((MCTaskContext *)(com->taskCtx))->priority;
#endif
	result = VPU_EncOpen(&ctx->handle, &ctx->encOpenParam, com->instIdx);
	if (result != RETCODE_SUCCESS) {
		if (result == RETCODE_VPU_RESPONSE_TIMEOUT) {
			VLOG(INFO, "%s[core%02d]%02d VPU_EncOpen timeout Error code is 0x%x \n",
				FILE_TAG, com->coreIdx, com->instIdx, result);
			VPU_InitWithBitcode((uint32_t)ctx->videoEncConfig.coreIdx, ctx->firmware,
				ctx->firmwareSize, ctx->fwPath);
			return TRUE;
		}
		VLOG(ERR, "%s[core%02d]%02d VPU_EncOpen failed Error code is 0x%x \n", FILE_TAG, com->coreIdx, com->instIdx, result);
		return FALSE;
	}

	if (com->debugLevel >= DEBUG_LEVEL5) {
		VPU_EncGiveCommand(ctx->handle, ENABLE_LOGGING, NULL);
	}
	LoadBalancerAddInstance((uint32_t)ctx->handle->instIndex);

	if (ctx->productID == PRODUCT_ID_420) {
		PrintVpuVersionInfo((Uint32)ctx->videoEncConfig.coreIdx);
	}

	if (allocateCustomBuffer(ctx->handle, com) == FALSE) {
		return FALSE;
	}

	lspn.handle = ctx->handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_OPEN, (void *)&lspn);

	if (ctx->videoEncConfig.rotAngle != 0) {
		VPU_EncGiveCommand(ctx->handle, ENABLE_ROTATION, NULL);
		VPU_EncGiveCommand(ctx->handle, SET_ROTATION_ANGLE,
			&ctx->videoEncConfig.rotAngle);
	}

	if (ctx->videoEncConfig.mirDir != MIRDIR_NONE) {
		VPU_EncGiveCommand(ctx->handle, ENABLE_MIRRORING, NULL);
		mirrorDirection = (MirrorDirection) ctx->videoEncConfig.mirDir;
		VPU_EncGiveCommand(ctx->handle, SET_MIRROR_DIRECTION,
			&mirrorDirection);
	}

	osal_memset(&secAxiUse, 0x00, sizeof(SecAxiUse));
	if (ctx->productID == PRODUCT_ID_420) {
		// USE_IMD_INTERNAL_BUF
		secAxiUse.u.wave.useEncImdEnable =
			((Uint32)ctx->videoEncConfig.secondaryAXI & 0x1U) != 0U ? 1 : 0;
		// USE_RDO_INTERNAL_BUF
		secAxiUse.u.wave.useEncRdoEnable =
			((Uint32)ctx->videoEncConfig.secondaryAXI & 0x2U) != 0U ? 1 : 0;
		// USE_LF_INTERNAL_BUF
		secAxiUse.u.wave.useEncLfEnable =
			((Uint32)ctx->videoEncConfig.secondaryAXI & 0x4U) != 0U ? 1 : 0;
	} else {
		// USE_RDO_INTERNAL_BUF
		secAxiUse.u.wave.useEncRdoEnable =
			((Uint32)ctx->videoEncConfig.secondaryAXI & 0x1U) != 0U ? 1 : 0;
		// USE_LF_INTERNAL_BUF
		secAxiUse.u.wave.useEncLfEnable =
			((Uint32)ctx->videoEncConfig.secondaryAXI & 0x2U) != 0U ? 1 : 0;
	}
	VPU_EncGiveCommand(ctx->handle, SET_SEC_AXI, &secAxiUse);
	VPU_EncGiveCommand(ctx->handle, SET_CYCLE_PER_TICK, (void *)&ctx->cyclePerTick);

	ctx->subFrameSyncCfg.subFrameSyncOn = ctx->videoEncConfig.subFrameSyncEn;
	ctx->stateDoing = FALSE;

	return TRUE;
}

static void check_user_modified_vlcbufsize(ComponentImpl *com, Uint32 width, Uint32 height, Uint32 fwVlcBufSize, Uint32 userVlcBufSize)
{
	// up to 10KB, for codec handle
	Uint32 res_param_bufsize = 10 * 1024;
	// ALIGN64(seq->width_in_mb* seq->height_in_mb) * AVC_ENC_INFO_FIFO_MB_SIZE
	Uint32 vcore_param_bufsize = VPU_ALIGN64(width/16U * height/16U) * 8U;
	Uint32 fw_min_vlcBufSize = (fwVlcBufSize / (Uint32)VLC_BUF_NUM) +
		(res_param_bufsize + vcore_param_bufsize) * COMMAND_QUEUE_DEPTH;

	if (userVlcBufSize < fw_min_vlcBufSize) {
		VLOG(TRACE, "%s[core%02d]%02d FW Report vlcBufSize=%d, User Modified vlcBufSize=%d!\n",
			FILE_TAG, com->coreIdx, com->instIdx, fwVlcBufSize, userVlcBufSize);
		VLOG(WARN, "%s[core%02d]%02d Notes: The vlcBufSize shouldn't be less than %d\n",
			FILE_TAG, com->coreIdx, com->instIdx, fw_min_vlcBufSize);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncExecuteEncoder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	BOOL ret = TRUE;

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

	switch (ctx->state) {
	case VIDEO_ENCODER_STATE_OPEN:
		ret = openEncoder(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = VIDEO_ENCODER_STATE_INIT_SEQ;
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_ENCODER_STATE_INIT_SEQ.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case VIDEO_ENCODER_STATE_INIT_SEQ:
		ret = setSequenceInfo(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = VIDEO_ENCODER_STATE_REGISTER_FB;
			if (taskCtx->vlcBufCallback.on_vlc_buffer_message != NULL) {
				EncInfo *pEncInfo = VPU_HANDLE_TO_ENCINFO(ctx->handle);
				Uint32 vlcBufSize = pEncInfo->vlcBufSize;
				taskCtx->vlcBufCallback.on_vlc_buffer_message(
					taskCtx->vlcUserdata, (hb_s32*)&vlcBufSize);
				if (vlcBufSize > 0U) {
					check_user_modified_vlcbufsize(com,
						(Uint32)ctx->videoEncConfig.picWidth, (Uint32)ctx->videoEncConfig.picHeight,
						pEncInfo->vlcBufSize, vlcBufSize);
					pEncInfo->vlcBufSize = vlcBufSize;
				} else {
					VLOG(ERR, "%s[core%02d]%02d Invalid User VLC buffer size %d!\n",
						FILE_TAG, com->coreIdx, com->instIdx, vlcBufSize);
				}
			}
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_ENCODER_STATE_REGISTER_FB.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case VIDEO_ENCODER_STATE_REGISTER_FB:
		ret = registerFrameBuffers(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = VIDEO_ENCODER_STATE_ENCODE_HEADER;
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_ENCODER_STATE_ENCODE_HEADER.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case VIDEO_ENCODER_STATE_ENCODE_HEADER:
		if (ctx->videoEncConfig.explicit_header == 0) {
			if ((ctx->productID == PRODUCT_ID_420) && (out == NULL)) {
				return TRUE;
			}
			ret = encodeHeader(com);
			if ((ctx->productID == PRODUCT_ID_420) && (out != NULL)) {
				PhysicalAddress paRdPtr = 0;
				PhysicalAddress paWrPtr = 0;
				Int32 size = 0;
				PortContainerES * outbuf = (PortContainerES*)out;
				VPU_EncGetBitstreamBuffer(ctx->handle, &paRdPtr, &paWrPtr, &size);
				VPU_EncUpdateBitstreamBuffer(ctx->handle, size);
				if (findEsBuffer(ctx, paRdPtr,
					&outbuf->buf) == FALSE) {
					VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to find buffer(0x%llx)\n",
						FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, paRdPtr);
					return FALSE;
				}
				outbuf->size = (uint32_t)size;
				outbuf->reuse = (size == 0) ? TRUE : FALSE;
				osal_memset(&outbuf->info, 0x00, sizeof(outbuf->info));
				outbuf->info.rdPtr = (Int32)paRdPtr;
				outbuf->info.wrPtr = (Int32)paWrPtr;
				outbuf->info.bitstreamSize = (uint32_t)size;
				outbuf->info.bitstreamBuffer = paRdPtr;
				DisplayEncodedInformation(ctx->handle,
					ctx->encOpenParam.bitstreamFormat,
					ctx->frameIdx, &outbuf->info,
					0, 0, ctx->videoEncConfig.performance);
			}
		} else {
			DisplayEncodedInformation(ctx->handle,
				ctx->encOpenParam.bitstreamFormat, 0, NULL, 0,
				0, ctx->videoEncConfig.performance);
		}
		if (ctx->stateDoing == FALSE) {
			ctx->state = VIDEO_ENCODER_STATE_ENCODING;
			VLOG(INFO, "%s[core%02d]%02d Component %s enters into VIDEO_ENCODER_STATE_ENCODING.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		break;
	case VIDEO_ENCODER_STATE_ENCODING:
		ret = encodeVideo(com, (PortContainerYuv *) in,
				(PortContainerES *) out);
		break;
	default:
		ret = FALSE;
		break;
	}

	if ((ret == FALSE) || (com->terminate == TRUE)) {
		ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_ENCODED_ALL,
			(void *)ctx->handle);
		if (out != NULL) {
			out->reuse = FALSE;	// TODO check this
			out->last = TRUE;
		}
	}

	return ret;
}

static BOOL VideoEncPrepareEncoder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	CNMComponentParamRet ret;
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

	ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
			GET_PARAM_READER_BITSTREAM_BUF, &ctx->bsBuf);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

#if 0
	if (ctx->encOpenParam.ringBufferEnable == TRUE) {
		ctx->bsBuffer = osal_malloc(sizeof(vpu_buffer_t *) * com->numSinkPortQueue);
		if (ctx->bsBuffer == NULL) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate bsBuffer room!\n", FILE_TAG, com->coreIdx, com->instIdx);
			return FALSE;
		}
		ctx->encOutQ = Queue_Create(com->numSinkPortQueue, sizeof(vpu_buffer_t));
		if (ctx->encOutQ == NULL) {
			VLOG(ERR, "%s[core%02d]%02d Fail to create enc output queue!\n", FILE_TAG, com->coreIdx, com->instIdx);
			osal_free(ctx->bsBuffer);
			return FALSE;
		}
		for (i = 0; i < com->numSinkPortQueue; i++) {
			if (i < ctx->bsBuf.num) {
				ctx->bsBuffer[i] = &ctx->bsBuf.bs[i];
			} else {
				ctx->bsBuffer[i] = osal_malloc(sizeof(vpu_buffer_t));
				osal_memcpy(ctx->bsBuffer[i], ctx->bsBuffer[0],
					sizeof(vpu_buffer_t));
			}

			Queue_Enqueue(ctx->encOutQ, (void *)&ctx->bsBuffer[i]);	//same addr enqueue
		}
	}
#endif
	ctx->encOutQ = Queue_Create(ctx->bsBuf.num, (uint32_t)sizeof(vpu_buffer_t));
	if (ctx->encOutQ == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to create enc output queue!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}
	for (i = 0; i < ctx->bsBuf.num; i++) {
		Queue_Enqueue(ctx->encOutQ, (void *)&ctx->bsBuf.bs[i]);
	}

	*done = TRUE;

	VLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void VideoEncReleaseEncoder(ComponentImpl * com)
{
	// Nothing to do
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncDestroyEncoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	BOOL success = TRUE;
	VideoEncIntStatus intStatus;
	int i, num;
	EncOutputInfo outputInfo;
	Uint32 timeout = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (NULL == ctx) {
		return TRUE;
	}
	if (ctx->handle != NULL) {
		LoadBalancerRemoveInstance((uint32_t)ctx->handle->instIndex);
		if ((ctx->productID == PRODUCT_ID_420) && (ctx->stateDoing == TRUE) &&
			(ctx->state == VIDEO_ENCODER_STATE_ENCODING)) {
			do {
				intStatus = handlingInterruptFlag(com);
			} while (intStatus == VIDEO_ENC_INT_STATUS_NONE);
			if (intStatus == VIDEO_ENC_INT_STATUS_DONE) {
				VLOG(INFO, "%s[core%02d]%02d VideoEncDestroyEncoder() : CLEAR REMAIN INTERRUPT\n", FILE_TAG, com->coreIdx, com->instIdx);
			}
			VPU_EncGetOutputInfo(ctx->handle, &outputInfo);
		}

		while (VPU_EncClose(ctx->handle) == RETCODE_VPU_STILL_RUNNING) {
			do {
				intStatus = handlingInterruptFlag(com);
				if (++timeout >= VPU_STILL_RUNNING_CHECK_TIMEOUT) {
					timeout = 0;
					VLOG(INFO, "%s[core%02d]%02d VPU encoder is still running without interrupt\n", FILE_TAG, com->coreIdx, com->instIdx);
					VLOG(INFO, "%s[core%02d]%02d VPU Current status: curIn=%d, curOut=%d, totalIn=%d, totalOut=%d, numReadyEncode=%d.\n",
						FILE_TAG, com->coreIdx, com->instIdx, taskCtx->status.cur_input_buf_cnt,
						taskCtx->status.cur_output_buf_cnt,
						taskCtx->status.total_input_buf_cnt,
						taskCtx->status.total_output_buf_cnt,
						ctx->numReadyEncode);
					break;
				}
			} while ((ctx->stateDoing == TRUE) && (intStatus == VIDEO_ENC_INT_STATUS_NONE));
			if (intStatus == VIDEO_ENC_INT_STATUS_TIMEOUT) {
				HandleEncoderError(ctx->handle, ctx->frameIdx, NULL);
				VLOG(ERR, "%s[core%02d]%02d NO RESPONSE FROM VPU_EncClose2()\n", FILE_TAG, com->coreIdx, com->instIdx);
				success = FALSE;
				break;
			} else if (intStatus == VIDEO_ENC_INT_STATUS_DONE) {
				VLOG(INFO, "%s[core%02d]%02d VPU_EncClose() : CLEAR REMAIN INTERRUPT\n", FILE_TAG, com->coreIdx, com->instIdx);
				VPU_EncGetOutputInfo(ctx->handle, &outputInfo);
				continue;
			} else {
				VLOG(TRACE, "%s[core%02d]%02d IntStatus is %d.\n", FILE_TAG, com->coreIdx, com->instIdx, intStatus);
			}

			osal_msleep(10);
		}
	}

	if (ctx->ptsMap != NULL) {
		osal_free(ctx->ptsMap);
		ctx->ptsMap = NULL;
	}
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_CLOSE, NULL);

	if (ctx->encodedSrcFrmIdxArr != NULL) {
		osal_free(ctx->encodedSrcFrmIdxArr);
	}

	if ((ctx->vbHrdRbsp.size != 0U) && (ctx->vbHrdRbsp.phys_addr != 0U)) {
		vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
			&ctx->vbHrdRbsp, ENC_ETC, ctx->instIdx);
	}

	if ((ctx->vbVuiRbsp.size != 0U) && (ctx->vbVuiRbsp.phys_addr != 0U)) {
		vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
			&ctx->vbVuiRbsp, ENC_ETC, ctx->instIdx);
	}

	if ((ctx->vbRoiImportantLevel.size != 0U) && (ctx->vbRoiImportantLevel.phys_addr != 0U)) {
		vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
			&ctx->vbRoiImportantLevel, ENC_ETC, ctx->instIdx);
	}

	//for (i = 0; i < ctx->fbCount.srcFbNum; i++) {
		if ((ctx->vbCustomMap.size != 0U) && (ctx->vbCustomMap.phys_addr != 0U)) {
			vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
				&ctx->vbCustomMap, ENC_ETC, ctx->instIdx);
		}
	//}
	if ((ctx->vbCustomLambda.size != 0U) && (ctx->vbCustomLambda.phys_addr != 0U)) {
		vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
			&ctx->vbCustomLambda, ENC_ETC, 0);
	}

	if ((ctx->vbScalingList.size != 0U) && (ctx->vbScalingList.phys_addr != 0U)) {
		vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
			&ctx->vbScalingList, ENC_ETC, 0);
	}

	if (ctx->encOutQ != NULL) {
		Queue_Destroy(ctx->encOutQ);
	}

	num = (int32_t)(sizeof(ctx->vbPrefixSeiNal)/sizeof(ctx->vbPrefixSeiNal[0]));
	for (i = 0; i < num; i++) {
		if ((ctx->vbPrefixSeiNal[i].size != 0U) &&
			(ctx->vbPrefixSeiNal[i].phys_addr != 0U)) {
			vdi_free_dma_memory(ctx->videoEncConfig.coreIdx,
				&ctx->vbPrefixSeiNal[i], ENC_ETC, ctx->instIdx);
		}
	}

	if (ctx->seiNALQ != NULL) {
		Queue_Destroy(ctx->seiNALQ);
	}

	VPU_DeInit((Uint32)ctx->videoEncConfig.coreIdx);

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
static Component VideoEncCreateEncoder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	VideoEncEncoderCtx *ctx;
	RetCode retCode;
	Int32 coreIdx;
	Uint16 *firmware;
	Uint32 firmwareSize;
	VpuAttr productInfo;
	Uint32 i, num;
	HevcSEIDataEnc seiDataEnc;

	if (componentParam == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}
	coreIdx = componentParam->videoEncConfig.coreIdx;
	firmware = (Uint16 *) componentParam->bitcode;
	firmwareSize = componentParam->sizeOfBitcodeInWord;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = osal_malloc(sizeof(VideoEncEncoderCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate VideoEncEncoderCtx.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset((void *)ctx, 0, sizeof(VideoEncEncoderCtx));
	ctx->instIdx = com->instIdx;
	ctx->component = com;
	ctx->handle = NULL;
	ctx->frameIdx = 0;
	ctx->fbCount.reconFbNum = 0;
	ctx->fbCount.srcFbNum = 0;
	ctx->videoEncConfig = componentParam->videoEncConfig;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ctx->videoEncConfig.debugLevel = componentParam->encOpenParam.debug;
	ctx->encOpenParam = componentParam->encOpenParam;
	ctx->productID = componentParam->videoEncConfig.productId;
	ctx->firmware = firmware;
	ctx->firmwareSize = componentParam->sizeOfBitcodeInWord;
	ctx->fwPath = componentParam->fwPath;
	com->context = ctx;
	com->numSinkPortQueue =
			(Uint32)componentParam->encOpenParam.streamBufCount;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->encOpenParam.debug;

	retCode = VPU_InitWithBitcode((Uint32)coreIdx, firmware, firmwareSize,
				componentParam->fwPath);
	if ((retCode != RETCODE_SUCCESS) && (retCode != RETCODE_CALLED_BEFORE)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to VPU_InitWidthBitCode, ret(%08x)\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, retCode);
		osal_free(ctx);
		return NULL;
	}

	retCode = PrintVpuProductInfo((Uint32)coreIdx, &productInfo);
	ctx->cyclePerTick = 32768;
	if (TRUE == productInfo.supportNewTimer) {
		ctx->cyclePerTick = 256;
	}
	if (retCode == RETCODE_VPU_RESPONSE_TIMEOUT) {
		//MCErrorSet(MC_ERROR_HANGUP);
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to PrintVpuProductInfo()\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		HandleEncoderError(ctx->handle, 0, NULL);
		VideoEncDestroyEncoder(com);
		com->context = NULL;
		return NULL;
	}

	osal_memset(&ctx->videoEncConfig.external_user_data, 0x00,
		sizeof(ctx->videoEncConfig.external_user_data));
	num = (Uint32)(sizeof(ctx->vbPrefixSeiNal)/sizeof(ctx->vbPrefixSeiNal[0]));
	ctx->seiNALQ = Queue_Create_With_Lock(num, (uint32_t)sizeof(HevcSEIDataEnc));
	if (ctx->seiNALQ != NULL) {
		for (i = 0; i < num; i++) {
			osal_memset(&seiDataEnc, 0x00, sizeof(HevcSEIDataEnc));
			ctx->vbPrefixSeiNal[i].size = SEI_NAL_DATA_BUF_SIZE;
			if (vdi_allocate_dma_memory(ctx->videoEncConfig.coreIdx, &ctx->vbPrefixSeiNal[i],
				ENC_ETC, ctx->instIdx) < 0) {
				ctx->vbPrefixSeiNal[i].size = 0;
				VLOG(ERR, "%s[core%02d]%02d Fail to allocate SEI buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
				VideoEncDestroyEncoder(com);
				com->context = NULL;
				return NULL;
			}
		}
		// Must set nal data after buffer is allocated.
		for (i = 0; i < num; i++) {
			if (componentParam->videoEncConfig.external_user_data[i].user_data_valid) {
				setSeiNALData(ctx, &componentParam->videoEncConfig.external_user_data[i]);
			}
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate SEI queue.\n", FILE_TAG, com->coreIdx, com->instIdx);
		VideoEncDestroyEncoder(com);
		com->context = NULL;
		return NULL;
	}

	if (ctx->encOpenParam.EncStdParam.waveParam.scalingListEnable) {
		ctx->vbScalingList.size = MAX_SCALING_LIST_SIZE;
		if (vdi_allocate_dma_memory
			(ctx->videoEncConfig.coreIdx, &ctx->vbScalingList, ENC_ETC,
			ctx->instIdx) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate scaling list buffer.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			VideoEncDestroyEncoder(com);
			com->context = NULL;
			return NULL;
		}
		ctx->encOpenParam.EncStdParam.waveParam.userScalingListAddr =
			ctx->vbScalingList.iova;

		if ((Uint32)ctx->encOpenParam.EncStdParam.waveParam.scalingListEnable
				== TRANS_SCALING_LIST_MODE_USER) {
			if (getScalingList(&ctx->scalingList, ctx->videoEncConfig.stdMode,
				&ctx->videoEncConfig.transform_params) == TRUE) {
				vdi_write_memory(ctx->videoEncConfig.coreIdx,
					ctx->vbScalingList.phys_addr,
					(Uint8 *)&ctx->scalingList,
					(Int32)sizeof(ctx->scalingList),
					(int32_t)VDI_LITTLE_ENDIAN);
			} else {
				ctx->encOpenParam.EncStdParam.waveParam.scalingListEnable = 0;
				VLOG(ERR, "%s[core%02d]%02d Fail to get scaling list.\n", FILE_TAG, com->coreIdx, com->instIdx);
				VideoEncDestroyEncoder(com);
				com->context = NULL;
				return NULL;
			}
		}
	}

	if (ctx->vbCustomMap.phys_addr == 0U) {
		ctx->vbCustomMap.size = (ctx->encOpenParam.bitstreamFormat ==
			STD_AVC) ? MAX_MB_NUM : MAX_CTU_NUM * 8U;
		if (vdi_allocate_dma_memory(ctx->videoEncConfig.coreIdx, &ctx->vbCustomMap,
			ENC_ETC, ctx->instIdx) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate ROI buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
			VideoEncDestroyEncoder(com);
			com->context = NULL;
			return NULL;
		}
	}
	if (ctx->productID == PRODUCT_ID_420) {
		if (ctx->vbRoiImportantLevel.phys_addr == 0U) {
			ctx->vbRoiImportantLevel.size = (ctx->encOpenParam.bitstreamFormat ==
				STD_AVC) ? MAX_MB_NUM : MAX_CTU_NUM;
			if (vdi_allocate_dma_memory(ctx->videoEncConfig.coreIdx, &ctx->vbRoiImportantLevel,
				ENC_ETC, ctx->instIdx) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Fail to allocate ROI buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
				VideoEncDestroyEncoder(com);
				com->context = NULL;
				return NULL;
			}
		}
	}
	// Try to set ROI map buffer
	VLOG(INFO, "%s[core%02d]%02d Initialize ROI map Buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
	SetRoiMapBuf(ctx, NULL, 0, 0);

	// Allocate vui data
	if (ctx->vbVuiRbsp.phys_addr == 0U) {
		ctx->vbVuiRbsp.size = VUI_HRD_RBSP_BUF_SIZE;
		if (vdi_allocate_dma_memory(ctx->videoEncConfig.coreIdx, &ctx->vbVuiRbsp, ENC_ETC,
			ctx->instIdx) < 0) {
			VLOG(ERR, "%s[core%02d]%02d Fail to allocate VUI rbsp buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
			ctx->vbVuiRbsp.size = 0;
			VideoEncDestroyEncoder(com);
			com->context = NULL;
			return NULL;
		}
	}
	if (ctx->encOpenParam.encodeVuiRbsp != 0U) {
		writeUserVuiRbsp(ctx);
	}

	if (ctx->productID == PRODUCT_ID_420) {
		if (ctx->vbHrdRbsp.phys_addr == 0U) {
			ctx->vbHrdRbsp.size = VUI_HRD_RBSP_BUF_SIZE;
			if (vdi_allocate_dma_memory(ctx->videoEncConfig.coreIdx, &ctx->vbHrdRbsp, ENC_ETC,
				ctx->instIdx) < 0) {
				VLOG(ERR, "%s[core%02d]%02d Fail to allocate HRD rbsp buffer\n", FILE_TAG, com->coreIdx, com->instIdx);
				ctx->vbHrdRbsp.size = 0;
				VideoEncDestroyEncoder(com);
				com->context = NULL;
				return NULL;
			}
		}
	}

	VLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component) com;
}

static Uint32 VideoEncGetPortContainerSizeEncoder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	PortContainerYuv *inPort = (PortContainerYuv *) data;
	PortContainerES *outPort = (PortContainerES *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (data == NULL) {
		return 0;
	}

	if (in) {
		return inPort->fb.size;
	}

	return outPort->size;
}

static BOOL VideoEncSignalWaitQueueEncoder(ComponentImpl *com,
				Int32 instIdx, Int32 reason)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	RetCode ret;

	if (ctx == NULL) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	ret = VPU_SignalPollFd((uint32_t)ctx->videoEncConfig.coreIdx, instIdx, reason);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL VideoEncSetComStatusEncoder(ComponentImpl *com, PortContainer *data,
				Int32 instIdx, mc_inter_status_t *status)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *) com->context;
	RetCode ret;
	hb_vpu_status_info_t mc_status = {0, };
	PortContainerES *srcData = (PortContainerES *) data;
	Uint64 curTime, tmp;
	Int64 intervalTime;
	Int32 expect_recv_num, left_recv_num, left_enc_num;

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
		tmp = ((uint64_t)ctx->numEncoded - (uint64_t)ctx->lastNumEncoded) *
			(uint64_t)ONE_SEC_TO_US / (uint64_t)intervalTime;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		ctx->lastFps = (int32_t)(tmp & 0xffffffffU);
		ctx->lastFpsUpdateTime = curTime;
		ctx->lastNumEncoded = ctx->numEncoded;
	}
	mc_status.fps = ctx->lastFps;
	expect_recv_num =
		ctx->videoEncConfig.start_info.video_enc_startup_params.receive_frame_number;
	if (expect_recv_num > 0) {
		left_recv_num = (expect_recv_num - (Int32)status->total_input_buf_cnt);
		status->left_recv_frame = (left_recv_num > 0)
			? (Uint32)left_recv_num : 0U;
		left_enc_num = (expect_recv_num - (Int32)status->total_output_buf_cnt);
		status->left_enc_frame = (left_enc_num > 0)
			? (Uint32)left_enc_num : 0U;
	}
	mc_status.inst_idx = (hb_u32)instIdx;
	mc_status.status = *status;
	if (srcData != NULL) {
		mc_h264_h265_output_stream_info_t *info = &mc_status.stream_info;
		info->frame_index = srcData->info.encPicCnt != 0 ? TRUE : FALSE;
		info->nalu_type = srcData->info.picType;
		if (mc_video_get_h26x_base_type(ctx->videoEncConfig.id) == MEDIA_CODEC_ID_H264) {
			info->slice_num = (hb_u32)srcData->info.numOfSlices;
			info->dependent_slice_num = 0;
			info->independent_slice_num = 0;
		} else {
			info->slice_num = 0;
			info->dependent_slice_num = (Uint32)srcData->info.numOfSlices >> 16U;
			info->independent_slice_num = (Uint32)srcData->info.numOfSlices & 0xFFU;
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
	}
	ret = VPU_SetMCStatus((uint32_t)ctx->videoEncConfig.coreIdx, instIdx, &mc_status);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

// return hb media error code
static Int32 VideoEncGetMediaErrorEncoder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *)com->context;
	Int32 ret = 0;

	if (ctx == NULL) {
		return HB_MEDIA_ERR_UNKNOWN;
	}

	ret = VPU_GetMediaErrorCode(ctx->errCode);
	if (ret == 0) {
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

static BOOL VideoEncGetPollIntFdEncoder(ComponentImpl *com, Int32 *fd) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *)com->context;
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

	ret = VPU_OpenPollFd((uint32_t)ctx->videoEncConfig.coreIdx, com->instIdx,
			(int32_t)VPU_INST_INTERRUPT, fd);
	if (ret != RETCODE_SUCCESS) {
		VLOG(ERR, "%s[core%02d]%02d Fail to get poll intfd(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, ret);
		return FALSE;
	}

	return TRUE;
}

static BOOL VideoEncIsExecutableEncoder(struct ComponentImpl *com, PortContainer *in,
			PortContainer *out, Int32 *stateDoing) {
	BOOL ret = TRUE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	VideoEncEncoderCtx *ctx = (VideoEncEncoderCtx *)com->context;
	QueueStatusInfo qStatus;

	if ((ctx == NULL) || (stateDoing == NULL)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (ctx->state != VIDEO_ENCODER_STATE_ENCODING) {
		return TRUE;
	}

	if (ctx->productID != PRODUCT_ID_420) {
		VPU_EncGiveCommand(ctx->handle, ENC_GET_QUEUE_STATUS, &qStatus);
		if ((COMMAND_QUEUE_DEPTH == qStatus.instanceQueueCount) ||
			(out == NULL) ||
			((in == NULL) && (ctx->encParam.srcEndFlag == 0))) {
			ret = FALSE;
		}
	} else {
		if ((ctx->stateDoing == TRUE) || (in == NULL) || (out == NULL)) {
			ret = FALSE;
		}
	}

	*stateDoing = (ctx->numReadyEncode > 0U) ? 1 : 0;

	return ret;
}

ComponentImpl waveEncoderComponentImpl = {
	"video_encoder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerES),
	VIDEO_ENC_ENCODER_DEFAULT_SINK_PORT_NUM,			/* encoder's numSinkPortQueue(relates to streambufcount) */
	VideoEncCreateEncoder,
	VideoEncGetParamEncoder,
	VideoEncSetParamEncoder,
	VideoEncPrepareEncoder,
	VideoEncExecuteEncoder,
	VideoEncReleaseEncoder,
	VideoEncDestroyEncoder,
	NULL,
	NULL,
	VideoEncGetPortContainerSizeEncoder,
	VideoEncSignalWaitQueueEncoder,
	VideoEncGetMediaErrorEncoder,
	VideoEncSetComStatusEncoder,
	VideoEncGetPollIntFdEncoder,
	VideoEncIsExecutableEncoder,
};
