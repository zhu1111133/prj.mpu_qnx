/*
 * Copyright (c) 2013 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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

#ifndef XI_IMGPROC_API_H__
#define XI_IMGPROC_API_H__

#include "xi_core_api.h"

/* helper macro */

/* temporary space requirement for xiResizeArea */
#define XI_RESIZE_AREA_U8_TMP_SIZE2(dst_width, dst_height, src_full_width, src_full_height) \
        {2 * (dst_width),  (src_full_height)}

#define XI_RESIZE_AREA_U8_TMP_CAPACITY2(dst_width, dst_height, src_full_width, src_full_height) \
        (size_t)(2 * (dst_width) * (src_full_height))

#define XI_RESIZE_AREA_U8Oa_TMP_SIZE2(dst_width, dst_height, src_full_width, src_full_height) \
        {2 * (XI_ALIGN_VALN(dst_width)),  (src_full_height)}

#define XI_RESIZE_AREA_U8Oa_TMP_CAPACITY2(dst_width, dst_height, src_full_width, src_full_height) \
        (size_t)(2 * (XI_ALIGN_VALN(dst_width)) * (src_full_height))

#define XI_RESIZE_AREA_S16_TMP_SIZE(dst_width, dst_height, src_full_width, src_full_height) \
        {(dst_width), (src_full_height)}

#define XI_RESIZE_AREA_S16_TMP_CAPACITY(dst_width, dst_height, src_full_width, src_full_height) \
        (size_t)(2 * (dst_width) * (src_full_height))

#define XI_RESIZE_AREA_S16Oa_TMP_SIZE(dst_width, dst_height, src_full_width, src_full_height) \
        {XI_ALIGN_VALN(dst_width), (src_full_height)}

#define XI_RESIZE_AREA_S16Oa_TMP_CAPACITY(dst_width, dst_height, src_full_width, src_full_height) \
        (size_t)(2 * (XI_ALIGN_VALN(dst_width)) * (src_full_height))


/* temporary space requirement for xiResizeBicubic */
#define XI_RESIZE_BICUBIC_U8_TMP_SIZE(dst_width, dst_height, src_full_width, src_full_height)           {0, 0}
#define XI_RESIZE_BICUBIC_U8Oa_TMP_SIZE(dst_width, dst_height, src_full_width, src_full_height)         {0, 0}
#define XI_RESIZE_BICUBIC_S16_TMP_SIZE(dst_width, dst_height, src_full_width, src_full_height)          {0, 0}
#define XI_RESIZE_BICUBIC_S16Oa_TMP_SIZE(dst_width, dst_height, src_full_width, src_full_height)        {0, 0}
#define XI_RESIZE_BICUBIC_U8_TMP_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)       0
#define XI_RESIZE_BICUBIC_U8Oa_TMP_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)     0
#define XI_RESIZE_BICUBIC_S16_TMP_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)      0
#define XI_RESIZE_BICUBIC_S16Oa_TMP_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)    0

#define XI_RESIZE_BICUBIC_U8_DST_SIZE(dst_width, dst_height, src_full_width, src_full_height)           {(dst_width), (dst_height)}
#define XI_RESIZE_BICUBIC_U8Oa_DST_SIZE(dst_width, dst_height, src_full_width, src_full_height)         {(dst_width), (dst_height)}
#define XI_RESIZE_BICUBIC_S16_DST_SIZE(dst_width, dst_height, src_full_width, src_full_height)          {(dst_width), (dst_height)}
#define XI_RESIZE_BICUBIC_S16Oa_DST_SIZE(dst_width, dst_height, src_full_width, src_full_height)        {(dst_width), (dst_height)}
#define XI_RESIZE_BICUBIC_U8_DST_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)       \
    (size_t)((dst_height) * (dst_width))
#define XI_RESIZE_BICUBIC_U8Oa_DST_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)     \
    (size_t)((dst_height) * XI_ALIGN_VALN(dst_width))
#define XI_RESIZE_BICUBIC_S16_DST_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)      \
    (size_t)(2 * (dst_height) * (dst_width))
#define XI_RESIZE_BICUBIC_S16Oa_DST_CAPACITY(dst_width, dst_height, src_full_width, src_full_height)    \
    (size_t)(2 * (dst_height) * XI_ALIGN_VALN(dst_width))

/* temporary space requirement for xiCalcHist */
#if XCHAL_HAVE_VISION_HISTOGRAM
// use vector registers only
#   define XI_CALCHIST_TMP_CAPACITY   0
#elif XCHAL_HAVE_VISION
// SIMD_WIDTH histograms by 256 bins
#   define XI_CALCHIST_TMP_CAPACITY   (XI_SIMD_WIDTH * 256 * sizeof(uint16_t))
#else
// 2 U16 histograms by 256 bins
#   define XI_CALCHIST_TMP_CAPACITY   (2 * 256 * sizeof(uint16_t))
#endif

/* flip around vertical axe */
XI_API__ XI_ERR_TYPE xiFlipHorizontal_I8   (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipHorizontal_I8A  (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipHorizontal_I8A2 (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipHorizontal_I8Oa2(xi_array const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiFlipHorizontal_I16  (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipHorizontal_I16A (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipHorizontal_I16Oa(xi_array const* src, xi_array const* dst);


/* flip around horizontal axe */
XI_API__ XI_ERR_TYPE xiFlipVertical_I8  (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipVertical_I8A2(xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipVertical_I16 (xi_array const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiFlipVertical_I16A(xi_array const* src, xi_array const* dst);

/* clockwise rotation (by 180 degrees) */
XI_API__ XI_ERR_TYPE xiRotate180_I8    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiRotate180_I16    (xi_array const *src, xi_array const *dst);

/* clockwise rotation (by 270 degrees) */
XI_API__ XI_ERR_TYPE xiRotate270_I8    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiRotate270_I16    (xi_array const *src, xi_array const *dst);

/* clockwise rotation (by 90 degrees) */
XI_API__ XI_ERR_TYPE xiRotateClockwise_I8    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiRotateClockwise_I8A   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiRotateClockwise_I8MSIa(xi_array const *src, xi_array *dst);

XI_API__ XI_ERR_TYPE xiRotateClockwise_I16    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiRotateClockwise_I16A   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiRotateClockwise_I16MSIa(xi_array const *src, xi_array *dst);


/* GetRectSubPix */
XI_API__ XI_ERR_TYPE xiGetRectSubPix_U8_Q16_15   (xi_tile const* src, xi_array const* dst, XI_Q16_15 cx, XI_Q16_15 cy);
XI_API__ XI_ERR_TYPE xiGetRectSubPix_U8Oa2_Q16_15(xi_tile const* src, xi_array const* dst, XI_Q16_15 cx, XI_Q16_15 cy);
XI_API__ XI_ERR_TYPE xiGetRectSubPix_S16_Q16_15  (xi_tile const* src, xi_array const* dst, XI_Q16_15 cx, XI_Q16_15 cy);
XI_API__ XI_ERR_TYPE xiGetRectSubPix_S16Oa_Q16_15(xi_tile const* src, xi_array const* dst, XI_Q16_15 cx, XI_Q16_15 cy);


/* threshold */
XI_API__ XI_ERR_TYPE xiThreshold2_U8  (xi_array const *src, xi_array const *dst, int32_t threshold, int32_t minval, int32_t maxval);
XI_API__ XI_ERR_TYPE xiThreshold2_U8A2(xi_array const *src, xi_array const *dst, int32_t threshold, int32_t minval, int32_t maxval);
XI_API__ XI_ERR_TYPE xiThreshold2_S16 (xi_array const *src, xi_array const *dst, int32_t threshold, int32_t minval, int32_t maxval);
XI_API__ XI_ERR_TYPE xiThreshold2_S16A(xi_array const *src, xi_array const *dst, int32_t threshold, int32_t minval, int32_t maxval);
XI_API__ XI_ERR_TYPE xiThreshold2_S16U8    (xi_array const *src, xi_array const *dst, int32_t threshold, int32_t minval, int32_t maxval);
XI_API__ XI_ERR_TYPE xiThreshold2_S16U8A   (xi_array const *src, xi_array const *dst, int32_t threshold, int32_t minval, int32_t maxval);

#define xiThreshold_U8(src, dst, threshold, maxval)         xiThreshold2_U8((src), (dst), (threshold), 0, (maxval))
#define xiThreshold_U8A2(src, dst, threshold, maxval)       xiThreshold2_U8A2((src), (dst), (threshold), 0, (maxval))
#define xiThreshold_S16(src, dst, threshold, maxval)        xiThreshold2_S16((src), (dst), (threshold), 0, (maxval))
#define xiThreshold_S16A(src, dst, threshold, maxval)       xiThreshold2_S16A((src), (dst), (threshold), 0, (maxval))

#define xiThresholdInv_U8(src, dst, threshold, maxval)      xiThreshold2_U8((src), (dst), (threshold), (maxval), 0)
#define xiThresholdInv_U8A2(src, dst, threshold, maxval)    xiThreshold2_U8A2((src), (dst), (threshold), (maxval), 0)
#define xiThresholdInv_S16(src, dst, threshold, maxval)     xiThreshold2_S16((src), (dst), (threshold), (maxval), 0)
#define xiThresholdInv_S16A(src, dst, threshold, maxval)    xiThreshold2_S16A((src), (dst), (threshold), (maxval), 0)

#define xiThreshold_S16U8(src, dst, threshold, maxval)      xiThreshold2_S16U8((src), (dst), (threshold), 0, (maxval))
#define xiThreshold_S16U8A(src, dst, threshold, maxval)     xiThreshold2_S16U8A((src), (dst), (threshold), 0, (maxval))
#define xiThresholdInv_S16U8(src, dst, threshold, maxval)   xiThreshold2_S16U8((src), (dst), (threshold), (maxval), 0)
#define xiThresholdInv_S16U8A(src, dst, threshold, maxval)  xiThreshold2_S16U8A((src), (dst), (threshold), (maxval), 0)

#define xiThresholdTrunc_U8(src, dst, threshold)   xiMinScalar_U8  ((src), (dst), (threshold))
#define xiThresholdTrunc_U8A2(src, dst, threshold) xiMinScalar_U8A2((src), (dst), (threshold))
#define xiThresholdTrunc_S16(src, dst, threshold)  xiMinScalar_S16 ((src), (dst), (threshold))
#define xiThresholdTrunc_S16A(src, dst, threshold) xiMinScalar_S16A((src), (dst), (threshold))

XI_API__ XI_ERR_TYPE xiGetThreshVal_Triangle_U8( const xi_pArray hist, int32_t *thresh);
XI_API__ XI_ERR_TYPE xiGetThreshVal_Triangle_U32( const xi_pArray hist, int32_t *thresh);
XI_API__ XI_ERR_TYPE xiThresholdToZero_U8  (xi_array const *src, xi_array const *dst, int32_t threshold);
XI_API__ XI_ERR_TYPE xiThresholdToZero_U8A2(xi_array const *src, xi_array const *dst, int32_t threshold);
XI_API__ XI_ERR_TYPE xiThresholdToZero_S16 (xi_array const *src, xi_array const *dst, int32_t threshold);
XI_API__ XI_ERR_TYPE xiThresholdToZero_S16A(xi_array const *src, xi_array const *dst, int32_t threshold);

XI_API__ XI_ERR_TYPE xiThresholdToZeroInv_U8  (xi_array const *src, xi_array const *dst, int32_t threshold);
XI_API__ XI_ERR_TYPE xiThresholdToZeroInv_U8A2(xi_array const *src, xi_array const *dst, int32_t threshold);
XI_API__ XI_ERR_TYPE xiThresholdToZeroInv_S16 (xi_array const *src, xi_array const *dst, int32_t threshold);
XI_API__ XI_ERR_TYPE xiThresholdToZeroInv_S16A(xi_array const *src, xi_array const *dst, int32_t threshold);



/* transpose */
XI_API__ XI_ERR_TYPE xiTranspose_I8    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiTranspose_I8A   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiTranspose_I8MSOa(xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiTranspose_I8MSIa(xi_array const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiTranspose_I16    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiTranspose_I16A   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiTranspose_I16MSOa(xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiTranspose_I16MSIa(xi_array const *src, xi_array const *dst);


/* affine transform helpers */
XI_API__ XI_ERR_TYPE xiInverseAffine(const xi_affine* affine, xi_affine* inverse);
XI_API__ XI_ERR_TYPE xiPrepareAffineFpt(const xi_affine* affine, xi_affine_fpt* affine_fpt, xi_bool inverse);
XI_API__ XI_ERR_TYPE xiProjectRectAffineNearest (const xi_affine_fpt* affine, xi_point pos, xi_size size, xi_point* projected_pos, xi_size* projected_size);
XI_API__ XI_ERR_TYPE xiProjectRectAffineBilinear(const xi_affine_fpt* affine, xi_point pos, xi_size size, xi_point* projected_pos, xi_size* projected_size);


/* affine transform */
XI_API__ XI_ERR_TYPE xiWarpAffineBilinear_U8_Q13_18 (xi_tile const *src, xi_tile const *dst, const xi_affine_fpt* affine);
XI_API__ XI_ERR_TYPE xiWarpAffineBilinear_S16_Q13_18(xi_tile const *src, xi_tile const *dst, const xi_affine_fpt* affine);
XI_API__ XI_ERR_TYPE xiWarpAffineNearest_I8_Q13_18  (xi_tile const *src, xi_tile const *dst, const xi_affine_fpt* affine);
XI_API__ XI_ERR_TYPE xiWarpAffineNearest_I16_Q13_18 (xi_tile const *src, xi_tile const *dst, const xi_affine_fpt* affine);

/* bi-linear image resize */
XI_API__ XI_ERR_TYPE xiResizeBilinear2_U8_Q13_18   (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBilinear2_U8Oa2_Q13_18(xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBilinear2_S16_Q13_18  (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBilinear2_S16Oa_Q13_18(xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));


/* bi-cubic image resize */
XI_API__ XI_ERR_TYPE xiResizeBicubicLUT_S16_init(xi_array const *lut);
XI_API__ XI_ERR_TYPE xiResizeBicubic2_U8_Q13_18   (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBicubic2_U8Oa_Q13_18 (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBicubic2_S16_Q13_18  (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, xi_array const *lut,XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBicubic2_S16Oa_Q13_18(xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, xi_array const *lut,XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeBicubic3_U8_Q13_18   (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));


/* nearest-neighbor image resize */
XI_API__ XI_ERR_TYPE xiResizeNearest_I8_Q13_18   (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeNearest_I8Oa2_Q13_18(xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeNearest_S16_Q13_18  (xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeNearest_S16Oa_Q13_18(xi_tile const *src, xi_tile const *dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));

/* area image resize */
XI_API__ XI_ERR_TYPE xiResizeArea_U8_Q13_18   (xi_tile const *src, xi_tile *dst, xi_array *tmpbuf, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeArea_U8Oa_Q13_18 (xi_tile const *src, xi_tile *dst, xi_array *tmpbuf, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeArea_S16_Q13_18  (xi_tile const *src, xi_tile *dst, xi_array *tmpbuf, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiResizeArea_S16Oa_Q13_18(xi_tile const *src, xi_tile *dst, xi_array *tmpbuf, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift XI_DEFAULT(0), XI_Q13_18 yshift XI_DEFAULT(0));


/* Canny */
XI_API__ XI_ERR_TYPE xiCannyTraceEdges(xi_array const *src, xi_array const *dst, xi_array const *tmp);
XI_API__ XI_ERR_TYPE xiCanny_3x3_U8_L1(xi_tile const *src, xi_array const * dst, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);
XI_API__ XI_ERR_TYPE xiCanny_3x3_U8_L2(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);

XI_API__ XI_ERR_TYPE xiCanny_3x3_S16U8_L1(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);
XI_API__ XI_ERR_TYPE xiCanny_3x3_S16U8_L2(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);

XI_API__ XI_ERR_TYPE xiCanny_5x5_U8_L1(xi_tile const *src, xi_array const * dst, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);
XI_API__ XI_ERR_TYPE xiCanny_5x5_U8_L2(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);

XI_API__ XI_ERR_TYPE xiCanny_5x5_S16U8_L1(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);
XI_API__ XI_ERR_TYPE xiCanny_5x5_S16U8_L2(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);

XI_API__ XI_ERR_TYPE xiCanny_7x7_U8_L1(xi_tile const *src, xi_array const *dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);
XI_API__ XI_ERR_TYPE xiCanny_7x7_U8_L2(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);

XI_API__ XI_ERR_TYPE xiCanny_7x7_S16U8_L1(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);
XI_API__ XI_ERR_TYPE xiCanny_7x7_S16U8_L2(xi_tile const *src, xi_array const * dst, xi_array const *dx_buf, xi_array const *dy_buf, xi_array const *tmp, uint32_t low_threshold, uint32_t high_threshold, xi_bool trace_edges);


/* Laplacian filters */
XI_API__ XI_ERR_TYPE xiLaplacian_3x3_U8S16  (xi_tile const *src, xi_array const *dst, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiLaplacian_3x3_U8S16Oa(xi_tile const *src, xi_array const *dst, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiLaplacian_3x3_S16    (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiLaplacian_3x3_S16Oa  (xi_tile const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiLaplacian2_3x3_U8S16  (xi_tile const *src, xi_array const *dst, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiLaplacian2_3x3_U8S16Oa(xi_tile const *src, xi_array const *dst, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiLaplacian2_3x3_S16    (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiLaplacian2_3x3_S16Oa  (xi_tile const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiLaplacian3_3x3_U8S16  (xi_tile const *src, xi_array const *dst, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiLaplacian3_3x3_U8S16Oa(xi_tile const *src, xi_array const *dst, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiLaplacian3_3x3_S16    (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiLaplacian3_3x3_S16Oa  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiLaplacian_7x7_U8S16(xi_tile const* src, xi_tile* dst, xi_array const* tmp, xi_array const* xkernel, xi_array const* ykernel);
XI_API__ XI_ERR_TYPE xiLaplacian_S16_init(xi_array const* lutX, xi_array const* lutY);

/* Scharr gradients */
XI_API__ XI_ERR_TYPE xiScharr_3x3_U8S16  (xi_tile const *src, xi_array const *dst_dx, xi_array const *dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiScharr_3x3_U8S16Oa(xi_tile const *src, xi_array const *dst_dx, xi_array const *dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiScharr_3x3_S16    (xi_tile const *src, xi_array const *dst_dx, xi_array const *dst_dy);
XI_API__ XI_ERR_TYPE xiScharr_3x3_S16Oa  (xi_tile const *src, xi_array const *dst_dx, xi_array const *dst_dy);


/* Sobel gradients */
XI_API__ XI_ERR_TYPE xiSobelX_3x3_U8S16   (xi_tile const *src, xi_array const *dst_dx, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobelX_3x3_U8S16Oa (xi_tile const *src, xi_array const *dst_dx, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobelX_3x3_S16     (xi_tile const *src, xi_array const * dst_dx);
XI_API__ XI_ERR_TYPE xiSobelX_3x3_S16Oa   (xi_tile const *src, xi_array const * dst_dx);
XI_API__ XI_ERR_TYPE xiSobelX_3x3_S16S32  (xi_tile const *src, xi_array const * dst_dx, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobelX_3x3_S16S32Oa(xi_tile const *src, xi_array const * dst_dx, xi_bool normalize XI_DEFAULT(false));

XI_API__ XI_ERR_TYPE xiSobelY_3x3_U8S16   (xi_tile const *src, xi_array const *dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobelY_3x3_U8S16Oa (xi_tile const *src, xi_array const *dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobelY_3x3_S16     (xi_tile const *src, xi_array const * dst_dy);
XI_API__ XI_ERR_TYPE xiSobelY_3x3_S16Oa   (xi_tile const *src, xi_array const * dst_dy);
XI_API__ XI_ERR_TYPE xiSobelY_3x3_S16S32  (xi_tile const *src, xi_array const * dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobelY_3x3_S16S32Oa(xi_tile const *src, xi_array const * dst_dy, xi_bool normalize XI_DEFAULT(false));

XI_API__ XI_ERR_TYPE xiSobel_3x3_U8S16   (xi_tile const *src, xi_array const *dst_dx, xi_array const *dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobel_3x3_U8S16Oa (xi_tile const *src, xi_array const *dst_dx, xi_array const *dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobel_3x3_S16     (xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy);
XI_API__ XI_ERR_TYPE xiSobel_3x3_S16Oa   (xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy);
XI_API__ XI_ERR_TYPE xiSobel_3x3_S16S32  (xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy, xi_bool normalize);
XI_API__ XI_ERR_TYPE xiSobel_3x3_S16S32Oa(xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy, xi_bool normalize);
XI_API__ XI_ERR_TYPE xiSobel_5x5_U8S16  (xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobel_5x5_U8S16Oa(xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy, xi_bool normalize XI_DEFAULT(false));
XI_API__ XI_ERR_TYPE xiSobel_5x5_S16    (xi_tile const *src, xi_array const * dst_dx, xi_array const * dst_dy);


/* Filter2D */
XI_API__ int32_t xiFilter2DComputeLshift(const XI_Q15* kernel, int32_t N, int32_t rshift, int32_t bias);

XI_API__ XI_ERR_TYPE xiFilter2D_R_U8   (xi_tile const *src, xi_array const *dst, xi_array const *tmp, const XI_Q15* kernel, int32_t ksize, int32_t lshift XI_DEFAULT(-1), int32_t rshift XI_DEFAULT(0), int32_t bias XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiFilter2D_R_S16  (xi_tile const *src, xi_array const *dst, xi_array const *tmp, const XI_Q15* kernel, int32_t ksize, int32_t rshift XI_DEFAULT(0), int32_t bias XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiFilter2D_R_S16Oa(xi_tile const *src, xi_array const *dst, const XI_Q15* kernel, int32_t ksize, int32_t rshift XI_DEFAULT(0), int32_t bias XI_DEFAULT(0));

XI_API__ XI_ERR_TYPE xiFilter2D_D_U8   (xi_tile const *src, xi_array const *dst, xi_array const *tmp, const XI_Q15* kernel, int32_t ksize, int32_t lshift XI_DEFAULT(-1), int32_t divisor XI_DEFAULT(1), int32_t bias XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiFilter2D_D_S16  (xi_tile const *src, xi_array const *dst, xi_array const *tmp, const XI_Q15* kernel, int32_t ksize, int32_t divisor XI_DEFAULT(1), int32_t bias XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiFilter2D_D_S16Oa(xi_tile const *src, xi_array const *dst, const XI_Q15* kernel, int32_t ksize, int32_t divisor XI_DEFAULT(1), int32_t bias XI_DEFAULT(0));


/* Separable Filter2D */
XI_API__ int32_t xiSepFilter2DComputeLshift(const XI_Q15* xkernel, const XI_Q15* ykernel, int32_t N, int32_t rshift, int32_t bias);

XI_API__ XI_ERR_TYPE xiSepFilter2D_R_U8 (xi_tile const *src, xi_array *dst, xi_array const *tmp, const XI_Q15* xkernel, const XI_Q15* ykernel, int32_t ksize, int32_t lshift XI_DEFAULT(-1), int32_t rshift XI_DEFAULT(0), int32_t bias XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiSepFilter2D_R_S16(xi_tile const *src, xi_array *dst, xi_array const *tmp, const XI_Q15* xkernel, const XI_Q15* ykernel, int32_t ksize, int32_t rshift XI_DEFAULT(0), int32_t bias XI_DEFAULT(0));

XI_API__ XI_ERR_TYPE xiSepFilter2D_D_U8 (xi_tile const *src, xi_array *dst, xi_array const *tmp, const XI_Q15* xkernel, const XI_Q15* ykernel, int32_t ksize, int32_t lshift XI_DEFAULT(-1), int32_t divisor XI_DEFAULT(1), int32_t bias XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiSepFilter2D_D_S16(xi_tile const *src, xi_array *dst, xi_array const *tmp, const XI_Q15* xkernel, const XI_Q15* ykernel, int32_t ksize, int32_t divisor XI_DEFAULT(1), int32_t bias XI_DEFAULT(0));


/* OpenVX-style custom convolution */
XI_API__ XI_ERR_TYPE xiConvolve_RS_U8    (xi_tile const* src, xi_array const* dst, const int16_t* kernel, int32_t kwidth, int32_t kheight, int32_t shift);
XI_API__ XI_ERR_TYPE xiConvolve_RS_U8S16 (xi_tile const* src, xi_array const* dst, const int16_t* kernel, int32_t kwidth, int32_t kheight, int32_t shift);
XI_API__ XI_ERR_TYPE xiConvolve_RS_S16   (xi_tile const* src, xi_array const* dst, const int16_t* kernel, int32_t kwidth, int32_t kheight, int32_t shift);
XI_API__ XI_ERR_TYPE xiConvolve_RS_S16S32(xi_tile const* src, xi_array const* dst, const int16_t* kernel, int32_t kwidth, int32_t kheight, int32_t shift);

XI_API__ XI_ERR_TYPE xiConvolve2_RS_U8(xi_tile const* src, xi_array const* dst, const int16_t* kernel, int32_t kwidth, int32_t kheight, int32_t shift);


/* bilateral filter 5x5 */
XI_API__ XI_ERR_TYPE xiGetBilateralFilterLUT64_U8 (XI_Q5_10* range_lut, float32_t range_sigma);
XI_API__ XI_ERR_TYPE xiGetBilateralFilterLUT64_S16(XI_Q15* range_lut, float32_t range_sigma);

XI_API__ XI_ERR_TYPE xiBilateralFilter_5x5_U8_lut64 (xi_tile const* src, xi_array const* dst, xi_array const* tmp, const XI_Q5_10* range_lut);
XI_API__ XI_ERR_TYPE xiBilateralFilter_5x5_S16_lut64(xi_tile const* src, xi_array const* dst, const XI_Q15* range_lut);

XI_API__ XI_ERR_TYPE xiBilateralFilter_9x9_U8_lut64 (xi_tile const* src, xi_array const* dst, const XI_Q5_10* range_lut);
XI_API__ XI_ERR_TYPE xiBilateralFilter_9x9_S16_lut64(xi_tile const* src, xi_array const* dst, const XI_Q15* range_lut);

XI_API__ XI_ERR_TYPE xiGetBilateralFilterLUT64Ocv_U8(XI_Q5_10 *lut, float32_t range_sigma);
XI_API__ XI_ERR_TYPE xiGetBilateralFilter5x5LUTOcv_U8(int16_t *lut, float32_t space_sigma);
XI_API__ XI_ERR_TYPE xiGetBilateralFilter9x9LUTOcv_U8(int16_t *lut, float32_t space_sigma);
XI_API__ XI_ERR_TYPE xiGetBilateralFilterLUT64Ocv_S16(XI_Q15 *range_lut, float32_t range_sigma);
XI_API__ XI_ERR_TYPE xiBilateralFilterOcv_5x5_S16_lut64(xi_tile const* src, xi_array const* dst, const XI_Q5_10 *range_lut, const int16_t *gaussian_kernel);
XI_API__ XI_ERR_TYPE xiBilateralFilterOcv_5x5_U8_lut64(xi_tile const* src, xi_array const* dst, const XI_Q5_10 *range_lut, const int16_t *gaussian_kernel);
XI_API__ XI_ERR_TYPE xiBilateralFilterOcv_9x9_U8_lut64(xi_tile const* src, xi_array const* dst, const XI_Q5_10 *range_lut, const int16_t *gaussian_kernel);
XI_API__ XI_ERR_TYPE xiBilateralFilterOcv_9x9_S16_lut64(xi_tile const* src, xi_array const* dst, const XI_Q5_10 *range_lut, const int16_t *gaussian_kernel);
/* normalized box filter */
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_U8Oa (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_S16  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_S16Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiBoxFilter_7x7_U8(xi_tile const* src, xi_array const* dst);


XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_U8Oa (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_S16  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_S16Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiBoxFilter_U8   (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiBoxFilter_U8Oa (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiBoxFilter_S16  (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiBoxFilter_S16Oa(xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);


/* box filter */
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_U8U16   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_U8U16Oa (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_S16S32  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_3x3_S16S32Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_U8U16   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_U8U16Oa (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_S16S32  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiBoxFilter_5x5_S16S32Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiBoxFilter_U8U16   (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiBoxFilter_U8U16Oa (xi_tile const* src, xi_array const* dst, int32_t ksize);
XI_API__ XI_ERR_TYPE xiBoxFilter_S16S32  (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiBoxFilter_S16S32Oa(xi_tile const* src, xi_array const* dst, int32_t ksize);


/* erode (min filter) */
XI_API__ XI_ERR_TYPE xiErode_1x2_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x3_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x4_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x5_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x6_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x7_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x8_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_1x9_U8   (xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiErode_2x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_3x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_4x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_5x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_6x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_7x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_8x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_9x1_U8   (xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiErode_3x3_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_3x3_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_3x3_S16  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_3x3_S16Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiErode_5x5_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_5x5_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_5x5_S16  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErode_5x5_S16Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiErode_U8    (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiErode_NxM_U8(xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t kwidth, int32_t kheight);
XI_API__ XI_ERR_TYPE xiErode_S16   (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);

/* erode pattern*/
XI_API__ XI_ERR_TYPE xiErodePatternCross_3x3_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternCross_5x5_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternCross_7x7_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternCross_3x3_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternCross_5x5_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternCross_7x7_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternCross_9x9_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternDisk_5x5_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternDisk_5x5_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternDisk_7x7_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternDisk_7x7_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternDisk_9x9_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePatternDisk_9x9_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiErodePattern_3x3_U8(xi_tile const* src, xi_array const* dst, const uint8_t *mask);
XI_API__ XI_ERR_TYPE xiErodePattern_NxM_U8(xi_tile const* src, xi_array const* dst, const uint8_t * mask, int32_t kwidth, int32_t kheight);

/* dilate (max filter) */
XI_API__ XI_ERR_TYPE xiDilate_1x2_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x3_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x4_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x5_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x6_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x7_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x8_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_1x9_U8   (xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiDilate_2x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_3x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_4x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_5x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_6x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_7x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_8x1_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_9x1_U8   (xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiDilate_3x3_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_3x3_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_3x3_S16  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_3x3_S16Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiDilate_5x5_U8   (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_5x5_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_5x5_S16  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilate_5x5_S16Oa(xi_tile const* src, xi_array const* dst);

XI_API__ XI_ERR_TYPE xiDilate_U8    (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);
XI_API__ XI_ERR_TYPE xiDilate_NxM_U8(xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t kwidth, int32_t kheight);
XI_API__ XI_ERR_TYPE xiDilate_S16   (xi_tile const* src, xi_array const* dst, xi_array const* tmp, int32_t ksize);

/* dilate pattern*/
XI_API__ XI_ERR_TYPE xiDilatePatternCross_3x3_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternCross_5x5_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternCross_7x7_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternCross_3x3_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternCross_5x5_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternCross_7x7_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternCross_9x9_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternDisk_5x5_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternDisk_5x5_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternDisk_7x7_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternDisk_7x7_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternDisk_9x9_U8(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePatternDisk_9x9_U8Oa2(xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiDilatePattern_3x3_U8(xi_tile const* src, xi_array const* dst, const uint8_t *mask);
XI_API__ XI_ERR_TYPE xiDilatePattern_NxM_U8(xi_tile const* src, xi_array const* dst, const uint8_t * mask, int32_t kwidth, int32_t kheight);


/* non maxima suppression */
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression2D_3x3_U8   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression2D_3x3_U8Oa2(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression2D_3x3_S16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression2D_3x3_U16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression2D_3x3_S16Oa(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression2D_3x3_U16Oa(xi_tile const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiNonMaximaSuppressionAsym2D_3x3_U8   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppressionAsym2D_3x3_U8Oa2(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppressionAsym2D_3x3_S16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppressionAsym2D_3x3_S16Oa(xi_tile const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiNonMaximaSuppression3D_3x3x3_U8   (xi_tile const *prev, xi_tile const *curr, xi_tile const *next, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression3D_3x3x3_U8Oa2(xi_tile const *prev, xi_tile const *curr, xi_tile const *next, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression3D_3x3x3_S16  (xi_tile const *prev, xi_tile const *curr, xi_tile const *next, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNonMaximaSuppression3D_3x3x3_S16Oa(xi_tile const *prev, xi_tile const *curr, xi_tile const *next, xi_array const *dst);


/* integral image */
XI_API__ XI_ERR_TYPE xiIntegral_U8U16 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral_U8U32 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegralTopLeftZero_U8U32 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral_I16   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral_S16S32(xi_array const *src, xi_array const *dst);


/* integral image of squared values*/
XI_API__ XI_ERR_TYPE xiIntegralSqr_U8U32 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegralSqr_S16U32(xi_array const *src, xi_array const *dst);

/* OpenVX-style Integral Image */
XI_API__ XI_ERR_TYPE xiIntegralImage_U8U32(xi_array const *src, xi_array const *dst_left, xi_array const *dst_top, xi_array const *dst);


/* 45-degree rotated integral image */
XI_API__ XI_ERR_TYPE xiIntegral45_U8U16  (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_U8U16A (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_U8U32  (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_U8U32A (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_I16    (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_I16A   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_S16S32 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiIntegral45_S16S32A(xi_array const *src, xi_array const *dst);


/* Gaussian Blur */
XI_API__ XI_ERR_TYPE xiGetGaussianKernel(XI_Q15* kernel, int32_t ksize, float32_t sigma);
XI_API__ XI_ERR_TYPE xiGaussianBlur_3x3_U8     (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_R_3x3_U8   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_3x3_U8Oa2  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_R_3x3_U8Oa2(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_3x3_S16    (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_R_3x3_S16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_R_3x3_S16Oa(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_3x3_S16Oa  (xi_tile const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiGaussianBlur_5x5_U8   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_5x5_S16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_5x5_S16Oa(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_5x5_S16_high_precision  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_5x5_S16Oa_high_precision(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiGaussianBlur_9x9_U8(xi_tile const *src, xi_array *dst,xi_array const *tmp, xi_array const * xkernel,  xi_array const * ykernel);

/* Blur image and downsample it */
XI_API__ XI_ERR_TYPE xiPyrDown_3x3_U8   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_3x3_U8Oa (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_3x3_S16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_3x3_S16Oa(xi_tile const *src, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiPyrDown_U8    (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_R_U8  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_U8Oa  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_R_U8Oa(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_S16   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrDown_S16Oa (xi_tile const *src, xi_array const *dst);


/* Fused construction step for OpenVX Laplacian pyramid */
XI_API__ XI_ERR_TYPE xiVXLaplacianPyrDown_U8   (xi_tile const *src, xi_array const *dst, xi_array const *dst_next);
XI_API__ XI_ERR_TYPE xiVXLaplacianPyrDown_U8Oa2(xi_tile const *src, xi_array const *dst, xi_array const *dst_next);


/* Fused reconstruction step for OpenVX Laplacian pyramid */
/* dst = upsample(src + laplacian) */
XI_API__ XI_ERR_TYPE xiVXLaplacianReconstruct1_S16 (xi_array const *src, xi_array const *laplacian, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiVXLaplacianReconstruct1_S16A(xi_array const *src, xi_array const *laplacian, xi_array const *dst);
/* dst = src + upsample(laplacian) */
XI_API__ XI_ERR_TYPE xiVXLaplacianReconstruct2_S16 (xi_array const *src, xi_array const *laplacian, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiVXLaplacianReconstruct2_S16A(xi_array const *src, xi_array const *laplacian, xi_array const *dst);


/* Median Blur filtering */
XI_API__ XI_ERR_TYPE xiMedianBlur_3x3_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_3x3_U8Oa2(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_3x3_S16(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_3x3_S16Oa(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_5x5_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPatternCross_3x3_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPatternCross_5x5_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPatternCross_3x3_U8Oa2(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPatternCross_7x7_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPatternCross_9x9_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPatternDisk_5x5_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlurPattern_3x3_U8(xi_tile const *src, xi_array const *dst, const uint8_t* mask);
XI_API__ XI_ERR_TYPE xiMedianBlurPattern_MxN_U8(xi_tile const *src, xi_array const *dst, const uint8_t* mask, int32_t kwidth, int32_t kheight);

#define xiMedianBlur_2x1_U8 xiErode_2x1_U8
XI_API__ XI_ERR_TYPE xiMedianBlur_3x1_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_4x1_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_5x1_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_6x1_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_7x1_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_8x1_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_9x1_U8(xi_tile const *src, xi_array const *dst);


#define xiMedianBlur_1x2_U8 xiErode_1x2_U8
XI_API__ XI_ERR_TYPE xiMedianBlur_1x3_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_1x4_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_1x5_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_1x6_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_1x7_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_1x8_U8(xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMedianBlur_1x9_U8(xi_tile const *src, xi_array const *dst);


/* Upsample image and blur it */
XI_API__ XI_ERR_TYPE xiPyrUp_U8   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrUp_S16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiPyrUp_S16Oa(xi_tile const *src, xi_array const *dst);


/* Upsample2x */
XI_API__ XI_ERR_TYPE xiUpsample2XNearest_I8  (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiUpsample2XNearest_I8A2(xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiUpsample2XNearest_I16 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiUpsample2XNearest_I16Oa(xi_array const *src, xi_array const *dst);



/* Generates distribution from an image */
XI_API__ XI_ERR_TYPE xiCalcHist_U8U16(xi_array const* src, xi_array const* histogram /*inout*/, xi_array const* tmp);
XI_API__ XI_ERR_TYPE xiCalcHist_U8U32(xi_array const* src, xi_array const* histogram /*inout*/, xi_array const* tmp);


/* Converts histogram into lookup with equalization */
XI_API__ XI_ERR_TYPE xiEqualizeHist_U16U8(xi_array const* histogram, xi_array const* lut);
XI_API__ XI_ERR_TYPE xiEqualizeHist_U32U8(xi_array const* histogram, xi_array const* lut);


/* Reduces number of bins in distribution */
XI_API__ XI_ERR_TYPE xiShrinkHist_U32(xi_array const *hist_in, xi_array const *hist_out, int32_t offset_in, int32_t range_in);


/* Unpack IYUV to YUV4 BT709 convert functions */
XI_API__ XI_ERR_TYPE xiCvtColor_UnpackUV_U8  (xi_array const* uv, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_UnpackUV_U8A2(xi_array const* uv, xi_array const* u, xi_array const* v);


/* RGB to Gray convert functions */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2Gray  (xi_array const *r, xi_array const *g, xi_array const *b, xi_array const *y);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGB2Gray(xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y);
XI_API__ XI_ERR_TYPE xiCvtColor_S16_RGB2Gray (xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y);
XI_API__ XI_ERR_TYPE xiCvtColor_S16A_RGB2Gray(xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y);

/* RGB to/from RGBX conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2RGBX  (xi_array const* rgb, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGB2RGBX(xi_array const* rgb, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGBX2RGB  (xi_array const* rgbx, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGBX2RGB(xi_array const* rgbx, xi_array const* rgb);


/* RGB and RGBX to YUV444 BT709 conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2YUV_BT709   (xi_array const* rgb,  xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGB2YUV_BT709 (xi_array const* rgb,  xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGBX2YUV_BT709  (xi_array const* rgbx, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGBX2YUV_BT709(xi_array const* rgbx, xi_array const* y, xi_array const* u, xi_array const* v);


/* RGB and RGBX to/from YUV422 BT709 conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_422_UYVY_BT709  (xi_array const* uyvy, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGB_422_UYVY_BT709(xi_array const* uyvy, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_422_YUYV_BT709  (xi_array const* yuyv, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGB_422_YUYV_BT709(xi_array const* yuyv, xi_array const* rgb);

XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGBX_422_UYVY_BT709  (xi_array const* uyvy, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGBX_422_UYVY_BT709(xi_array const* uyvy, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGBX_422_YUYV_BT709  (xi_array const* yuyv, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGBX_422_YUYV_BT709(xi_array const* yuyv, xi_array const* rgbx);

/* RGB and RGBX to/from YUV420 BT709 conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2YUV_420_BT709   (xi_array const* rgb, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGB2YUV_420_BT709 (xi_array const* rgb, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGBX2YUV_420_BT709  (xi_array const* rgbx, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGBX2YUV_420_BT709(xi_array const* rgbx, xi_array const* y, xi_array const* u, xi_array const* v);

XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_420_BT709   (xi_array const* y, xi_array const* u, xi_array const* v, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGB_420_BT709 (xi_array const* y, xi_array const* u, xi_array const* v, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGBX_420_BT709  (xi_array const* y, xi_array const* u, xi_array const* v, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGBX_420_BT709(xi_array const* y, xi_array const* u, xi_array const* v, xi_array const* rgbx);

XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2YUV_420_NV12_BT709   (xi_array const* rgb, xi_array const* y, xi_array const* uv);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGB2YUV_420_NV12_BT709 (xi_array const* rgb, xi_array const* y, xi_array const* uv);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGBX2YUV_420_NV12_BT709  (xi_array const* rgbx, xi_array const* y, xi_array const* uv);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGBX2YUV_420_NV12_BT709(xi_array const* rgbx, xi_array const* y, xi_array const* uv);

XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_420_NV12_BT709   (xi_array const* y, xi_array const* uv, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGB_420_NV12_BT709 (xi_array const* y, xi_array const* uv, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGBX_420_NV12_BT709  (xi_array const* y, xi_array const* uv, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGBX_420_NV12_BT709(xi_array const* y, xi_array const* uv, xi_array const* rgbx);

XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_420_NV21_BT709   (xi_array const* y, xi_array const* uv, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGB_420_NV21_BT709 (xi_array const* y, xi_array const* uv, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGBX_420_NV21_BT709  (xi_array const* y, xi_array const* uv, xi_array const* rgbx);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUV2RGBX_420_NV21_BT709(xi_array const* y, xi_array const* uv, xi_array const* rgbx);

/* RGB to/from YUV420 BT601 conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_420_NV12_BT601(xi_array const* y, xi_array const* uv, xi_array const* rgb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2YUV_420_NV21_BT601(xi_array const* rgb, xi_array const* y, xi_array const* uv);

/* YUV422 to YUV420 conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUYV_NV12  (xi_array const* yuyv, xi_array const* y, xi_array const* uv);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUYV_NV12(xi_array const* yuyv, xi_array const* y, xi_array const* uv);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_UYVY_NV12  (xi_array const* uyvy, xi_array const* y, xi_array const* uv);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_UYVY_NV12(xi_array const* uyvy, xi_array const* y, xi_array const* uv);

XI_API__ XI_ERR_TYPE xiCvtColor_U8_YUYV_IYUV  (xi_array const* yuyv, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_YUYV_IYUV(xi_array const* yuyv, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8_UYVY_IYUV  (xi_array const* uyvy, xi_array const* y, xi_array const* u, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_UYVY_IYUV(xi_array const* uyvy, xi_array const* y, xi_array const* u, xi_array const* v);


/* RGB to YCrCb conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2YCrCb  (xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y, xi_array const * cr, xi_array const * cb);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A2_RGB2YCrCb(xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y, xi_array const * cr, xi_array const * cb);
XI_API__ XI_ERR_TYPE xiCvtColor_S16_RGB2YCrCb (xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y, xi_array const * cr, xi_array const * cb);
XI_API__ XI_ERR_TYPE xiCvtColor_S16A_RGB2YCrCb(xi_array const * r, xi_array const * g, xi_array const * b, xi_array const * y, xi_array const * cr, xi_array const * cb);


/* YCrCb to RGB conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_YCrCb2RGB  (xi_array const * y, xi_array const * cr, xi_array const * cb, xi_array const * r, xi_array const * g, xi_array const * b);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A_YCrCb2RGB (xi_array const * y, xi_array const * cr, xi_array const * cb, xi_array const * r, xi_array const * g, xi_array const * b);
XI_API__ XI_ERR_TYPE xiCvtColor_S16_YCrCb2RGB (xi_array const * y, xi_array const * cr, xi_array const * cb, xi_array const * r, xi_array const * g, xi_array const * b);
XI_API__ XI_ERR_TYPE xiCvtColor_S16A_YCrCb2RGB(xi_array const * y, xi_array const * cr, xi_array const * cb, xi_array const * r, xi_array const * g, xi_array const * b);


/* RGB to HSV conversion */
XI_API__ XI_ERR_TYPE xiCvtColor_U8_RGB2HSV  (xi_array const* r, xi_array const* g, xi_array const* b, xi_array const* h, xi_array const* s, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_U8A_RGB2HSV (xi_array const* r, xi_array const* g, xi_array const* b, xi_array const* h, xi_array const* s, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_S16_RGB2HSV (xi_array const* r, xi_array const* g, xi_array const* b, xi_array const* h, xi_array const* s, xi_array const* v);
XI_API__ XI_ERR_TYPE xiCvtColor_S16A_RGB2HSV(xi_array const* r, xi_array const* g, xi_array const* b, xi_array const* h, xi_array const* s, xi_array const* v);


/* NCC */
XI_API__ XI_ERR_TYPE xiNCC_U8Q16(xi_array const *src, xi_array const *templ, xi_array const * dst);

/* ZNCC */
XI_API__ XI_ERR_TYPE xiCompareCcoeffNorm_U8Q15	(xi_array const *src, xi_array const *templ, xi_array const *temptempl, xi_array const *tempsrc, xi_array const *dst);

/* Hamming */
XI_API__ XI_ERR_TYPE xiCompareHamming_U8U16(xi_array const *src, xi_array const *templ, xi_array const *dst);

/* L1 */
XI_API__ XI_ERR_TYPE xiCompareL1_U8U16(xi_array const *src, xi_array const *templ, xi_array const *dst);

/* L2 */
XI_API__ XI_ERR_TYPE xiCompareL2_U8U16(xi_array const *src, xi_array const *templ, xi_array const *dst);

/*Cross correlation*/
XI_API__ XI_ERR_TYPE xiCompareCcorr_U8U16(xi_array const *src, xi_array const *templ, xi_array const *dst);

/* L2 Norm*/
XI_API__ XI_ERR_TYPE xiCompareL2Norm_U8Q16(xi_array const *src, xi_array const *templ, xi_array const *dst);

/* Cross correlation Norm*/
XI_API__ XI_ERR_TYPE xiCompareCcorrNorm_U8Q16(xi_array const *src, xi_array const *templ, xi_array const *tempsrcsqr, xi_array const *temptemplsqr, xi_array const *dst);

/* SQDiff */
XI_API__ XI_ERR_TYPE xiSQDiff_U8U16(xi_array const *src, xi_array const *templ, xi_array const *dst);


/* Census transform */
XI_API__ XI_ERR_TYPE xiCensusTransform_U8     (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiCensusTransform_U8Oa2  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiCensusTransform_S16U8  (xi_tile const* src, xi_array const* dst);
XI_API__ XI_ERR_TYPE xiCensusTransform_S16U8Oa(xi_tile const* src, xi_array const* dst);


/* Modified census transform (MCT) */
XI_API__ XI_ERR_TYPE xiMCT_U8U16   (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMCT_U8U16Oa (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMCT_S16U16  (xi_tile const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMCT_S16U16Oa(xi_tile const *src, xi_array const *dst);


/* Revised modified census transform (RMCT) */
XI_API__ XI_ERR_TYPE xiRMCT_U8U16   (xi_tile const *src, xi_array const *dst, int32_t r);
XI_API__ XI_ERR_TYPE xiRMCT_U8U16Oa (xi_tile const *src, xi_array const *dst, int32_t r);
XI_API__ XI_ERR_TYPE xiRMCT_S16U16  (xi_tile const *src, xi_array const *dst, int32_t r);
XI_API__ XI_ERR_TYPE xiRMCT_S16U16Oa(xi_tile const *src, xi_array const *dst, int32_t r);

/* Perspective transform */
XI_API__ XI_ERR_TYPE xiPreparePerspective(const xi_perspective* perspective, xi_perspective_fpt* perspective_fpt, xi_bool inverse);
XI_API__ XI_ERR_TYPE xiProjectRectPerspective(const xi_perspective_fpt* perspective, xi_point pos, xi_size size, xi_point* projected_pos, xi_size* projected_size);

XI_API__ XI_ERR_TYPE xiWarpPerspective_U8_Q13_18  (xi_tile const *src, xi_tile const *dst, const xi_perspective_fpt* perspective);
XI_API__ XI_ERR_TYPE xiWarpPerspective_U8Oa_Q13_18(xi_tile const *src, xi_tile const *dst, const xi_perspective_fpt* perspective);

XI_API__ XI_ERR_TYPE xiWarpPerspective_S16_Q13_18  (xi_tile const *src, xi_tile const *dst, const xi_perspective_fpt* perspective);

XI_API__ XI_ERR_TYPE xiWarpPerspective_S16Oa_Q13_18(xi_tile const *src, xi_tile const *dst, const xi_perspective_fpt* perspective);


XI_API__ XI_ERR_TYPE xiWarpPerspectiveNearest_I8_Q13_18 (xi_tile const *src, xi_tile const *dst, const xi_perspective_fpt* perspective);
XI_API__ XI_ERR_TYPE xiWarpPerspectiveNearest_I16_Q13_18(xi_tile const *src, xi_tile const *dst, const xi_perspective_fpt* perspective);


/* Applies generic geometric transformation */
XI_API__ XI_ERR_TYPE xiRemapNearest_I8(xi_tile const *src, xi_array const *dst, xi_array const *remap_int);
XI_API__ XI_ERR_TYPE xiRemapNearest_I16(xi_tile const *src, xi_array const *dst, xi_array const *remap_int);

XI_API__ XI_ERR_TYPE xiRemapBilinear_U8(xi_tile const *src, xi_array const *dst, xi_array const *remap_int, xi_array const *remap_frac);
XI_API__ XI_ERR_TYPE xiRemapBilinear_S16(xi_tile const *src, xi_array const *dst, xi_array const *remap_int, xi_array const *remap_frac);


/* Spatial moments of raster image: M00, M01, M10, M11, M20, M02 */
XI_API__ XI_ERR_TYPE xiMoments_U8  (xi_array const *src, xi_moments* moments);
XI_API__ XI_ERR_TYPE xiMoments_U8A (xi_array const *src, xi_moments* moments);
XI_API__ XI_ERR_TYPE xiMoments_S16 (xi_array const *src, xi_moments* moments);
XI_API__ XI_ERR_TYPE xiMoments_S16A(xi_array const *src, xi_moments* moments);


/* Connection component labeling functions */
XI_API__ XI_ERR_TYPE xiConnectedComponents4_I8U16 (xi_array const* src, xi_array const* dst, xi_array const* buf);
XI_API__ XI_ERR_TYPE xiConnectedComponents4_I8U16A(xi_array const* src, xi_array const* dst, xi_array const* buf);

XI_API__ XI_ERR_TYPE xiConnectedComponents8_I8U16 (xi_array const* src, xi_array const* dst, xi_array const* buf);
XI_API__ XI_ERR_TYPE xiConnectedComponents8_I8U16A(xi_array const* src, xi_array const* dst, xi_array const* buf);

XI_API__ XI_ERR_TYPE xiConnectedComponents_ocv_FoldLut(xi_tile const *LUT, int32_t max_label);
XI_API__ XI_ERR_TYPE xiConnectedComponents_ocv_I8U16_applyLUT(xi_array const *src, xi_array const *dst, xi_tile const *LUT, int32_t max_label);
XI_API__ XI_ERR_TYPE xiConnectedComponents4_ocv_I8U16(xi_array const *src, xi_tile const *dst, xi_tile const *dststart, xi_tile const *buf, uint32_t *pmax_label);
XI_API__ XI_ERR_TYPE xiConnectedComponents8_ocv_I8U16(xi_array const *src, xi_tile const *dst, xi_tile const *dststart, xi_tile const *buf, uint32_t *pmax_label);
/* Ellipse fitting */
#define XI_FIT_MODE_ACCURATE    0
#define XI_FIT_MODE_APPROXIMATE 1

XI_API__ XI_ERR_TYPE xiFitEllipse_U8(xi_array const* ptx, xi_array const* pty, xi_rotated_rect_f* ellipse, int32_t mode XI_DEFAULT(XI_FIT_MODE_ACCURATE));


/* Adaptive threshold */
XI_API__ XI_ERR_TYPE xiAdaptiveThreshold_3x3_U8   (xi_tile const *src, xi_array *dst, uint8_t maxval XI_DEFAULT(255), XI_Q15_16 c XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiAdaptiveThreshold_3x3_S16U8(xi_tile const *src, xi_array *dst, uint8_t maxval XI_DEFAULT(255), int32_t c XI_DEFAULT(0));

XI_API__ XI_ERR_TYPE xiAdaptiveThreshold_5x5_U8   (xi_tile const *src, xi_array *dst, uint8_t maxval XI_DEFAULT(255), XI_Q15_16 c XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiAdaptiveThreshold_5x5_S16U8(xi_tile const *src, xi_array *dst, uint8_t maxval XI_DEFAULT(255), int32_t c XI_DEFAULT(0));

XI_API__ XI_ERR_TYPE xiAdaptiveThreshold_U8   (xi_tile const *src, xi_array *dst, xi_array const *tmp, int32_t ksize, uint8_t maxval XI_DEFAULT(255), XI_Q15_16 c XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiAdaptiveThreshold_S16U8(xi_tile const *src, xi_array *dst, xi_array const *tmp, int32_t ksize, uint8_t maxval XI_DEFAULT(255), int32_t c XI_DEFAULT(0));


/* Applies the standard Hough transform to an image tile */
XI_API__ XI_ERR_TYPE xiPrepareHoughLines(xi_size size_img, xi_size size_map, xi_array *buff);
XI_API__ XI_ERR_TYPE xiHoughLinesTransform_U16(xi_array const *locations, xi_tile const *response_map /*inout*/, xi_array const *buff);
XI_API__ XI_ERR_TYPE xiHoughLinesExtract_U16(xi_tile const *response_map, int32_t threshold, xi_array *lines, int32_t* count, xi_array const *buff, xi_point *nextstart_loc);
XI_API__ XI_ERR_TYPE xiHoughLinesExtractNext_U16(xi_tile const *response_map, xi_point start_loc, int32_t threshold, xi_array *lines, int32_t* count, xi_array const *buff, xi_point *nextstart_loc);


/* Hough circles transform */
XI_API__ XI_ERR_TYPE xiHoughCirclesGetEdgePoints_U8S16S16(xi_tile const *src_canny, xi_array const *src_sobel_dx, xi_array const *src_sobel_dy, xi_array *edge, xi_array *gradient,int32_t max_edgepoints,  int32_t* count);
XI_API__ XI_ERR_TYPE xiHoughCirclesGetNextEdgePoints_U8S16S16(xi_tile const *src_canny, xi_array const *src_sobel_dx, xi_array const *src_sobel_dy, xi_point start_loc, xi_array *edge, xi_array *gradient, int32_t max_edgepoints, int32_t* count);
XI_API__ XI_ERR_TYPE xiHoughCirclesTransform_U16(xi_array const *edge, xi_array const *gradient, int32_t count, xi_tile const *response_map, int32_t min_radius, int32_t max_radius);
XI_API__ XI_ERR_TYPE xiHoughCirclesFindRadius(xi_array const *edge, xi_point center, int32_t* radius, xi_array const *tmp, int32_t threshold, int32_t min_radius, int32_t max_radius);

/*Standard LBP*/
XI_API__ XI_ERR_TYPE xiLBP_3x3_U8 (xi_tile const *src, xi_tile const *dst);
XI_API__ XI_ERR_TYPE xiLBP_5x5_U8 (xi_tile const *src, xi_tile const *dst);

/*Modified LBP*/
XI_API__ XI_ERR_TYPE xiMLBP_3x3_U8 (xi_tile const *src, xi_tile const *dst);
XI_API__ XI_ERR_TYPE xiMLBP_5x5_U8 (xi_tile const *src, xi_tile const *dst);

/*Uniform LBP*/
XI_API__ XI_ERR_TYPE xiULBP_3x3_U8 (xi_tile const *src, xi_tile const *dst);
XI_API__ XI_ERR_TYPE xiULBP_5x5_U8 (xi_tile const *src, xi_tile const *dst);


/* Guided filter */
XI_API__ XI_ERR_TYPE xiGuidedFilter_3x3_U8(xi_tile const* guide, xi_tile const* src, xi_array const* dst, xi_array const* tmp, double64_t eps);

/* Circle filter */
XI_API__ XI_ERR_TYPE xiCircleFilter_U8(xi_tile const* src, xi_array const* dst, xi_array const* radius, xi_array const* tmp, xi_array const *lut_mask);
XI_API__ XI_ERR_TYPE xiCircleFilter_U16_U8(xi_tile const* src, xi_array const* dst, xi_tile const* weight, xi_array const* radius, xi_array const* tmp, xi_array const *lut_mask);
XI_API__ XI_ERR_TYPE xiCircleFilterLUT_U32_init(xi_array const *lut);

/* resize lancoz*/
XI_API__ XI_ERR_TYPE xiResizeLancozLUT_S16_init(xi_array const *lut);
XI_API__ XI_ERR_TYPE xiResizeLancoz_U8_Q11_20(xi_tile const *src, xi_tile const *dst, XI_Q11_20 xscale, XI_Q11_20 yscale, xi_array const *lut_lancoz);

/* DCT-IDCT Transform */
XI_API__ XI_ERR_TYPE xiInitCoeffTileIDCT(xi_tile const* coeff);
XI_API__ XI_ERR_TYPE xiInitCoeffTileDCT (xi_tile const* coeff);
XI_API__ XI_ERR_TYPE xiDctIdct_Normalized_8x8_S16(xi_tile const* src, xi_tile const* dst, xi_tile const* normCoeff, xi_tile const* coeff);
XI_API__ XI_ERR_TYPE xiDctIdct_8x8_S16(xi_tile const* src, xi_tile const* dst, xi_tile const* coeff);
XI_API__ XI_ERR_TYPE xiDctIdct_PackedNormalized_8x8_S16(xi_tile const* src, xi_tile const* dst, xi_tile const* coeff, int32_t *norm);
XI_API__ XI_ERR_TYPE xiDctIdct_Packed_8x8_S16(xi_tile const* src, xi_tile const* dst, xi_tile const* coeff);

XI_API__ XI_ERR_TYPE xiGetQuadrangleSubPix_U8_Q13_18 (xi_tile const *src, xi_tile const *dst, const xi_affine_fpt* affine);
XI_API__ XI_ERR_TYPE xiMinAreaRect_Init(xi_array const *atan_lut, xi_array const *mag_lutvalt, xi_array const *mag_lutdifft);
XI_API__ XI_ERR_TYPE xiMinAreaRectS16(xi_point* points, xi_rotated_rect_f* dst, xi_array const *tmp, int32_t total_points, xi_array const* atan_lut, xi_array const* mag_lutvalt, xi_array const* mag_lutdifft);

XI_API__ XI_ERR_TYPE xiGetNonLocalMeansLUTL1_U8(int16_t* lut, float range_sigma, float32_t almost_dist2actual_dist_multiplier, int32_t almost_max_dist);
XI_API__ XI_ERR_TYPE xiGetNonLocalMeansLUTL2_U8(int16_t* lut, float range_sigma, float32_t almost_dist2actual_dist_multiplier, int32_t almost_max_dist);
XI_API__ XI_ERR_TYPE xiNonLocalMeansL1_MxN_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);
XI_API__ XI_ERR_TYPE xiNonLocalMeansL1_7x5_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);
XI_API__ XI_ERR_TYPE xiNonLocalMeansL1_Mx5_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL1_Mx3_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL1_Mx7_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL2_MxN_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL2_Mx5_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL2_Mx3_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL2_Mx7_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

XI_API__ XI_ERR_TYPE xiNonLocalMeansL1_5x7_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);
XI_API__ XI_ERR_TYPE xiNonLocalMeansL2_5x7_U8(const xi_pTile src, const xi_pTile dst, const xi_pTile tmp, const int16_t* weights_lut, int32_t template_window_size, int32_t search_window_size, int32_t lut_size, int32_t bin_shift);

#endif
