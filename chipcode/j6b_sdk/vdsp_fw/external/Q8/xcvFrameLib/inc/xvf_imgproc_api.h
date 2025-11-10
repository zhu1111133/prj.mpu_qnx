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

#ifndef __XVFIMGPROCAPI__
#define __XVFIMGPROCAPI__
#include "xi_api.h"
#include "xvf_frameDefines.h"



_XVF_API_ int32_t xvfIntegralImage_U8U32(xvTileManager *pxvTM, xvfIntegralImage_U8U32_API_t *pParam);

/**
 * @brief Sobel filter.
 *
 * Calculates the first order x and y derivatives using the 3-by-3 Sobel operator.
 * Function takes @p src as input frame and generates x and y derivatives in
 * @p dstX and @p dstY respectively.
 *
 * @param pxvTM       context to tile manager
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
_XVF_API_ int32_t xvfFilterSobel_U8S16(xvTileManager *pxvTM, xvfFilterSobel_U8S16_API_T *filterSobel_U8S16_Params);

/**
 * @brief Gaussian filter.
 *
 * Blurs the image using Gaussian filter mask.
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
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
_XVF_API_ int32_t xvfFilterGaussian_U8(xvTileManager *pxvTM, xvfFilterGaussian_U8_API_T *filterGaussian_U8_Params);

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
 * @param pxvTM       context to tile manager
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
_XVF_API_ int32_t xvfRGBToYUV420_U8(xvTileManager *pxvTM, xvfRGBToYUV420_U8_API_T *RGBToYUV420_U8_Params);

/**
 * @brief Color conversion from YUV420 to RGB.
 *
 * Color conversion of RGB frame to YUV420 based on followingn equation.
 *        R = Y + 1.5748 * (V − 128)
 *        G = Y − 0.1873 * (U − 128) − 0.4681 * (V − 128)
 *        B = Y + 1.8556 * (U − 128)
 * Function takes @p srcY, @p srcU and @p srcV as input frames and generates @p dstRGB as output.
 *
 * @param pxvTM       context to tile manager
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
_XVF_API_ int32_t xvfYUV420ToRGB_U8(xvTileManager *pxvTM, xvfYUV420ToRGB_U8_API_T *YUV420ToRGB_U8_Params);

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
_XVF_API_ int32_t xvfRGBToGray_U8(xvTileManager *pxvTM, xvfRGBToGray_U8_API_T *RGBToGray_U8_Params);
_XVF_API_ int32_t xvfRGBToGray_interleaved_U8(xvTileManager *pxvTM, xvfRGBToGray_interleaved_U8_API_T *RGBToGray_U8_Params);

/**
 * @brief Image transpose.
 *
 * Function takes @p src as input frame and generates transposed @p dst image as output.
 *
 * @param pxvTM       context to tile manager
 * @param Transpose_U8_Params pointer to function API structure @p xvfTranspose_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * @note none.
 */
_XVF_API_ int32_t xvfTranspose_U8(xvTileManager *pxvTM, xvfTranspose_U8_API_T *Transpose_U8_Params);

/**
 * @brief Affine Transformation.
 *
 * Applies an affine transform to an image.
 * Function takes @p src as input frame, applies @p affineMatrix as affine transformation
 * matrix and generates @p dst as output frame.
 *
 * @param pxvTM       context to tile manager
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
_XVF_API_ int32_t xvfAffineTransform_U8(xvTileManager *pxvTM, xvfAffineTransform_U8_API_T *AffineTransform_U8_Params);


/**
 * @brief Perspective Transformation.
 *
 * Applies an perspective transform to an image.
 * Function takes @p src as input frame, applies @p perspectiveMatrix as perspective transformation
 * matrix and generates @p dst as output frame.
 *
 * @param pxvTM       context to tile manager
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
_XVF_API_ int32_t xvfPerspectiveTransform_U8 (xvTileManager *pxvTM, xvfPerspectiveTransform_U8_API_T *PerspectiveTransform_U8_Params);

/**
 * @brief UV Color plane conversion.
 *
 * Separates interleaved UV color components in 420 format to two U and V planes in 444 format.
 * Function takes @p srcUV as input frame. Input frame have U and V color components of
 * (@p srcWidth/2 * @p srcHeight/2) size in interleaved manner. Function applies upscale via pixel repetition,
 * and deinterleaves input into 2 separate planes @p dstU and @p dstY.
 *
 * @param pxvTM       context to tile manager
 * @param YUV420To444_U8_Params pointer to function API structure @p xvfYUV420To444_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 */
_XVF_API_ int32_t xvfYUV420To444_U8(xvTileManager *pxvTM, xvfYUV420To444_U8_API_T *YUV420To444_U8_Params);

/**
 * @brief Label input binary image.
 *
 * Labels connected components of a binary image. There are two variants of the algorithm that differ
 * based on the pixel connectivity: 4-connected and 8-connected.
 *
 * @param pxvTM       context to tile manager
 * @param ConnectedComponent_U8U16_Params pointer to function API structure @p xvfConnectedComponent_U8U16_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note
 */
_XVF_API_ int32_t xvfConnectedComponent_U8U16(xvTileManager *pxvTM, xvfConnectedComponent_U8U16_API_T *ConnectedComponent_U8U16_Params);

/**
 * @brief Resize the image.
 *
 * Resize input image into destination image, with scale defined by input and output images.
 * Function takes @p src as input image with width and height as @p srcWidth, @p srcHeight respectivly.
 * Function dose resize based on dimentions of input and output images. The scaled image is available in
 * @p dst output image with dimension of (@p dstWidth, @p dstHeight).
 *
 * @param pxvTM       context to tile manager
 * @param Scale_U8_Params pointer to function API structure @p xvfScale_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *                    error code is returned.
 * @warning none.
 * @note : TODO
 */
_XVF_API_ int32_t xvfScale_U8(xvTileManager *pxvTM, xvfScale_U8_API_T * Scale_U8_Params);

/**
 * @brief Canny edge detection and tracing.
 *
 * Calls xvfCannyEdgeDetect function. If trace_edges input is 1, then calls xvfCannyEdgeTrace function
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
 * @param canny_U8_Params pointer to function API structure @p xvfCanny_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dst and dst_trace should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_ int32_t xvfCanny(xvTileManager *pxvTM, xvfCanny_API_T *canny_Params);

/**
 * @brief median blur filter.
 *
 * blurs input image by taking median in the masked region
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
 * @param medianBlur_U8_Params pointer to function API structure @p xvfMedianBlur_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dst should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_ int32_t xvfMedianBlur_U8(xvTileManager *pxvTM, xvfMedianBlur_U8_API_T *medianBlur_U8_Params);

/**
 * @brief Dilate image.
 *
 * Dilates input image by taking values in masked region into consideration
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
 * @param dilate_U8_Params pointer to function API structure @p xvfDilate_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dst should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_ int32_t xvfDilate_U8(xvTileManager *pxvTM, xvfDilate_U8_API_T *dilate_U8_Params);

/**
 * @brief Erode image.
 *
 * Erodes input image by taking values in masked region into consideration
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
 * @param erode_U8_Params pointer to function API structure @p xvfErode_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dst should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_ int32_t xvfErode_U8(xvTileManager *pxvTM, xvfErode_U8_API_T *erode_U8_Params);

/**
 * @brief Filter image using box filter.
 *
 * Filter input image by using box filter of dimension ksize x ksize
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
 * @param boxFilter_U8_Params pointer to function API structure @p xvfBoxFilter_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dst should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_ int32_t xvfBoxFilter_U8(xvTileManager *pxvTM, xvfBoxFilter_U8_API_T *boxFilter_U8_Params);

/**
 * @brief Filter image using another input image as guiding image.
 *
 * Filter input image by using guiding image
 * Function takes @p src as input frame and generates @p dst as output.
 *
 * @param pxvTM       context to tile manager
 * @param guidedFilter_U8_Params pointer to function API structure @p xvfGuidedFilter_U8_API_T
 *
 * @return If the function succeeds, the return value is XVTM_SUCCESS otherwise non-zero
 *         error code is returned.
 * @warning none.
 * - @p dst should have same dimensions as of @p src.
 * - The function cannot operate in-place.
 * @note
 * - @p borderType supports ZERO_PADDING and EDGE_PADDING type of padding.
 */
_XVF_API_ int32_t xvfGuidedFilter_U8(xvTileManager *pxvTM, xvfGuidedFilter_U8_API_T *guidedFilter_U8_Params);

_XVF_API_ int32_t xvfBilateralFilter(xvTileManager *pxvTM, xvfBilateralFilter_U8_API_T *bilateralFilter_Params);

_XVF_API_ int32_t xvfPyrDown_U8(xvTileManager *pxvTM, xvfPyrDown_U8_API_T *PyrDown_Params);

_XVF_API_ int32_t xvfPyrDown_S16(xvTileManager *pxvTM, xvfPyrDown_S16_API_T *PyrDown_Params);

_XVF_API_ int32_t xvfLKPyrDown_FIK_U8(xvTileManager *pxvTM, xvfLKPyrDownGatherBased_U8_API_T *LKPyrDown_Params);

_XVF_API_ int32_t xvfCornerHarris(xvTileManager *pxvTM, xvfCornerHarris_API_T *CornerHarris_Params);

_XVF_API_ int32_t xvfCensus_U8(xvTileManager *pxvTM, xvfCensus_U8_API_T *census_U8_Params);

_XVF_API_ int32_t xvfFlipHorizontal(xvTileManager *pxvTM, xvfFlipHorizontal_API_T *FlipHorizontal_Params);

_XVF_API_ int32_t xvfFlipVertical(xvTileManager *pxvTM, xvfFlipVertical_API_T *FlipVertical_Params);

_XVF_API_ int32_t xvfFilterFAST_U8(xvTileManager *pxvTM, xvfFilterFAST_API_T *FAST_U8_Params);

_XVF_API_ int32_t xvfFilterFAST_S16(xvTileManager *pxvTM, xvfFilterFAST_API_T *FAST_S16_Params);

_XVF_API_ int32_t xvfNonMaximaSuppression(xvTileManager *pxvTM, xvfNonMaximaSuppression_API_T *NonMaximaSuppression_Params);

_XVF_API_ int32_t xvfNcc(xvTileManager *pxvTM, xvfNcc_API_T *Ncc_Params);

_XVF_API_ int32_t xvfTemplateMatch(xvTileManager *pxvTM, xvfTemplateMatch_API_T *TemplateMatch_Params);

_XVF_API_ int32_t xvfExtractPoints_U8(xvTileManager *pxvTM, xvfExtractPoints_U8_API_T *ExtractPoints_Params);

_XVF_API_ int32_t xvfExtractPoints_S16(xvTileManager *pxvTM, xvfExtractPoints_S16_API_T *ExtractPoints_Params);
_XVF_API_ int32_t xvfThreshold_U8(xvTileManager *pxvTM, xvfThreshold_U8_API_T *Threshold_Params);
_XVF_API_ int32_t xvfCornerHarris_NonMaxima(xvTileManager *pxvTM, xvfCornerHarrisNonMaxima_API_T *CornerHarrisNMS_Params);
_XVF_API_ int32_t xvfsort_S16(xvTileManager *pxvTM, xvfSort_S16_API_T *Sort_S16_Params);
_XVF_API_ int32_t xvfExtractPoints_S32(xvTileManager *pxvTM, xvfExtractPoints_S32_API_T *ExtractPoints_Params);
_XVF_API_ int32_t xvfExtractKeyPoints_U8(xvTileManager *pxvTM, xvfExtractKeyPoints_U8_API_T *ExtractPoints_Params);

_XVF_API_ int32_t xvfCalcHist(xvTileManager *pxvTM, xvfEqualizeHist_API_T *EqualizeHist_Params);

_XVF_API_ int32_t xvfEqualizeHist(xvTileManager *pxvTM, xvfEqualizeHist_API_T *EqualizeHist_Params);

_XVF_API_ int32_t xvfEqualizeHist_LUT(xvTileManager *pxvTM, xvfEqualizeHist_API_T *equalizeHist_Params);

_XVF_API_ int32_t xvfPyrUp_U8(xvTileManager *pxvTM, xvfPyrUp_U8_API_T *PyrUp_Params);

_XVF_API_ int32_t xvfPyrUp_S16(xvTileManager *pxvTM, xvfPyrUp_S16_API_T *PyrUp_Params);

_XVF_API_ int32_t xvfSepFilter2d_R_U8(xvTileManager *pxvTM, xvfSepFilter2d_R_U8_API_T *SepFilter2d_R_U8_Params);

_XVF_API_ int32_t xvfSepFilter2d_R_S16(xvTileManager *pxvTM, xvfSepFilter2d_R_S16_API_T *SepFilter2d_R_S16_Params);

_XVF_API_ int32_t xvfSepFilter2d_D_U8(xvTileManager *pxvTM, xvfSepFilter2d_D_U8_API_T *SepFilter2d_D_U8_Params);

_XVF_API_ int32_t xvfSepFilter2d_D_S16(xvTileManager *pxvTM, xvfSepFilter2d_D_S16_API_T *SepFilter2d_D_S16_Params);

_XVF_API_ int32_t xvfFilter2d_R_U8(xvTileManager *pxvTM, xvfFilter2d_R_U8_API_T *Filter2d_R_U8_Params);

_XVF_API_ int32_t xvfFilter2d_R_S16(xvTileManager *pxvTM, xvfFilter2d_R_S16_API_T *Filter2d_R_S16_Params);

_XVF_API_ int32_t xvfFilter2d_D_U8(xvTileManager *pxvTM, xvfFilter2d_D_U8_API_T *Filter2d_D_U8_Params);

_XVF_API_ int32_t xvfFilter2d_D_S16(xvTileManager *pxvTM, xvfFilter2d_D_S16_API_T *Filter2d_D_S16_Params);

_XVF_API_ int32_t xvfLaplacianPyrDown_U8(xvTileManager *pxvTM, xvfLaplacianPyrDown_U8_API_T *LaplacianPyrDown_U8_Params);

_XVF_API_ int32_t xvfLaplacianReconstruct_S16(xvTileManager *pxvTM, xvfLaplacianReconstruct_S16_API_T *LaplacianReconstruct_S16_Params);

_XVF_API_ int32_t xvfLaplacianReconstruct2_S16(xvTileManager *pxvTM, xvfLaplacianReconstruct2_S16_API_T *LaplacianReconstruct2_S16_Params);

_XVF_API_ int32_t xvfLBP_U8(xvTileManager *pxvTM, xvfLBP_U8_API_T *LBP_U8_Params);

_XVF_API_ int32_t xvfMLBP_U8(xvTileManager *pxvTM, xvfLBP_U8_API_T *LBP_U8_Params);

_XVF_API_ int32_t xvfULBP_U8(xvTileManager *pxvTM, xvfLBP_U8_API_T *LBP_U8_Params);

_XVF_API_ int32_t xvfMCT_U8U16(xvTileManager *pxvTM, xvfMCT_API_T *MCT_Params);

_XVF_API_ int32_t xvfMCT_S16U16(xvTileManager *pxvTM, xvfMCT_S16U16_API_T *MCT_S16U16_Params);

_XVF_API_ int32_t xvfBoxFilter_S16(xvTileManager *pxvTM, xvfBoxFilter_S16_API_T *BoxFilter_S16_Params);

_XVF_API_ int32_t xvfFilterGaussian_R_U8(xvTileManager *pxvTM, xvfFilterGaussian_U8_API_T *filterGaussian_U8_Params);

_XVF_API_ int32_t xvfConvolve_RS_U8(xvTileManager *pxvTM, xvfConvolve_RS_U8_API_T *Convolve_RS_U8_Params);

_XVF_API_ int32_t xvfUpsample2XNearest_I8(xvTileManager *pxvTM, xvfUpsample2XNearest_I8_API_T *Upsample2XNearest_I8_Params);

_XVF_API_ int32_t xvfLaplacian3x3_U8S16(xvTileManager *pxvTM, xvfLaplacian3x3_U8S16_API_T *Laplacian3x3_U8S16_Params);
_XVF_API_ int32_t xvfLaplacian7x7_U8S16(xvTileManager *pxvTM, xvfLaplacian7x7_U8S16_API_T *Laplacian7x7_U8S16_Params);

_XVF_API_ int32_t xvfRemapNearest_I8(xvTileManager *pxvTM, xvfRemapNearest_I8_API_T *RemapNearest_I8_Params);

_XVF_API_ int32_t xvfCornerShiTomasi(xvTileManager *pxvTM, xvfCornerShiTomasi_API_T *CornerShiTomasi_Params);

_XVF_API_ int32_t xvfOpticalFlowBM_U8(xvTileManager *pxvTM, xvfOpticalFlowBM_U8_API_T *OpticalFlowBM_Params);

_XVF_API_ int32_t xvfPrepareHoughLines(xvTileManager *pxvTM, xvfHoughLines_API_T *HoughLines_Params);

_XVF_API_ int32_t xvfGatherLocationsEq(xvTileManager *pxvTM, xvfGatherLocationsEq_API_T *GatherLocationsEq_Params);

_XVF_API_ int32_t xvfHoughLinesTransform(xvTileManager *pxvTM, xvfHoughLinesTransform_API_T *HoughLinesTransform_Params);

_XVF_API_ int32_t xvfHoughLinesExtract(xvTileManager *pxvTM, xvfHoughLinesExtract_API_T *HoughLinesExtract_Params);

_XVF_API_ int32_t xvfCircleFilter_U8(xvTileManager *pxvTM, xvfCircleFilter_U8_API_T *circleFilter_U8_Params);

_XVF_API_ int32_t xvfBilateralFilter(xvTileManager *pxvTM, xvfBilateralFilter_U8_API_T *bilateralFilter_Params);

_XVF_API_ int32_t xvfCircleFilter_U16_U8(xvTileManager *pxvTM, xvfCircleFilter_U16_U8_API_T *circleFilter_U16_U8_Params);

_XVF_API_ int32_t xvfNonLocalMeans(xvTileManager* pxvTM, xvfNonLocalMeans_U8_API_T* nonlocalMeans_Params);
_XVF_API_ int32_t xvfYUV420ToRGB_U8_NV12_BT601(xvTileManager *pxvTM, xvfYUVToRGB_420_NV12_BT601_U8_API_T *YUVToRGB_420_NV12_BT601_U8_Params);
_XVF_API_ int32_t xvfRGBToYUV_420_NV21_BT601_U8(xvTileManager *pxvTM, xvfRGBToYUV_NV21_BT601_U8_API_T *RGBToYUV_NV21_BT601_U8_Params);
_XVF_API_ int32_t xvfThreshTriangle(xvTileManager *pxvTM, xvfThreshTriangle_API_T *ThreshTriangle_Params);
_XVF_API_ int32_t xvfThreshTriangle_U32(xvTileManager *pxvTM, xvfThreshTriangle_API_T *ThreshTriangle_Params);

#endif
