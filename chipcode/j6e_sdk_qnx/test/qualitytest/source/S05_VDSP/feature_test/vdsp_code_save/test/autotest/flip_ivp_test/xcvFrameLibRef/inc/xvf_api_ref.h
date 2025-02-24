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

#ifndef __XVFFRAMEAPIREF__
#define __XVFFRAMEAPIREF__
#include "xi_api_ref.h"
#include "xvf_frameDefines.h"
#include "xvf_framestructs.h"
//#include "xi_siftdetectandcompute_api.h"

#if defined(_MSC_VER)
#  define _XVF_EXPORTSREF_ __declspec(dllexport)
#  define _XVF_API_REF_ _XVF_EXTERN_C_ _XVF_EXPORTSREF_
#else
#  define _XVF_API_REF_ _XVF_API_
#  define _XVF_EXPORTSREF_ _XVF_EXPORTS_
#endif
#ifdef XT_FITRUNC_S
#define FLOAT2INT16_COMPAT(a) XT_FITRUNC_S(a)
#else
#define FLOAT2INT16_COMPAT(a) (a+(1e-6))
#endif

#define FAST9_TILE_BASED_REF

_XVF_API_REF_ int32_t xvfIntegralImage_U8U32_ref(xvfIntegralImage_U8U32_API_t *pParam);

/**
 * @brief Sobel filter.
 *
 * Calculates the first order x and y derivatives using the 3-by-3 Sobel operator.
 * Function takes @p src as input frame and generates x and y derivatives in
 * @p dstX and @p dstY respectively.
 *
 * @param filterSobel_U8S16_Params pointer to function API structure @p xvfFilterSobel_U8S16_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 * - @p dstX and @p dstY should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 */
_XVF_API_REF_ int32_t xvfFilterSobel_U8S16_ref (xvfFilterSobel_U8S16_API_T *filterSobel_U8S16_Params);

/**
 * @brief Gaussian filter.
 *
 * Blurs the image using Gaussian filter mask.
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param filterGaussian_U8_Params pointer to function API structure @p xvfFilterGaussian_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dstX and @p dstY should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_REF_ int32_t xvfFilterGaussian_U8_ref (xvfFilterGaussian_U8_API_T *filterGaussian_U8_Params);
_XVF_API_REF_ int32_t xvfFilterGaussian_R_U8_ref(xvfFilterGaussian_U8_API_T *filterGaussian_U8_Params);
/**
 * @brief Color conversion from RGB to YUV420.
 *
 * Color conversion of RGB frame to YUV420 based on followingn equation.
 *        y = 0.2126f * r + 0.7152f * g + 0.0722f * b;
 *        u = (b - y) * 0.5389f + 128.0f;
 *        v = (r - y) * 0.6350f + 128.0f;
 * Function takes @p src as input RGB frame and generates @p dstY, @p dstU and @p dstV as
 * output.
 *
 * @param RGBToYUV420_U8_Params pointer to function API structure @p xvfRGBToYUV420_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * @note
 * - input RGB image @p src, should have height and width multiple of 2.
 * - @p width, @p height should be given in pixel context, hence is equal to size of output @p dstY frame.
 * - Width and height of @p dstU, @p dstV will be equal to @p width/2, @p height/2 respectively.
 */
_XVF_API_REF_ int32_t xvfRGBToYUV420_U8_ref (xvfRGBToYUV420_U8_API_T *RGBToYUV420_U8_Params);

/**
 * @brief Color conversion from YUV420 to RGB.
 *
 * Color conversion of RGB frame to YUV420 based on followingn equation.
 *        R = Y + 1.5748 * (V − 128)
 *        G = Y − 0.1873 * (U − 128) − 0.4681 * (V − 128)
 *        B = Y + 1.8556 * (U − 128)
 * Function takes @p srcY, @p srcU and @p srcV as input frames and generates @p dstRGB as output.
 *
 * @param YUV420ToRGB_U8_Params pointer to function API structure @p xvfYUV420ToRGB_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * @note
 * - input Y image @p srcY, should have height and width multiple of 2.
 * - @p width, @p height should be given in pixel context, hence is equal to size of output @p srcY frame.
 * - Width and height of @p srcU, @p srcV will be equal to @p width/2, @p height/2 respectively.
 */
_XVF_API_REF_ int32_t xvfYUV420ToRGB_U8_ref (xvfYUV420ToRGB_U8_API_T *YUV420ToRGB_U8_Params);

/**
 * @brief Color conversion from RGB to Gray.
 *
 * Color conversion of RGB frame to YUV420 based on followingn equation.
 *      Y = 0.299 * R + 0.587 * G + 0.114 * B
 * Function takes @p srcR, @p srcG and @p srcB as input frames and generates @p dstY as output.
 *
 * @param pxvTM       context to tile manager
 * @param RGBToGray_U8_Params pointer to function API structure @p xvfRGBToGray_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * @note
 * - input image @p srcR, @p srcG, @p srcB, should have same height and width.
 * - @p width, @p height should be given in pixel context, hence is equal to size of output @p dstY frame.
 */
_XVF_API_REF_ int32_t xvfRGBToGray_U8_ref (xvfRGBToGray_U8_API_T *RGBToGray_U8_Params);

/**
 * @brief Image transpose.
 *
 * Function takes @p src as input frame and generates transposed @p dst image as output.
 *
 * @param Transpose_U8_Params pointer to function API structure @p xvfTranspose_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * @note none.
 */
_XVF_API_REF_ int32_t xvfTranspose_U8_ref (xvfTranspose_U8_API_T *Transpose_U8_Params);

_XVF_API_REF_ int32_t extractTILE(const uint8_t *srcImg, uint8_t *roiImg, int32_t srcPitch, int32_t srcHeight, int32_t roiW, int32_t roiH, int32_t Xcoord, int32_t Ycoord);

_XVF_API_REF_ int32_t extractTILE_S16(const int16_t *srcImg, int16_t *roiImg, int32_t srcPitch, int32_t srcHeight, int32_t roiW, int32_t roiH, int32_t Xcoord, int32_t Ycoord);

_XVF_API_REF_ int32_t extractTILE_U16(const uint16_t *srcImg, uint16_t *roiImg, int32_t srcPitch, int32_t srcHeight, int32_t roiW, int32_t roiH, int32_t Xcoord, int32_t Ycoord);

_XVF_API_REF_ int32_t fillPaddingTILE(const uint8_t *memSrcFrame, int32_t srcWidth, int32_t srcHeight, int32_t edgePadding, int blurBorder);

_XVF_API_REF_ int32_t fillPaddingTILE_1(const uint8_t *memSrcFrame, int32_t srcWidth, int32_t srcHeight, int32_t edge_w, int32_t edge_h, int blurBorder);

_XVF_API_REF_ int32_t fillPaddingTILE_S16(const int16_t *memSrcFrame, int32_t srcWidth, int32_t srcHeight, int32_t edgePadding, int blurBorder);

_XVF_API_REF_ int32_t fillPaddingTILE_U16(const uint16_t *memSrcFrame, int32_t srcWidth, int32_t srcHeight, int32_t edgePadding, int blurBorder);

/**
 * @brief Affine Transformation.
 *
 * Applies an affine transform to an image.
 * Function takes @p src as input frame, applies @p affineMatrix as affine transformation
 * matrix and generates @p dst as output frame.
 *
 * @param AffineTransform_U8_Params pointer to function API structure @p xvfAffineTransform_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 * - @p borderType supports ZERO_PADDING type of padding.
 * - @p interpolationType supports XVF_INTERPOLATION_TYPE_NEAREST_NEIGHBOR and XVF_INTERPOLATION_TYPE_BILINEAR modes.
 * - @p dstX and @p dstY can be of different size than @p src.
 * - The function cannot operate in-place.
 */
_XVF_API_REF_ int32_t xvfAffineTransform_U8_ref (xvfAffineTransform_U8_API_T *AffineTransform_U8_Params);

/**
 * @brief Perspective Transformation.
 *
 * Applies an perspective transform to an image.
 * Function takes @p src as input frame, applies @p perspectiveMatrix as perspective transformation
 * matrix and generates @p dst as output frame.
 *
 * @param PerspectiveTransform_U8_Params pointer to function API structure @p xvfPerspectiveTransform_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 * - @p borderType supports ZERO_PADDING type of padding.
 * - @p interpolationType supports XVF_INTERPOLATION_TYPE_NEAREST_NEIGHBOR and XVF_INTERPOLATION_TYPE_BILINEAR modes.
 * - @p dstX and @p dstY can be of different size than @p src.
 * - The function cannot operate in-place.
 */
_XVF_API_REF_ int32_t xvfPerspectiveTransform_U8_ref (xvfPerspectiveTransform_U8_API_T *PerspectiveTransform_U8_Params);

/**
 * @brief UV Color plane conversion.
 *
 * Separates interleaved UV color components in 420 format to two U and V planes in 444 format.
 * Function takes @p srcUV as input frame. Input frame have U and V color components of
 * (@p srcWidth/2 * @p srcHeight/2) size in interleaved manner. Function applies upscale via pixel repetition,
 * and deinterleaves input into 2 separate planes @p dstU and @p dstY.
 *
 * @param YUV420To444_U8_Params pointer to function API structure @p xvfYUV420To444_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 */
_XVF_API_REF_ int32_t xvfYUV420To444_U8_ref (xvfYUV420To444_U8_API_T *YUV420To444_U8_Params);

/**
 * @brief Labels connected components of a binary image.
 *
 * Labels connected components of a binary image based on 4-connected and 8-connected connectivity.
 * Function takes @p src as input frame and have (@p srcWidth, @p srcHeight) size. Input frame should be binary type.
 * Function returns @p dst as output label array. Output array is of same dimension as @p src with
 * @p dstStride stride.
 *
 * @param ConnectedComponent_U8U16_Params pointer to function API structure @p xvfConnectedComponent_U8U16_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 */
_XVF_API_REF_ int32_t xvfConnectedComponent_U8U16_ref (xvfConnectedComponent_U8U16_API_T *ConnectedComponent_U8U16_Params);

/**
 * @brief Resize the image.
 *
 * Scale an image Horizontaly and/or Vertically by arbitrary ratio
 * The scaling ratios are automatically determined from the specified source
 * image size and destination image size
 * Function takes @p src as input image with width and height as @p srcWidth, @p srcHeight respectivly.
 * Function dose resize based on dimentions of input and output images. The scaled image is available in
 * @p dst output image with dimension of (@p dstWidth, @p dstHeight).
 *
 * @param Scale_U8_Params pointer to function API structure @p xvfScale_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 * - @p interpolation supports @p XVF_INTERPOLATION_TYPE_BILINEAR and @p XVF_INTERPOLATION_TYPE_NEAREST_NEIGHBOR modes
 */
_XVF_API_REF_ int32_t xvfScale_U8_ref (xvfScale_U8_API_T * Scale_U8_Params);

/**
 * @brief Find edges in the input image using canny edge detector.
 *
 * @param xvfCanny_U8_API_T pointer to function API structure @p xvfCanny_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 */
_XVF_API_REF_ int32_t xvfCanny_ref(xvfCanny_API_T * canny_Params);

/**
 * @brief Blurs input image by taking median of masked values arounf the pixel.
 *
 * @param xvfMedian_U8_API_T pointer to function API structure @p xvfMedian_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 */
_XVF_API_REF_ int32_t xvfMedianBlur_U8_ref(xvfMedianBlur_U8_API_T * medianBlur_U8_Params);

/**
 * @brief Dilates input image by using masked values around the pixels.
 *
 * @param xvfDilate_U8_API_T pointer to function API structure @p xvfDilate_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 */
_XVF_API_REF_ int32_t xvfDilate_U8_ref(xvfDilate_U8_API_T * dilate_U8_Params);

/**
 * @brief Erodes input image by using masked values around the pixels.
 *
 * @param xvfErode_U8_API_T pointer to function API structure @p xvfErode_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 */
_XVF_API_REF_ int32_t xvfErode_U8_ref(xvfErode_U8_API_T * erode_U8_Params);

/**
 * @brief Filters input image by using box filter.
 *
 * @param xvfBoxFilter_U8_API_T pointer to function API structure @p xvfBoxFilter_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 */
_XVF_API_REF_ int32_t xvfBoxFilter_U8_ref(xvfBoxFilter_U8_API_T * boxFilter_U8_Params);
_XVF_API_REF_ int32_t xvfBoxFilter_S16_ref(xvfBoxFilter_S16_API_T *BoxFilter_S16_Params);
/**
 * @brief Filters input image by using guidance image.
 *
 * @param xvfGuidedFilter_U8_API_T pointer to function API structure @p xvfGuidedFilter_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 */
_XVF_API_REF_ int32_t xvfGuidedFilter_U8_ref(xvfGuidedFilter_U8_API_T * guidedFilter_U8_Params);

_XVF_API_REF_ int32_t xvfBilateralFilter_ref(xvfBilateralFilter_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfNonLocalMeans_ref(xvfNonLocalMeans_U8_API_T*pParam);
_XVF_API_REF_ int32_t xvfNonLocalMeansL2_ref(xvfNonLocalMeans_U8_API_T*pParam);
_XVF_API_REF_ int32_t xvfLKPyrDown_FIK_U8_ref(xvfLKPyrDownGatherBased_U8_API_T *LKPyrDown_Params);

_XVF_API_REF_ int32_t xvfCornerHarris_ref(xvfCornerHarris_API_T *pParam);

_XVF_API_REF_ int32_t xvfPyrDown_U8_ref(xvfPyrDown_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfPyrDown_S16_ref(xvfPyrDown_S16_API_T *pParam);

_XVF_API_REF_ int32_t xvfCensus_U8_ref(xvfCensus_U8_API_T * census_U8_Params);

_XVF_API_REF_ int32_t xvfFlipHorizontal_ref (xvfFlipHorizontal_API_T *FlipHorizontal_Params);

_XVF_API_REF_ int32_t xvfFlipVertical_ref (xvfFlipVertical_API_T *FlipVertical_Params);

_XVF_API_REF_ int32_t xvfFAST_U8_ref(xvfFilterFAST_API_T *FAST_U8_Params);

_XVF_API_REF_ int32_t xvfFAST_S16_ref(xvfFilterFAST_API_T *FAST_S16_Params);

_XVF_API_REF_ int32_t xvfNonMaximaSuppression_ref(xvfNonMaximaSuppression_API_T *nonMaximaSuppression_Params);

_XVF_API_REF_ int32_t xvfNcc_ref (xvfNcc_API_T *Ncc_Params);

_XVF_API_REF_ int32_t xvfTemplateMatch_ref (xvfTemplateMatch_API_T *TemplateMatch_Params);

_XVF_API_REF_ int32_t xvfExtractPoints_U8_ref(xvfExtractPoints_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfExtractPoints_S16_ref(xvfExtractPoints_S16_API_T *pParam);

_XVF_API_REF_ int32_t xvfCornerHarris_NMS_ref(xvfCornerHarrisNonMaxima_API_T *pParam);

_XVF_API_REF_ int32_t xvfExtractKeyPoints_U8_ref(xvfExtractKeyPoints_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfEqualizeHist_ref(xvfEqualizeHist_API_T * equalizeHist_Params);

_XVF_API_REF_ int32_t xvfPyrDown_U8_ref(xvfPyrDown_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfPyrDown_S16_ref(xvfPyrDown_S16_API_T *pParam);

_XVF_API_REF_ int32_t xvfPyrUp_U8_ref(xvfPyrUp_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfPyrUp_S16_ref(xvfPyrUp_S16_API_T *pParam);

_XVF_API_REF_ int32_t xvfSepFilter2d_R_U8_ref(xvfSepFilter2d_R_U8_API_T *sepFilter2d_R_U8_Params);

_XVF_API_REF_ int32_t xvfSepFilter2d_R_S16_ref(xvfSepFilter2d_R_S16_API_T *sepFilter2d_R_S16_Params);

_XVF_API_REF_ int32_t xvfSepFilter2d_D_U8_ref(xvfSepFilter2d_D_U8_API_T *sepFilter2d_D_U8_Params);

_XVF_API_REF_ int32_t xvfSepFilter2d_D_S16_ref(xvfSepFilter2d_D_S16_API_T *sepFilter2d_D_S16_Params);

_XVF_API_REF_ int32_t xvfFilter2d_R_U8_ref(xvfFilter2d_R_U8_API_T *Filter2d_R_U8_Params);

_XVF_API_REF_ int32_t xvfFilter2d_R_S16_ref(xvfFilter2d_R_S16_API_T *Filter2d_R_S16_Params);

_XVF_API_REF_ int32_t xvfFilter2d_D_U8_ref(xvfFilter2d_D_U8_API_T *Filter2d_D_U8_Params);

_XVF_API_REF_ int32_t xvfFilter2d_D_S16_ref(xvfFilter2d_D_S16_API_T *Filter2d_D_S16_Params);

_XVF_API_REF_ int32_t xvfLaplacianPyrDown_U8_ref(xvfLaplacianPyrDown_U8_API_T *LaplacianPyrDown_U8_Params);

_XVF_API_REF_ int32_t xvfLaplacianReconstruct_S16_ref(xvfLaplacianReconstruct_S16_API_T *LaplacianReconstruct_S16_Params);

_XVF_API_REF_ int32_t xvfLaplacianReconstruct2_S16_ref(xvfLaplacianReconstruct2_S16_API_T *LaplacianReconstruct2_S16_Params);

_XVF_API_REF_ int32_t xvfLBP_U8_ref(xvfLBP_U8_API_T *LBP_U8_Params);

_XVF_API_REF_ int32_t xvfMLBP_U8_ref(xvfLBP_U8_API_T *LBP_U8_Params);

_XVF_API_REF_ int32_t xvfULBP_U8_ref(xvfLBP_U8_API_T *LBP_U8_Params);

_XVF_API_REF_ int32_t xvfMCT_U8U16_ref(xvfMCT_API_T *MCT_Params);

_XVF_API_REF_ int32_t xvfMCT_S16U16_ref(xvfMCT_S16U16_API_T *MCT_S16U16_Params);

_XVF_API_REF_ int32_t xvfBoxFilter_S16_ref(xvfBoxFilter_S16_API_T *BoxFilter_S16_Params);

_XVF_API_REF_ int32_t xvfFilterGaussian_R_U8_ref (xvfFilterGaussian_U8_API_T *filterGaussian_U8_Params);

_XVF_API_REF_ int32_t xvfConvolve_RS_U8_ref(xvfConvolve_RS_U8_API_T *Convolve_RS_U8_Params);

_XVF_API_REF_ int32_t xvfUpsample2XNearest_I8_ref(xvfUpsample2XNearest_I8_API_T *Upsample2XNearest_I8_Params);

_XVF_API_REF_ int32_t xvfLaplacian3x3_U8S16_ref(xvfLaplacian3x3_U8S16_API_T *Laplacian3x3_U8S16_Params);
_XVF_API_REF_ int32_t xvfLaplacian7x7_U8S16_ref(xvfLaplacian7x7_U8S16_API_T *Laplacian7x7_U8S16_Params);

_XVF_API_REF_ int32_t xvfRemapNearest_I8_ref(xvfRemapNearest_I8_API_T *RemapNearest_I8_Params);
_XVF_API_REF_ int32_t xvfCornerShiTomasi_ref(xvfCornerShiTomasi_API_T *pParam);
_XVF_API_REF_ int32_t xvfOpticalFlowBM_U8_ref(xvfOpticalFlowBM_U8_API_T *pParam);

_XVF_API_REF_ int32_t xvfGatherLocationsEq_ref(xvfGatherLocationsEq_API_T *pParam);

_XVF_API_REF_ int32_t xvfFillTile_ref(xvfFillTile_API_T *pParam);

_XVF_API_REF_ int32_t xvfHoughLinesTransform_ref(xvfHoughLinesTransform_API_T *pParams);

_XVF_API_REF_ int32_t xvfHoughLinesExtract_ref(xvfHoughLinesExtract_API_T *pParams);
_XVF_API_REF_ int32_t xvfCircleFilter_U8_ref(xvfCircleFilter_U8_API_T *CircleFilter_U8_Params);
_XVF_API_REF_ int32_t xvfExtractPoints_S32_ref(xvfExtractPoints_S32_API_T *pParam);

_XVF_API_REF_ int32_t xvfCircleFilter_U16_U8_ref(xvfCircleFilter_U16_U8_API_T *CircleFilter_U16_U8_Params);

_XVF_API_REF_ int32_t xvfThreshold_U8_ref(xvfThreshold_U8_API_T *threshold_U8_Params);
_XVF_API_REF_ int32_t xvfRGBToGray_interleaved_U8_ref(xvfRGBToGray_interleaved_U8_API_T *RGBToGray_interL_U8_Params);
_XVF_API_REF_ int32_t xvfEqualizeHist_LUT_ref(xvfEqualizeHist_API_T *equalizeHist_Params);
_XVF_API_REF_ int32_t xvfYUVToRGB_420_NV12_BT601_U8_ref(xvfYUVToRGB_420_NV12_BT601_U8_API_T *YUVToRGB_420_NV12_BT601_U8_Params);
_XVF_API_REF_ int32_t xvfRGBToYUV_420_NV21_BT601_U8_ref(xvfRGBToYUV_NV21_BT601_U8_API_T *RGBToYUV_NV21_BT601_U8_Params);
_XVF_API_REF_ int32_t xvfThreshTriangle_ref( xvfThreshTriangle_API_T *ThreshTriangle_Params);
_XVF_API_REF_ int32_t xvfThreshTriangle_U32_ref( xvfThreshTriangle_API_T *ThreshTriangle_Params);

#endif

