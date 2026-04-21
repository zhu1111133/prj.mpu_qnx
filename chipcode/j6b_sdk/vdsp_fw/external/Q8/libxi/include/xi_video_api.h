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


#ifndef XI_VIDEO_API_H__
#define XI_VIDEO_API_H__

#include "xi_core_api.h"


/* Accumulate functions */
XI_API__ XI_ERR_TYPE xiAccumulate_U8U16 (xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulate_U8U16A(xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulate_I16   (xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulate_I16A  (xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);


/* Accumulate Weighted functions */
XI_API__ XI_ERR_TYPE xiAccumulateWeighted_U8  (xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateWeighted_U8A2(xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateWeighted_S16 (xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateWeighted_S16A(xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha, xi_array const* msk);


/* AccumulateWeightedImage functions */
XI_API__ XI_ERR_TYPE xiAccumulateWeightedImage_U8  (xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha);
XI_API__ XI_ERR_TYPE xiAccumulateWeightedImage_U8A2(xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha);
XI_API__ XI_ERR_TYPE xiAccumulateWeightedImage_S16 (xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha);
XI_API__ XI_ERR_TYPE xiAccumulateWeightedImage_S16A(xi_array const* src, xi_array const* dst /*inout*/, XI_Q15 alpha);


/* AccumulateSquare functions */
XI_API__ XI_ERR_TYPE xiAccumulateSquare_U8U16 (xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateSquare_U8U16A(xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateSquare_I16   (xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateSquare_I16A  (xi_array const* src, xi_array const* dst /*inout*/, xi_array const* msk);


/* AccumulateSquareImage functions */
XI_API__ XI_ERR_TYPE xiAccumulateSquareImage_S_U8S16  (xi_array const* src, xi_array const* dst /*inout*/, int32_t shift);
XI_API__ XI_ERR_TYPE xiAccumulateSquareImage_S_U8S16A (xi_array const* src, xi_array const* dst /*inout*/, int32_t shift);
XI_API__ XI_ERR_TYPE xiAccumulateSquareImage_S_S16S32 (xi_array const* src, xi_array const* dst /*inout*/, int32_t shift);
XI_API__ XI_ERR_TYPE xiAccumulateSquareImage_S_S16S32A(xi_array const* src, xi_array const* dst /*inout*/, int32_t shift);


/* AccumulateProduct functions */
XI_API__ XI_ERR_TYPE xiAccumulateProduct_U8S16 (xi_array const* src1, xi_array const* src2, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateProduct_U8S16A(xi_array const* src1, xi_array const* src2, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateProduct_I16   (xi_array const* src1, xi_array const* src2, xi_array const* dst /*inout*/, xi_array const* msk);
XI_API__ XI_ERR_TYPE xiAccumulateProduct_I16A  (xi_array const* src1, xi_array const* src2, xi_array const* dst /*inout*/, xi_array const* msk);


/* AccumulateImage functions */
XI_API__ XI_ERR_TYPE xiAccumulateImage_S_U8S16  (xi_array const* src, xi_array const* dst /*inout*/);
XI_API__ XI_ERR_TYPE xiAccumulateImage_S_U8S16A (xi_array const* src, xi_array const* dst /*inout*/);
XI_API__ XI_ERR_TYPE xiAccumulateImage_S_S16S32 (xi_array const* src, xi_array const* dst /*inout*/);
XI_API__ XI_ERR_TYPE xiAccumulateImage_S_S16S32A(xi_array const* src, xi_array const* dst /*inout*/);
XI_API__ XI_ERR_TYPE xiAccumulateScalar_S_S16   (xi_array const* dst /*inout*/, int16_t val);
XI_API__ XI_ERR_TYPE xiAccumulateScalar_S_S16A  (xi_array const* dst /*inout*/, int16_t val);


/* AccumulateScalar functions */
XI_API__ XI_ERR_TYPE xiAccumulateWeightedScalar_U8(xi_array const* dst, int32_t val, XI_Q15 alpha);
XI_API__ XI_ERR_TYPE xiAccumulateWeightedScalar_U8A2(xi_array const* dst, int32_t val, XI_Q15 alpha);


/* MeanShift tracking */
XI_API__ XI_ERR_TYPE xiMeanShift2_U8 (xi_tile const* src, xi_rect* window /*inout*/, int32_t max_steps, int32_t eps2, int32_t* curr_step /*inout*/, xi_point* prev_offset /*inout*/, int32_t frame_width, int32_t frame_height);
XI_API__ XI_ERR_TYPE xiMeanShift2_S16(xi_tile const* src, xi_rect* window /*inout*/, int32_t max_steps, int32_t eps2, int32_t* curr_step /*inout*/, xi_point* prev_offset /*inout*/, int32_t frame_width, int32_t frame_height);

#define xiMeanShift_U8(src, window, max_steps, eps2) xiMeanShift2_U8((src), (window), (max_steps), (eps2), 0, 0, 0, 0)
#define xiMeanShift_S16(src, window, max_steps, eps2) xiMeanShift2_S16((src), (window), (max_steps), (eps2), 0, 0, 0, 0)


/* CamShift tracking */
XI_API__ XI_ERR_TYPE xiCamShift2_U8 (xi_tile const *src, xi_rect* start_wnd /*inout*/, xi_rotated_rect* r_wnd, int32_t max_steps, int32_t eps2, int32_t* curr_step, xi_point* prev_offset, int32_t frame_width, int32_t frame_height);
XI_API__ XI_ERR_TYPE xiCamShift2_S16(xi_tile const *src, xi_rect* start_wnd /*inout*/, xi_rotated_rect* r_wnd, int32_t max_steps, int32_t eps2, int32_t* curr_step, xi_point* prev_offset, int32_t frame_width, int32_t frame_height);

#define xiCamShift_U8(src, start_wnd, r_wnd, max_steps, eps2) xiCamShift2_U8((src), (start_wnd), (r_wnd), (max_steps), (eps2), 0, 0, 0, 0)
#define xiCamShift_S16(src, start_wnd, r_wnd, max_steps, eps2) xiCamShift2_S16((src), (start_wnd), (r_wnd), (max_steps), (eps2), 0, 0, 0, 0)


/* Background subtractor functions */
XI_API__ XI_ERR_TYPE xiBS_MOG_U8(xi_array const* src, xi_array const* fgmask, XI_Q0_15 learningRate,
                                 xi_array const* meanM /*inout*/, xi_array const* weightM /*inout*/, xi_array const* varM /*inout*/);

XI_API__ XI_ERR_TYPE xiBS_MOG_U8A(xi_array const* src, xi_array const* fgmask, XI_Q0_15 learningRate,
                                  xi_array const* meanM /*inout*/, xi_array const* weightM /*inout*/, xi_array const* varM /*inout*/);


/* Lucas Kanade optical flow point tracking function */
XI_API__ XI_ERR_TYPE xiOpticalFlowLK_TrackPoint_U8(xi_tile const* prev, xi_tile const* next, xi_array const* tmp,
                                                   xi_size win_size, XI_Q13_18 fpt_min_eig_threshold,
                                                   XI_Q1_30 fpt_criteria_epsilon, int32_t criteria_max_count,
                                                   xi_point_fpt prevpt, xi_point_fpt* nextpt, xi_bool* status);

XI_API__ XI_ERR_TYPE xiOpticalFlowLK_TrackPointGatherBased_U8(xi_tile const* prev, xi_tile const* next, xi_array const* tmp,
		int32_t PrvPitch, int32_t NxtPitch,
	xi_size win_size, XI_Q13_18 fpt_min_eig_threshold,
	XI_Q1_30 fpt_criteria_epsilon, int32_t criteria_max_count,
	xi_point_fpt* prevpt, xi_point_fpt* nextpt, uint16_t* status,
	uint16_t* PrvStartX, uint16_t* PrvStartY, uint16_t* PrvWidth, uint16_t* PrvHeight,
	uint16_t* NxtStartX, uint16_t* NxtStartY, uint16_t* NxtWidth, uint16_t* NxtHeight, int32_t CurNumpt
);

XI_API__ XI_ERR_TYPE xiOpticalFlowLK_TrackPointGatherBasedNOSIMD_U8(xi_tile const* prev, xi_tile const* next, xi_array const* tmp,
	int32_t PrvPitch, int32_t NxtPitch,
	xi_size win_size, XI_Q13_18 fpt_min_eig_threshold,
	XI_Q1_30 fpt_criteria_epsilon, int32_t criteria_max_count,
	xi_point_fpt* prevpt, xi_point_fpt* nextpt, uint16_t* status,
	uint16_t* PrvStartX, uint16_t* PrvStartY, uint16_t* PrvWidth, uint16_t* PrvHeight,
	uint16_t* NxtStartX, uint16_t* NxtStartY, uint16_t* NxtWidth, uint16_t* NxtHeight, int32_t CurNumpt
);
XI_API__ XI_ERR_TYPE xiOpticalFlowLK_TrackPoint_S16(xi_tile const* prev, xi_tile const* next, xi_array const* tmp,
                                                    xi_size win_size, XI_Q13_18 fpt_min_eig_threshold,
                                                    XI_Q1_30 fpt_criteria_epsilon, int32_t criteria_max_count,
                                                    xi_point_fpt prevpt, xi_point_fpt* nextpt, xi_bool* status);


/* size of velocity for OpticalFlowBM */
#define XI_OPTFLOWBM_VEL_SIZE(frame_sz, block_sz, shift_sz) \
        {(((frame_sz).width - (block_sz).width) + (shift_sz).width) / (shift_sz).width, (((frame_sz).height - (block_sz).height) + (shift_sz).height) / (shift_sz).height}

/* Block matching optical flow */
XI_API__ XI_ERR_TYPE xiCalcOpticalFlowBM_U8S16(xi_array const *prev, xi_tile const *curr, xi_size blockSize, xi_size shiftSize,
                                               xi_size maxRange, xi_array const *velx, xi_array const *vely);

XI_API__ XI_ERR_TYPE xiCalcOpticalFlowBM_S16(xi_array const *prev, xi_tile const *curr, xi_size blockSize, xi_size shiftSize,
                                             xi_size maxRange, xi_array const *velx, xi_array const *vely);


/* Farneback optical flow */
XI_API__ XI_ERR_TYPE xiGetFarnebacksKernels(XI_Q0_31* kernels, int32_t ksize, double64_t sigma);
XI_API__ XI_ERR_TYPE xiCalcOpticalFlowFarnebackPolyExp_Q8_7S16(xi_tile const *src, xi_tile const *dst, xi_array const *tmp, XI_Q0_31* kernels, int32_t ksize);
XI_API__ XI_ERR_TYPE xiTakeNextSizesFromOpticalFlow_S32(xi_tile const *flow, const xi_size framesize, xi_size* nextsiz, xi_point* nextXY);
XI_API__ XI_ERR_TYPE xiOpticalFlowFarnebackCreateM_S16S32(xi_tile const *R0, xi_tile const *R1, xi_tile const *flow, xi_tile const *matM);
XI_API__ XI_ERR_TYPE xiCalcOpticalFlowFarneback_S32(xi_tile const *matM, xi_tile const *flow, int32_t ksize);

#endif
