/*
 * Copyright (c) 2020 - 2023 Cadence Design Systems Inc. ALL RIGHTS RESERVED.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */



#ifndef __XVFFRAMEUTILS__
#define __XVFFRAMEUTILS__
#include "xi_api.h"

#define DMA_CH_0 TM_IDMA_CH0
#define DMA_CH_1 TM_IDMA_CH1

#define N2_1 (IVP_SIMD_WIDTH*2 - 1)

#define NULL_VALUE (0u)

#if defined(__XTENSA__)
#include <sys/times.h>  // timer
#define TIME_STAMP(cyc_cnt)      \
_Pragma ("no_reorder") \
  __asm__ __volatile__ (         \
    "rsr.ccount %0"              \
    : "=a" (cyc_cnt) :: "memory" \
    );\
_Pragma ("no_reorder")\

#else  //__XTENSA__
#define TIME_STAMP(cyc_cnt) (cyc_cnt = 0)
#endif  //__XTENSA__


#define xvsAllocateBuffer(pxvTM, buffSize, buffColor, buffAlignment)\
	xvAllocateBuffer(pxvTM, (buffSize + N2_1)&(~N2_1), buffColor, buffAlignment)

#define xvREQUEST_SysMem_Buff(dmaIdx, pxvTM, pDramDst, pSysMemSrc, nBytes) \
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_0, pxvTM, (void *)pDramDst, (void *)pSysMemSrc, (nBytes), 1, (nBytes), (nBytes), 0)

#define xvREQUEST_LocalMem_Buff(dmaIdx, pxvTM, pSysMemDst, pDramSrc, nBytes) \
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_1, pxvTM, (void *)pSysMemDst, (void *)pDramSrc, (nBytes), 1, (nBytes), (nBytes), 0);

#define xvREQUEST_SysMem_Buff2d(dmaIdx, pDramDst, pSysMemSrc, nBytes, nRows, srcPitch, dstPitch)	\
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_0, pxvTM, (void *)pDramDst, (void *)pSysMemSrc, (nBytes), nRows, srcPitch, dstPitch, 0)

#define xvREQUEST_LocalMem_Buff2d(dmaIdx, pSysMemDst, pDramSrc, nBytes, nRows, srcPitch, dstPitch)	\
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_1, pxvTM, (void *)pSysMemDst, (void *)pDramSrc, (nBytes), nRows, srcPitch, dstPitch, 0);


//xvCreateTile(*pxvTM, tileBuffSize, width, height, pitch, edgeWidth, edgeHeight, color, *pFrame, xvTileType, alignType)
#define XVS_CREATE_TILE(string, pTile, type, bytesPerVal, width, dram) \
{\
	pTile = xvCreateTile(pxvTM, width*bytesPerVal, width, 1, width, 0, 0, dram, NULL, type, alignType); \
	XV_CHECK_ERROR((pTile == (xvTile *)XVTM_ERROR), xvGetErrorInfo(pxvTM);, XVTM_ERROR, string); \
} 
#define XVS_CREATE_TILE_2D(string, pTile, type, bytesPerVal, width, height, dram) \
{\
	pTile = xvCreateTile(pxvTM, width*height*bytesPerVal, width, height, width, 0, 0, dram, NULL, type, alignType); \
	XV_CHECK_ERROR((pTile == (xvTile *)XVTM_ERROR), xvGetErrorInfo(pxvTM);, XVTM_ERROR, string); \
} 

#define xvREQUEST_SysMemTo1Dtile(dmaIdx, pxvTM, pDramDst, pSysMemSrc, nBytes) \
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_0, pxvTM, (void *)XV_TILE_GET_DATA_PTR(pDramDst), (void *)pSysMemSrc, (nBytes), 1, (nBytes), (nBytes), 0)

#define xvREQUEST_1DtileToSysMem(dmaIdx, pxvTM, pSysMemDst, pDramSrc, nBytes) \
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_1, pxvTM, (void *)pSysMemDst, (void *)XV_TILE_GET_DATA_PTR(pDramSrc), (nBytes), 1, (nBytes), (nBytes), 0);

#define xvREQUEST_SysMemTo2dTile(dmaIdx, pDramDst, pSysMemSrc, nBytes, nRows, srcPitch, dstPitch)	\
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_0, pxvTM, (void *)XV_TILE_GET_DATA_PTR(pDramDst), (void *)pSysMemSrc, (nBytes), nRows, (nBytes), (nBytes), 0)

#define xvREQUEST_2DTileToSysMem_(dmaIdx, pSysMemDst, pDramSrc, nBytes, nRows, srcPitch, dstPitch)	\
	if((nBytes)!=0) \
	dmaIdx = xvAddIdmaRequestMultiChannel(DMA_CH_1, pxvTM, (void *)pSysMemDst, (void *)XV_TILE_GET_DATA_PTR(pDramSrc), (nBytes), nRows, (nBytes), (nBytes), 0);



#define XVS_ALLOCATE_BUFFER(string, variable, type, size, dram)\
	type *variable = (type *)xvAllocateBuffer(pxvTM, (size + N2_1)&(~N2_1), dram, 2*XCHAL_IVPN_SIMD_WIDTH);\
	XV_CHECK_ERROR((variable == (type *)XVTM_ERROR), xvGetErrorInfo(pxvTM);, XVTM_ERROR, string); \



#endif
