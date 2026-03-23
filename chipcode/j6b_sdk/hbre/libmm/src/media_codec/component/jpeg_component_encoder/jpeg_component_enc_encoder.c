/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <sys/time.h>
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"
#include "misc/debug.h"
#include "yuv2yuv/include/yuv2yuv.h"
#include "hb_media_error.h"

#define FILE_TAG "[JPGEncoder]"

#define USER_DATA_BUF_SIZE           0x400
#define JPG_ENC_ENCODER_DEFAULT_SINK_PORT_NUM 5

typedef enum {
	JPG_ENC_ENCODER_STATE_OPEN,
	JPG_ENC_ENCODER_STATE_INIT_SEQ,
	JPG_ENC_ENCODER_STATE_REGISTER_FB,
	JPG_ENC_ENCODER_STATE_ENCODE_HEADER,
	JPG_ENC_ENCODER_STATE_ENCODING,
} JpgEncEncoderState;

#define MAXMAPENCNUM 32
typedef struct {
	hb_jpu_ion_phys_map_t addr[3];
	BOOL hasMap;
} JpgMapEnc;

typedef struct {
	Int32 instIdx;
	ComponentImpl *component;
	JpgEncHandle handle;
	JpgEncConfig encConfig;
	JpgEncOpenParam encOpenParam;
	JpgEncParam encParam;
	JpgEncParamSet encHeaderParam;
	JpgEncOutputInfo outputInfo;
	Queue *encOutQ;
	JpgProductInfo productInfo;
	ParamEncBitstreamBuffer bsBuf;
	ParamEncJPEGYUVBuffer yuvBuf;
	JpgEncEncoderState state;
	BOOL stateDoing;
	Uint32 frameIndex;
	Uint32 jpgHeaderSize;
	Uint32 fbCount;
	BOOL last;
	Queue *userDataQ;
	void * userdataBuf[MAX_EXTERNAL_USER_DATA];
	Int32 *encodedSrcFrmIdxArr;
	Uint64 startTimeout;
	JpgRet errCode;
	Uint64 curPTS; /**! Current timestamp in 90KHz */
	Uint32 fps;
	PhysicalAddress slicePaWrPtr;
	jpu_buffer_t sliceBuffer;
	Uint32 sliceBufTrigger;
	Int32 lastFps;
	Uint64 lastFpsUpdateTime;
	Uint32 lastNumEncoded;
	Uint32 numEncoded;	/*!<< The number of encoded frames */
	JpgMapEnc mapEnc[MAXMAPENCNUM];
} JpgEncEncoderContext;

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet setCropInfo(JpgFrameBuffer *buf, JpgEncOpenParam *pParams)
{
	Uint64 cropX, cropY, strideY, strideC;

	cropX = (Uint64)pParams->crop_x;
	cropY = (Uint64)pParams->crop_y;
	strideY = (Uint64)buf->stride;
	strideC = (Uint64)buf->strideC;
	if (buf->bufY) {
		buf->bufY += cropX * strideY / pParams->picWidth + cropY * strideY;
	}
	if (buf->bufCb) {
		switch (buf->format) {
		case JPG_FORMAT_420:
		case JPG_FORMAT_440:
			buf->bufCb += cropX * strideC / pParams->picWidth +
				cropY * strideC / 2UL;
			break;
		default:
			buf->bufCb += cropX * strideC / pParams->picWidth + cropY * strideC;
			break;
		}
	}
	if (buf->bufCr) {
		switch (buf->format) {
		case JPG_FORMAT_420:
		case JPG_FORMAT_440:
			buf->bufCr += cropX * strideC / pParams->picWidth +
				cropY * strideC / 2UL;
			break;
		default:
			buf->bufCr += cropX * strideC / pParams->picWidth + cropY * strideC;
			break;
		}
	}

	return JPG_RET_SUCCESS;
}

#if defined(J5) || defined(J6)

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 getMapEncIdx(JpgEncEncoderContext *ctx, PortContainerYuv* in, Uint32 *idx)
{
	Int32 i = 0;
	ComponentImpl *com = (ComponentImpl *)ctx->component;
	/* check buffer in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if ((ctx->mapEnc[i].addr[0].phys_addr == in->fb.bufY) &&
			(ctx->mapEnc[i].addr[1].phys_addr == in->fb.bufCb || in->fb.bufCbSize == 0U) &&
			(ctx->mapEnc[i].addr[2].phys_addr == in->fb.bufCr || in->fb.bufCrSize == 0U)) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	/* found the free idx in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapEnc[i].hasMap == FALSE) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to get map idx!\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
	return -1;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Int32 getMapEncIdx2(JpgEncEncoderContext *ctx, JPG_FRAME_BUF *pFrame, Uint32 *idx)
{
	Int32 i = 0;
	ComponentImpl *com = (ComponentImpl *)ctx->component;
	/* check buffer in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if ((ctx->mapEnc[i].addr[0].phys_addr == pFrame->vbY.phys_addr) &&
			(ctx->mapEnc[i].addr[1].phys_addr == pFrame->vbCb.phys_addr || pFrame->vbCb.size == 0U) &&
			(ctx->mapEnc[i].addr[2].phys_addr == pFrame->vbCr.phys_addr || pFrame->vbCr.size == 0U)) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	/* found the free idx in map array */
	for (i = 0; i < MAXMAPENCNUM; i++) {
		if (ctx->mapEnc[i].hasMap == FALSE) {
			*idx = (uint32_t)i;
			return 0;
		}
	}
	VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to get map idx!\n",
		FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
	return -1;
}

static void unmapInPhysAddr(JpgEncEncoderContext *ctx, JpgMapEnc *mapCtx)
{
	Int32 plane;
	hb_jpu_ion_phys_map_t *map = NULL;
	Int32 instIdx = ctx->component->instIdx;
	Int32 coreIdx = ctx->component->coreIdx;
	if (mapCtx == NULL || mapCtx->hasMap == FALSE) {
		return ;
	}

	for (plane = 0; plane < 3; plane++) {
		map = &mapCtx->addr[plane];
		if (map->size == 0U) {
			continue;
		}
		if ((int32_t)JPU_UnmapIONPhys((Uint32)coreIdx, instIdx, map) < 0) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map->iova, map->size);
		}
		osal_memset(map, 0, sizeof(*map));
	}
	mapCtx->hasMap = FALSE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet mapInPhysAddr2(JpgEncEncoderContext *ctx, JPG_FRAME_BUF *pFrame) {
 	JpgRet ret;
 	hb_jpu_ion_phys_map_t map = {0, };
	Int32 instIdx = ctx->component->instIdx;
	Uint32 coreIdx = (Uint32)ctx->component->coreIdx;
	Uint32 idx = 0;
	Int32 rets;

	rets = getMapEncIdx2(ctx, pFrame, &idx);
	if (rets != 0) {
		return JPG_RET_FAILURE;
	}

	if (pFrame->vbY.size) {
		if (ctx->mapEnc[idx].addr[0].iova != 0ULL) {
			pFrame->vbY.iova = ctx->mapEnc[idx].addr[0].iova;
		} else {
			map.phys_addr = pFrame->vbY.phys_addr;
			map.size = pFrame->vbY.size;
			ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				return ret;
			}
			pFrame->vbY.iova = map.iova;
			ctx->mapEnc[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapEnc[idx].addr[0], &map, sizeof(map));
		}
	}

	if (pFrame->vbCb.size) {
		if (ctx->mapEnc[idx].addr[1].iova != 0ULL) {
			pFrame->vbCb.iova = ctx->mapEnc[idx].addr[1].iova;
		} else {
			map.phys_addr = pFrame->vbCb.phys_addr;
			map.size = pFrame->vbCb.size;
			ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			pFrame->vbCb.iova = map.iova;
			ctx->mapEnc[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapEnc[idx].addr[1], &map, sizeof(map));
		}
	}

	if (pFrame->vbCr.size) {
		if (ctx->mapEnc[idx].addr[2].iova != 0ULL) {
			pFrame->vbCr.iova = ctx->mapEnc[idx].addr[2].iova;
		} else {
			map.phys_addr = pFrame->vbCr.phys_addr;
			map.size = pFrame->vbCr.size;
			ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			pFrame->vbCr.iova = map.iova;
			ctx->mapEnc[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapEnc[idx].addr[2], &map, sizeof(map));
 		}
	}

	return JPG_RET_SUCCESS;

err_map:
	unmapInPhysAddr(ctx, &ctx->mapEnc[idx]);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet mapInPhysAddr(JpgEncEncoderContext *ctx, PortContainerYuv* in) {
 	JpgRet ret;
 	hb_jpu_ion_phys_map_t map = {0, };
	Int32 instIdx = ctx->component->instIdx;
	Uint32 coreIdx = (Uint32)ctx->component->coreIdx;
	Uint32 idx = 0;
	Int32 rets;
	rets = getMapEncIdx(ctx, in, &idx);
	if (rets != 0) {
		return JPG_RET_FAILURE;
	}

	if (in->fb.bufYIova == 0U && in->fb.bufYSize != 0U) {
		if (ctx->mapEnc[idx].addr[0].iova != 0ULL) {
			in->fb.bufYIova = ctx->mapEnc[idx].addr[0].iova;
		} else {
			map.phys_addr = in->fb.bufY;
			map.size = in->fb.bufYSize;
			ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			in->fb.bufYIova = map.iova;
			ctx->mapEnc[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapEnc[idx].addr[0], &map, sizeof(map));
		}
	}
	if (in->fb.bufCbIova == 0U && in->fb.bufCbSize != 0U) {
		if (ctx->mapEnc[idx].addr[1].iova != 0ULL) {
			in->fb.bufCbIova = ctx->mapEnc[idx].addr[1].iova;
		} else {
			map.phys_addr = in->fb.bufCb;
			map.size = in->fb.bufCbSize;
			ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			in->fb.bufCbIova = map.iova;
			ctx->mapEnc[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapEnc[idx].addr[1], &map, sizeof(map));
 		}
	}

	if (in->fb.bufCrIova == 0U && in->fb.bufCrSize != 0U) {
		if (ctx->mapEnc[idx].addr[2].iova != 0ULL) {
			in->fb.bufCrIova = ctx->mapEnc[idx].addr[2].iova;
		} else {
			map.phys_addr = in->fb.bufCr;
			map.size = in->fb.bufCrSize;
			ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
			if (ret != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to map phys=0x%llx, size=%d.\n",
					FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.phys_addr, map.size);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_map;
			}
			in->fb.bufCrIova = map.iova;
			ctx->mapEnc[idx].hasMap = TRUE;
			osal_memcpy(&ctx->mapEnc[idx].addr[2], &map, sizeof(map));
 		}
	}

	return JPG_RET_SUCCESS;

err_map:
	unmapInPhysAddr(ctx, &ctx->mapEnc[idx]);
	return ret;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
/*static void unmapInPhysAddr(Int32 instIdx, JpgEncParam *encParam, PortContainerYuv* in) {
	hb_jpu_ion_phys_map_t map = {0, };

	if (encParam->sourceFrame.bufYSize) {
		map.size = encParam->sourceFrame.bufYSize;
		map.iova = encParam->sourceFrame.bufY;
		if ((int32_t)JPU_UnmapIONPhys(coreIdx, instIdx, &map) < 0) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.iova, map.size);
		}
		encParam->sourceFrame.bufYSize = 0;
		in->fb.bufYIova = 0;
	}

	if (encParam->sourceFrame.bufCbSize) {
		map.size = encParam->sourceFrame.bufCbSize;
		map.iova = encParam->sourceFrame.bufCb;
		if ((int32_t)JPU_UnmapIONPhys(coreIdx, instIdx, &map) < 0) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.iova, map.size);
		}
		encParam->sourceFrame.bufCbSize = 0;
		in->fb.bufCbIova = 0;
	}

	if (encParam->sourceFrame.bufCrSize) {
		map.size = encParam->sourceFrame.bufCrSize;
		map.iova = encParam->sourceFrame.bufCr;
		if ((int32_t)JPU_UnmapIONPhys(coreIdx, coreIdxinstIdx, &map) < 0) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to unmap iova=0x%llx, size=%d.\n",
				FILE_TAG, coreIdx, instIdx, __FUNCTION__, __LINE__, map.iova, map.size);
		}
		encParam->sourceFrame.bufCrSize = 0;
		in->fb.bufCrIova = 0;
	}
}*/
static void unmapInAllPhysAddr(JpgEncEncoderContext *ctx)
{
	Int32 idx;
	if (!ctx->encConfig.externel_buffer) {
		return ;
 	}

	for (idx = 0; idx < MAXMAPENCNUM; idx++) {
		if (ctx->mapEnc[idx].hasMap == FALSE) {
			continue;
 		}
		unmapInPhysAddr(ctx, &ctx->mapEnc[idx]);
 	}
}

/*static JpgRet MapOutPhysAddr(Int32 instIdx, jpu_buffer_t *out) {
	JpgRet ret;
	hb_jpu_ion_phys_map_t map = {0, };
	if (out->size) {
		map.phys_addr = out->phys_addr;
		map.size = out->size;
		ret = JPU_MapIONPhys(coreIdx, instIdx, &map);
		if (ret != JPG_RET_SUCCESS) {
			return ret;
		}
		out->iova = map.iova;
	}
	return JPG_RET_SUCCESS;
}

static void UnmapOutPhysAddr(Int32 instIdx, jpu_buffer_t *out) {
	hb_jpu_ion_phys_map_t map = {0, };
	if (out->size) {
		map.phys_addr = out->phys_addr;
		map.iova = out->iova;
		map.size = out->size;
		JPU_UnmapIONPhys(coreIdx, instIdx, &map);
		out->iova = 0;
	}
}
*/
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet convertYUYV422(ComponentImpl * com, PortContainerYuv *in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	Uint64 y_addr, cb_addr, cr_addr;
	JPG_FRAME_BUF *pFrame = NULL;

	if (ctx->encConfig.pix_fmt != MC_PIXEL_FORMAT_NV12 &&
		ctx->encConfig.pix_fmt != MC_PIXEL_FORMAT_NV21 &&
		ctx->encConfig.pix_fmt != MC_PIXEL_FORMAT_YUV420P &&
		ctx->encConfig.pix_fmt != MC_PIXEL_FORMAT_YUV422P &&
		ctx->encConfig.pix_fmt != MC_PIXEL_FORMAT_NV16 &&
		ctx->encConfig.pix_fmt != MC_PIXEL_FORMAT_NV61) {
		return JPG_RET_NOT_SUPPORT;
	}

	if (ctx->yuvBuf.pFrameBuf == NULL || ctx->yuvBuf.pBackFrameBuf == NULL) {
		JLOG(ERR, "%s[core%02d]%02d NULL pFrameBuf or pBackFrameBuf!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return JPG_RET_FAILURE;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgEncEncoderContext *)com->context;
	pFrame = ctx->yuvBuf.pBackFrameBuf;

	if ((in->srcFbIndex < 0) || (in->srcFbIndex >= (Int32)ctx->fbCount)) {
		JLOG(ERR, "%s[core%02d]%02d Invalid source frame idx %d.\n",
			FILE_TAG, com->coreIdx, com->instIdx, in->srcFbIndex);
		return JPG_RET_FAILURE;
	}
	y_addr = ctx->yuvBuf.pFrameBuf[in->srcFbIndex].vbY.virt_addr;
	cb_addr = ctx->yuvBuf.pFrameBuf[in->srcFbIndex].vbCb.virt_addr;
	cr_addr = ctx->yuvBuf.pFrameBuf[in->srcFbIndex].vbCr.virt_addr;
	if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV12) {
		if (ctx->encConfig.extendedSequential == FALSE) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			hb_yuv2yuv_nv12toyuy2_neon((const uint8_t*)y_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(uint8_t*)pFrame->vbY.virt_addr,
				(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
				ctx->encConfig.extendedSequential ? 2 : 1);
		} else {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			hb_yuv2yuv_nv12toyuy2_c((const uint8_t*)y_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(uint8_t*)pFrame->vbY.virt_addr,
				(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
				ctx->encConfig.extendedSequential ? 2 : 1);
		}
	} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV21) {
		if (ctx->encConfig.extendedSequential == FALSE) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			hb_yuv2yuv_nv21toyvyu_neon((const uint8_t*)y_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(uint8_t*)pFrame->vbY.virt_addr,
				(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
				ctx->encConfig.extendedSequential ? 2 : 1);
		} else {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			hb_yuv2yuv_nv21toyvyu_c((const uint8_t*)y_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(uint8_t*)pFrame->vbY.virt_addr,
				(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
				ctx->encConfig.extendedSequential ? 2 : 1);
		}
	} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV420P) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		hb_yuv2yuv_420ptoyuyv_c((const uint8_t*)y_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t*)pFrame->vbY.virt_addr,
			(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
			ctx->encConfig.extendedSequential ? 2 : 1);
	} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_YUV422P) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		hb_yuv2yuv_422ptoyuyv_c((const uint8_t*)y_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t*)pFrame->vbY.virt_addr,
			(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
			ctx->encConfig.extendedSequential ? 2 : 1);
	} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV16) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		hb_yuv2yuv_nv16toyuyv_c((const uint8_t*)y_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(uint8_t*)pFrame->vbY.virt_addr,
			(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
			ctx->encConfig.extendedSequential ? 2 : 1);
	} else if (ctx->encConfig.pix_fmt == MC_PIXEL_FORMAT_NV61) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		hb_yuv2yuv_nv61toyuyv_c((const uint8_t*)y_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(const uint8_t*)cb_addr, (const uint8_t*)cr_addr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01s
			(uint8_t*)pFrame->vbY.virt_addr,
			(Int32)ctx->encOpenParam.picWidth, (Int32)ctx->encOpenParam.picHeight,
			ctx->encConfig.extendedSequential ? 2 : 1);
	} else {
		return JPG_RET_NOT_SUPPORT;
	}

#ifdef USE_ION
	// Flush the cache buffer
	if (jdi_flush_dma_memory(com->coreIdx, ctx->yuvBuf.pBackVbBase, 0, ctx->yuvBuf.pBackVbBase->size) < 0) {
		JLOG(ERR, "%s[core%02d]%02d Component %s fails to flush buffer(phy=0x%llx, size=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, ctx->yuvBuf.pBackVbBase->phys_addr,
			ctx->yuvBuf.pBackVbBase->size);
		return JPG_RET_FAILURE;
	}
#endif
#if defined(J5) || defined(J6)
	if (ctx->encConfig.externel_buffer != FALSE) {
		if (mapInPhysAddr2(ctx, pFrame) != JPG_RET_SUCCESS) {
			JLOG(WARN, "%s[core%02d]%02d <%s:%d> Fail to map phsical address 0x%llx.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, pFrame->vbY.phys_addr);
			return JPG_RET_FAILURE;
		}
	}
#endif
	ctx->encParam.sourceFrame.bufY = pFrame->vbY.iova;
	ctx->encParam.sourceFrame.bufCb = pFrame->vbCb.iova;
	ctx->encParam.sourceFrame.bufCr = pFrame->vbCr.iova;
	ctx->encParam.sourceFrame.bufYSize = pFrame->vbY.size;
	ctx->encParam.sourceFrame.bufCbSize = pFrame->vbCb.size;
	ctx->encParam.sourceFrame.bufCrSize = pFrame->vbCr.size;
	ctx->encParam.sourceFrame.stride = pFrame->strideY;
	ctx->encParam.sourceFrame.strideC = pFrame->strideC;

	return JPG_RET_SUCCESS;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void calcSliceHeight(JpgEncOpenParam * encOP, Uint32 sliceHeight)
{
	Uint32 rotation = encOP->rotation;
	Uint32 w = (encOP->crop_en) ? encOP->crop_w : encOP->picWidth;
	Uint32 h = (encOP->crop_en) ? encOP->crop_h : encOP->picHeight;
	Uint32 width, height;
	JpgFrameFormat format = encOP->sourceFormat;

	width = w;
	height = h;
	if (rotation == 90U || rotation == 270U) {
		if (format == JPG_FORMAT_422)
			format = JPG_FORMAT_440;
		else if (format == JPG_FORMAT_440)
			format = JPG_FORMAT_422;
		else {
		}
		width = h;
		height = w;
	}
	encOP->sliceHeight = (sliceHeight == 0U) ? height : sliceHeight;
	if (encOP->sliceHeight != height) {
		if (format == JPG_FORMAT_420 || format == JPG_FORMAT_422)
			encOP->restartInterval = width / 16U;
		else
			encOP->restartInterval = width / 8U;

		if (format == JPG_FORMAT_420 || format == JPG_FORMAT_440)
			encOP->restartInterval *= (encOP->sliceHeight / 16U);
		else
			encOP->restartInterval *= (encOP->sliceHeight / 8U);
		encOP->sliceInstMode = TRUE;
	}
}

/**
 * openJpgEncoder - open encoder
 * @comp [in]: pointer to component object.
 *
 * open encoder
 * - JPU_EncOpen with encoder open parameter
  -
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet openJpgEncoder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	JpgRet ret;
	Uint32 coreIdx = (Uint32)com->coreIdx;

	calcSliceHeight(&ctx->encOpenParam, ctx->encConfig.sliceHeight);
	ctx->stateDoing = TRUE;
	ctx->encOpenParam.bitstreamBuffer = ctx->bsBuf.jpu_bs[0].phys_addr;
	ctx->encOpenParam.bitstreamBufferSize = ctx->bsBuf.jpu_bs[0].size;

	ret = JPU_EncOpen(coreIdx, &ctx->handle, &ctx->encOpenParam, com->instIdx);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d JPU_EncOpen failed! error code (0x%x)\n",
				FILE_TAG, com->coreIdx, com->instIdx, ret);
		return ret;
	}

	ctx->outputInfo.encodeState = ENCODE_STATE_NEW_FRAME;
	JPU_EncGiveCommand(coreIdx, ctx->handle, SET_JPG_DEBUG_LOG, &ctx->encOpenParam.debug);
	if (com->debugLevel >= DEBUG_LEVEL5) {
		JPU_EncGiveCommand(coreIdx, ctx->handle, ENABLE_JPG_LOGGING, NULL);
	}
	ctx->stateDoing = FALSE;

	return JPG_RET_SUCCESS;
}

static JpgRet releaseUserData(JpgEncEncoderContext * ctx,
			mc_external_user_data_info_t * params) {
	Uint32 i, num;
	mc_external_user_data_info_t *info;
	ComponentImpl *com = (ComponentImpl *)ctx->component;

	num = (Uint32)(sizeof(ctx->userdataBuf)/sizeof(ctx->userdataBuf[0]));
	info = ctx->encConfig.external_user_data;

	for (i = 0; i < num; i++) {
		if ((info[i].user_data_valid != FALSE) &&
			(info[i].virt_addr == params->virt_addr)) {
			info[i].size = 0;
			info[i].virt_addr = NULL;
			info[i].user_data_valid = FALSE;
			break;
		}
	}
	if (i == num) {
		JLOG(ERR, "%s[core%02d]%02d Fail to release user data!\n", FILE_TAG, com->coreIdx, com->instIdx);
		return JPG_RET_FAILURE;
	}

	return JPG_RET_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet changeEncDynamicParam(ComponentImpl *com, MCTaskContext *taskCtx)
{
	JpgRet ret = JPG_RET_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	Uint32 qFactor, restartInterval;
	Uint8 *yTable, *cTable;
	Uint16 *yEsTable, *cEsTable;
	Uint32 i = 0U;

	pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
	if ((ctx->encConfig.paramChanged == TRUE) &&
		(ctx->outputInfo.encodeState == ENCODE_STATE_NEW_FRAME)) {
		qFactor = ctx->encConfig.encQualityPercentage;
		restartInterval = ctx->encOpenParam.restartInterval;

		if (mc_video_get_jpeg_base_type(ctx->encConfig.id) == MEDIA_CODEC_ID_MJPEG) {
			qFactor = ctx->encConfig.encQualityPercentage;
			restartInterval = ctx->encConfig.mjpeg_params.restart_interval;
			yTable = ctx->encConfig.mjpeg_params.luma_quant_table;
			cTable = ctx->encConfig.mjpeg_params.chroma_quant_table;
			yEsTable = ctx->encConfig.mjpeg_params.luma_quant_es_table;
			cEsTable = ctx->encConfig.mjpeg_params.chroma_quant_es_table;
		} else {
			qFactor = ctx->encConfig.jpeg_params.quality_factor;
			restartInterval = ctx->encConfig.jpeg_params.restart_interval;
			yTable = ctx->encConfig.jpeg_params.luma_quant_table;
			cTable = ctx->encConfig.jpeg_params.chroma_quant_table;
			yEsTable = ctx->encConfig.jpeg_params.luma_quant_es_table;
			cEsTable = ctx->encConfig.jpeg_params.chroma_quant_es_table;
			ctx->encOpenParam.crop_en = ctx->encConfig.jpeg_params.crop_en;
			ctx->encOpenParam.crop_x =
				ctx->encConfig.jpeg_params.crop_rect.x_pos;
			ctx->encOpenParam.crop_y =
				ctx->encConfig.jpeg_params.crop_rect.y_pos;
			ctx->encOpenParam.crop_w =
				ctx->encConfig.jpeg_params.crop_rect.width;
			ctx->encOpenParam.crop_h =
				ctx->encConfig.jpeg_params.crop_rect.height;
			// update crop
			if(openJpgEncoder(com) != JPG_RET_SUCCESS) {
				JLOG(ERR, "%s[core%02d]%02d Fail to reopen encoder.\n",
					FILE_TAG, com->coreIdx, com->instIdx);
				pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
				return JPG_RET_FAILURE;
			}
			// restore state after open encoder
			ctx->stateDoing = TRUE;
		}

		// update quality factor
		if (qFactor <= 100U) {
			ctx->encConfig.encQualityPercentage = qFactor;
		}
		// update restart interval
		ret = JPU_EncGiveCommand((Uint32)com->coreIdx, ctx->handle, SET_JPG_RESTART_INTERVAL,
				&restartInterval);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d Fail to set restart interval.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
			return JPG_RET_FAILURE;
		}
		ctx->encOpenParam.restartInterval = restartInterval;

		// update qMatTab
		for (i = 0; i < 64U; i++) {
			ctx->encOpenParam.qMatTab[DC_TABLE_INDEX0][InvScanTable[i]] =
				ctx->encConfig.extendedSequential != FALSE ?
				yEsTable[i] & 0xffffU : ((Uint16)yTable[i] & 0x00ffU);
			ctx->encOpenParam.qMatTab[DC_TABLE_INDEX1][InvScanTable[i]] =
				ctx->encOpenParam.qMatTab[DC_TABLE_INDEX0][InvScanTable[i]];
			ctx->encOpenParam.qMatTab[AC_TABLE_INDEX0][InvScanTable[i]] =
				ctx->encConfig.extendedSequential != FALSE ?
				cEsTable[i] & 0xffffU : ((Uint16)cTable[i] & 0x00ffU);
			ctx->encOpenParam.qMatTab[AC_TABLE_INDEX1][InvScanTable[i]] =
				ctx->encOpenParam.qMatTab[AC_TABLE_INDEX0][InvScanTable[i]];
		}
		if (ctx->encConfig.encQualityPercentage > 0U) {
			GetJpgEncQualityFactor(&ctx->encOpenParam,
				ctx->encConfig.encQualityPercentage);
		}
		ctx->encConfig.paramChanged = FALSE;
		JLOG(INFO, "%s[core%02d]%02d Parameter Changed.\n", FILE_TAG, com->coreIdx, com->instIdx);
		JLOG(INFO, "%s[core%02d]%02d Qfactor: %d.\n", FILE_TAG, com->coreIdx, com->instIdx,
			ctx->encConfig.encQualityPercentage);
		JLOG(INFO, "%s[core%02d]%02d Restart interval: %d.\n",
			FILE_TAG, com->coreIdx, com->instIdx, restartInterval);
	}
	pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet processPreEncoding(ComponentImpl *com, PortContainerYuv *in,
				PortContainerES *out, jpu_buffer_t *outBuf)
{
	JpgRet ret = JPG_RET_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	CNMComListenerEncStartOneFrame lsnpStartOneFrame = { 0 };
	JpgEncParamSet *pJpgParamSet = &ctx->encHeaderParam;
	JpgEncParam *encParam = &ctx->encParam;
	jpu_buffer_t stream_buf;

	if (ctx->outputInfo.encodeState != ENCODE_STATE_NEW_FRAME) {
		return ret;
	}

	if (ctx->sliceBufTrigger != 0U) {
		ctx->sliceBufTrigger = 0U;
		out->sliceBufEnable = (int32_t)ctx->sliceBufTrigger;
		osal_memset(&ctx->sliceBuffer, 0x00, sizeof(ctx->sliceBuffer));
		ctx->slicePaWrPtr = 0;
		out->sliceHeight = 0;
	}

	if (ctx->encConfig.encHeaderMode == ENC_HEADER_MODE_NORMAL) {
		lsnpStartOneFrame.jpgHandle = ctx->handle;
		ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_START_ONE_FRAME,
			(void *)&lsnpStartOneFrame);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		pJpgParamSet->pParaSet = (BYTE*)outBuf->virt_addr;
		pJpgParamSet->size = outBuf->size;
		pJpgParamSet->headerMode = ENC_HEADER_MODE_NORMAL;
		pJpgParamSet->quantMode = (Int32)JPG_TBL_NORMAL;
		pJpgParamSet->huffMode = (Int32)JPG_TBL_NORMAL;
		pJpgParamSet->disableAPPMarker = 0;
		pJpgParamSet->enableSofStuffing = 1;
		if (pJpgParamSet->headerMode == ENC_HEADER_MODE_NORMAL) {
			mc_external_user_data_info_t *insert;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			insert =(mc_external_user_data_info_t *)Queue_Dequeue(ctx->userDataQ);
			if (insert != NULL) {
				ctx->encHeaderParam.user_data_en = insert->user_data_valid;
				ctx->encHeaderParam.user_data = insert->virt_addr;
				ctx->encHeaderParam.user_data_len = insert->size;
			} else {
				ctx->encHeaderParam.user_data_en = FALSE;
				ctx->encHeaderParam.user_data = NULL;
				ctx->encHeaderParam.user_data_len = 0;
			}
			if (pJpgParamSet->pParaSet != NULL) {
				ret = JPU_EncGiveCommand((Uint32)com->coreIdx, ctx->handle, ENC_JPG_GET_HEADER, pJpgParamSet);
				if (ret != JPG_RET_SUCCESS) {
					JLOG(ERR, "%s[core%02d]%02d Fail to get jpeg stream header.\n",
						FILE_TAG, com->coreIdx, com->instIdx);
					return ret;
				}
				ctx->jpgHeaderSize = pJpgParamSet->size;
#ifdef J5
				/*if (MapOutPhysAddr(ctx->handle->instIndex, outBuf) ==
					FALSE) {
					JLOG(ERR, "%s[core%02d]%02d Fail to map output phsical address.\n",
						FILE_TAG, com->coreIdx, com->instIdx);
					return FALSE;
				}*/
#endif
				stream_buf.phys_addr = outBuf->iova + (Uint64)pJpgParamSet->size;
				stream_buf.size = (outBuf->size - (Uint32)pJpgParamSet->size);
				ret = JPU_EncGiveCommand((Uint32)com->coreIdx, ctx->handle, SET_JPG_ENC_STREAM_BUFFER,
						&stream_buf);
				if (ret != JPG_RET_SUCCESS) {
					JLOG(ERR, "%s[core%02d]%02d Fail to set jpeg stream buffer.\n",
						FILE_TAG, com->coreIdx, com->instIdx);
					return ret;
				}
			}
			if (insert != NULL) {
				releaseUserData(ctx, insert);
			}
		}
	}

	/* start encoding a frame */
	encParam->sourceFrame.format = ctx->encOpenParam.sourceFormat;
	if (ctx->encConfig.enable_convert) {
		ret = convertYUYV422(com, in);
		if (ret != JPG_RET_SUCCESS && ret != JPG_RET_NOT_SUPPORT) {
			JLOG(ERR, "%s[core%02d]%02d Fail to convert to yuyv422.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			return ret;
		}
	}
	if (ctx->encConfig.enable_convert == FALSE || ret == JPG_RET_NOT_SUPPORT) {
#if defined(J5) || defined(J6)
		if (ctx->encConfig.externel_buffer != FALSE) {
			if (mapInPhysAddr(ctx, in) != JPG_RET_SUCCESS) {
				JLOG(WARN, "%s[core%02d]%02d <%s:%d> Fail to map phsical address 0x%llx.\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, in->fb.bufY);
				return JPG_RET_FAILURE;
			}
		}
#endif
		encParam->sourceFrame.bufY = in->fb.bufYIova;
		encParam->sourceFrame.bufCb = in->fb.bufCbIova;
		encParam->sourceFrame.bufCr = in->fb.bufCrIova;
		encParam->sourceFrame.bufYSize = in->fb.bufYSize;
		encParam->sourceFrame.bufCbSize = in->fb.bufCbSize;
		encParam->sourceFrame.bufCrSize = in->fb.bufCrSize;
		encParam->sourceFrame.stride = (Uint32)in->fb.stride;
		encParam->sourceFrame.strideC = (Uint32)in->fb.strideC;
	}

	if ((mc_video_get_jpeg_base_type(ctx->encConfig.id) == MEDIA_CODEC_ID_JPEG) &&
		(ctx->encConfig.jpeg_params.crop_en != FALSE)) {
		ret = setCropInfo(&encParam->sourceFrame, &ctx->encOpenParam);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d Fail to set crop info.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			return ret;
		}
	}

	return JPG_RET_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet processLastInputFrame(ComponentImpl *com, PortContainerYuv *in,
				PortContainerES *out, jpu_buffer_t *outBuf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	CNMComListenerEncDone lsnpPicDone = { 0 };

	Queue_Dequeue(ctx->encOutQ);
	in->reuse = FALSE;
	out->reuse = FALSE;
	ctx->last = TRUE;
	out->last = TRUE;
	out->buf = *outBuf;
	out->size = 0;
	osal_memset(&out->jpgInfo, 0x00, sizeof(out->jpgInfo));
	out->jpgInfo.encSrcIdx = in->srcFbIndex;
	if ((in->srcFbIndex > 0) && (in->srcFbIndex < (int32_t)ctx->fbCount)) {
		ctx->encodedSrcFrmIdxArr[in->srcFbIndex] = 1;
	}
	if (mc_video_get_jpeg_base_type(ctx->encConfig.id) == MEDIA_CODEC_ID_MJPEG) {
		out->pts = (ctx->encOpenParam.enablePTS == TRUE) ? ctx->curPTS : in->pts;
		if (ctx->encOpenParam.enablePTS) {
			ctx->curPTS += 90000UL/(ctx->fps != 0U ? (Uint64)ctx->fps : 30UL); /* 90KHz/fps */
		}
	} else {
		out->pts = in->pts;
	}
	out->jpgInfo.frameStartAddr = in->fb.bufY;
	out->jpgInfo.frameSize = in->fb.size;
	out->sliceBufEnable = 0;
	out->sliceHeight = 0;
	ctx->frameIndex++;
	ctx->numEncoded++;
	com->terminate = TRUE;
	DisplayJpgEncodedInformation((Uint32)com->coreIdx, ctx->handle, ctx->frameIndex, &out->jpgInfo,
		ctx->jpgHeaderSize, ctx->last ? 1 : 0, in->srcFbIndex);
	lsnpPicDone.jpgHandle = ctx->handle;
	lsnpPicDone.jpgOutput = &out->jpgInfo;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_GET_OUTPUT_INFO,
		(void *)&lsnpPicDone);

	JLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream(size=%d).\n",
		FILE_TAG, com->coreIdx, com->instIdx, com->name, out->size);

	return JPG_RET_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet processEncodedFrame(ComponentImpl *com, PortContainerYuv *in,
				PortContainerES *out, jpu_buffer_t *outBuf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	CNMComListenerEncDone lsnpPicDone = { 0 };

	Queue_Dequeue(ctx->encOutQ);
	out->buf = *outBuf;
	if (in->last) {
		out->size = 0;
		com->terminate = TRUE;
		JLOG(INFO, "%s[core%02d]%02d Component %s gets the last stream(size=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, out->size);
	} else {
		out->size = ctx->jpgHeaderSize + ctx->outputInfo.bitstreamSize;
	}
	out->jpgInfo = ctx->outputInfo;
	out->jpgInfo.encSrcIdx = in->srcFbIndex;
	out->last = ctx->last;
	if ((in->srcFbIndex >= 0) && (in->srcFbIndex < (int32_t)ctx->fbCount)) {
		ctx->encodedSrcFrmIdxArr[in->srcFbIndex] = 1;
	}
	if (mc_video_get_jpeg_base_type(ctx->encConfig.id) == MEDIA_CODEC_ID_MJPEG) {
		out->pts = (ctx->encOpenParam.enablePTS == TRUE) ? ctx->curPTS : in->pts;
		if (ctx->encOpenParam.enablePTS) {
			ctx->curPTS += (uint64_t)90000 / (ctx->fps != 0U ?
			(uint64_t)ctx->fps : (uint64_t)30); /* 90KHz/fps */
		}
	} else {
		out->pts = in->pts;
	}

	if (ctx->outputInfo.encodeState != ENCODE_STATE_SLICE_DONE) {
		in->reuse = FALSE;
	} else {
		in->reuse = TRUE;
	}
	out->jpgInfo.frameStartAddr = in->fb.bufY;
	out->jpgInfo.frameSize = in->fb.size;
	out->reuse = FALSE;
	if (ctx->outputInfo.encodeState == ENCODE_STATE_SLICE_DONE) {
		ctx->sliceBufTrigger = 1U;
		out->sliceBufEnable = 1;
	}
	if (ctx->sliceBufTrigger) {
		out->rdPtr = ctx->slicePaWrPtr != 0U ? ctx->slicePaWrPtr :
						ctx->outputInfo.streamRdPtr;
		out->wrPtr = ctx->outputInfo.streamWrPtr;
		if (ctx->slicePaWrPtr == 0U) {
			osal_memcpy(&ctx->sliceBuffer, &out->buf,
				sizeof(ctx->sliceBuffer));
			out->rdPtr = out->rdPtr - ctx->jpgHeaderSize;
		}
		out->size = (uint32_t)((out->wrPtr - out->rdPtr) & 0xffffffffU);
		osal_memcpy(&out->newBsBuf, &ctx->sliceBuffer, sizeof(out->newBsBuf));
		ctx->slicePaWrPtr = ctx->outputInfo.streamWrPtr;
		out->sliceBufEnable = (int32_t)ctx->sliceBufTrigger;
		out->sliceHeight = ctx->encOpenParam.sliceHeight;
	}
		// out->info = ctx->outputInfo;
	ctx->frameIndex++;
	ctx->numEncoded++;
	DisplayJpgEncodedInformation((Uint32)com->coreIdx, ctx->handle, ctx->frameIndex, &out->jpgInfo,
	ctx->jpgHeaderSize, ctx->last ? 1 : 0, in->srcFbIndex);
	lsnpPicDone.jpgHandle = ctx->handle;
	lsnpPicDone.jpgOutput = &out->jpgInfo;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_GET_OUTPUT_INFO,
		(void *)&lsnpPicDone);

	return JPG_RET_SUCCESS;
}

/**
 * Encode - Encode in (yuv) to out (jpeg picture)
 * @com [in]: pointer to component object.
 * @in	[in]: in port container
 * @out [out]: out port container
 *
 * encode
 * - push out->buf into encOutQ
 * -
 * -
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet encodeJpg(ComponentImpl *com, PortContainerYuv *in, PortContainerES *out) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	Uint32 coreIdx = (Uint32)com->coreIdx;
	JpgEncParam *encParam = &ctx->encParam;
	JpgRet ret = JPG_RET_SUCCESS;
	Uint64 currentTimeout;
	Int32 instIdx = ctx->handle->instIndex;
	Int32 int_reason = 0;
	jpu_buffer_t *outBuf = NULL;
	BOOL doEncode = FALSE;
	CNMComListenerHandlingInt lsnpHandlingInt = { 0 };
	CNMComListenerEncReadyOneFrame lsnpReadyOneFrame = { 0, };

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		com->terminate = TRUE;
		return JPG_RET_INVALID_PARAM;
	}

	if ((in == NULL) || (out == NULL)) {
		return JPG_RET_SUCCESS;
	}
	lsnpReadyOneFrame.jpgHandle = ctx->handle;
	ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_READY_ONE_FRAME,
		&lsnpReadyOneFrame);

	if (out->buf.virt_addr != 0U) {
		Queue_Enqueue(ctx->encOutQ, (void *)&out->buf);
		osal_memset(&out->buf, 0x00, sizeof(out->buf));
	}

	if (Queue_Get_Cnt(ctx->encOutQ) > 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		outBuf = (jpu_buffer_t *) Queue_Peek(ctx->encOutQ);
	} else {
		JLOG(ERR, "%s[core%02d]%02d No available output buffer.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return JPG_RET_SUCCESS;
	}

	if ((in->last == TRUE) && (ctx->stateDoing == FALSE)) {
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		return processLastInputFrame(com, in, out, outBuf);
	}

	if (ctx->stateDoing == FALSE) {
		doEncode = TRUE;
		in->reuse = FALSE;
		out->reuse = FALSE;
		ctx->last = in->last;
	}

	if (doEncode) {
		ctx->stateDoing = TRUE;
		ret = changeEncDynamicParam(com, taskCtx);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d Fail to change dynamic parameters.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			ctx->stateDoing = FALSE;
			return ret;
		}
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		ret = processPreEncoding(com, in, out, outBuf);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d Fail to process preencoding.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			ctx->stateDoing = FALSE;
			return ret;
		}

		// for slice instance mode and search for the key word sliceInstMode
		if ((ctx->encOpenParam.sliceInstMode == TRUE) &&
			(ctx->outputInfo.encodeState != ENCODE_STATE_SLICE_DONE)) {
			JpgEnterLock(coreIdx);
		}
		ret = JPU_EncStartOneFrame(coreIdx, ctx->handle, encParam);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d JPU_EncStartOneFrame failed(ret=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, ret);
			ctx->stateDoing = FALSE;
			return ret;
		}
	}

	if (ctx->startTimeout == 0ULL) {
		ctx->startTimeout = osal_gettime();
	}

	/* wait jpu interrupt */
	int_reason = JPU_WaitInterrupt(coreIdx, ctx->handle, JPU_INTERRUPT_TIMEOUT_MS);
	if (int_reason == -1) {
		currentTimeout = osal_gettime();
		if ((currentTimeout - ctx->startTimeout) > JPU_ENC_TIMEOUT) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> StartTimeout(%lld) currentTime(%lld) diff(%lld)\n",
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
			JPU_EncGetOutputInfo(coreIdx, ctx->handle, &ctx->outputInfo);
			ctx->stateDoing = FALSE;
		}

		return ret;
	}

	ctx->startTimeout = 0ULL;

	if (int_reason == -2) {
		JLOG(WARN, "%s[core%02d]%02d Interrupt occured. "
				"but this interrupt is not for my instance\n", FILE_TAG, com->coreIdx, com->instIdx);
		in->reuse = TRUE;
		out->reuse = TRUE;
		// just wait next interrupt
		return JPG_RET_SUCCESS;
	}

	if (((uint32_t)int_reason & (1U << INT_JPU_BIT_BUF_FULL)) != 0U) {
		PhysicalAddress paBsBufWrPtr;
		PhysicalAddress paBsBufRdPtr;
		int size = 0;
		JLOG(INFO, "%s[core%02d]%02d INT_JPU_BIT_BUF_FULL interrupt issued INSTANCE %d.\n",
			FILE_TAG, com->coreIdx, com->instIdx, instIdx);
		JLOG(ERR, "%s[core%02d]%02d Bitstream buffer is too small.\n", FILE_TAG, com->coreIdx, com->instIdx);
		//JPU_ClrStatus(com->coreIdx, ctx->handle, (1 << INT_JPU_BIT_BUF_FULL));

		in->reuse = TRUE;
		out->reuse = TRUE;
		ctx->errCode = JPG_RET_BIT_FULL;

		ret = JPU_EncGetBitstreamBuffer(coreIdx, ctx->handle, &paBsBufRdPtr, &paBsBufWrPtr, &size);
		if (JPG_RET_SUCCESS != ret) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> JPU_EncGetBitstreamBuffer failed Error code is 0x%x \n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
			return ret;
		}
		ret = JPU_EncUpdateBitstreamBuffer(coreIdx, ctx->handle, 0);
		if (JPG_RET_SUCCESS != ret) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> JPU_EncUpdateBitstreamBuffer failed Error code is 0x%x.\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
			return ret;
		}

		ret = JPU_EncGetOutputInfo(coreIdx, ctx->handle, &ctx->outputInfo);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> JPU_EncGetOuputInfo failed(ret=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
		}
		ctx->stateDoing = FALSE;

		return JPG_RET_FAILURE;
	}

	if ((((uint32_t)int_reason & (1U << INT_JPU_DONE)) != 0U ? TRUE : FALSE) ||
		(((uint32_t)int_reason & (1U << INT_JPU_SLICE_DONE)) != 0U ? TRUE : FALSE)) {
		ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_HANDLING_INT,
			(void *)&lsnpHandlingInt);

		/* get output info */
		ret = JPU_EncGetOutputInfo(coreIdx, ctx->handle, &ctx->outputInfo);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> JPU_EncGetOuputInfo failed(ret=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
			return ret;
		}
// #if defined(J5) || defined(J6)
// 		if (ctx->encConfig.externel_buffer) {
// 			unmapInPhysAddr(ctx->handle->instIndex, encParam, in);
// 		}
// 		//UnmapOutPhysAddr(ctx->handle->instIndex, outBuf);
// #endif

		processEncodedFrame(com, in, out, outBuf);
		ctx->stateDoing = FALSE;
	} else {
		JLOG(ERR, "%s[core%02d]%02d Unknown interrupt = %d.\n", FILE_TAG, com->coreIdx, com->instIdx, int_reason);
		in->reuse = TRUE;
		out->reuse = TRUE;
		// reset stateDoing and leave the lock to encode again
		ret = JPU_EncGetOutputInfo(coreIdx, ctx->handle, &ctx->outputInfo);
		if (ret != JPG_RET_SUCCESS) {
			JLOG(ERR, "%s[core%02d]%02d <%s:%d> JPU_EncGetOuputInfo failed(ret=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, ret);
			return ret;
		}
		ctx->stateDoing = FALSE;
	}

	return JPG_RET_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static JpgRet setUserData(JpgEncEncoderContext * ctx,
			mc_external_user_data_info_t * params) {
	Uint32 i, num;
	mc_external_user_data_info_t *info, insert;
	ComponentImpl *com;

	if (ctx == NULL || params == NULL) {
		JLOG(ERR, "%s Fail to set user data!\n", FILE_TAG);
		return JPG_RET_INVALID_PARAM;
	}

	com = (ComponentImpl *)ctx->component;
	if (Queue_IsFull(ctx->userDataQ)) {
		JLOG(ERR, "%s[core%02d]%02d User data buffer is full(%d)!\n",
			FILE_TAG, com->coreIdx, com->instIdx, Queue_Get_Cnt(ctx->userDataQ));
		return JPG_RET_INVALID_PARAM;
	}

	num = (Uint32)(sizeof(ctx->userdataBuf)/sizeof(ctx->userdataBuf[0]));
	info = ctx->encConfig.external_user_data;

	for (i = 0; i < num; i++) {
		if (info[i].user_data_valid == FALSE) {
			osal_memset(&insert, 0x00, sizeof(insert));
			osal_memcpy(ctx->userdataBuf[i], params->virt_addr, params->size);
			info[i].size = params->size;
			insert.size = info[i].size;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			info[i].virt_addr = ctx->userdataBuf[i];
			insert.virt_addr = info[i].virt_addr;
			info[i].user_data_valid = TRUE;
			insert.user_data_valid = info[i].user_data_valid;
			Queue_Enqueue(ctx->userDataQ, &insert);
			break;
		 }
	}
	if (i == num) {
		JLOG(ERR, "%s[core%02d]%02d User data cache(%d) is full!\n", FILE_TAG, com->coreIdx, com->instIdx, num);
		return JPG_RET_FAILURE;
	}

	return JPG_RET_SUCCESS;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component JpgEncCreateEncoder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	JpgEncEncoderContext *ctx;
	JpgRet ret;
	Uint32 i, num, coreIdx;
	coreIdx = (Uint32)com->coreIdx;

	if (componentParam == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (JpgEncEncoderContext *)osal_malloc(sizeof(JpgEncEncoderContext));
	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate JpgEncEncoderContext.\n", FILE_TAG, com->coreIdx, com->instIdx);
		return NULL;
	}
	osal_memset((void *)ctx, 0, sizeof(JpgEncEncoderContext));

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

	ctx->encConfig = componentParam->jpgEncConfig;
	ctx->encOpenParam = componentParam->jpgEncOpenParam;
	ctx->fbCount = ctx->encOpenParam.sourceBufCount;
	ctx->fps = (mc_video_get_jpeg_base_type(ctx->encConfig.id) == MEDIA_CODEC_ID_MJPEG) ?
		ctx->encConfig.rc_params.mjpeg_fixqp_params.frame_rate : 0U;
	ctx->instIdx = com->instIdx;
	ctx->component = com;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx->encodedSrcFrmIdxArr = osal_malloc(ctx->fbCount * sizeof(Int32));
	if (ctx->encodedSrcFrmIdxArr == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate encoded src idx addr.\n",
			FILE_TAG, com->coreIdx, com->instIdx);
		JPU_DeInit(coreIdx);
		osal_free(ctx);
		return NULL;
	}
	osal_memset(ctx->encodedSrcFrmIdxArr, 0x00, ctx->fbCount * sizeof(Int32));

	osal_memset(&ctx->encConfig.external_user_data, 0x00,
		sizeof(ctx->encConfig.external_user_data));
	num = (Uint32)(sizeof(ctx->userdataBuf)/sizeof(ctx->userdataBuf[0]));
	ctx->userDataQ = Queue_Create_With_Lock(num, (uint32_t)sizeof(mc_external_user_data_info_t));
	if (ctx->userDataQ == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate userdata queue.\n", FILE_TAG, com->coreIdx, com->instIdx);
		osal_free(ctx->encodedSrcFrmIdxArr);
		JPU_DeInit(coreIdx);
		osal_free(ctx);
		return NULL;
	}
	for (i = 0; i < num; i++) {
		ctx->userdataBuf[i] = osal_malloc(USER_DATA_BUF_SIZE);
		if (ctx->userdataBuf[i] == NULL) {
			JLOG(ERR, "%s[core%02d]%02d Fail to allocate userdata buffer.\n",
				FILE_TAG, com->coreIdx, com->instIdx);
			Queue_Destroy(ctx->userDataQ);
			osal_free(ctx->encodedSrcFrmIdxArr);
			JPU_DeInit(coreIdx);
			osal_free(ctx);
			return NULL;
		}
		osal_memset(ctx->userdataBuf[i], 0x00, USER_DATA_BUF_SIZE);
	}
	// Must set user data after buffer is allocated.
	for (i = 0; i < num; i++) {
		if (componentParam->jpgEncConfig.external_user_data[i].user_data_valid) {
			setUserData(ctx, &componentParam->jpgEncConfig.external_user_data[i]);
		}
	}

	com->context = ctx;
	com->numSinkPortQueue = ctx->encOpenParam.streamBufCount;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	com->debugLevel = componentParam->jpgEncOpenParam.debug;

	JLOG(TRACE, "%s[core%02d]%02d Success to create %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return (Component)com;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static CNMComponentParamRet JpgEncGetParamEncoder(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	PortContainerYuv *container;
	mc_external_user_data_info_t *userdata;
	Uint32 i, num;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (data == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	switch (commandType) {
	case GET_PARAM_ENC_HANDLE:
		if (ctx->handle == NULL) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(JpgEncHandle*)data = ctx->handle;
		break;
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		container = (PortContainerYuv *) data;
		if ((container->srcFbIndex >= 0) && (container->srcFbIndex < (Int32)ctx->fbCount)) {
			if (ctx->encodedSrcFrmIdxArr[container->srcFbIndex] != 0) {
				ctx->encodedSrcFrmIdxArr[container->srcFbIndex] = 0;
				container->consumed = TRUE;
			}
		}
		break;
	case GET_PARAM_JPEG_ENC_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(mc_jpeg_enc_params_t*)data = ctx->encConfig.jpeg_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_MJPEG_ENC_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(mc_mjpeg_enc_params_t*)data = ctx->encConfig.mjpeg_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_INSERT_USER_DATA_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		num = (Uint32)(sizeof(ctx->encConfig.external_user_data)/
			sizeof(ctx->encConfig.external_user_data[0]));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		userdata = (mc_external_user_data_info_t *) data;
		for (i=0; i < num; i++) {
			userdata[i] = ctx->encConfig.external_user_data[i];
		}
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	case GET_PARAM_RATE_CONTROL_PARAMS:
		pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(mc_rate_control_params_t *) data = ctx->encConfig.rc_params;
		pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static CNMComponentParamRet JpgEncSetParamEncoder(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *) com->context;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
	BOOL result = TRUE;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	if (taskCtx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL taskCtx.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_NOT_READY;
	}

	if (data == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	pthread_mutex_lock(&taskCtx->dynamicParamsMutexLock);
	switch (commandType) {
	case SET_PARAM_COM_PAUSE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		com->pause = *(BOOL*)data;
		break;
	case SET_PARAM_JPEG_ENC_PARAMS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ctx->encConfig.jpeg_params = *(mc_jpeg_enc_params_t*)data;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		taskCtx->config.jpgEncConfig.jpeg_params = *(mc_jpeg_enc_params_t*)data;
		ctx->encConfig.paramChanged = TRUE;
		break;
	case SET_PARAM_MJPEG_ENC_PARAMS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ctx->encConfig.mjpeg_params = *(mc_mjpeg_enc_params_t*)data;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		taskCtx->config.jpgEncConfig.mjpeg_params = *(mc_mjpeg_enc_params_t*)data;
		ctx->encConfig.paramChanged = TRUE;
		break;
	case SET_PARAM_SLICE_PARAMS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ctx->encConfig.slice_params = *(mc_video_slice_params_t*)data;
		taskCtx->config.jpgEncConfig.slice_params = ctx->encConfig.slice_params;
		ctx->encConfig.sliceHeight = ctx->encConfig.slice_params.mjpeg_slice.mjpeg_slice_height;
		taskCtx->config.jpgEncConfig.sliceHeight = ctx->encConfig.sliceHeight;
		ctx->encConfig.paramChanged = TRUE;
		break;
	case SET_PARAM_USER_DATA_PARAMS: {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		mc_external_user_data_info_t *userdata = (mc_external_user_data_info_t *)data;
		result = (setUserData(ctx, userdata) == JPG_RET_SUCCESS) ? TRUE : FALSE;
		break;
	}
	case SET_PARAM_RATE_CONTROL_PARAMS: {
		mc_rate_control_params_t *rc_params =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(mc_rate_control_params_t *)data;
		ctx->encConfig.rc_params = *rc_params;
		ctx->encConfig.encQualityPercentage =
			rc_params->mjpeg_fixqp_params.quality_factor;
		ctx->encConfig.paramChanged = TRUE;
		break;
	}
	case SET_PARAM_RECEIVE_NUMBER_PARAMS:
		ctx->encConfig.start_info.video_enc_startup_params.receive_frame_number =
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			*(Int32 *) data;
		break;
	default:
		JLOG(INFO, "%s[core%02d]%02d CommandType not support:%d\n", FILE_TAG, com->coreIdx, com->instIdx, commandType);
		result = FALSE;
		break;
	}
	pthread_mutex_unlock(&taskCtx->dynamicParamsMutexLock);

	return (result == TRUE) ? CNM_COMPONENT_PARAM_SUCCESS :
			CNM_COMPONENT_PARAM_FAILURE;
}

/**
 * PrepareEncoder - prepare encoder
 * @comp [in]: pointer to component object.
 * @done [out]: result
 *
 * prepare encoder
 * - get bit stream buffer from stream reader element.
 * - create encoder output queue
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncPrepareEncoder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	CNMComponentParamRet ret;
	BOOL success;
	Uint32 i;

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

	/* get bit stream buffer info from stream reader element */
	ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
			GET_PARAM_READER_BITSTREAM_BUF, &ctx->bsBuf);
	if (ComponentParamReturnTest(ret, &success) == FALSE)
		return success;

	ret = ComponentGetParameter(com, com->srcPort.connectedComponent,
			GET_PARAM_YUVFEEDER_FRAME_BUF, (void *)&ctx->yuvBuf);
	if (ComponentParamReturnTest(ret, &success) == FALSE)
		return success;

	ctx->encOutQ = Queue_Create(ctx->bsBuf.num, (uint32_t)sizeof(jpu_buffer_t));
	if (ctx->encOutQ == NULL) {
		JLOG(ERR, "%s[core%02d]%02d Fail to allocate enc output queue.\n",
			FILE_TAG, com->coreIdx, com->instIdx);
		return FALSE;
	}

	for (i = 0; i < ctx->bsBuf.num; i++) {
		Queue_Enqueue(ctx->encOutQ, (void *)&ctx->bsBuf.jpu_bs[i]);
	}

	*done = TRUE;

	JLOG(TRACE, "%s[core%02d]%02d Success to prepare %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);

	return TRUE;
}

/**
 * ExecuteEncoder - execute encoder
 * @comp [in]: pointer to component object.
 * @in	 [in]: srcPort container
 * @out  [out]: sinkPort Container
 *
 * execute encoder
 * - execute encode, process input yuv to output bitstream.
 */
static BOOL JpgEncExecuteEncoder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	JpgRet jpg_ret;
	BOOL ret = TRUE;
	CNMComListenerEncCompleteSeq lsnpCompleteSeq = { 0 };

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	switch (ctx->state) {
	case JPG_ENC_ENCODER_STATE_OPEN:
		jpg_ret = openJpgEncoder(com);
		if (ctx->stateDoing == FALSE) {
			ctx->state = JPG_ENC_ENCODER_STATE_ENCODING;
			JLOG(INFO, "%s[core%02d]%02d Component %s enters into JPG_ENC_ENCODER_STATE_ENCODING.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
			DisplayJpgEncodedInformation((Uint32)com->coreIdx, ctx->handle, 0, NULL, 0, 0, 0);
			lsnpCompleteSeq.jpgHandle = ctx->handle;
			ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_COMPLETE_SEQ,
				(void *)&lsnpCompleteSeq);
		}
		ret = (jpg_ret == JPG_RET_SUCCESS) ? TRUE : FALSE;
		break;
	case JPG_ENC_ENCODER_STATE_ENCODING:
		jpg_ret = encodeJpg(com, (PortContainerYuv *)in, (PortContainerES *)out);
		ret = (jpg_ret == JPG_RET_SUCCESS) ? TRUE : FALSE;;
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
static void JpgEncReleaseEncoder(ComponentImpl * com)
{
	// Release Encoder Resource
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncDestroyEncoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	Uint32 i, ret, num = 0, coreIdx;
	coreIdx = (Uint32)com->coreIdx;

	if (ctx != NULL) {
		if (ctx->handle != NULL) {
			if ((ctx->stateDoing == TRUE) && (ctx->state == JPG_ENC_ENCODER_STATE_ENCODING)) {
				JPU_EncGetOutputInfo(coreIdx, ctx->handle, &ctx->outputInfo);
			}
			ret = (uint32_t)JPU_EncClose(coreIdx, ctx->handle);
			if (ret == (uint32_t)JPG_RET_FRAME_NOT_COMPLETE) {
				ret = (uint32_t)JPU_EncClose(coreIdx, ctx->handle);
			}
			if (ret != 0U) {
				JLOG(ERR, "%s[core%02d]%02d JPU_EncClose failed(ret=%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, ret);
			}
		}

		num = (Uint32)(sizeof(ctx->userdataBuf)/sizeof(ctx->userdataBuf[0]));
		for (i = 0; i < num; i++) {
			if (ctx->userdataBuf[i] != NULL) {
				osal_free(ctx->userdataBuf[i]);
			}
		}

		if (ctx->userDataQ != NULL) {
			Queue_Destroy(ctx->userDataQ);
		}

		if (ctx->encOutQ != NULL) {
			Queue_Destroy(ctx->encOutQ);
		}

		if (ctx->encodedSrcFrmIdxArr != NULL) {
			osal_free(ctx->encodedSrcFrmIdxArr);
		}
		ComponentNotifyListeners(com, COMPONENT_EVENT_ENC_CLOSE, NULL);

		JPU_DeInit(coreIdx);
		JLOG(TRACE, "%s[core%02d]%02d Success to Destroy %s.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
#if defined(J5) || defined(J6)
		unmapInAllPhysAddr(ctx);
#endif
		osal_free(ctx);
		com->context = NULL;
	}

	return TRUE;
}

static Uint32 JpgEncGetPortContainerSizeEncoder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	PortContainerYuv *inPort = (PortContainerYuv *) data;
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

	if (in) {
		return inPort->fb.size;
	}

	return outPort->size;
}

static BOOL JpgEncSignalWaitQueueEncoder(ComponentImpl *com,
				Int32 instIdx, Int32 reason)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
	JpgRet ret;

	if (ctx == NULL) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	ret = JPU_SignalPollFd((Uint32)com->coreIdx, instIdx, reason);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL JpgEncSetComStatusEncoder(ComponentImpl *com, PortContainer *data,
				Int32 instIdx, mc_inter_status_t *status)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *) com->context;
	JpgRet ret;
	hb_jpu_status_info_t mc_status = {0, };
	PortContainerES *sinkData = (PortContainerES *) data;
	Uint64 curTime;
	Int64 intervalTime;
	Int32 expectRecvNum = 0, leftRecvNum = 0, leftEncNum = 0;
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
		tmp = (uint32_t)((((uint64_t)ctx->numEncoded - (uint64_t)ctx->lastNumEncoded) *
			(uint64_t)ONE_SEC_TO_US / (uint64_t)intervalTime) & 0xffffffffU);
		ctx->lastFps = (int32_t)tmp;
		ctx->lastFpsUpdateTime = curTime;
		ctx->lastNumEncoded = ctx->numEncoded;
	}
	mc_status.fps = ctx->lastFps;
	expectRecvNum =
		ctx->encConfig.start_info.video_enc_startup_params.receive_frame_number;
	if (expectRecvNum > 0) {
		leftRecvNum = (expectRecvNum - (Int32)status->total_input_buf_cnt);
		status->left_recv_frame = (leftRecvNum > 0) ? (Uint32)leftRecvNum : 0U;
		leftEncNum = (expectRecvNum - (Int32)status->total_output_buf_cnt);
		status->left_enc_frame = (leftEncNum > 0) ? (Uint32)leftEncNum : 0U;
	}
	mc_status.inst_idx = (Uint32)instIdx;
	mc_status.status = *status;
	if (sinkData != NULL) {
		mc_mjpeg_jpeg_output_stream_info_t * info = &mc_status.stream_info;
		info->frame_cycle = sinkData->jpgInfo.frameCycle;
	}

	ret = JPU_SetMCStatus((Uint32)com->coreIdx, instIdx, &mc_status);
	if (ret != JPG_RET_SUCCESS) {
		JLOG(ERR, "%s[core%02d]%02d %s failed(ret=%d).\n", FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

// return hb media error code
static Int32 JpgEncGetMediaErrorEncoder(ComponentImpl *com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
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

static BOOL JpgEncGetPollIntFdEncoder(ComponentImpl *com, Int32 *fd) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;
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

static BOOL JpgEncIsExecutableEncoder(struct ComponentImpl *com, PortContainer *in,
				PortContainer *out, Int32 *stateDoing) {
	BOOL ret = TRUE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	JpgEncEncoderContext *ctx = (JpgEncEncoderContext *)com->context;

	if ((ctx == NULL) || (stateDoing == NULL)) {
		JLOG(ERR, "%s[core%02d]%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (ctx->state != JPG_ENC_ENCODER_STATE_ENCODING) {
		return TRUE;
	}

	if ((ctx->stateDoing == TRUE) || (in == NULL) || (out == NULL)) {
		ret = FALSE;
	}
	*stateDoing = ctx->stateDoing ? 1 : 0;

	return ret;
}

ComponentImpl codajEncoderComponentImpl = {
	"jpg_encoder",
	NULL,
	{0, },
	{0, },
	(uint32_t)sizeof(PortContainerES),
	JPG_ENC_ENCODER_DEFAULT_SINK_PORT_NUM,			/* encoder's numSinkPortQueue(relates to streambufcount) */
	JpgEncCreateEncoder,
	JpgEncGetParamEncoder,
	JpgEncSetParamEncoder,
	JpgEncPrepareEncoder,
	JpgEncExecuteEncoder,
	JpgEncReleaseEncoder,
	JpgEncDestroyEncoder,
	NULL,
	NULL,
	JpgEncGetPortContainerSizeEncoder,
	JpgEncSignalWaitQueueEncoder,
	JpgEncGetMediaErrorEncoder,
	JpgEncSetComStatusEncoder,
	JpgEncGetPollIntFdEncoder,
	JpgEncIsExecutableEncoder,
};
