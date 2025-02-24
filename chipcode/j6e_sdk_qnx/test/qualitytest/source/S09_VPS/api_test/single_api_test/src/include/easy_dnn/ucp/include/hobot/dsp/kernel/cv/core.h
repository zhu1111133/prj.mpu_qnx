// Copyright (c) 2022 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef __HB_DSP_CV_CORE_H_
#define __HB_DSP_CV_CORE_H_

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef enum {
  // [0x800, 0xfff) for cv operators
  HB_DSP_RPC_CMD_CV_RESIZE = 0x800,
  HB_DSP_RPC_CMD_CV_CVT_COLOR = 0x801,
  HB_DSP_RPC_CMD_CV_THRESHOLD = 0x802,
  HB_DSP_RPC_CMD_CV_BILATERAL_FILTER = 0x803,
  HB_DSP_RPC_CMD_CV_BOX_FILTER = 0x804,
  HB_DSP_RPC_CMD_CV_GAUSSIAN_BLUR = 0x805,
  HB_DSP_RPC_CMD_CV_MEDIAN_BLUR = 0x806,
  HB_DSP_RPC_CMD_CV_SOBEL = 0x807,
  HB_DSP_RPC_CMD_CV_ERODE = 0x808,
  HB_DSP_RPC_CMD_CV_PYR_UP = 0x809,
  HB_DSP_RPC_CMD_CV_EQUALIZE_HIST = 0x80a,
  HB_DSP_RPC_CMD_CV_FILTER2D = 0x80b,
  HB_DSP_RPC_CMD_CV_SEP_FILTER2D = 0x80c,
  HB_DSP_RPC_CMD_CV_TRANSPOSE = 0x80d,
  HB_DSP_RPC_CMD_CV_PYR_DOWN = 0x80e,
  HB_DSP_RPC_CMD_CV_WARP_AFFINE = 0x80f,
  HB_DSP_RPC_CMD_CV_WARP_PERSPECTIVE = 0x810,
  HB_DSP_RPC_CMD_CV_FLIP = 0x811,
  HB_DSP_RPC_CMD_CV_DILATE = 0x812,
  HB_DSP_RPC_CMD_CV_INTEGRAL = 0x813,
  HB_DSP_RPC_CMD_CV_CANNY = 0x814,
  HB_DSP_RPC_CMD_CV_ROTATE = 0x815,
} hbDSPCvCmd;

#define HB_DSP_REGISTER_CV_RESIZE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_RESIZE, hb_dsp_resize, 0);
#define HB_DSP_REGISTER_CV_CVTCOLOR \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_CVT_COLOR, hb_dsp_cvt_color, 0);
#define HB_DSP_REGISTER_CV_THRESHOLD \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_THRESHOLD, hb_dsp_threshold, 0);
#define HB_DSP_REGISTER_CV_BILATERALFILTER \
  hb_dsp_register_fn(                      \
      HB_DSP_RPC_CMD_CV_BILATERAL_FILTER, hb_dsp_bilateral_filter, 0);
#define HB_DSP_REGISTER_CV_BOXFILTER \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_BOX_FILTER, hb_dsp_box_filter, 0);
#define HB_DSP_REGISTER_CV_GAUSSIANBLUR \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_GAUSSIAN_BLUR, hb_dsp_gaussian_blur, 0);
#define HB_DSP_REGISTER_CV_MEDIANBLUR \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_MEDIAN_BLUR, hb_dsp_median_blur, 0);
#define HB_DSP_REGISTER_CV_SOBEL \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_SOBEL, hb_dsp_sobel, 0);
#define HB_DSP_REGISTER_CV_ERODE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_ERODE, hb_dsp_erode, 0);
#define HB_DSP_REGISTER_CV_PYRUP \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_PYR_UP, hb_dsp_pyr_up, 0);
#define HB_DSP_REGISTER_CV_EQUALIZEHIST \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_EQUALIZE_HIST, hb_dsp_equalize_hist, 0);
#define HB_DSP_REGISTER_CV_FILTER2D \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_FILTER2D, hb_dsp_filter_2d, 0);
#define HB_DSP_REGISTER_CV_SEPFILTER2D \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_SEP_FILTER2D, hb_dsp_sep_filter_2d, 0);
#define HB_DSP_REGISTER_CV_TRANSPOSE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_TRANSPOSE, hb_dsp_transpose, 0);
#define HB_DSP_REGISTER_CV_PYRDOWN \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_PYR_DOWN, hb_dsp_pyr_down, 0);
#define HB_DSP_REGISTER_CV_WARPAFFINE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_WARP_AFFINE, hb_dsp_warp_affine, 0);
#define HB_DSP_REGISTER_CV_WARPPERSPECTIVE \
  hb_dsp_register_fn(                      \
      HB_DSP_RPC_CMD_CV_WARP_PERSPECTIVE, hb_dsp_warp_perspective, 0);
#define HB_DSP_REGISTER_CV_FLIP \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_FLIP, hb_dsp_flip, 0);
#define HB_DSP_REGISTER_CV_DILATE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_DILATE, hb_dsp_dilate, 0);
#define HB_DSP_REGISTER_CV_INTEGRAL \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_INTEGRAL, hb_dsp_integral, 0);
#define HB_DSP_REGISTER_CV_CANNY \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_CANNY, hb_dsp_canny, 0);

#define HB_DSP_REGISTER_CV_ALL                                                 \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_RESIZE, hb_dsp_resize, 0);              \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_CVT_COLOR, hb_dsp_cvt_color, 0);        \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_THRESHOLD, hb_dsp_threshold, 0);        \
  hb_dsp_register_fn(                                                          \
      HB_DSP_RPC_CMD_CV_BILATERAL_FILTER, hb_dsp_bilateral_filter, 0);         \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_BOX_FILTER, hb_dsp_box_filter, 0);      \
  hb_dsp_register_fn(                                                          \
      HB_DSP_RPC_CMD_CV_GAUSSIAN_BLUR, hb_dsp_gaussian_blur, 0);               \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_MEDIAN_BLUR, hb_dsp_median_blur, 0);    \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_SOBEL, hb_dsp_sobel, 0);                \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_ERODE, hb_dsp_erode, 0);                \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_PYR_UP, hb_dsp_pyr_up, 0);              \
  hb_dsp_register_fn(                                                          \
      HB_DSP_RPC_CMD_CV_EQUALIZE_HIST, hb_dsp_equalize_hist, 0);               \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_FILTER2D, hb_dsp_filter_2d, 0);         \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_SEP_FILTER2D, hb_dsp_sep_filter_2d, 0); \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_TRANSPOSE, hb_dsp_transpose, 0);        \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_PYR_DOWN, hb_dsp_pyr_down, 0);          \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_WARP_AFFINE, hb_dsp_warp_affine, 0);    \
  hb_dsp_register_fn(                                                          \
      HB_DSP_RPC_CMD_CV_WARP_PERSPECTIVE, hb_dsp_warp_perspective, 0);         \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_FLIP, hb_dsp_flip, 0);                  \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_DILATE, hb_dsp_dilate, 0);              \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_INTEGRAL, hb_dsp_integral, 0);          \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_CANNY, hb_dsp_canny, 0);                \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_CV_ROTATE, hb_dsp_rotate, 0);

/**
 * hb_dsp_bilateral_filter
 * @param[in] bilateral_spec spec, type is (BilateralFilterSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_bilateral_filter(void *bilateral_spec, void *non, void *tm);

/**
 * hb_box_filter
 * @param[in] box_spec spec, type is (BoxFilterSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_box_filter(void *box_spec, void *non, void *tm);

/**
 * hb_dsp_canny
 * @param[in] canny_spec spec, type is (CannySpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_canny(void *canny_spec, void *non, void *tm);

/**
 * conver image color space to another
 * @param cvt_color_spec cvtColor spec, type is (CvtColorSpec *)
 * @param non Unused parameters
 * @param tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_cvt_color(void *cvt_color_spec, void *non, void *tm);

/**
 * hb_dsp_dilate
 * @param[in] dilate_spec DilateSpec spec, type is (DilateSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_dilate(void *dilate_spec, void *non, void *tm);

/**
 * hb_dsp_equalize_hist
 * @param[in] equalize_hist_spec spec, type is (EqualizeHistSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_equalize_hist(void *equalize_hist_spec, void *non, void *tm);

/**
 * hb_dsp_erode
 * @param[in] erode_spec spec, type is (ErodeSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_erode(void *erode_spec, void *non, void *tm);

/**
 * hb_dsp_filter_2d
 * @param[in] filter2D_spec spec, type is (Filter2DSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_filter_2d(void *filter2D_spec, void *non, void *tm);

/**
 * hb_dsp_flip
 * @param[in] flip_spec FlipSpec spec, type is (FlipSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_flip(void *flip_spec, void *non, void *tm);

/**
 * hb_dsp_gaussian_blur
 * @param[in] gaussian_spec spec, type is (GaussianBlurSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_gaussian_blur(void *gaussian_spec, void *non, void *tm);

/**
 * hb_dsp_integral
 * @param[in] integral_spec IntegralSpec spec, type is (IntegralSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_integral(void *integral_spec, void *non, void *tm);

/**
 * hb_dsp_median_blur
 * @param[in] median_spec spec, type is (MedianBlurSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_median_blur(void *median_spec, void *non, void *tm);

/**
 * hb_dsp_pyr_down
 * @param[in] spec Spec, type is (PyrDownSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_pyr_down(void *pyrdown_spec, void *non, void *tm);

/**
 * hb_dsp_pyr_up
 * @param[in] spec Spec, type is (PyrUpSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_pyr_up(void *pyrup_spec, void *non, void *tm);

/**
 * hb_dsp_resize
 * @param[in] resize_spec Resize spec, type is (ResizeSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_resize(void *resize_spec, void *non, void *tm);

/**
 * hb_dsp_sep_filter_2d
 * @param[in] sep_filter2D_spec spec, type is (SepFilter2DSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_sep_filter_2d(void *sep_filter2D_spec, void *non, void *tm);

/**
 * hb_dsp_sobel
 * @param[in] sobel_spec spec, type is (SobelSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_sobel(void *sobel_spec, void *non, void *tm);

/**
 * hb_dsp_threshold
 * @param[in] threshold_spec Threshold spec, type is (ThresholdSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_threshold(void *threshold_spec, void *non, void *tm);

/**
 * hb_dsp_transpose
 * @param[in] transpose_spec spec, type is (TransposeSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_transpose(void *transpose_spec, void *non, void *tm);

/**
 * hb_dsp_warp_affine
 * @param[in] warp_affine_spec WarpAffine spec, type is (WarpAffineSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_warp_affine(void *warp_affine_spec, void *non, void *tm);

/**
 * hb_dsp_warp_perspective
 * @param[in] warp_perspective_spec WarpPerspective spec, type is
 * (WarpPerspectiveSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_warp_perspective(void *warp_perspective_spec, void *non, void *tm);

/**
 * hb_dsp_rotate
 * @param[in] rotate_spec spec, type is (RotateSpec *)
 * @param[in] non Unused parameters
 * @param[in] tm global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_rotate(void *rotate_spec, void *non, void *tm);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // __HB_DSP_CV_CORE_H_
