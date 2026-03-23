/*
 * Copyright (c) 2014-2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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

#ifndef XI_FEATURES2D_API_H__
#define XI_FEATURES2D_API_H__


#include "xi_core_api.h"


/* BRIEF descriptor */
XI_API__ XI_ERR_TYPE xiBRIEF_48x48_init(xi_array const *pattern);

XI_API__ XI_ERR_TYPE xiBRIEF16_48x48_S16U8_3(xi_tile const *src, xi_point keypoint, uint8_t* descriptor, xi_array const *pattern);
XI_API__ XI_ERR_TYPE xiBRIEF16_48x48_U16U8_3(xi_tile const *src, xi_point keypoint, uint8_t* descriptor, xi_array const *pattern);

XI_API__ XI_ERR_TYPE xiBRIEF32_48x48_S16U8_3(xi_tile const *src, xi_point keypoint, uint8_t* descriptor, xi_array const *pattern);
XI_API__ XI_ERR_TYPE xiBRIEF32_48x48_U16U8_3(xi_tile const *src, xi_point keypoint, uint8_t* descriptor, xi_array const *pattern);

XI_API__ XI_ERR_TYPE xiBRIEF64_48x48_S16U8_3(xi_tile const *src, xi_point keypoint, uint8_t* descriptor, xi_array const *pattern);
XI_API__ XI_ERR_TYPE xiBRIEF64_48x48_U16U8_3(xi_tile const *src, xi_point keypoint, uint8_t* descriptor, xi_array const *pattern);


XI_API__ XI_ERR_TYPE xiBRIEF16_48x48_S16U8_2(xi_tile const *src, xi_point keypoint, uint8_t* descriptor);
XI_API__ XI_ERR_TYPE xiBRIEF16_48x48_U16U8_2(xi_tile const *src, xi_point keypoint, uint8_t* descriptor);

XI_API__ XI_ERR_TYPE xiBRIEF32_48x48_S16U8_2(xi_tile const *src, xi_point keypoint, uint8_t* descriptor);
XI_API__ XI_ERR_TYPE xiBRIEF32_48x48_U16U8_2(xi_tile const *src, xi_point keypoint, uint8_t* descriptor);

XI_API__ XI_ERR_TYPE xiBRIEF64_48x48_S16U8_2(xi_tile const *src, xi_point keypoint, uint8_t* descriptor);
XI_API__ XI_ERR_TYPE xiBRIEF64_48x48_U16U8_2(xi_tile const *src, xi_point keypoint, uint8_t* descriptor);


/* Harris corner detector */
XI_API__ XI_ERR_TYPE xiCornerHarris_3x3_3x3_U8S16(xi_tile const * src, xi_array const * dst, xi_array const * tmp, XI_Q15 k_sqrt XI_DEFAULT(6554));
XI_API__ XI_ERR_TYPE xiCornerHarris_3x3_5x5_U8S16(xi_tile const * src, xi_array const * dst, xi_array const * tmp, XI_Q15 k_sqrt XI_DEFAULT(6554));
XI_API__ XI_ERR_TYPE xiCornerHarris_U8S32(xi_tile const * src, xi_array const * dst, xi_array const * tmp, int32_t block_size, int32_t ksize, XI_Q31 k_sqrt XI_DEFAULT(429496736));
XI_API__ XI_ERR_TYPE xiCornerHarris_S16S32  (xi_tile const * src, xi_array const * dst, xi_array const * tmp, int32_t block_size, int32_t ksize, XI_Q31 k_sqrt XI_DEFAULT(429496736));

XI_API__ XI_ERR_TYPE xiCornerHarrisNonMaxima(xi_pArray src_p /*inout*/, xi_pArray src_v /*inout*/, int32_t min_dist);


/* Shi-Tomasi corner detector */
XI_API__ XI_ERR_TYPE xiCornerShiTomasi_3x3_3x3_U8S16(xi_tile const * src, xi_array const * dst, xi_array const * tmp);
XI_API__ XI_ERR_TYPE xiCornerShiTomasi_3x3_5x5_U8S16(xi_tile const * src, xi_array const * dst, xi_array const * tmp);
XI_API__ XI_ERR_TYPE xiCornerShiTomasi_U8S32(xi_tile const * src, xi_array const * dst, xi_array const * tmp, int32_t block_size, int32_t ksize);
XI_API__ XI_ERR_TYPE xiCornerShiTomasi_S16S32(xi_tile const * src, xi_array const * dst, xi_array const * tmp, int32_t block_size, int32_t ksize);

/* FAST corner detector */
XI_API__ XI_ERR_TYPE xiFAST_U8        (xi_tile const *src, xi_array const *score, int32_t threshold);
XI_API__ XI_ERR_TYPE xiFAST_U8MSOa2   (xi_tile const * src, xi_array const * score, int32_t threshold);
XI_API__ XI_ERR_TYPE xiFAST_S16U16    (xi_tile const * src, xi_array const * score, int32_t threshold);
XI_API__ XI_ERR_TYPE xiFAST_S16U16MSOa(xi_tile const * src, xi_array const * score, int32_t threshold);

XI_API__ XI_ERR_TYPE xiFAST2_U8        (xi_tile const *src, xi_array const *score, int32_t threshold, xi_array const *tmp);
XI_API__ XI_ERR_TYPE xiFAST2_S16U16    (xi_tile const * src, xi_array const *score, int32_t threshold, xi_array const *tmp);


/* extract keypoints */
XI_API__ XI_ERR_TYPE xiExtractKeypoints_U8 (xi_tile const *responce_map, xi_array *keypoints, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractKeypoints_U8A(xi_tile const *responce_map, xi_array *keypoints, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractNextKeypoints_U8 (xi_tile const *responce_map, xi_point32 start_loc, xi_array *keypoints, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractNextKeypoints_U8A(xi_tile const *responce_map, xi_point32 start_loc, xi_array *keypoints, int32_t* count);


/* For each line of query tile searches nearest neighbour(s) among lines of train */
XI_API__ XI_ERR_TYPE xiKnnSearch1_L1_U8     (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);
XI_API__ XI_ERR_TYPE xiKnnSearch1_L2S_U8    (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);
XI_API__ XI_ERR_TYPE xiKnnSearch1_Hamming_U8(xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);

XI_API__ XI_ERR_TYPE xiKnnSearch1_L1_S16    (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);
XI_API__ XI_ERR_TYPE xiKnnSearch1_L2S_S16   (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);

XI_API__ XI_ERR_TYPE xiKnnSearch2_L1_U8     (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);
XI_API__ XI_ERR_TYPE xiKnnSearch2_L2S_U8    (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);
XI_API__ XI_ERR_TYPE xiKnnSearch2_Hamming_U8(xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);

XI_API__ XI_ERR_TYPE xiKnnSearch2_L1_S16    (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);
XI_API__ XI_ERR_TYPE xiKnnSearch2_L2S_S16   (xi_array const *query, xi_array const *train, xi_array const *matches, xi_array const *distance);


/* extract points */
XI_API__ XI_ERR_TYPE xiExtractPoints_U8(xi_tile const *responce_map, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractPoints_S8(xi_tile const *responce_map, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);

XI_API__ XI_ERR_TYPE xiExtractPoints_U16(xi_tile const *responce_map, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractPoints_S16(xi_tile const *responce_map, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractPoints_S32(xi_tile const *responce_map, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractNextPoints_S32(xi_tile const * src, xi_point start_loc, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractNextPoints_U16(xi_tile const * src, xi_point start_loc, int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);
XI_API__ XI_ERR_TYPE xiExtractNextPoints_S16(xi_tile const * src, xi_point start_loc,   int32_t threshold, xi_pArray points, xi_pArray weight, int32_t* count);

#endif  //XI_FEATURES2D_API_H__
