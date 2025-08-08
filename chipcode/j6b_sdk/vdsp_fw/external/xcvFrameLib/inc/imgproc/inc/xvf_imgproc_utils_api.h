/*
 * Copyright (c) 2021 - 2023 Cadence Design Systems Inc. ALL RIGHTS RESERVED.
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
#ifndef XVF_IMGPROC_UTILS_API_H__
#define XVF_IMGPROC_UTILS_API_H__

XI_ERR_TYPE xiCanny_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile dx_tile, xi_pTile dy_tile, uint32_t edge, uint32_t kernelType, int updateOnlyFlag);
XI_ERR_TYPE xiCannyTraceEdges_SetupTiles(xi_pTile src_overlapped_tile, xi_pTile src_tile, xi_pTile dst_overlapped_tile, xi_pTile dst_tile, xi_pTile tmp_tile, int overlap, uint32_t edge, int updateOnlyFlag);

XI_ERR_TYPE xiMedianBlur_U8_SetupTiles(xi_tile *src, xi_tile *dst, int32_t mask_width, int32_t mask_height, int updateOnlyFlag);
XI_ERR_TYPE xiDilatePattern_U8_SetupTiles(xi_tile *src, xi_tile *dst,xi_tile *tmp, int32_t mask_width, int32_t mask_height, int updateOnlyFlag);
XI_ERR_TYPE xiErodePattern_U8_SetupTiles(xi_tile *src, xi_tile *dst,xi_tile *tmp, int32_t mask_width, int32_t mask_height, int updateOnlyFlag);
XI_ERR_TYPE xiBoxFilter_U8_SetupTiles(xi_tile *src, xi_tile *dst, xi_tile *tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiIntegralImage_U8U32_SetupTiles(xi_pTile src,  xi_pTile dst_left,  xi_pTile dst_top, xi_pTile dst, int32_t updateOnlyFlag);
XI_ERR_TYPE xiResizeBilinear3_U8U16_Q8_8_SetupTiles(const xi_pTile src, xi_pTile dst, XI_Q13_18 xscale, XI_Q13_18 yscale, XI_Q13_18 xshift, XI_Q13_18 yshift,  int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2D_7x7_U16_SetupTiles(const xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2D_9x9_U16_SetupTiles(const xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2D_11x11_U16_SetupTiles(const xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2D_13x13_U16_SetupTiles(const xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2D_17x17_U16_SetupTiles(const xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2D_21x21_U16_SetupTiles(const xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiSobel_3x3_U8S16_SetupTiles(xi_pTile src, xi_pTile dst_dx, xi_pTile dst_dy, int updateOnlyFlag);
XI_ERR_TYPE xiSobel_5x5_U8S16_SetupTiles(xi_pTile src, xi_pTile dst_dx, xi_pTile dst_dy, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_U8_RGBToGray_SetupTiles(xi_pTile r, xi_pTile g, xi_pTile b, xi_pTile y, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_U8_RGBToGray_interleaved_SetupTiles(xi_pTile src,xi_pTile srcR, xi_pTile srcG, xi_pTile srcB, xi_pTile dstY, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_U8_RGB2YUV_420_BT709_SetupTiles(xi_pTile rgb, xi_pTile y, xi_pTile u, xi_pTile v, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_420_BT709_SetupTiles(xi_pTile y, xi_pTile u, xi_pTile v, xi_pTile rgb, int updateOnlyFlag);
XI_ERR_TYPE xiTranspose_I8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiGaussianBlur_3x3_U8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiGaussianBlur_5x5_U8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiGaussianBlur_9x9_U8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp,int updateOnlyFlag);
XI_ERR_TYPE xiWarpAffineBilinear_U8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, const xi_affine_fpt affineInvFpt,
    int frameHeight, int frameWidth, int frameBorderType, int updateOnlyFlag);
XI_ERR_TYPE xiWarpAffineNearest_I8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, const xi_affine_fpt affineInvFpt,
    int frameHeight, int frameWidth, int frameBorderType, int updateOnlyFlag);
XI_ERR_TYPE xiWarpPerspective_U8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, const xi_perspective_fpt *perspectiveInvFpt,
    int frameHeight, int frameWidth, int frameBorderType, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_UnpackUV_U8_SetupTiles(xi_pTile srcUV, xi_pTile dst_U, xi_pTile dst_V, int updateOnlyFlag);
XI_ERR_TYPE xiConnectedComponents_ocv_I8U16_applyLUT_SetupTiles(xi_pTile src, xi_pTile dst, int32_t updateOnlyFlag);
XI_ERR_TYPE xiConnectedComponents_ocv_I8U16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile dststart, int32_t updateOnlyFlag);
XI_ERR_TYPE xiResizeNearest_I8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, XI_Q13_18 scale_x, XI_Q13_18 scale_y, int updateOnlyFlag);
XI_ERR_TYPE xiResizeBilinear2_U8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, XI_Q13_18 scale_x, XI_Q13_18 scale_y, int updateOnlyFlag);
XI_ERR_TYPE xiGuidedFilter_U8_SetupTiles(xi_pTile gd, xi_pTile src, xi_pTile dst, xi_pTile tmp, int updateOnlyFlag);
XI_ERR_TYPE xiBilateralFilter_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag, int kernelSize, int bytesPerPel);
XI_ERR_TYPE xiPyrDown_U8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiPyrDown_S16_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiCensus_U8_SetupTiles(xi_tile *src, xi_tile *dst, int updateOnlyFlag);
XI_ERR_TYPE xiFlipHorizontal_SetupTiles(xi_pTile src, xi_pTile dst, int frameBorderType,
		int updateOnlyFlag, uint32_t bytesPerPel);
XI_ERR_TYPE xiFlipVertical_SetupTiles(xi_pTile src, xi_pTile dst, int frameBorderType,
		int updateOnlyFlag, uint32_t bytesPerPel);
XI_ERR_TYPE xiNonMaximaSuppression_SetupTiles(xi_pTile src_p, xi_pTile src, xi_pTile src_n, xi_pTile dst, uint32_t bytesPerPel, uint32_t dim, int updateOnlyFlag);
XI_ERR_TYPE xiNcc_SetupTiles(xi_pTile src, xi_pTile tmpl, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiTemplateMatch_SetupTiles(xi_pTile src, xi_pTile tmpl, xi_pTile srcsqr, xi_pTile tmplsqr,
		xi_pTile dst, uint32_t tmplMatchType, int updateOnlyFlag);
XI_ERR_TYPE xiResizeArea_I8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst,xi_pTile tmp, XI_Q13_18 scale_x, XI_Q13_18 scale_y, int updateOnlyFlag);
XI_ERR_TYPE xiResizeBicubic_I8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, XI_Q13_18 scale_x, XI_Q13_18 scale_y, int updateOnlyFlag);
XI_ERR_TYPE xiSort_S16_SetupTiles(xi_tile *src, xi_tile *dst,xi_tile *tmp_k,xi_tile *tmp_v, int updateOnlyFlag);
XI_ERR_TYPE xiCalcHist_SetupTiles(xi_tile *src, xi_tile *dst, xi_tile *tmp, int updateOnlyFlag);
XI_ERR_TYPE xiCalcHist_applyLUT_SetupTiles(xi_tile *src, xi_tile *dst, int updateOnlyFlag);
XI_ERR_TYPE xiPyrUp_U8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiPyrUp_S16_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2d_R_U8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2d_R_S16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2d_D_U8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiSepFilter2d_D_S16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiFilter2d_R_U8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiFilter2d_R_S16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiFilter2d_D_U8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiFilter2d_D_S16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiLaplacianPyrDown_U8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile dst_next, int updateOnlyFlag);
XI_ERR_TYPE xiLaplacianReconstruct_S16_SetupTiles(xi_pTile src,xi_pTile laplacian, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiLaplacianReconstruct2_S16_SetupTiles(xi_pTile src,xi_pTile laplacian, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiLBP_U8_SetupTiles(xi_pTile src, xi_pTile dst,int kernel_type, int updateOnlyFlag);
XI_ERR_TYPE xiMLBP_U8_SetupTiles(xi_pTile src, xi_pTile dst,int kernel_type, int updateOnlyFlag);
XI_ERR_TYPE xiULBP_U8_SetupTiles(xi_pTile src, xi_pTile dst,int kernel_type, int updateOnlyFlag);
XI_ERR_TYPE xiMCT_U8U16_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiMCT_S16U16_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiBoxFilter_S16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp, int32_t ksize, int updateOnlyFlag);
XI_ERR_TYPE xiGaussianBlur_3x3_R_U8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiConvolve_RS_U8_SetupTiles(xi_pTile src, xi_pTile dst,int32_t kwidth,int32_t kheight, int updateOnlyFlag);
XI_ERR_TYPE xiUpsample2XNearest_I8_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiLaplacian3x3_U8S16_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiRemapNearest_I8_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile map,float scalex,float scaley, int updateOnlyFlag);
XI_ERR_TYPE xiOpticalFlowBM_SetupTiles(xi_pTile src_p, xi_pTile src_n,xi_pTile dst_x,xi_pTile dst_y, int updateOnlyFlag,xi_size block,xi_size shift);
XI_ERR_TYPE xiPrepareHoughLines_SetupTiles(xi_tile *dstLUT, int updateOnlyFlag);
XI_ERR_TYPE xiGatherLocationsEq_SetupTiles(xi_tile *src, xi_tile *locations, int32_t max_dst_size, int32_t updateOnlyFlag);
XI_ERR_TYPE xiHoughLinesTransform_SetupTiles(xi_tile *src, xi_tile *dst, xi_tile *lut, xi_size mapSize, int32_t updateOnlyFlag);
XI_ERR_TYPE xiHoughLinesExtract_SetupTiles(xi_tile *src, xi_tile *dst, xi_tile *buff, xi_size mapSize, int32_t updateOnlyFlag);
XI_ERR_TYPE xiCircleFilter_U8_SetupTiles(xi_pTile src, xi_pTile dst,xi_pTile rad, xi_pTile tmp, int32_t edge_sz, int updateOnlyFlag);
XI_ERR_TYPE xiResizeLancoz_I8_Q13_18_SetupTiles(xi_pTile src, xi_pTile dst, XI_Q11_20 scale_x, XI_Q11_20 scale_y, int updateOnlyFlag);
XI_ERR_TYPE xiNonLocalMeans_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag, int searchwindowsize,int templatewindowsize, int bytesPerPel); 
XI_ERR_TYPE xiBilateralFilter_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag, int kernelSize, int bytesPerPel); XI_ERR_TYPE xiCircleFilter_U16_U8_SetupTiles(xi_pTile src, xi_pTile dst,xi_pTile weight,xi_pTile rad, xi_pTile tmp, int32_t edge_sz, int updateOnlyFlag);
XI_ERR_TYPE xiCircleFilter_U16_U8_SetupTiles(xi_pTile src, xi_pTile dst,xi_pTile weight,xi_pTile rad, xi_pTile tmp, int32_t edge_sz, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_U8_YUV2RGB_420_BT601_SetupTiles(xi_pTile srcY, xi_pTile srcUV, xi_pTile dstRGB, int updateOnlyFlag);
XI_ERR_TYPE xiCvtColor_U8_RGB2YUV_NV21_BT601_SetupTiles(xi_pTile src, xi_pTile dstY, xi_pTile dstUV, int updateOnlyFlag);
XI_ERR_TYPE xiCalcHist_U8U16_SetupTiles(xi_tile *src, xi_tile *dst, xi_tile *tmp, int updateOnlyFlag);
XI_ERR_TYPE xiCalcHist_U8U32_SetupTiles(xi_tile *src, xi_tile *dst, xi_tile *tmp, int updateOnlyFlag);
XI_ERR_TYPE xiThreshold2_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag);
XI_ERR_TYPE xiLaplacian7x7_U8S16_SetupTiles(xi_pTile src, xi_pTile dst, xi_pTile tmp,int updateOnlyFlag);
#endif //IMGPROC_UTILS_API_H__
