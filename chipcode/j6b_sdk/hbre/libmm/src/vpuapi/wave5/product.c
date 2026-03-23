/*
 * Copyright (c) 2019, Chips&Media
 * All rights reserved.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#include "product.h"
#include "common/common.h"
#include "wave/wave4.h"
#include "wave/wave5.h"
#include "main_helper.h"

#define FILE_TAG "[VPUPRODUCT]"
VpuAttr g_VpuCoreAttributes[MAX_NUM_VPU_CORE];

static Int32 s_ProductIds[MAX_NUM_VPU_CORE] = {
    PRODUCT_ID_NONE,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
    PRODUCT_ID_NONE,
    PRODUCT_ID_NONE,
#endif
};

typedef struct FrameBufInfoStruct {
    Uint32 unitSizeHorLuma;
    Uint32 sizeLuma;
    Uint32 sizeChroma;
    BOOL   fieldMap;
} FrameBufInfo;


Uint32 ProductVpuScan(Uint32 coreIdx)
{
    Uint32  productId;
    Uint32 foundProducts = 0;

    /* Already scanned */
    if (s_ProductIds[coreIdx] != PRODUCT_ID_NONE) 
        return 1;

    // for (i=0; i<MAX_NUM_VPU_CORE; i++) {
#ifdef CODA9
        productId = Coda9VpuGetProductId(coreIdx);
#else
        productId = PRODUCT_ID_NONE;
        if (productId == PRODUCT_ID_NONE) 
            productId = WaveVpuGetProductId(coreIdx);
#endif
        if (productId != PRODUCT_ID_NONE) {
            s_ProductIds[coreIdx] = productId;
            foundProducts++;
        }
    // }

    return (foundProducts >= 1);
}


Int32 ProductVpuGetId(Uint32 coreIdx)
{
    return s_ProductIds[coreIdx];
}

RetCode ProductVpuGetVersion(
    Uint32  coreIdx, 
    Uint32* versionInfo, 
    Uint32* revision 
    )
{
    Int32   productId = s_ProductIds[coreIdx];
    RetCode ret = RETCODE_SUCCESS;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuGetVersion(coreIdx, versionInfo, revision);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuGetVersion(coreIdx, versionInfo, revision);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuGetVersion(coreIdx, versionInfo, revision);
        break;
    default:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
    }

    return ret;
}

RetCode ProductVpuGetProductInfo(
    Uint32  coreIdx, 
    VpuAttr* attr 
    )
{
    Int32   productId = s_ProductIds[coreIdx];
    RetCode ret = RETCODE_SUCCESS;

    if (coreIdx >= MAX_NUM_VPU_CORE)
        return RETCODE_INVALID_PARAM;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
        break;
#endif
    case PRODUCT_ID_420:
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        osal_memcpy(attr, &g_VpuCoreAttributes[coreIdx], sizeof(VpuAttr));
        break;
    default:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
    }

    return ret;
}

RetCode ProductVpuInit(Uint32 coreIdx, void* firmware, Uint32 size)
{
    RetCode ret = RETCODE_SUCCESS; 
    int     productId;

    productId  = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuInit(coreIdx, firmware, size);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuInit(coreIdx, firmware, size);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuInit(coreIdx, firmware, size);
        break;
    default:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
    }

    return ret;
}

RetCode ProductVpuReInit(Uint32 coreIdx, void* firmware, Uint32 size)
{
    RetCode ret = RETCODE_SUCCESS; 
    int     productId;

    productId  = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuReInit(coreIdx, firmware, size);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuReInit(coreIdx, firmware, size);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuReInit(coreIdx, firmware, size);
        break;
    default:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
    }

    return ret;
}

Uint32 ProductVpuIsInit(Uint32 coreIdx)
{
    Uint32  pc = 0;
    int     productId;

    productId  = s_ProductIds[coreIdx];

    if (productId == PRODUCT_ID_NONE) {
        ProductVpuScan(coreIdx);
        productId  = s_ProductIds[coreIdx];
    }

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        pc = Coda9VpuIsInit(coreIdx);
        break;
#endif
    case PRODUCT_ID_420:
        pc = Wave4VpuIsInit(coreIdx);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        pc = Wave5VpuIsInit(coreIdx);
        break;
    }

    return pc;
}

Int32 ProductVpuIsBusy(Uint32 coreIdx)
{
    Int32  busy;
    int    productId;

    productId = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        busy = Coda9VpuIsBusy(coreIdx);
        break;
#endif
    case PRODUCT_ID_420:
        busy = Wave4VpuIsBusy(coreIdx);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        busy = Wave5VpuIsBusy(coreIdx);
        break;
    default:
        busy = 0;
        break;
    }

    return busy;
}

Int32 ProductVpuWaitInterrupt(CodecInst *instance, Int32 timeout)
{
    int     productId;
    int     flag = -1;

    productId = s_ProductIds[instance->coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        flag = Coda9VpuWaitInterrupt(instance, timeout);
        break;
#endif
    case PRODUCT_ID_420:
        flag = Wave4VpuWaitInterrupt(instance, timeout);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        flag = Wave5VpuWaitInterrupt(instance, timeout, FALSE);
        break;
    default:
        flag = -1;
        break;
    }

    return flag;
}

RetCode ProductVpuReset(Uint32 coreIdx, SWResetMode resetMode)
{
    int     productId;
    RetCode ret = RETCODE_SUCCESS;

    productId = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuReset(coreIdx, resetMode);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuReset(coreIdx, resetMode);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuReset(coreIdx, resetMode);
        break;
    default:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
        break;
    }

    return ret;
}

RetCode ProductVpuSleepWake(Uint32 coreIdx, int iSleepWake, const Uint16* code, Uint32 size)
{
    int     productId;
    RetCode ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuSleepWake(coreIdx, iSleepWake, (void*)code, size);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuSleepWake(coreIdx, iSleepWake, (void*)code, size);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuSleepWake(coreIdx, iSleepWake, (void*)code, size);
        break;
    }

    return ret;
}
RetCode ProductVpuClearInterrupt(Uint32 coreIdx, Uint32 flags)
{
    int     productId;
    RetCode ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuClearInterrupt(coreIdx);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuClearInterrupt(coreIdx, 0xffff);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuClearInterrupt(coreIdx, flags);
        break;
    }

    return ret;
}

RetCode ProductVpuDecBuildUpOpenParam(CodecInst* pCodec, DecOpenParam* param)
{
    Int32   productId;
    Uint32  coreIdx;
    RetCode ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    coreIdx   = pCodec->coreIdx;
    productId = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuBuildUpDecParam(pCodec, param);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuBuildUpDecParam(pCodec, param);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuBuildUpDecParam(pCodec, param);
        break;
    }

    return ret;
}

PhysicalAddress ProductVpuDecGetRdPtr(CodecInst* instance)
{
    Int32   productId;
    Uint32  coreIdx;
    PhysicalAddress retRdPtr; 
    DecInfo*    pDecInfo;
    RetCode ret = RETCODE_SUCCESS;

    pDecInfo = VPU_HANDLE_TO_DECINFO(instance);

    coreIdx   = instance->coreIdx;
    productId = s_ProductIds[coreIdx];

    switch (productId) {
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecGetRdPtr(instance, &retRdPtr);
        if (ret != RETCODE_SUCCESS) {
            retRdPtr = pDecInfo->streamRdPtr;
        } else {
            pDecInfo->streamRdPtr = retRdPtr;
		}
        break;
    default:
        retRdPtr = VpuReadReg(coreIdx, pDecInfo->streamRdPtrRegAddr);
        break;
    }

    return retRdPtr;

}


RetCode ProductVpuEncUpdateBitstreamBuffer(CodecInst* instance, Int32 size)
{
    Int32   productId;
    Uint32  coreIdx;
    RetCode ret = RETCODE_SUCCESS;
    BOOL    updateNewbsBuf = (BOOL)(size == 0);
    coreIdx   = instance->coreIdx;
    productId = s_ProductIds[coreIdx];

    switch (productId) {
    case PRODUCT_ID_521:
        ret = Wave5VpuEncUpdateBS(instance, updateNewbsBuf);
        break;
    default:
        ret = RETCODE_NOT_FOUND_VPU_DEVICE;
    }

    return ret;
}
RetCode ProductVpuEncGetRdWrPtr(CodecInst* instance, PhysicalAddress* rdPtr, PhysicalAddress* wrPtr)
{
    Int32   productId;
    Uint32  coreIdx;
    EncInfo*    pEncInfo;
    RetCode ret = RETCODE_SUCCESS;
    pEncInfo = VPU_HANDLE_TO_ENCINFO(instance);

    coreIdx   = instance->coreIdx;
    productId = s_ProductIds[coreIdx];

    switch (productId) {
    case PRODUCT_ID_521:
        ret = Wave5VpuEncGetRdWrPtr(instance, rdPtr, wrPtr);
        if (ret != RETCODE_SUCCESS) {
            *rdPtr = pEncInfo->streamRdPtr;
            *wrPtr = pEncInfo->streamWrPtr;
        }
        else {
            pEncInfo->streamRdPtr = *rdPtr;
            pEncInfo->streamWrPtr = *wrPtr;
        }
        break;
    default:
        *wrPtr = pEncInfo->streamWrPtr;
        *rdPtr = pEncInfo->streamRdPtr;
        break;
    }

    return ret;

}

RetCode ProductVpuEncBuildUpOpenParam(CodecInst* pCodec, EncOpenParam* param)
{
    Int32   productId;
    Uint32  coreIdx;
    RetCode ret = RETCODE_NOT_SUPPORTED_FEATURE;

    coreIdx   = pCodec->coreIdx;
    productId = s_ProductIds[coreIdx];

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuBuildUpEncParam(pCodec, param);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuBuildUpEncParam(pCodec, param);
        break;
    case PRODUCT_ID_521:
        ret = Wave5VpuBuildUpEncParam(pCodec, param);
        break;
    default:
        ret = RETCODE_NOT_SUPPORTED_FEATURE;
    }

    return ret;
}

RetCode ProductCheckDecOpenParam(DecOpenParam* param)
{
    Int32       productId; 
    Uint32      coreIdx;
    VpuAttr*    pAttr;

    if (param == 0) {
        VLOG(ERR, "%s Parameter is NULL.\n", FILE_TAG);
        return RETCODE_INVALID_PARAM;
    }

    if (param->coreIdx >= MAX_NUM_VPU_CORE) {
        VLOG(ERR, "%s Core index(%d) is greater than max(%d).\n",
            FILE_TAG, param->coreIdx, MAX_NUM_VPU_CORE);
        return RETCODE_INVALID_PARAM;
    }

    coreIdx   = param->coreIdx;
    productId = s_ProductIds[coreIdx];
    pAttr     = &g_VpuCoreAttributes[coreIdx];

    if (param->bitstreamBuffer % 8) {
        VLOG(ERR, "%s bitstreamBuffer(0x%llx) is not aligned with 8.\n",
            FILE_TAG, param->bitstreamBuffer);
        return RETCODE_INVALID_PARAM;
    }

    if (param->bitstreamMode == BS_MODE_INTERRUPT) {
        if (param->bitstreamBufferSize % 1024 || param->bitstreamBufferSize < 1024) {
            VLOG(ERR, "%s bitstreamBufferSize(%d) is not aligned with 1024 or "
                "little than 1024.\n",
                FILE_TAG, param->bitstreamBufferSize);
            return RETCODE_INVALID_PARAM;
        }
    }

    if (PRODUCT_ID_W_SERIES(productId)) {
        if (param->virtAxiID > 16) {
            VLOG(ERR, "%s virtAxiID (%d) is not allowed to be greater than 16.\n",
                FILE_TAG, param->virtAxiID);
            // Maximum number of AXI channels is 15
            return RETCODE_INVALID_PARAM;
        }
    }

    // Check bitstream mode
    if ((pAttr->supportBitstreamMode&(1<<param->bitstreamMode)) == 0) {
        VLOG(ERR, "%s Unsupported bitstream mode (%d). Should be (%d).\n",
            FILE_TAG, pAttr->supportBitstreamMode, (1<<param->bitstreamMode));
        return RETCODE_INVALID_PARAM;
    }

    if ((pAttr->supportDecoders&(1<<param->bitstreamFormat)) == 0) {
        VLOG(ERR, "%s Unsupported decoders (%d). Should be (%d).\n",
            FILE_TAG, pAttr->supportDecoders, (1<<param->bitstreamFormat));
        return RETCODE_INVALID_PARAM;
    }

    /* check framebuffer endian */
    if ((pAttr->supportEndianMask&(1<<param->frameEndian)) == 0) {
		VLOG(ERR, "%s %s:%d Invalid frame endian(%d)\n", FILE_TAG,
		     __FUNCTION__, __LINE__, (Int32) param->frameEndian);
        return RETCODE_INVALID_PARAM;
    }

    /* check streambuffer endian */
    if ((pAttr->supportEndianMask&(1<<param->streamEndian)) == 0) {
		VLOG(ERR, "%s %s:%d Invalid stream endian(%d)\n", FILE_TAG,
		     __FUNCTION__, __LINE__, (Int32) param->streamEndian);
        return RETCODE_INVALID_PARAM;
    }

    /* check WTL */
    if (param->wtlEnable) {
        if (pAttr->supportWTL == 0) {
            VLOG(ERR, "%s Unsupported WTL.\n", FILE_TAG);
            return RETCODE_NOT_SUPPORTED_FEATURE;
         }
        switch (productId) {
#ifdef CODA9
        case PRODUCT_ID_960:
        case PRODUCT_ID_980:
            if (param->wtlMode != FF_FRAME && param->wtlMode != FF_FIELD ) 
                return RETCODE_INVALID_PARAM;
            break;
#endif
        default:
            break;
        }
    }

    /* Tiled2Linear */
    if (param->tiled2LinearEnable) {
        if (pAttr->supportTiled2Linear == 0) {
            VLOG(ERR, "%s Unsupported Tiled2Linear.\n", FILE_TAG);
            return RETCODE_NOT_SUPPORTED_FEATURE;
        }

#ifdef CODA9
        if (productId == PRODUCT_ID_960 || productId == PRODUCT_ID_980) {
            if (param->tiled2LinearMode != FF_FRAME && param->tiled2LinearMode != FF_FIELD ) {
				VLOG(ERR,
				     "%s %s:%d Invalid Tiled2LinearMode(%d)\n",
				     FILE_TAG, __FUNCTION__, __LINE__,
				     (Int32) param->tiled2LinearMode);
                return RETCODE_INVALID_PARAM;
            }
        }
#endif
    }
#ifdef CODA9
    if (productId == PRODUCT_ID_960 || productId == PRODUCT_ID_980) {
        if( param->mp4DeblkEnable == 1 && !(param->bitstreamFormat == STD_MPEG4 || param->bitstreamFormat == STD_H263 || param->bitstreamFormat == STD_MPEG2 || param->bitstreamFormat == STD_DIV3)) 
            return RETCODE_INVALID_PARAM;
        if (param->wtlEnable && param->tiled2LinearEnable) 
            return RETCODE_INVALID_PARAM;
    } 
    else
#endif
    {
        if (param->mp4DeblkEnable || param->mp4Class)
            return RETCODE_INVALID_PARAM;
        if (param->avcExtension) {
            VLOG(ERR, "%s Unsupported avcExtension.\n", FILE_TAG);
            return RETCODE_INVALID_PARAM;
        }
        if (param->tiled2LinearMode != FF_NONE) {
            VLOG(ERR, "%s Unsupported tiled2LinearMode(%d).\n",
                FILE_TAG, param->tiled2LinearMode);
            return RETCODE_INVALID_PARAM;
        }
    }

    return RETCODE_SUCCESS;
}

RetCode ProductVpuDecSetRdPtr(CodecInst* instance, PhysicalAddress rdPtr)
{
    if (PRODUCT_ID_NOT_W_SERIES(instance->productId))
        return RETCODE_INVALID_COMMAND;

    return Wave5VpuDecSetRdPtr(instance, rdPtr);
}

RetCode ProductVpuDecInitSeq(CodecInst* instance)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId   = instance->productId;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuDecInitSeq(instance);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuDecInitSeq(instance);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecInitSeq(instance);
        break;
    }

    return ret;
}

RetCode ProductVpuDecFiniSeq(CodecInst* instance)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId   = instance->productId;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuFiniSeq(instance);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuDecFiniSeq(instance);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecFiniSeq(instance);
        break;
    }

    return ret;
}

RetCode ProductVpuDecGetSeqInfo(CodecInst* instance, DecInitialInfo* info)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId   = instance->productId;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuDecGetSeqInfo(instance, info);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuDecGetSeqInfo(instance, info);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecGetSeqInfo(instance, info);
        break;
    }

    return ret;
}

RetCode ProductVpuDecCheckCapability(CodecInst* instance)
{
    DecInfo* pDecInfo;
    VpuAttr* pAttr     = &g_VpuCoreAttributes[instance->coreIdx];

    pDecInfo = &instance->CodecInfo->decInfo;

    if ((pAttr->supportDecoders&(1<<pDecInfo->openParam.bitstreamFormat)) == 0)
        return RETCODE_NOT_SUPPORTED_FEATURE;

    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
        if (pDecInfo->mapType >= TILED_FRAME_NO_BANK_MAP) 
            return RETCODE_NOT_SUPPORTED_FEATURE;
        if (pDecInfo->tiled2LinearMode == FF_FIELD) 
            return RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    case PRODUCT_ID_980:
        if (pDecInfo->mapType >= COMPRESSED_FRAME_MAP) 
            return RETCODE_NOT_SUPPORTED_FEATURE;
        break;
#endif
    case PRODUCT_ID_420:
        if (pDecInfo->mapType != LINEAR_FRAME_MAP && pDecInfo->mapType != COMPRESSED_FRAME_MAP)
            return RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        if (pDecInfo->mapType != LINEAR_FRAME_MAP && pDecInfo->mapType != COMPRESSED_FRAME_MAP && pDecInfo->mapType != COMPRESSED_FRAME_MAP_DUAL_CORE_8BIT && pDecInfo->mapType != COMPRESSED_FRAME_MAP_DUAL_CORE_10BIT)
            return RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    }

    return RETCODE_SUCCESS;
}

RetCode ProductVpuDecode(CodecInst* instance, DecParam* option)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId = instance->productId;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuDecode(instance, option);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuDecode(instance, option);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecode(instance, option);
        break;
    }

    return ret;
}

RetCode ProductVpuDecGetResult(CodecInst*  instance, DecOutputInfo* result)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId = instance->productId;

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuDecGetResult(instance, result);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuDecGetResult(instance, result);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecGetResult(instance, result);
        break;
    }

    return ret;
}

RetCode ProductVpuDecFlush(CodecInst* instance, FramebufferIndex* retIndexes, Uint32 size)
{
    RetCode ret = RETCODE_SUCCESS;

    switch (instance->productId) {
    case PRODUCT_ID_420:
        ret = Wave4VpuDecFlush(instance, retIndexes, size);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = Wave5VpuDecFlush(instance, retIndexes, size);
        break;
    default:
#ifdef CODA9
        ret = Coda9VpuDecFlush(instance, retIndexes, size);
#endif
        break;
    }

    return ret;
}

/************************************************************************/
/* Decoder & Encoder                                                    */
/************************************************************************/

RetCode ProductVpuDecSetBitstreamFlag(
    CodecInst*  instance,
    BOOL        running,
    Int32       size
    )
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;
    BOOL        eos; 
    BOOL        checkEos;
    BOOL        explicitEnd;
    DecInfo*    pDecInfo = &instance->CodecInfo->decInfo;

    productId = instance->productId;

    eos      = (BOOL)(size == 0);
    checkEos = (BOOL)(size > 0);
    explicitEnd = (BOOL)(size == -2);

    switch (productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        if (checkEos || explicitEnd) eos = (BOOL)((pDecInfo->streamEndflag&0x04) == 0x04);
        ret = Coda9VpuDecSetBitstreamFlag(instance, running, eos);
        break;
#endif
    case PRODUCT_ID_420:
        if (checkEos) eos = (BOOL)pDecInfo->streamEndflag;
        ret = Wave4VpuDecSetBitstreamFlag(instance, running, eos, explicitEnd);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        if (checkEos || explicitEnd) eos = (BOOL)pDecInfo->streamEndflag;
        ret = Wave5VpuDecSetBitstreamFlag(instance, running, eos, explicitEnd);
        break;
    }

    return ret;
}

/**
 * \param   stride          stride of framebuffer in pixel.
 */
RetCode ProductVpuAllocateFramebuffer(
    CodecInst* inst, FrameBuffer* fbArr, TiledMapType mapType, Int32 num, 
    Int32 stride, Int32 height, FrameBufferFormat format, 
    BOOL cbcrInterleave, BOOL nv21, Int32 endian, 
    vpu_buffer_t* vb, Int32 gdiIndex,
    FramebufferAllocType fbType)
{
    Int32           i;
#ifdef CODA9
    Uint32          coreIdx;
#endif
    vpu_buffer_t    vbFrame;
    FrameBufInfo    fbInfo;
    DecInfo*        pDecInfo = &inst->CodecInfo->decInfo;
    EncInfo*        pEncInfo = &inst->CodecInfo->encInfo;
    // Variables for TILED_FRAME/FILED_MB_RASTER
    Uint32          sizeLuma;
    Uint32          sizeChroma;
#ifdef CODA9
    ProductId       productId     = (ProductId)inst->productId;
#endif
    RetCode         ret           = RETCODE_SUCCESS;
    
    osal_memset((void*)&vbFrame, 0x00, sizeof(vpu_buffer_t));
    osal_memset((void*)&fbInfo,  0x00, sizeof(FrameBufInfo));

#ifdef CODA9
    coreIdx = inst->coreIdx;
#endif
    if (inst->codecMode == W_VP9_DEC) {
        Uint32 framebufHeight;
            framebufHeight = VPU_ALIGN64(height);
        sizeLuma   = CalcLumaSize(inst, inst->productId, stride, framebufHeight, format, cbcrInterleave, mapType, NULL);
        sizeChroma = CalcChromaSize(inst, inst->productId, stride, framebufHeight, format, cbcrInterleave, mapType, NULL);
    }
    else {
        DRAMConfig* bufferConfig = NULL;
#ifdef CODA9
        if (productId == PRODUCT_ID_960) {
            bufferConfig = &pDecInfo->dramCfg;
            bufferConfig = (inst->isDecoder == TRUE) ? &pDecInfo->dramCfg : &pEncInfo->dramCfg;
        }
#endif
        sizeLuma   = CalcLumaSize(inst, inst->productId, stride, height, format, cbcrInterleave, mapType, bufferConfig);
        sizeChroma = CalcChromaSize(inst, inst->productId, stride, height, format, cbcrInterleave, mapType, bufferConfig);
    }

    // Framebuffer common informations
    for (i=0; i<num; i++) {
        if (fbArr[i].updateFbInfo == TRUE ) {
            fbArr[i].updateFbInfo = FALSE;
            fbArr[i].myIndex        = i+gdiIndex;
            fbArr[i].stride         = stride;
            fbArr[i].height         = height;
            fbArr[i].mapType        = mapType;
            fbArr[i].format         = format;
            fbArr[i].cbcrInterleave = (mapType >= COMPRESSED_FRAME_MAP ? TRUE : cbcrInterleave);
            fbArr[i].nv21           = nv21;
            fbArr[i].endian         = (mapType >= COMPRESSED_FRAME_MAP ? VDI_128BIT_LITTLE_ENDIAN : endian);
            fbArr[i].lumaBitDepth   = pDecInfo->initialInfo.lumaBitdepth;
            fbArr[i].chromaBitDepth = pDecInfo->initialInfo.chromaBitdepth;
            fbArr[i].bufYSize       = sizeLuma;
            fbArr[i].bufCbSize      = (mapType < COMPRESSED_FRAME_MAP && cbcrInterleave == TRUE) ? sizeChroma * 2 : sizeChroma;
            fbArr[i].bufCrSize      = (cbcrInterleave == TRUE) ? 0 : sizeChroma;
            fbArr[i].sourceLBurstEn = FALSE;
            if(inst->codecMode == W_HEVC_ENC || inst->codecMode == W_SVAC_ENC || inst->codecMode == W_AVC_ENC) {
                fbArr[i].endian         = (mapType >= COMPRESSED_FRAME_MAP ? VDI_128BIT_LITTLE_ENDIAN : endian);
                fbArr[i].lumaBitDepth   = pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth;
                fbArr[i].chromaBitDepth = pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth;
            }
        }
    }

    //********* START : framebuffers for SVAC spatial SVC **********/
    // Decoder
    if (inst->codecMode == W_SVAC_DEC && pDecInfo->initialInfo.spatialSvcEnable == TRUE && mapType >= COMPRESSED_FRAME_MAP) {
        stride = (pDecInfo->initialInfo.lumaBitdepth > 8) ? VPU_ALIGN32(VPU_ALIGN32(VPU_ALIGN128(pDecInfo->initialInfo.picWidth>>1)*5)/4) : VPU_ALIGN128(pDecInfo->initialInfo.picWidth>>1);
        for (i=num; i<num*2; i++) {
            if (fbArr[i].updateFbInfo == TRUE ) {
                fbArr[i].updateFbInfo = FALSE;
                fbArr[i].myIndex        = i+gdiIndex;
                fbArr[i].stride         = stride;
                fbArr[i].height         = VPU_ALIGN128(pDecInfo->initialInfo.picHeight>>1);
                fbArr[i].mapType        = COMPRESSED_FRAME_MAP_SVAC_SVC_BL;
                fbArr[i].format         = format;
                fbArr[i].cbcrInterleave = TRUE;
                fbArr[i].nv21           = nv21;
                fbArr[i].endian         = endian;
                fbArr[i].lumaBitDepth   = pDecInfo->initialInfo.lumaBitdepth;
                fbArr[i].chromaBitDepth = pDecInfo->initialInfo.chromaBitdepth;
                fbArr[i].sourceLBurstEn = FALSE;
            }
        }
    }

    // Encoder
    if (inst->codecMode == W_SVAC_ENC && pEncInfo->openParam.EncStdParam.waveParam.svcEnable == TRUE && mapType >= COMPRESSED_FRAME_MAP) { // only set when allocating recon buffer. (do not set when allocating source buffer)
        stride = (pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth > 8) ? VPU_ALIGN32(VPU_ALIGN32(VPU_ALIGN16(pEncInfo->openParam.picWidthBL)*5)/4) : VPU_ALIGN32(pEncInfo->openParam.picWidthBL);
        for (i=num; i<num*2; i++) {
            if (fbArr[i].updateFbInfo == TRUE ) {
                fbArr[i].updateFbInfo = FALSE;
                fbArr[i].myIndex        = i+gdiIndex;
                fbArr[i].stride         = stride;
                fbArr[i].height         = pEncInfo->openParam.picHeightBL;
                fbArr[i].mapType        = COMPRESSED_FRAME_MAP_SVAC_SVC_BL;
                fbArr[i].format         = format;
                fbArr[i].cbcrInterleave = TRUE;
                fbArr[i].nv21           = nv21;
                fbArr[i].endian         = endian;
                fbArr[i].lumaBitDepth   = pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth;
                fbArr[i].chromaBitDepth = pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth;
                fbArr[i].sourceLBurstEn = FALSE;
                if(inst->codecMode == W_SVAC_ENC) {
#if 0
                    fbArr[i].endian         = (mapType >= COMPRESSED_FRAME_MAP ? VDI_128BIT_LITTLE_ENDIAN : endian);
#else
                    fbArr[i].endian         = VDI_128BIT_LITTLE_ENDIAN;
#endif
                    fbArr[i].lumaBitDepth   = pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth;
                    fbArr[i].chromaBitDepth = pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth;
                }
            }
        }
    }
    //********* END : framebuffers for SVAC spatial SVC **********/


    switch (mapType) {
    case LINEAR_FRAME_MAP:
    case LINEAR_FIELD_MAP:
    case COMPRESSED_FRAME_MAP:
    case COMPRESSED_FRAME_MAP_DUAL_CORE_8BIT:
    case COMPRESSED_FRAME_MAP_DUAL_CORE_10BIT:
        ret = UpdateFrameBufferAddr(mapType, fbArr, num, sizeLuma, sizeChroma);
        if (ret != RETCODE_SUCCESS)
            break;

        if (inst->codecMode == W_SVAC_DEC && pDecInfo->initialInfo.spatialSvcEnable == TRUE && mapType >= COMPRESSED_FRAME_MAP) {
            stride = (pDecInfo->initialInfo.lumaBitdepth > 8) ? VPU_ALIGN32(VPU_ALIGN32(VPU_ALIGN128(pDecInfo->initialInfo.picWidth>>1)*5)/4) : VPU_ALIGN128(pDecInfo->initialInfo.picWidth>>1);
            // Update FrameBufferAddr for SVC BL
            sizeLuma   = CalcLumaSize(inst, inst->productId, stride, VPU_ALIGN128(pDecInfo->initialInfo.picHeight>>1), format, cbcrInterleave, mapType, NULL);
            sizeChroma = CalcChromaSize(inst, inst->productId, stride, VPU_ALIGN128(pDecInfo->initialInfo.picHeight>>1), format, cbcrInterleave, mapType, NULL);
            ret = UpdateFrameBufferAddr(COMPRESSED_FRAME_MAP_SVAC_SVC_BL, fbArr+num, num, sizeLuma, sizeChroma);
        }
        if (inst->codecMode == W_SVAC_ENC && pEncInfo->openParam.EncStdParam.waveParam.svcEnable == TRUE  && mapType >= COMPRESSED_FRAME_MAP) { // only set when allocating recon buffer. (do not set when allocating source buffer)
            stride = (pEncInfo->openParam.EncStdParam.waveParam.internalBitDepth > 8) ? VPU_ALIGN32(VPU_ALIGN32(VPU_ALIGN16(pEncInfo->openParam.picWidthBL)*5)/4) : VPU_ALIGN32(pEncInfo->openParam.picWidthBL);
            sizeLuma   = CalcLumaSize(inst, inst->productId, stride, pEncInfo->openParam.picHeightBL, format, cbcrInterleave, mapType, NULL);
            sizeChroma = CalcChromaSize(inst, inst->productId, stride, pEncInfo->openParam.picHeightBL, format, cbcrInterleave, mapType, NULL);
            ret = UpdateFrameBufferAddr(COMPRESSED_FRAME_MAP_SVAC_SVC_BL, fbArr+num, num, sizeLuma, sizeChroma);
        }
        break;

    default:
        /* Tiled map */
#ifdef CODA9
        if (productId == PRODUCT_ID_960) {
            DRAMConfig*     pDramCfg;
            PhysicalAddress tiledBaseAddr = 0;
            TiledMapConfig* pMapCfg;

            pDramCfg = (inst->isDecoder == TRUE) ? &pDecInfo->dramCfg : &pEncInfo->dramCfg;
            pMapCfg  = (inst->isDecoder == TRUE) ? &pDecInfo->mapCfg  : &pEncInfo->mapCfg;
            vbFrame.phys_addr = GetTiledFrameBase(coreIdx, fbArr, num); 
            if (fbType == FB_TYPE_PPU) {
                tiledBaseAddr = pMapCfg->tiledBaseAddr;
            }
            else {
                pMapCfg->tiledBaseAddr = vbFrame.phys_addr;
                tiledBaseAddr = vbFrame.phys_addr;
            }
            *vb = vbFrame;
            ret = AllocateTiledFrameBufferGdiV1(mapType, tiledBaseAddr, fbArr, num, sizeLuma, sizeChroma, pDramCfg);
        }
        else {
            // PRODUCT_ID_980
            ret = AllocateTiledFrameBufferGdiV2(mapType, fbArr, num, sizeLuma, sizeChroma);
        }
#endif
        break;
    }
    for (i=0; i<num; i++) {
        if(inst->codecMode == W_HEVC_ENC || inst->codecMode == W_SVAC_ENC || inst->codecMode == W_AVC_ENC) {
            if (gdiIndex != 0) {        // FB_TYPE_PPU
                VLOG(INFO, "%s SOURCE FB[%02d] Y(0x%16llx)/(0x%16llx),"
                    "Cb(0x%16llx)/(0x%16llx), Cr(0x%16llx)/(0x%16llx)\n",
                    FILE_TAG, i, fbArr[i].bufY, fbArr[i].bufYIova,
                    fbArr[i].bufCb, fbArr[i].bufCbIova,
                    fbArr[i].bufCr, fbArr[i].bufCrIova);
            }
        }
    }
    return ret;
}

RetCode ProductVpuRegisterFramebuffer(CodecInst* instance)
{
    RetCode         ret = RETCODE_FAILURE;
    FrameBuffer*    fb;
    DecInfo*        pDecInfo = &instance->CodecInfo->decInfo;
    Int32           gdiIndex = 0;
    EncInfo*        pEncInfo = &instance->CodecInfo->encInfo;
    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        if (IS_CODA_DECODER_HANDLE(instance))
            ret = Coda9VpuDecRegisterFramebuffer(instance);
        else 
            ret = Coda9VpuEncRegisterFramebuffer(instance);
        break;
#endif
    case PRODUCT_ID_420:
        if (instance->codecMode == HEVC_DEC) {
            if (pDecInfo->mapType != COMPRESSED_FRAME_MAP)
                return RETCODE_NOT_SUPPORTED_FEATURE;

            fb = pDecInfo->frameBufPool;

            gdiIndex = 0;
            if (pDecInfo->wtlEnable == TRUE) {
                if (fb[0].mapType == COMPRESSED_FRAME_MAP)
                    gdiIndex = pDecInfo->numFbsForDecoding;
                ret = Wave4VpuDecRegisterFramebuffer(instance, &fb[gdiIndex], LINEAR_FRAME_MAP, pDecInfo->numFbsForWTL);
                if (ret != RETCODE_SUCCESS)
                    return ret;
                gdiIndex = gdiIndex == 0 ? pDecInfo->numFbsForDecoding: 0;
            }
            ret = Wave4VpuDecRegisterFramebuffer(instance, &fb[gdiIndex], COMPRESSED_FRAME_MAP, pDecInfo->numFbsForDecoding);
            if (ret != RETCODE_SUCCESS)
                return ret;
        }
        else {
        // ********************************************
        //    HEVC_ENC
        //*********************************************
        if (pEncInfo->mapType != COMPRESSED_FRAME_MAP)
            return RETCODE_NOT_SUPPORTED_FEATURE;

        fb = pEncInfo->frameBufPool;

        gdiIndex = 0;
        ret = Wave4VpuEncRegisterFramebuffer(instance, &fb[gdiIndex], COMPRESSED_FRAME_MAP, pEncInfo->numFrameBuffers);

        if (ret != RETCODE_SUCCESS)
            return ret;
        }
        break;
    default:
        /************************************************************************/
        /*        for WAVE5 series (511/517/537/521...)                 */
        /************************************************************************/
        if (IS_WAVE_DECODER_HANDLE(instance)) {
            if (pDecInfo->mapType < COMPRESSED_FRAME_MAP)
                return RETCODE_NOT_SUPPORTED_FEATURE;

            fb = pDecInfo->frameBufPool;

            gdiIndex = 0;
            if (pDecInfo->wtlEnable == TRUE) {
                if (fb[0].mapType >= COMPRESSED_FRAME_MAP) 
                    gdiIndex = pDecInfo->numFbsForDecoding;

                if (instance->codecMode == W_SVAC_DEC && pDecInfo->initialInfo.spatialSvcEnable == TRUE)
                    gdiIndex = pDecInfo->numFbsForDecoding*2;

                ret = Wave5VpuDecRegisterFramebuffer(instance, &fb[gdiIndex], LINEAR_FRAME_MAP, pDecInfo->numFbsForWTL);
                if (ret != RETCODE_SUCCESS)
                    return ret;
                gdiIndex = gdiIndex == 0 ? pDecInfo->numFbsForDecoding: 0;
            }

            ret = Wave5VpuDecRegisterFramebuffer(instance, &fb[gdiIndex], COMPRESSED_FRAME_MAP, pDecInfo->numFbsForDecoding);
            if (ret != RETCODE_SUCCESS)
                return ret;

            if (instance->codecMode == W_SVAC_DEC && pDecInfo->initialInfo.spatialSvcEnable == TRUE) { // BL for SVC
                gdiIndex = pDecInfo->numFbsForDecoding;
                ret = Wave5VpuDecRegisterFramebuffer(instance, &fb[gdiIndex], COMPRESSED_FRAME_MAP_SVAC_SVC_BL, pDecInfo->numFbsForDecoding);
                if (ret != RETCODE_SUCCESS)
                    return ret;
            }
        }
        else {
            // ENCODER
            if (pEncInfo->mapType < COMPRESSED_FRAME_MAP)
                return RETCODE_NOT_SUPPORTED_FEATURE;

            fb = pEncInfo->frameBufPool;

            if (instance->codecMode == W_SVAC_ENC && pEncInfo->openParam.EncStdParam.waveParam.svcEnable == TRUE) {  // for BL
                gdiIndex = pEncInfo->numFrameBuffers;
                (void)Wave5VpuEncRegisterFramebuffer(instance, &fb[gdiIndex],
                    COMPRESSED_FRAME_MAP_SVAC_SVC_BL, pEncInfo->numFrameBuffers);
            }

            gdiIndex = 0;   // for EL
            ret = Wave5VpuEncRegisterFramebuffer(instance, &fb[gdiIndex], COMPRESSED_FRAME_MAP, pEncInfo->numFrameBuffers);

            if (ret != RETCODE_SUCCESS)
                return ret;
        }
        break;
    }
    return ret;
}

RetCode ProductVpuDecUpdateFrameBuffer(CodecInst* instance, FrameBuffer* fbcFb, FrameBuffer* linearFb, Uint32 mvColIndex, Uint32 picWidth, Uint32 picHeight)
{
    RetCode ret = RETCODE_NOT_SUPPORTED_FEATURE;

    if (instance->productId == PRODUCT_ID_521) {
        EnterLock(instance->coreIdx);
        ret = Wave5VpuDecUpdateFramebuffer(instance, fbcFb, linearFb, mvColIndex, picWidth, picHeight);
        LeaveLock(instance->coreIdx);
    }

    return ret;
}

Int32 ProductCalculateFrameBufSize(CodecInst* inst, Int32 productId, Int32 stride, Int32 height, TiledMapType mapType, FrameBufferFormat format, BOOL interleave, DRAMConfig* pDramCfg)
{
    Int32 size_dpb_lum, size_dpb_chr, size_dpb_all;

    size_dpb_lum = CalcLumaSize(inst, productId, stride, height, format, interleave, mapType, pDramCfg);
    size_dpb_chr = CalcChromaSize(inst, productId, stride, height, format, interleave, mapType, pDramCfg);

    if (mapType < COMPRESSED_FRAME_MAP)
        size_dpb_all = size_dpb_lum + size_dpb_chr*2;
    else
        size_dpb_all = size_dpb_lum + size_dpb_chr;

    return size_dpb_all;
}


Int32 ProductCalculateAuxBufferSize(Int32 productId, AUX_BUF_TYPE type, CodStd codStd, Int32 width, Int32 height)
{
    Int32 size = 0;

    switch (type) {
    case AUX_BUF_TYPE_MVCOL:
        if (codStd == STD_AVC || codStd == STD_VC1 || codStd == STD_MPEG4 || codStd == STD_H263 || codStd == STD_RV || codStd == STD_AVS ) {
            size =  VPU_ALIGN32(width)*VPU_ALIGN32(height);
            size = (size*3)/2;
            size = (size+4)/5;
            size = ((size+7)/8)*8;
        } 
        else if (codStd == STD_HEVC) {
            if (productId == PRODUCT_ID_521) {
                size = WAVE5_DEC_HEVC_MVCOL_BUF_SIZE(width, height);
            } else {
                size = WAVE4_DEC_HEVC_MVCOL_BUF_SIZE(width, height);
            }
        }
        else if (codStd == STD_VP9) {
            if (productId == PRODUCT_ID_521) {
                size = WAVE5_DEC_VP9_MVCOL_BUF_SIZE(width, height);
            } else {
                size = WAVE4_DEC_VP9_MVCOL_BUF_SIZE(width, height);
            }
        }
        else if (codStd == STD_AVS2) {
            size = WAVE5_DEC_AVS2_MVCOL_BUF_SIZE(width, height);
        }
        else if (codStd == STD_AV1) {
            size = WAVE5_DEC_AV1_MVCOL_BUF_SIZE(width, height);
        }
        else {
            size = 0;
        }
        break;
    case AUX_BUF_TYPE_FBC_Y_OFFSET:
        if (productId == PRODUCT_ID_521) {
            size  = WAVE5_FBC_LUMA_TABLE_SIZE(width, height);
        } else {
            size  = WAVE4_FBC_LUMA_TABLE_SIZE(width, height);
        }
        break;
    case AUX_BUF_TYPE_FBC_C_OFFSET:
        if (productId == PRODUCT_ID_521) {
            size  = WAVE5_FBC_CHROMA_TABLE_SIZE(width, height);
        } else {
            size  = WAVE4_FBC_CHROMA_TABLE_SIZE(width, height);
        }
        break;
    }

    return size;
}

RetCode ProductClrDispFlag(CodecInst* instance, Uint32 index)
{
    RetCode ret = RETCODE_SUCCESS;
    ret = Wave5DecClrDispFlag(instance, index);
    return ret;
}

RetCode ProductSetDispFlag(CodecInst* instance, Uint32 index)
{
    RetCode ret = RETCODE_SUCCESS;
    ret = Wave5DecSetDispFlag(instance, index);
    return ret;
}

RetCode ProductVpuGetBandwidth(CodecInst* instance, VPUBWData* data)
{
    if (data == 0) {
        return RETCODE_INVALID_PARAM;
    }                

    if (PRODUCT_ID_NOT_W_SERIES(instance->productId))
        return RETCODE_INVALID_COMMAND;

    return Wave5VpuGetBwReport(instance, data);
}


RetCode ProductVpuGetDebugInfo(CodecInst* instance, VPUDebugInfo* info)
{
    if (info == 0) {
        return RETCODE_INVALID_PARAM;
    }               

    if (PRODUCT_ID_NOT_W_SERIES(instance->productId))
        return RETCODE_INVALID_COMMAND;

    return Wave5VpuGetDebugInfo(instance, info);
}

/************************************************************************/
/* ENCODER                                                              */
/************************************************************************/
RetCode ProductVpuGetSrcBufFlag(CodecInst* instance, Uint32* flag) 
{
    if (instance->productId < PRODUCT_ID_521)
        return RETCODE_INVALID_COMMAND;

    return Wave5VpuGetSrcBufFlag(instance, flag);
}

RetCode ProductCheckEncOpenParam(EncOpenParam* pop)
{
    Int32       coreIdx;
    Int32       picWidth;
    Int32       picHeight;
    Int32       productId;
    VpuAttr*    pAttr;

    if (pop == 0) 
        return RETCODE_INVALID_PARAM;

    if (pop->coreIdx >= MAX_NUM_VPU_CORE)
        return RETCODE_INVALID_PARAM;

    coreIdx   = pop->coreIdx;
    picWidth  = pop->picWidth;
    picHeight = pop->picHeight;    
    productId = s_ProductIds[coreIdx];
    pAttr     = &g_VpuCoreAttributes[coreIdx];

    if (pop->bitstreamFormat == STD_AVC &&
        pop->EncStdParam.waveParam.internalBitDepth == 10 &&
        pAttr->supportAVC10bitEnc != TRUE) {
        VLOG(ERR, "%s Unsupported feature bitstreamForamt %d and bit depth %d.\n",
            FILE_TAG, pop->bitstreamFormat, pop->srcBitDepth);
        return RETCODE_NOT_SUPPORTED_FEATURE;
    }
    if (pop->bitstreamFormat == STD_HEVC &&
        pop->EncStdParam.waveParam.internalBitDepth == 10 &&
        pAttr->supportHEVC10bitEnc != TRUE) {
        VLOG(ERR, "%s Unsupported feature bitstreamForamt %d and bit depth %d.\n",
            FILE_TAG, pop->bitstreamFormat, pop->srcBitDepth);
        return RETCODE_NOT_SUPPORTED_FEATURE;
    }
	if ((pAttr->supportEncoders & (1 << pop->bitstreamFormat)) == 0) {
	    VLOG(ERR, "%s Unsupported feature bitstreamForamt %d.\n",
			FILE_TAG, pop->bitstreamFormat);
        return RETCODE_NOT_SUPPORTED_FEATURE;
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
    if (pop->lowLightEnhance == TRUE) {
        if ((pop->srcFormat != FORMAT_420_P10_16BIT_MSB) && (pop->srcFormat != FORMAT_420_P10_16BIT_LSB)) {
            VLOG(ERR, "%s Invalid srcFormat %d.\n", FILE_TAG, pop->srcFormat);
            return RETCODE_NOT_SUPPORTED_FEATURE;
        }
        if (pop->cbcrInterleave == 0) {
            VLOG(ERR, "%s Invalid cbcrInterleave(0).\n", FILE_TAG);
            return RETCODE_NOT_SUPPORTED_FEATURE;
        }
    }
#endif

    if (pop->ringBufferEnable == TRUE) {
        if (pop->bitstreamBuffer % 8) {
			VLOG(ERR, "%s Invalid bitstream buffer addr 0x%llx.(8x)\n",
				FILE_TAG, pop->bitstreamBuffer);
            return RETCODE_INVALID_PARAM;
        }

        if (productId == PRODUCT_ID_521 || productId == PRODUCT_ID_420) {
			if (pop->bitstreamBuffer % 16) {
				VLOG(ERR, "%s Invalid bitstream buffer addr 0x%llx.(16x)\n",
					FILE_TAG, pop->bitstreamBuffer);
                return RETCODE_INVALID_PARAM;
        }
		}

        if (productId == PRODUCT_ID_521 || productId == PRODUCT_ID_420) {
            if (pop->bitstreamBufferSize < (1024*64)) {
				VLOG(ERR, "%s Invalid bitstream buffer size %u.[1024*64, )\n",
					FILE_TAG, pop->bitstreamBufferSize);
                return RETCODE_INVALID_PARAM;
            }
        }

		if (pop->bitstreamBufferSize % 1024
		    || pop->bitstreamBufferSize < 1024) {
			VLOG(ERR, "%s Invalid bitstream buffer size %u.[1024, )&1024x\n",
				FILE_TAG, pop->bitstreamBufferSize);
            return RETCODE_INVALID_PARAM;
		}
    }

	if (pop->frameRateInfo == 0) {
		VLOG(ERR, "%s Invalid frameRateInfo %d.\n",
			FILE_TAG, pop->frameRateInfo);
        return RETCODE_INVALID_PARAM;
	}

    if (pop->bitstreamFormat == STD_AVC) {
        if (productId == PRODUCT_ID_980) {
            if (pop->bitRate > 524288 || pop->bitRate < 0) 
                return RETCODE_INVALID_PARAM;
        }
    }
    else if (pop->bitstreamFormat == STD_HEVC || pop->bitstreamFormat == STD_SVAC) {
        if ( productId == PRODUCT_ID_521 || productId == PRODUCT_ID_420) {
			if (pop->bitRate > 700000000 || pop->bitRate < 0) {
				VLOG(ERR, "%s Invalid bitrate %d.(0,700000000)\n",
					FILE_TAG, pop->bitRate);
                return RETCODE_INVALID_PARAM;
			}
        }
	} else {
		if (pop->bitRate > 32767 || pop->bitRate < 0) {
			VLOG(ERR, "%s Invalid bitrate %d.(0,32767)\n",
				FILE_TAG, pop->bitRate);
            return RETCODE_INVALID_PARAM;
        }
	}

	if (productId == PRODUCT_ID_420) {
		if (pop->bitRate !=0 && pop->initialDelay > 32767) {
			VLOG(ERR, "%s Invalid bitrate %d.(0,700000000) "
				" or initialDealy %d(0, 3000)\n",
				FILE_TAG, pop->bitRate, pop->initialDelay);
	        return RETCODE_INVALID_PARAM;
		}

	    if (pop->bitRate !=0 && pop->initialDelay != 0 && pop->vbvBufferSize < 0) {
			VLOG(ERR, "%s Invalid bitrate %d.(0,700000000) "
				" or initialDealy %d(0, 3000) "
				" or vbvBufferSize %d.\n",
				FILE_TAG, pop->bitRate, pop->initialDelay, pop->vbvBufferSize);
	        return RETCODE_INVALID_PARAM;
		}
	}

	if (pop->frameSkipDisable != 0 && pop->frameSkipDisable != 1) {
		VLOG(ERR, "%s Invalid frameSkipDisable %d.[0, 1]\n",
			FILE_TAG, pop->frameSkipDisable);
        return RETCODE_INVALID_PARAM;
	}

	if (pop->sliceMode.sliceMode != 0 && pop->sliceMode.sliceMode != 1) {
		VLOG(ERR, "%s Invalid sliceMode %d.[0, 1]\n",
			FILE_TAG, pop->sliceMode.sliceMode);
        return RETCODE_INVALID_PARAM;
	}

    if (pop->sliceMode.sliceMode == 1) {
		if (pop->sliceMode.sliceSizeMode != 0
		    && pop->sliceMode.sliceSizeMode != 1) {
			VLOG(ERR, "%s Invalid sliceSizeMode %d.[0, 1]\n",
				FILE_TAG, pop->sliceMode.sliceSizeMode);
            return RETCODE_INVALID_PARAM;
        }
		if (pop->sliceMode.sliceSizeMode == 1
		    && pop->sliceMode.sliceSize == 0) {
			VLOG(ERR, "%s Invalid sliceSizeMode %d and sliceSize %d.\n",
				FILE_TAG, pop->sliceMode.sliceSizeMode, pop->sliceMode.sliceSize);
            return RETCODE_INVALID_PARAM;
        }
    }

	if (pop->intraRefreshNum < 0) {
		VLOG(ERR, "%s Invalid intraRefreshNum %d.(0, )\n",
			FILE_TAG, pop->intraRefreshNum);
        return RETCODE_INVALID_PARAM;
	}

	if (pop->MEUseZeroPmv != 0 && pop->MEUseZeroPmv != 1) {
		VLOG(ERR, "%s Invalid intraRefreshNum %d.[0, 1]\n",
			FILE_TAG, pop->MEUseZeroPmv);
        return RETCODE_INVALID_PARAM;
	}

	if (pop->intraCostWeight < 0 || pop->intraCostWeight >= 65535) {
		VLOG(ERR, "%s Invalid intraCostWeight %d.(0, 65535]\n",
			FILE_TAG, pop->intraCostWeight);
        return RETCODE_INVALID_PARAM;
	}

    if (productId == PRODUCT_ID_980) {
        if (pop->MESearchRangeX < 0 || pop->MESearchRangeX > 4) {
            return RETCODE_INVALID_PARAM;
        }
        if (pop->MESearchRangeY < 0 || pop->MESearchRangeY > 3) {
            return RETCODE_INVALID_PARAM;
        }        
	} else {
		if (pop->MESearchRange < 0 || pop->MESearchRange >= 4) {
			VLOG(ERR, "%s Invalid intraRefreshNum %d.[0, 4)\n",
				FILE_TAG, pop->MESearchRange);
            return RETCODE_INVALID_PARAM;
        }
	}

    if (pop->bitstreamFormat == STD_MPEG4) {
        EncMp4Param * param = &pop->EncStdParam.mp4Param;
		if (param->mp4DataPartitionEnable != 0
		    && param->mp4DataPartitionEnable != 1) {
            return RETCODE_INVALID_PARAM;
        }
        if (param->mp4DataPartitionEnable == 1) {
			if (param->mp4ReversibleVlcEnable != 0
			    && param->mp4ReversibleVlcEnable != 1) {
                return RETCODE_INVALID_PARAM;
            }
        }
        if (param->mp4IntraDcVlcThr < 0 || 7 < param->mp4IntraDcVlcThr) {
            return RETCODE_INVALID_PARAM;
        }

		if (picWidth < MIN_ENC_PIC_WIDTH
		    || picWidth > MAX_ENC_PIC_WIDTH) {
            return RETCODE_INVALID_PARAM;
        }

        if (picHeight < MIN_ENC_PIC_HEIGHT) {
            return RETCODE_INVALID_PARAM;
        }
	} else if (pop->bitstreamFormat == STD_H263) {
        EncH263Param * param = &pop->EncStdParam.h263Param;
        Uint32 frameRateInc, frameRateRes;

		if (param->h263AnnexJEnable != 0
		    && param->h263AnnexJEnable != 1) {
            return RETCODE_INVALID_PARAM;
        }
		if (param->h263AnnexKEnable != 0
		    && param->h263AnnexKEnable != 1) {
            return RETCODE_INVALID_PARAM;
        }
		if (param->h263AnnexTEnable != 0
		    && param->h263AnnexTEnable != 1) {
            return RETCODE_INVALID_PARAM;
        }

		if (picWidth < MIN_ENC_PIC_WIDTH
		    || picWidth > MAX_ENC_PIC_WIDTH) {
            return RETCODE_INVALID_PARAM;
        }
        if (picHeight < MIN_ENC_PIC_HEIGHT) {
            return RETCODE_INVALID_PARAM;
        }

        frameRateInc = ((pop->frameRateInfo>>16) &0xFFFF) + 1;
        frameRateRes = pop->frameRateInfo & 0xFFFF;

        if ((frameRateRes/frameRateInc) <15) {
            return RETCODE_INVALID_PARAM;
        }
	} else if (pop->bitstreamFormat == STD_AVC
		   && productId != PRODUCT_ID_521) {

        EncAvcParam* param     = &pop->EncStdParam.avcParam;

		if (param->constrainedIntraPredFlag != 0
		    && param->constrainedIntraPredFlag != 1) {
			VLOG(ERR, "%s Invalid constrainedIntraPredFlag %d.[0, 1]\n",
				FILE_TAG, param->constrainedIntraPredFlag);
            return RETCODE_INVALID_PARAM;
		}
		if (param->disableDeblk != 0 && param->disableDeblk != 1
		    && param->disableDeblk != 2) {
			VLOG(ERR, "%s Invalid disableDeblk %d.[0, 2]\n",
				FILE_TAG, param->disableDeblk);
            return RETCODE_INVALID_PARAM;
		}
		if (param->deblkFilterOffsetAlpha < -6
		    || 6 < param->deblkFilterOffsetAlpha) {
			VLOG(ERR, "%s Invalid deblkFilterOffsetAlpha %d.[-6, 6]\n",
				FILE_TAG, param->deblkFilterOffsetAlpha);
            return RETCODE_INVALID_PARAM;
		}
		if (param->deblkFilterOffsetBeta < -6
		    || 6 < param->deblkFilterOffsetBeta) {
			VLOG(ERR, "%s Invalid deblkFilterOffsetBeta %d.[-6, 6]\n",
				FILE_TAG, param->deblkFilterOffsetBeta);
            return RETCODE_INVALID_PARAM;
		}
		if (param->chromaQpOffset < -12 || 12 < param->chromaQpOffset) {
			VLOG(ERR, "%s Invalid chromaQpOffset %d.[-12, 12]\n",
				FILE_TAG, param->chromaQpOffset);
            return RETCODE_INVALID_PARAM;
		}
		if (param->audEnable != 0 && param->audEnable != 1) {
			VLOG(ERR, "%s Invalid audEnable %d.[0, 1]\n",
				FILE_TAG, param->audEnable);
            return RETCODE_INVALID_PARAM;
		}
		if (param->frameCroppingFlag != 0
		    && param->frameCroppingFlag != 1) {
			VLOG(ERR, "%s Invalid frameCroppingFlag %d.[0, 1]\n",
				FILE_TAG, param->frameCroppingFlag);
            return RETCODE_INVALID_PARAM;
		}
		if (param->frameCropLeft & 0x01 || param->frameCropRight & 0x01
		    || param->frameCropTop & 0x01
		    || param->frameCropBottom & 0x01) {
			VLOG(ERR, "%s Invalid frameCropLeft %d frameCropRight %d "
				"frameCropTop %d frameCropBottom %d.(2x)\n",
				FILE_TAG, param->frameCropLeft, param->frameCropRight,
				param->frameCropTop, param->frameCropBottom);
                return RETCODE_INVALID_PARAM;
        }

		if (picWidth < MIN_ENC_PIC_WIDTH
		    || picWidth > MAX_ENC_PIC_WIDTH) {
			VLOG(ERR, "%s Invalid picWidth %d.[%d, %d]\n",
				FILE_TAG, picWidth, MIN_ENC_PIC_WIDTH, MAX_ENC_PIC_WIDTH);
            return RETCODE_INVALID_PARAM;
		}
		if (picHeight < MIN_ENC_PIC_HEIGHT) {
			VLOG(ERR, "%s Invalid picHeight %d.[%d, ]\n",
				FILE_TAG, picHeight, MIN_ENC_PIC_HEIGHT);
            return RETCODE_INVALID_PARAM;
    }
	} else if (pop->bitstreamFormat == STD_HEVC
		   || pop->bitstreamFormat == STD_SVAC
		   || (pop->bitstreamFormat == STD_AVC
		       && productId == PRODUCT_ID_521)) {
        EncWaveParam* param     = &pop->EncStdParam.waveParam;

		if (param->svcEnable == TRUE
		    && pop->bitstreamFormat != STD_SVAC)
            return RETCODE_INVALID_PARAM;

		if (picWidth < W4_MIN_ENC_PIC_WIDTH
		    || picWidth > W4_MAX_ENC_PIC_WIDTH) {
			VLOG(ERR, "%s Invalid picWidth %d.[%d, %d]\n",
				FILE_TAG, picWidth, W4_MIN_ENC_PIC_WIDTH, W4_MAX_ENC_PIC_WIDTH);
            return RETCODE_INVALID_PARAM;
		}

		if (picHeight < W4_MIN_ENC_PIC_HEIGHT
		    || picHeight > W4_MAX_ENC_PIC_HEIGHT) {
			VLOG(ERR, "%s Invalid picHeight %d.[%d, %d]\n",
				FILE_TAG, picHeight, W4_MIN_ENC_PIC_HEIGHT, W4_MAX_ENC_PIC_HEIGHT);
            return RETCODE_INVALID_PARAM;
		}

        if (param->profile!=0) {
            if (pop->bitstreamFormat == STD_HEVC) { // only for HEVC condition
				if (productId == PRODUCT_ID_420) {
					if (param->profile != HEVC_PROFILE_MAIN
					    && param->profile != HEVC_PROFILE_STILLPICTURE) {
						VLOG(ERR, "%s Invalid profile %d. Should be %d or %d.\n",
							FILE_TAG, param->profile,
							HEVC_PROFILE_MAIN, HEVC_PROFILE_STILLPICTURE);
						return RETCODE_INVALID_PARAM;
					}
				} else {
					if (param->profile != HEVC_PROFILE_MAIN
						&& param->profile != HEVC_PROFILE_MAIN10
						&& param->profile != HEVC_PROFILE_STILLPICTURE) {
						VLOG(ERR, "%s Invalid profile %d.[%d, %d]\n",
							FILE_TAG, param->profile,
							HEVC_PROFILE_MAIN, HEVC_PROFILE_STILLPICTURE);
						return RETCODE_INVALID_PARAM;
					}
				}
				if (param->internalBitDepth > 8
				    && param->profile == HEVC_PROFILE_MAIN) {
					VLOG(ERR, "%s Invalid internalBitDepth %d.\n",
						FILE_TAG, param->internalBitDepth);
                    return RETCODE_INVALID_PARAM;
				}
            } else if (pop->bitstreamFormat == STD_AVC) {
				if ( (param->internalBitDepth > 8
					&& param->profile != H264_PROFILE_HIGH10)) {
					VLOG(ERR, "%s Invalid profile %d.\n",
						FILE_TAG, param->profile);
                    return RETCODE_INVALID_PARAM;
				}
			}
		}

		if (param->internalBitDepth != 8
		    && param->internalBitDepth != 10) {
			VLOG(ERR, "%s Invalid internalBitDepth %d.[8, 10]\n",
				FILE_TAG, param->internalBitDepth);
            return RETCODE_INVALID_PARAM;
		}

		if (pop->bitstreamFormat == STD_SVAC && param->svcEnable == TRUE
		    && param->svcMode == 1) {
            // only low delay encoding supported when svc enable.
			if (param->gopPresetIdx == PRESET_IDX_IBPBP
			    || param->gopPresetIdx == PRESET_IDX_IBBBP
			    || param->gopPresetIdx == PRESET_IDX_RA_IB) {
				VLOG(ERR, "%s Invalid gopPresetIdx %d.\n",
					FILE_TAG, param->gopPresetIdx);
                return RETCODE_INVALID_PARAM;
        }
		}
		if (productId == PRODUCT_ID_420) {
			if (param->chromaFormatIdc < 0 || param->chromaFormatIdc > 3) {
				VLOG(ERR, "%s Invalid chromaFormatIdc %d.[0, 3]\n",
					FILE_TAG, param->chromaFormatIdc);
				return RETCODE_INVALID_PARAM;
			}
		}

		if (param->decodingRefreshType < 0
		    || param->decodingRefreshType > 2) {
			VLOG(ERR, "%s Invalid decodingRefreshType %d.[0, 2]\n",
				FILE_TAG, param->decodingRefreshType);
            return RETCODE_INVALID_PARAM;
		}

		if (productId == PRODUCT_ID_420) {
			if (param->gopParam.useDeriveLambdaWeight != 1 &&
				param->gopParam.useDeriveLambdaWeight != 0) {
				VLOG(ERR, "%s Invalid useDeriveLambdaWeight %d.[0, 1]\n",
					FILE_TAG, param->gopParam.useDeriveLambdaWeight);
				return RETCODE_INVALID_PARAM;
			}
		}

        if (param->gopPresetIdx == PRESET_IDX_CUSTOM_GOP) {
			if (param->gopParam.customGopSize < 1
			    || param->gopParam.customGopSize > MAX_GOP_NUM) {
				VLOG(ERR, "%s Invalid customGopSize %d.[1, MAX_GOP_NUM]\n",
					FILE_TAG, param->gopParam.customGopSize);
                return RETCODE_INVALID_PARAM;
            }
        }


        if (pop->bitstreamFormat == STD_AVC) {
			if (param->customLambdaEnable == 1) {
				VLOG(ERR, "%s Invalid customLambdaEnable %d for avc.\n",
					FILE_TAG, param->customLambdaEnable);
                return RETCODE_INVALID_PARAM;
            }
		}
		if (param->constIntraPredFlag != 1
		    && param->constIntraPredFlag != 0) {
			VLOG(ERR, "%s Invalid constIntraPredFlag %d.[0, 1]\n",
				FILE_TAG, param->constIntraPredFlag);
            return RETCODE_INVALID_PARAM;
		}

		if (productId == PRODUCT_ID_521) {
			if (param->intraRefreshMode < 0 || param->intraRefreshMode > 4) {
				VLOG(ERR, "%s Invalid intraRefreshMode %d.[0, 4]\n",
					FILE_TAG, param->intraRefreshMode);
	            return RETCODE_INVALID_PARAM;
			}
		}
		if (productId == PRODUCT_ID_420) {
		if (param->intraRefreshMode < 0 || param->intraRefreshMode > 3) {
				VLOG(ERR, "%s Invalid intraRefreshMode %d.[0, 3]\n",
					FILE_TAG, param->intraRefreshMode);
				return RETCODE_INVALID_PARAM;
			}
		}

        if (pop->bitstreamFormat == STD_HEVC) {
			if (param->independSliceMode < 0
			    || param->independSliceMode > 1) {
				VLOG(ERR, "%s Invalid independSliceMode %d.[0, 1]\n",
					FILE_TAG, param->independSliceMode);
                return RETCODE_INVALID_PARAM;
			}

            if (param->independSliceMode != 0) {
				if (param->dependSliceMode < 0
				    || param->dependSliceMode > 2) {
					VLOG(ERR, "%s Invalid dependSliceMode %d.[0, 2]\n",
						FILE_TAG, param->dependSliceMode);
                    return RETCODE_INVALID_PARAM;
            }
        }
		}
        
		if (param->useRecommendEncParam < 0
		    && param->useRecommendEncParam > 3) {
			VLOG(ERR, "%s Invalid useRecommendEncParam %d.[0, 3]\n",
				FILE_TAG, param->useRecommendEncParam);
            return RETCODE_INVALID_PARAM;
		}

		if (param->useRecommendEncParam == 0
		    || param->useRecommendEncParam == 2
		    || param->useRecommendEncParam == 3) {

			if (param->intraInInterSliceEnable != 1 &&
				param->intraInInterSliceEnable != 0) {
				VLOG(ERR, "%s Invalid intraInInterSliceEnable %d.[0, 1]\n",
					FILE_TAG, param->intraInInterSliceEnable);
				return RETCODE_INVALID_PARAM;
			}
			if (param->intraNxNEnable != 1
			    && param->intraNxNEnable != 0) {
				VLOG(ERR, "%s Invalid intraNxNEnable %d.[0, 1]\n",
					FILE_TAG, param->intraNxNEnable);
                return RETCODE_INVALID_PARAM;
			}
            
			if (param->skipIntraTrans != 1
			    && param->skipIntraTrans != 0) {
				VLOG(ERR, "%s Invalid skipIntraTrans %d.[0, 1]\n",
					FILE_TAG, param->skipIntraTrans);
                return RETCODE_INVALID_PARAM;
			}

			if (param->scalingListEnable != 2 &&
				param->scalingListEnable != 1 &&
				param->scalingListEnable != 0) {
				VLOG(ERR, "%s Invalid scalingListEnable %d.[0, 2]\n",
					FILE_TAG, param->scalingListEnable);
                return RETCODE_INVALID_PARAM;
			}

			if (param->tmvpEnable != 1 && param->tmvpEnable != 0) {
				VLOG(ERR, "%s Invalid tmvpEnable %d.[0, 1]\n",
					FILE_TAG, param->tmvpEnable);
                return RETCODE_INVALID_PARAM;
			}

			if (param->wppEnable != 1 && param->wppEnable != 0) {
				VLOG(ERR, "%s Invalid wppEnable %d.[0, 1]\n",
					FILE_TAG, param->wppEnable);
                return RETCODE_INVALID_PARAM;
			}

            if (param->useRecommendEncParam != 3) {     // in FAST mode (recommendEncParam==3), maxNumMerge value will be decided in FW
				if (param->maxNumMerge < 0
				    || param->maxNumMerge > 3) {
					VLOG(ERR, "%s Invalid maxNumMerge %d.[0, 3]\n",
						FILE_TAG, param->maxNumMerge);
                    return RETCODE_INVALID_PARAM;
            }
			}

			if (param->disableDeblk != 1
			    && param->disableDeblk != 0) {
				VLOG(ERR, "%s Invalid disableDeblk %d.[0, 1]\n",
					FILE_TAG, param->disableDeblk);
                return RETCODE_INVALID_PARAM;
			}

            if (param->disableDeblk == 0 || param->saoEnable != 0) {
				if (param->lfCrossSliceBoundaryEnable != 1
				    && param->lfCrossSliceBoundaryEnable != 0) {
					VLOG(ERR, "%s Invalid lfCrossSliceBoundaryEnable %d.[0, 1]\n",
						FILE_TAG, param->lfCrossSliceBoundaryEnable);
                    return RETCODE_INVALID_PARAM;
            }
			}

            if (param->disableDeblk == 0) {
				if (param->betaOffsetDiv2 < -6
				    || param->betaOffsetDiv2 > 6) {
					VLOG(ERR, "%s Invalid betaOffsetDiv2 %d.[-6, 6]\n",
						FILE_TAG, param->betaOffsetDiv2);
                    return RETCODE_INVALID_PARAM;
				}

				if (param->tcOffsetDiv2 < -6
				    || param->tcOffsetDiv2 > 6) {
					VLOG(ERR, "%s Invalid tcOffsetDiv2 %d.[-6, 6]\n",
						FILE_TAG, param->tcOffsetDiv2);
                    return RETCODE_INVALID_PARAM;
            }
        }
		}

		if (param->losslessEnable != 1 && param->losslessEnable != 0) {
			VLOG(ERR, "%s Invalid losslessEnable %d.[0, 1]\n",
				FILE_TAG, param->losslessEnable);
            return RETCODE_INVALID_PARAM;
		}

		if (param->intraQP < 0 || param->intraQP > 63) {
			VLOG(ERR, "%s Invalid intraQP %d.[0, 63]\n",
				FILE_TAG, param->intraQP);
            return RETCODE_INVALID_PARAM;
		}

		if (pop->bitstreamFormat == STD_SVAC
		    && param->internalBitDepth != 8) {
            if (param->intraQP < 1 || param->intraQP > 63) 
                return RETCODE_INVALID_PARAM;
        }

		if (pop->rcEnable != 1 && pop->rcEnable != 0) {
			VLOG(ERR, "%s Invalid rcEnable %d.[0, 1]\n",
				FILE_TAG, pop->rcEnable);
            return RETCODE_INVALID_PARAM;
		}

		if (param->ctuOptParam.roiEnable && pop->rcEnable == 0) {
			VLOG(ERR, "%s Roi is uselees when rate control is off\n",
				FILE_TAG);
			return RETCODE_INVALID_PARAM;
		}

		if (pop->rcEnable == 1) {
			if (productId == PRODUCT_ID_521) {
				if (param->minQpI < 0 || param->minQpI > 63) {
					VLOG(ERR, "%s Invalid minQpI %d.[0, 63]\n",
						FILE_TAG, param->minQpI);
	                return RETCODE_INVALID_PARAM;
				}
				if (param->maxQpI < 0 || param->maxQpI > 63) {
					VLOG(ERR, "%s Invalid maxQpI %d.[0, 63]\n",
						FILE_TAG, param->maxQpI);
	                return RETCODE_INVALID_PARAM;
				}

				if (param->minQpP < 0 || param->minQpP > 63) {
					VLOG(ERR, "%s Invalid minQpP %d.[0, 63]\n",
						FILE_TAG, param->minQpP);
	                return RETCODE_INVALID_PARAM;
				}
				if (param->maxQpP < 0 || param->maxQpP > 63) {
					VLOG(ERR, "%s Invalid maxQpP %d.[0, 63]\n",
						FILE_TAG, param->maxQpP);
	                return RETCODE_INVALID_PARAM;
				}

				if (param->minQpB < 0 || param->minQpB > 63) {
					VLOG(ERR, "%s Invalid minQpB %d.[0, 63]\n",
						FILE_TAG, param->minQpB);
	                return RETCODE_INVALID_PARAM;
				}
				if (param->maxQpB < 0 || param->maxQpB > 63) {
					VLOG(ERR, "%s Invalid maxQpB %d.[0, 63]\n",
						FILE_TAG, param->maxQpB);
	                return RETCODE_INVALID_PARAM;
				}
			} else if (productId == PRODUCT_ID_420) {
				if (param->minQp < 0 || param->minQp > 51) {
					VLOG(ERR, "%s Invalid minQp %d.[0, 51]\n",
						FILE_TAG, param->minQp);
					return RETCODE_INVALID_PARAM;
				}

				if (param->maxQp < 0 || param->maxQp > 51) {
					VLOG(ERR, "%s Invalid maxQp %d.[0, 51]\n",
						FILE_TAG, param->maxQp);
					return RETCODE_INVALID_PARAM;
				}
			}

			if (pop->bitstreamFormat == STD_SVAC
			    && param->internalBitDepth != 8) {
                if (param->minQpI < 1 || param->minQpI > 63) 
                    return RETCODE_INVALID_PARAM;
                if (param->maxQpI < 1 || param->maxQpI > 63) 
                    return RETCODE_INVALID_PARAM;

                if (param->minQpP < 1 || param->minQpP > 63) 
                    return RETCODE_INVALID_PARAM;
                if (param->maxQpP < 1 || param->maxQpP > 63) 
                    return RETCODE_INVALID_PARAM;

                if (param->minQpB < 1 || param->minQpB > 63) 
                    return RETCODE_INVALID_PARAM;
                if (param->maxQpB < 1 || param->maxQpB > 63) 
                    return RETCODE_INVALID_PARAM;
            }
         
			if (productId == PRODUCT_ID_420) {
				if (param->initialRcQp < 0 || param->initialRcQp > 63) {
					VLOG(ERR, "%s Invalid initialRcQp %d.[0, 63]\n",
						FILE_TAG, param->initialRcQp);
					return RETCODE_INVALID_PARAM;
				}
				if ((param->initialRcQp < 52) &&
					((param->initialRcQp > param->maxQp) ||
					(param->initialRcQp < param->minQp))) {
					VLOG(ERR, "%s Invalid initialRcQp %d.[%d, %d]\n",
						FILE_TAG, param->initialRcQp, param->minQp, param->maxQp);
					return RETCODE_INVALID_PARAM;
				}
				// can't enable both rcEnable and ctuQpEnable together.
				if (param->ctuOptParam.ctuQpEnable) {
					VLOG(ERR, "%s Can't enable both rcEnable and ctuQpEnable "
						"together\n", FILE_TAG);
					return RETCODE_INVALID_PARAM;
				}
				if (param->intraQpOffset < -10 && param->intraQpOffset > 10) {
					VLOG(ERR, "%s Invalid intraQpOffset %d.[-10, 10]\n",
						FILE_TAG, param->maxQp);
					return RETCODE_INVALID_PARAM;
				}
			}

			if (param->cuLevelRCEnable != 1
			    && param->cuLevelRCEnable != 0) {
				VLOG(ERR, "%s Invalid cuLevelRCEnable %d.[0, 1]\n",
					FILE_TAG, param->cuLevelRCEnable);
                return RETCODE_INVALID_PARAM;
			}
            
			if (param->hvsQPEnable != 1 && param->hvsQPEnable != 0) {
				VLOG(ERR, "%s Invalid hvsQPEnable %d.[0, 1]\n",
					FILE_TAG, param->hvsQPEnable);
                return RETCODE_INVALID_PARAM;
			}

            if (param->hvsQPEnable) {
				if (param->hvsMaxDeltaQp < 0
				    || param->hvsMaxDeltaQp > 51) {
					VLOG(ERR, "%s Invalid hvsMaxDeltaQp %d.[0, 51]\n",
						FILE_TAG, param->hvsMaxDeltaQp);
                    return RETCODE_INVALID_PARAM;
				}

				if (param->hvsQpScaleEnable != 1 &&
					param->hvsQpScaleEnable != 0) {
					VLOG(ERR, "%s Invalid hvsQpScaleEnable %d.[0, 1]\n",
						FILE_TAG, param->hvsQpScaleEnable);
					return RETCODE_INVALID_PARAM;
				}

				if (param->hvsQpScaleEnable == 1) {
					if (param->hvsQpScale < 0 || param->hvsQpScale > 4) {
						VLOG(ERR, "%s Invalid hvsQpScaleEnable %d.[0, 4]\n",
							FILE_TAG, param->hvsQpScale);
						return RETCODE_INVALID_PARAM;
					}
				}
			}

			if (param->bitAllocMode < 0 && param->bitAllocMode > 2) {
				VLOG(ERR, "%s Invalid bitAllocMode %d.[0, 2]\n",
					FILE_TAG, param->bitAllocMode);
                return RETCODE_INVALID_PARAM;
			}

			if (productId == PRODUCT_ID_521) {
				if (pop->vbvBufferSize < 10
				    || pop->vbvBufferSize > 3000) {
					VLOG(ERR, "%s Invalid vbvBufferSize %d.[10, 3000]\n",
						FILE_TAG, pop->vbvBufferSize);
					return RETCODE_INVALID_PARAM;
				}
			}
			if (productId == PRODUCT_ID_420) {
				if (param->ctuOptParam.roiEnable) {
					if (param->ctuOptParam.roiDeltaQp < 1 ||
						param->ctuOptParam.roiDeltaQp > 51) {
						VLOG(ERR, "%s Invalid roiDeltaQp %d.[1, 51]\n",
							FILE_TAG, param->ctuOptParam.roiDeltaQp);
						return RETCODE_INVALID_PARAM;
					}
				}

				// can not use both ROI and hvsQp
				if (param->ctuOptParam.roiEnable && param->hvsQPEnable) {
					VLOG(ERR, "%s can't use both ROI and hvsQp\n",
						FILE_TAG);
					return RETCODE_INVALID_PARAM;
				}

				if (param->initBufLevelx8 < 0 || param->initBufLevelx8 > 8) {
					VLOG(ERR, "%s Invalid initBufLevelx8 %d.[0, 8]\n",
						FILE_TAG, param->initBufLevelx8);
					return RETCODE_INVALID_PARAM;
				}

				if (pop->initialDelay < 10 || pop->initialDelay > 3000) {
					VLOG(ERR, "%s Invalid initialDelay %d.[10, 3000]\n",
						FILE_TAG, pop->initialDelay);
					return RETCODE_INVALID_PARAM;
				}
			}
		}
        // packed format & cbcrInterleave & nv12 can't be set at the same time. 
		if (pop->packedFormat == 1 && pop->cbcrInterleave == 1) {
			VLOG(ERR, "%s Invalid packedFormat %d cbcrInterleave %d.\n",
				FILE_TAG, pop->packedFormat, pop->cbcrInterleave);
            return RETCODE_INVALID_PARAM;
		}

		if (pop->packedFormat == 1 && pop->nv21 == 1) {
			VLOG(ERR, "%s Invalid packedFormat %d nv21 %d.\n",
				FILE_TAG, pop->packedFormat, pop->nv21);
            return RETCODE_INVALID_PARAM;
		}

        // check valid for common param
		if (productId == PRODUCT_ID_521) {
			if (CheckEncCommonParamValid(pop) == RETCODE_FAILURE) {
				VLOG(ERR, "%s Invalid common param.\n",
					FILE_TAG);
	            return RETCODE_INVALID_PARAM;
			}
		} else if (productId == PRODUCT_ID_420) {
			if (CheckWave4EncCommonParamValid(pop) == RETCODE_FAILURE) {
				VLOG(ERR, "%s Invalid common param.\n",
					FILE_TAG);
				return RETCODE_INVALID_PARAM;
			}
		}
        // check valid for RC param
		if (productId == PRODUCT_ID_521) {
			if (CheckEncRcParamValid(pop) == RETCODE_FAILURE) {
				VLOG(ERR, "%s Invalid rc param.\n",
					FILE_TAG);
	            return RETCODE_INVALID_PARAM;
			}
		} else if (productId == PRODUCT_ID_420) {
			if (CheckWave4EncRcParamValid(pop) == RETCODE_FAILURE) {
				VLOG(ERR, "%s Invalid rc param.\n",
					FILE_TAG);
				return RETCODE_INVALID_PARAM;
			}
		}

        if (param->gopPresetIdx == PRESET_IDX_CUSTOM_GOP) {
			if (CheckEncCustomGopParamValid(pop) == RETCODE_FAILURE) {
				VLOG(ERR, "%s Invalid custom gop param.\n",
					FILE_TAG);
                return RETCODE_INVALID_COMMAND;
			}
		}
		if (productId == PRODUCT_ID_420) {
			// WPP can be processed on only linebuffer mode.
			if (param->wppEnable && pop->ringBufferEnable) {
				VLOG(ERR, "%s WPP can be processed on only linebuffer mode.\n",
					FILE_TAG);
				return RETCODE_INVALID_PARAM;
			}
		}

		if (param->chromaCbQpOffset < -12
		    || param->chromaCbQpOffset > 12) {
			VLOG(ERR, "%s Invalid chromaCbQpOffset %d.[-12, 12]\n",
				FILE_TAG, param->chromaCbQpOffset);
            return RETCODE_INVALID_PARAM;
		}

		if (param->chromaCrQpOffset < -12
		    || param->chromaCrQpOffset > 12) {
			VLOG(ERR, "%s Invalid chromaCrQpOffset %d.[-12, 12]\n",
				FILE_TAG, param->chromaCrQpOffset);
            return RETCODE_INVALID_PARAM;
		}
        
		if (param->intraRefreshMode == 3 && param->intraRefreshArg == 0) {
			VLOG(ERR, "%s Invalid intraRefreshMode %d, intraRefreshArg %d\n",
				FILE_TAG, param->intraRefreshMode, param->intraRefreshArg);
            return RETCODE_INVALID_PARAM;
		}
		if (productId == PRODUCT_ID_420) {
			if (param->ctuOptParam.ctuModeEnable == 1 && param->maxNumMerge == 0)
				return RETCODE_INVALID_PARAM;

			if (param->ctuOptParam.ctuModeEnable == 1 && param->intraInInterSliceEnable == 0)
				return RETCODE_INVALID_PARAM;
		}

        if (pop->bitstreamFormat == STD_HEVC) {
            if (param->nrYEnable != 1 && param->nrYEnable != 0) 
                return RETCODE_INVALID_PARAM;

            if (param->nrCbEnable != 1 && param->nrCbEnable != 0) 
                return RETCODE_INVALID_PARAM;

            if (param->nrCrEnable != 1 && param->nrCrEnable != 0) 
                return RETCODE_INVALID_PARAM;

			if (param->nrNoiseEstEnable != 1
			    && param->nrNoiseEstEnable != 0)
                return RETCODE_INVALID_PARAM;

            if (param->nrNoiseSigmaY > 255)
                return RETCODE_INVALID_PARAM;

            if (param->nrNoiseSigmaCb > 255)
                return RETCODE_INVALID_PARAM;

            if (param->nrNoiseSigmaCr > 255)
                return RETCODE_INVALID_PARAM;

            if (param->nrIntraWeightY > 31)
                return RETCODE_INVALID_PARAM;

            if (param->nrIntraWeightCb > 31)
                return RETCODE_INVALID_PARAM;

            if (param->nrIntraWeightCr > 31)
                return RETCODE_INVALID_PARAM;

            if (param->nrInterWeightY > 31)
                return RETCODE_INVALID_PARAM;

            if (param->nrInterWeightCb > 31)
                return RETCODE_INVALID_PARAM;

            if (param->nrInterWeightCr > 31)
                return RETCODE_INVALID_PARAM;

			if ((param->nrYEnable == 1 || param->nrCbEnable == 1
			     || param->nrCrEnable == 1)
			    && (param->losslessEnable == 1))
                return RETCODE_INVALID_PARAM;
        }
        
        
        if (pop->bitstreamFormat == STD_SVAC) {
            // set parameters that not used for SVAC encoder to default value (=0)
            param->decodingRefreshType  = 0;
            param->customMDEnable       = 0;
            param->customLambdaEnable   = 0;
            param->maxNumMerge          = 0;

			if (param->chromaAcQpOffset < -3
			    || param->chromaAcQpOffset > 3)
                return RETCODE_INVALID_PARAM;

			if (param->chromaDcQpOffset < -3
			    || param->chromaDcQpOffset > 3)
                return RETCODE_INVALID_PARAM;

			if (param->lumaDcQpOffset < -3
			    || param->lumaDcQpOffset > 3)
                return RETCODE_INVALID_PARAM;
        }
    }
    if (pop->linear2TiledEnable == TRUE) {
		if (pop->linear2TiledMode != FF_FRAME
		    && pop->linear2TiledMode != FF_FIELD)
			VLOG(ERR, "%s Invalid linear2TiledMode %d.\n",
				FILE_TAG, pop->linear2TiledMode);
            return RETCODE_INVALID_PARAM;
    }
    
    return RETCODE_SUCCESS;
}

RetCode ProductVpuEncFiniSeq(CodecInst* instance)
{
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuFiniSeq(instance);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuEncFiniSeq(instance);
        break;
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    case PRODUCT_ID_521:
        ret = Wave5VpuEncFiniSeq(instance);
        break;
    }
    return ret;
}

RetCode ProductVpuEncSetup(CodecInst* instance)
{
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuEncSetup(instance);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuEncSetup(instance);
        break;
    case PRODUCT_ID_521:
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    }

    return ret;
}

RetCode ProductVpuEncode(CodecInst* instance, EncParam* param)
{
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuEncode(instance, param);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuEncode(instance, param);
        break;
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    case PRODUCT_ID_521:
        ret = Wave5VpuEncode(instance, param);
        break;
    default:
        break;
    }

    return ret;
}

RetCode ProductVpuEncGetResult(CodecInst* instance, EncOutputInfo* result)
{
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuEncGetResult(instance, result);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuEncGetResult(instance, result);
        break;
    case PRODUCT_ID_511:
    case PRODUCT_ID_517:
        ret = RETCODE_NOT_SUPPORTED_FEATURE;
        break;
    case PRODUCT_ID_521:
        ret = Wave5VpuEncGetResult(instance, result);
        break;
    }

    return ret;
}

RetCode ProductVpuEncGiveCommand(CodecInst* instance, CodecCommand cmd, void* param)
{
    RetCode     ret = RETCODE_NOT_SUPPORTED_FEATURE;

    switch (instance->productId) {
#ifdef CODA9
    case PRODUCT_ID_960:
    case PRODUCT_ID_980:
        ret = Coda9VpuEncGiveCommand(instance, cmd, param);
        break;
#endif
    case PRODUCT_ID_420:
        ret = Wave4VpuEncGiveCommand(instance, cmd, param);
        break;
    default:
        ret = Wave5VpuEncGiveCommand(instance, cmd, param);
        break;
    }
    
    return ret;
}

RetCode ProductVpuEncInitSeq(CodecInst* instance)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId   = instance->productId;

    switch (productId) {
    case PRODUCT_ID_521:
        ret = Wave5VpuEncInitSeq(instance);
        break;
    default:
        break;
    }

    return ret;
}

RetCode ProductVpuEncGetSeqInfo(CodecInst* instance, EncInitialInfo* info)
{
    int         productId;
    RetCode     ret = RETCODE_NOT_FOUND_VPU_DEVICE;

    productId   = instance->productId;

    switch (productId) {
    case PRODUCT_ID_521:
        ret = Wave5VpuEncGetSeqInfo(instance, info);
        break;
    default:
        break;
    }

    return ret;
}

RetCode ProductVpuAllocateInstId(Uint32 coreIdx, Int32 * instIdx)
{
	if (coreIdx >= MAX_NUM_VPU_CORE) {
		return RETCODE_INVALID_PARAM;
	}
	return Wave5VpuAllocateInstId(coreIdx, instIdx);
}

RetCode ProductVpuFreeInstId(Uint32 coreIdx, Int32 instIdx)
{
	if (coreIdx >= MAX_NUM_VPU_CORE) {
		return RETCODE_INVALID_PARAM;
	}
	return Wave5VpuFreeInstId(coreIdx, instIdx);
}

RetCode ProductVpuOpenPollFd(Uint32 coreIdx, Int32 instIdx, Int32 reason, Int32 *pollFd)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = Wave5VpuOpenPollFd(coreIdx, instIdx, reason, pollFd);
	return ret;
}

RetCode ProductVpuClosePollFd(Uint32 coreIdx, Int32 pollFd)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = Wave5VpuClosePollFd(coreIdx, pollFd);
	return ret;
}

RetCode ProductVpuSignalPollFd(Uint32 coreIdx, Int32 instIdx,
			Int32 reason)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = Wave5VpuSignalPollFd(coreIdx, instIdx, reason);
	return ret;
}

RetCode ProductVpuSetMCCtxInfo(Uint32 coreIdx, Int32 instIdx,
			hb_vpu_ctx_info_t * config)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = WaveVpuSetMCCtxInfo(coreIdx, instIdx, config);
	return ret;
}

RetCode ProductVpuSetMCStatus(Uint32 coreIdx, Int32 instIdx,
			hb_vpu_status_info_t * status)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = WaveVpuSetMCStatus(coreIdx, instIdx, status);
	return ret;
}

RetCode ProductVpuMapIONFd(Uint32 coreIdx, Int32 instIdx,
			hb_vpu_ion_fd_map_t * map)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = WaveVpuMapIONFd(coreIdx, instIdx, map);
	return ret;
}

RetCode ProductVpuUnmapIONFd(Uint32 coreIdx,
			hb_vpu_ion_fd_map_t * unmap)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = WaveVpuUnmapIONFd(coreIdx, unmap);
	return ret;
}

RetCode ProductVpuMapIONPhys(Uint32 coreIdx, Int32 instIdx,
			hb_vpu_ion_phys_map_t * map)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = WaveVpuMapIONPhys(coreIdx, instIdx, map);
	return ret;
}

RetCode ProductVpuUnmapIONPhys(Uint32 coreIdx,
			hb_vpu_ion_phys_map_t * unmap)
{
	RetCode ret = RETCODE_SUCCESS;
	if (coreIdx >= MAX_NUM_VPU_CORE)
		return RETCODE_INVALID_PARAM;

	ret = WaveVpuUnmapIONPhys(coreIdx, unmap);
	return ret;
}
