/*
 * Copyright (c) 2015 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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
 
 
#ifndef XI_OBJDETECT_API_H__
#define XI_OBJDETECT_API_H__

#include "xi_core_api.h"

/* RANSAC */
XI_API__ XI_ERR_TYPE xiRANSAC_line(xi_array const* data, uint32_t model_inliers, uint32_t dist_threshold, uint32_t max_iters, uint32_t term_threshold, int32_t *a, int32_t *b, int32_t *c, int32_t seed);
XI_API__ XI_ERR_TYPE xiRANSAC_parabola(xi_array const* data, uint32_t model_inliers, uint32_t dist_threshold, uint32_t max_iters, uint32_t term_threshold, int32_t *a, int32_t *b, int32_t *c, int32_t seed);
XI_API__ XI_ERR_TYPE xiRANSAC_affine(xi_array const* data_from, xi_array const* data_to,
                                     uint32_t model_inliers, uint32_t dist_threshold, uint32_t max_iters,
                                     uint32_t term_threshold_mme, xi_affine_fpt* model, int32_t seed);


/* Haar */
XI_API__ XI_ERR_TYPE xiHaarPrepareCascade(int32_t integral_stride, int16_t *cascade);
XI_API__ XI_ERR_TYPE xiHaarStump_U16U8(xi_array const* integral_image, xi_array const* stdDev, int16_t* cascade, xi_array const* detect_map /*inout*/, int32_t xstep, int32_t ystep, xi_size window, int32_t numStages, int32_t *pskipSum);


/* HOG Histogram */
XI_API__ XI_ERR_TYPE xiHOGBinPlanes_S16(xi_array const* src_mag, xi_array const* src_ang_Q3_12, xi_pArray* dst /*inout*/, int32_t nbins);
XI_API__ XI_ERR_TYPE xiHOGBinPlanes_S16A(xi_array const* src_mag, xi_array const* src_ang_Q3_12, xi_pArray* dst /*inout*/, int32_t nbins);
XI_API__ XI_ERR_TYPE xiHOGGradient_U8S16(xi_tile const* src, xi_array const* dst_dx, xi_array const* dst_dy);
XI_API__ XI_ERR_TYPE xiHOGWeighted2_S16U32_Q16_15(xi_tile const* src_mag, xi_array const* src_ang_Q3_12, xi_array const* weight_Q15, xi_array const* hist /*inout*/, xi_point pt, xi_size cellSize, int32_t nbins, xi_array* tmp /*inout*/);
XI_API__ XI_ERR_TYPE xiHOGNormalize_U32U16_Q15(xi_array const* src, xi_array const* dst, int32_t count);


/* SVM */
XI_API__ XI_ERR_TYPE xiSVMPredict_S16(xi_array const* sample, xi_array const* support_vectors, xi_array* result);

#endif
