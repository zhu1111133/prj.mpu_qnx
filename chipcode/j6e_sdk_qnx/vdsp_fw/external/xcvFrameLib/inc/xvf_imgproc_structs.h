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
#ifndef _IMGPROC_FRAME_STRUCTS_H_
#define _IMGPROC_FRAME_STRUCTS_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * Argument structure used for function xvfFilterSobel_U8S16().
 *
 * @param height      image height for src and dst
 * @param width       image width for src and dst
 * @param srcPitch    image pitch for src
 * @param dstPitch    image pitch for dst @p height
 * @param borderType  indicates type of padding to be used for pixels outside frame.
 * @param kernelType  kernelType = 3x3 or 5x5 (3x3 will be supported right now)
 * @param tileWidth   width of tile for IVP processing
 * @param tileHeight  height of tile for IVP processing
 * @param src         source image pointer
 * @param dstX        output array with computed x derivative
 * @param dstY        output array with computed y derivative 
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       kernelType;
    xi_bool       normalize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint16_t      *dstX;
    uint16_t      *dstY;    
} xvfFilterSobel_U8S16_API_T;

/**
 * Argument structure used for function xvfFilterGaussian_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelType     kernelType = 3x3 or 5x5 (3x3 will be supported right now)
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       kernelType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    float32_t     sigma;
} xvfFilterGaussian_U8_API_T;

/**
 * Argument structure used for function xvfCanny_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelType     kerlenType = U8 or S16
 * @param kernelSize     kernelSize = 3x3 or 5x5 (3x3 will be supported right now)
 * @param norm           norm = L1 or L2
 * @param low_thresh     low threshold for deciding canny edge
 * @param high_thresh    high threshold for deciding canny edge
 * @param trace_edges    boolean flag to trace or not trace edges
 * @param src            source image pointer
 * @param dst            edge detection destination image pointer
 * @param dst_trace      edge tracing destination img pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       kernelSize;
	int32_t       kernelType;
	int32_t       norm;
    uint32_t      low_thresh;
    uint32_t      high_thresh;
    int32_t       overlap;
    bool          trace_edges;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    uint8_t       *dst;
    uint8_t       *dst_trace;
} xvfCanny_API_T;

/**
 * Argument structure used for function xvfMedianBlur_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param mask_width     width of mask
 * @param mask_height    height of mask *
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param mask           pointer to mask data
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       mask_width;
    int32_t       mask_height;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    uint8_t      *mask;
} xvfMedianBlur_U8_API_T;

/**
 * Argument structure used for function xvfDilate_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param mask_width     width of mask
 * @param mask_height    height of mask
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param mask           pointer to mask data
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       mask_width;
    int32_t       mask_height;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    uint8_t       *mask;
} xvfDilate_U8_API_T;

/**
 * Argument structure used for function xvfErode_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param mask_width     width of mask
 * @param mask_height    height of mask *
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param mask           pointer to mask data
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       mask_width;
    int32_t       mask_height;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    uint8_t       *mask;
} xvfErode_U8_API_T;

/**
 * Argument structure used for function xvfBoxFilter_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          box filter dimension ksize x ksize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfBoxFilter_U8_API_T;

/**
 * Argument structure used for function xvfGuidedFilter_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param gdWidth        guiding image width
 * @param gdHeight       guiding image height
 * @parag gdPitch        guiding image pitch
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param eps			 eps value as input
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param guide          guiding image pointer
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      gdHeight;
    uint32_t      gdWidth;
    uint32_t      gdPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    double64_t    eps;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
	const uint8_t *guide;
    const uint8_t *src;
    uint8_t       *dst;
} xvfGuidedFilter_U8_API_T;

/**
 * Argument structure used for function xvfRGBToYUV420_U8().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitchY      pitch for destination image Y plane
 * @param dstPitchUV     pitch for destination image U and V planes
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer to RGB
 * @param dstY           destination image Y plane pointer
 * @param dstU           destination image U plane pointer
 * @param dstV           destination image V plane pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitchY;
    uint32_t      dstPitchUV;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *srcRGB;
    uint8_t       *dstY;
    uint8_t       *dstU;
    uint8_t       *dstV;
} xvfRGBToYUV420_U8_API_T;

/**
 * Argument structure used for function xvfYUV420ToRGB_U8().
 * @param height      image height for src and dst
 * @param width       image width for src and dst
 * @param srcPitchY   pitch for source image Y plane
 * @param srcPitchUV  pitch for source image U and V plane
 * @param dstPitch    pitch for destination
 * @param tileWidth   width of tile for IVP processing
 * @param tileHeight  height of tile for IVP processing
 * @param srcY        source image Y plane pointer
 * @param srcU        source image U plane pointer
 * @param srcV        source image V plane pointer
 * @param dstRGB      destination image pointer to RGB
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitchY;
    uint32_t      srcPitchUV;
    uint32_t      dstPitch;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *srcY;
    const uint8_t *srcU;
    const uint8_t *srcV;
    uint8_t       *dstRGB;
} xvfYUV420ToRGB_U8_API_T;

/**
 * Argument structure used for function xvfRGBToGray_U8().
 * @param height          image height for src and dst
 * @param width           image width for src and dst
 * @param srcPitchR       image pitch for src R
 * @param srcPitchG       image pitch for src G
 * @param srcPitchB       image pitch for src B
 * @param dstPitchY       pitch for destination image Y plane
 * @param tileWidth       width of tile for IVP processing
 * @param tileHeight      height of tile for IVP processing
 * @param srcR            source image pointer to R component
 * @param srcG            source image pointer to G component
 * @param srcB            source image pointer to B component
 * @param dstY            destination image Y plane pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitchR;
    uint32_t      srcPitchG;
    uint32_t      srcPitchB;
    uint32_t      dstPitchY;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *srcR;
    const uint8_t *srcG;
    const uint8_t *srcB;
    uint8_t       *dstY;
} xvfRGBToGray_U8_API_T;

/**
 * Argument structure used for function xvfTranspose_U8().
 * @param srcHeight  image height for src
 * @param srcWidth   image width for src
 * @param srcPitch   image pitch for src
 * @param dstPitch   image pitch for dst
 * @param src        source image pointer
 * @param dst        destination image pointer
 */
typedef struct {
    uint32_t      srcHeight;
    uint32_t      srcWidth;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfTranspose_U8_API_T;

/**
 * Argument structure used for function xvfRGBToGray_interleaved_U8().
 * @param height          image height for src and dst
 * @param width           image width for src and dst
 * @param srcPitchR       image pitch for src R
 * @param srcPitchG       image pitch for src G
 * @param srcPitchB       image pitch for src B
 * @param dstPitchY       pitch for destination image Y plane
 * @param tileWidth       width of tile for IVP processing
 * @param tileHeight      height of tile for IVP processing
 * @param srcR            source image pointer to R component
 * @param srcG            source image pointer to G component
 * @param srcB            source image pointer to B component
 * @param dstY            destination image Y plane pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitchY;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dstY;
} xvfRGBToGray_interleaved_U8_API_T;

/**
 * Argument structure used for function test_xvfIntegralImage_U8U32().
 * @param srcWidth       image width for @p src image
 * @param srcHeight      image height for @p src image
 * @param srcStride      image pitch for @p src image
 * @param dstPitch       image pitch for @p dst image
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t     srcWidth;
    uint32_t     srcHeight;
    uint32_t     srcStride;
    uint32_t     dstStride;
    uint32_t     tileWidth;
    uint32_t     tileHeight;
    uint8_t      *src;
    uint32_t     *dst;
}xvfIntegralImage_U8U32_API_t;

/**
 * Argument structure used for function xvfAffineTransform_U8().
 * @param srcHeight      image height for @p src image
 * @param srcWidth       image width for @p src image
 * @param srcPitch       image pitch for @p src image
 * @param dstHeight      image height for @p dst image
 * @param dstWidth       image width for @p dst image
 * @param dstPitch       image pitch for @p dst image
 * @param borderType     indicates type of padding to be used for pixels outside frame.
 * @param interpolationType  interpolation type used by kernel
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param affineMatrix   inverse affine matrix coefficients in float array
 */
typedef struct {
    uint32_t      srcHeight;
    uint32_t      srcWidth;
    uint32_t      srcPitch;
    uint32_t      dstHeight;
    uint32_t      dstWidth;
    uint32_t      dstPitch;
    int32_t       borderType;
    enum xvfInterpolationType interpolationType;
    uint32_t     tileWidth;
    uint32_t     tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    const float   *affineMatrix;
} xvfAffineTransform_U8_API_T;

/**
 * Argument structure used for function xvfPerspectiveTransform_U8().
 * @param srcHeight      image height for @p src image
 * @param srcWidth       image width for @p src image
 * @param srcPitch       image pitch for @p src image *
 * @param dstHeight      image height for @p dst image
 * @param dstWidth       image width for @p dst image
 * @param dstPitch       image pitch for @p dst image
 * @param borderType     indicates type of padding to be used for pixels outside frame.
 * @param interpolationType  interpolation type used by kernel
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param perspectiveMatrix   inverse perspective matrix coefficients in float array
 */
typedef struct {
    uint32_t      srcHeight;
    uint32_t      srcWidth;
    uint32_t      srcPitch;
    uint32_t      dstHeight;
    uint32_t      dstWidth;
    uint32_t      dstPitch;
    uint32_t      borderType;
    enum xvfInterpolationType interpolationType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    const float   *perspectiveMatrix;
} xvfPerspectiveTransform_U8_API_T;

/**
 * Argument structure used for function xvfYUV420To444_U8().
 * @param srcHeight   image height for src and dst
 * @param srcWidth    image width for src and dst
 * @param srcPitchUV  pitch for source image UV plane
 * @param dstPitchUV  pitch for destination image U and V planes
 * @param srcUV       source interleaved image UV pointer
 * @param dstU        destination image U pointer
 * @param dstV        destination image V pointer
 */
typedef struct {
    uint32_t       srcHeight;
    uint32_t       srcWidth;
    uint32_t       srcPitchUV;
    uint32_t       dstPitchUV;
    int32_t		   tileWidth;
    int32_t		   tileHeight;
    const uint8_t  *srcUV;
    const uint8_t  *dstU;
    const uint8_t  *dstV;
} xvfYUV420To444_U8_API_T;

/**
 * Argument structure used for function xvfConnectedComponent_U8U16().
 * @params srcWidth        image height for src
 * @params srcHeight       image width for src
 * @params srcStride       pitch for source image
 * @params dstStride       pitch for destination image
 * @params ConectivityType connectivity type
 * @params src             source image pointer
 * @params dst             destination image pointer
 */
typedef struct {
    uint32_t      srcWidth;
    uint32_t      srcHeight;
    uint32_t      srcStride;
    uint32_t      dstStride;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    enum xvfConectivityType ConectivityType;
    const uint8_t *src;
    uint16_t      *dst;
} xvfConnectedComponent_U8U16_API_T;

/**
 * Argument structure used for function xvfxvfScale_U8().
 * @params srcWidth      Source Image width
 * @params srcHeight     Source Image height
 * @params srcStride     Stride of source image. If set to 0, srcStride=srcWidth as default
 * @params dstWidth      Destination Image width
 * @params dstHeight     Destination Image height
 * @params dstStride     Stride of Destination image.  If set to 0, dstStride=dstWidth as default
 * @params interpolation The interpolation method used for scaling
 * @params src           Input image
 * @params dst           Output image
 */
typedef struct {
    uint32_t      srcWidth;
    uint32_t      srcHeight;
    uint32_t      srcStride;
    uint32_t      dstWidth;
    uint32_t      dstHeight;
    uint32_t      dstStride;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    double64_t 		  inv_scaleX;
    double64_t 		  inv_scaleY;
    uint32_t 		  dsize_zero_flag;
    enum xvfInterpolationType interpolation;
    const uint8_t *src;
    uint8_t       *dst;
} xvfScale_U8_API_T;

/**
 * Argument structure used for function xvfBilaterFilter_U8/S16().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelSize     kernelSize = 5 for 5x5 and 9 for 9x9
 * @param bytesPerPel	 1 for U8 variants and 2 for S16 variants.
 * @param sigma			 sigma value for LUT generation
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       kernelSize;
    uint32_t	  bytesPerPel;
    float 		  sigma;
	float   	  spaceSigma;
    int32_t		  tileWidth;
    int32_t		  tileHeight;	
    const void    *src;
    void          *dst;    
} xvfBilateralFilter_U8_API_T;
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    uint32_t      templatewindowsize;
    uint32_t      searchewindowsize;
    uint32_t	  bytesPerPel;
    float 		  sigma;
    float   	  spaceSigma;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t       lut_size;
    uint8_t       norm_type;
    const void* src;
    void* dst;
    void* lut_ptr;

} xvfNonLocalMeans_U8_API_T;


/**
 * Argument structure used for function xvfPyrDown_U8().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @params dst           Output image
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfPyrDown_U8_API_T;

/**
 * Argument structure used for function xvfLKTrackPoint_U8().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param numPryLevels	 number of pyramid layers
 * @param winWidth	 	 window width
 * @param winHeight	 	 window height
 * @param prev            source image pointer
 * @param next            source next image pointer
 * @param  pointsToTrack  Points to track pointer
 * @param  trackedPoint   Tracked points pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    float 		  minEigThreshold;
    float 		  criteria_epsilon;
    int32_t		  maxIters;
    int32_t       numPoints;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  winWidth;
    int32_t		  winHeight;
    const uint8_t *prev;
    const uint8_t *next;
    xi_point_f *pointsToTrack;
    xi_point_f *trackedPoint;
} xvfLKTrackPoint_U8_API_T;

/**
 * Argument structure used for function xvfLKTrackPoint_U8().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param numPryLevels	 number of pyramid layers
 * @param winWidth	 	 window width
 * @param winHeight	 	 window height
 * @param prev            source image pointer
 * @param next            source next image pointer
 * @param  pointsToTrack  Points to track pointer
 * @param  trackedPoint   Tracked points pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    float 		  minEigThreshold;
    float 		  criteria_epsilon;
    int32_t		  maxIters;
    int32_t       numPoints;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  winWidth;
    int32_t		  winHeight;
    const uint8_t *prev;
    const uint8_t *next;
    xi_point_fpt *pointsToTrack;
    xi_point_fpt *trackedPoint;
} xvfLKTrackPointGatherBased_U8_API_T;

/**
 * Argument structure used for function xvfCornerHarris().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelSize	 kernel size - 3, 5 etc
 * @param blockSize		 covariance block size
 * @param bytesPerPelSrc	number of bytes per pixel for src 1 for U8, 2 for S16
 * @param bytesPerPelDst	number of bytes per pixel for dst 2 for S16, 4 for S32
 * @param sensivity		 sensivity parameter
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    uint32_t      borderType;
    uint32_t      kernelSize;
    uint32_t      blockSize;
    uint32_t	  bytesPerPelSrc;
    uint32_t	  bytesPerPelDst;
    float		  sensivity;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    void          *dst;
} xvfCornerHarris_API_T;

#define MAX_PYRAMID	10
/**
 * Argument structure used for function xvfLKPyrDown_U8().
 * @param height         image height for level 0
 * @param width          image width for level 0
 * @param srcPitch       image pitch for level 0
 * @param  minEigThreshold	minimum threshold for termination
 * @param  criteria_epsilon	epsilon value
 * @param  maxIters		 maximum iterations for termination
 * @param  numPoints	 number of points to be tracked
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param numPryLevels	 number of pyramid layers
 * @param winWidth	 	 window width
 * @param winHeight	 	 window height
 * @param PyrTileWidth   Tile width
 * @param PyrTileWidth   Tile height
 * @param prev           array of pointers of previous image pyramid
 * @param next           array of pointers of next image pyramid
 * @param pointsToTrack  points to track
 * @param trackedPoint	 tracked points
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    float 		  minEigThreshold;
    float 		  criteria_epsilon;
    int32_t		  maxIters;
    int32_t       numPoints;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  winWidth;
    int32_t		  winHeight;
    int32_t		  PyrTileWidth;
    int32_t		  PyrTileHeight;
    uint8_t *prev[MAX_PYRAMID];
    uint8_t *next[MAX_PYRAMID];
    xi_point_f *pointsToTrack;
    xi_point_f *trackedPoint;
} xvfLKPyrDown_U8_API_T;

/**
 * Argument structure used for function xvfLKPyrDown_U8().
 * @param height         image height for level 0
 * @param width          image width for level 0
 * @param srcPitch       image pitch for level 0
 * @param  minEigThreshold	minimum threshold for termination
 * @param  criteria_epsilon	epsilon value
 * @param  maxIters		 maximum iterations for termination
 * @param  numPoints	 number of points to be tracked
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param numPryLevels	 number of pyramid layers
 * @param winWidth	 	 window width
 * @param winHeight	 	 window height
 * @param PyrTileWidth   Tile width
 * @param PyrTileWidth   Tile height
 * @param prev           array of pointers of previous image pyramid
 * @param next           array of pointers of next image pyramid
 * @param pointsToTrack  points to track
 * @param trackedPoint	 tracked points
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    float 		  minEigThreshold;
    float 		  criteria_epsilon;
    int32_t		  maxIters;
    int32_t       numPoints;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  winWidth;
    int32_t		  winHeight;
    int32_t		  PyrTileWidth;
    int32_t		  PyrTileHeight;
    uint8_t *prev[MAX_PYRAMID];
    uint8_t *next[MAX_PYRAMID];
    xi_point_fpt *pointsToTrack;
    xi_point_fpt *trackedPoint;
} xvfLKPyrDownGatherBased_U8_API_T;


/**
 * Argument structure used for function xvfPyrDown_S16().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int16_t *src;
    int16_t       *dst;
} xvfPyrDown_S16_API_T;

/**
 * Argument structure used for function xvfLKTrackPoint_S16().
 * @param height         image height for level 0
 * @param width          image width for level 0
 * @param srcPitch       image pitch for level 0
 * @param  minEigThreshold	minimum threshold for termination
 * @param  criteria_epsilon	epsilon value
 * @param  maxIters		 maximum iterations for termination
 * @param  numPoints	 number of points to be tracked
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param numPryLevels	 number of pyramid layers
 * @param winWidth	 	 window width
 * @param winHeight	 	 window height
 * @param PyrTileWidth   Tile width
 * @param PyrTileWidth   Tile height
 * @param prev           array of pointers of previous image pyramid
 * @param next           array of pointers of next image pyramid
 * @param pointsToTrack  points to track
 * @param trackedPoint	 tracked points
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    float 		  minEigThreshold;
    float 		  criteria_epsilon;
    int32_t		  maxIters;
    int32_t       numPoints;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  winWidth;
    int32_t		  winHeight;
    const int16_t *prev;
    const int16_t *next;
    xi_point_f *pointsToTrack;
    xi_point_f *trackedPoint;
} xvfLKTrackPoint_S16_API_T;

/**
 * Argument structure used for function xvfLKPyrDown_S16().
 * @param height         image height for level 0
 * @param width          image width for level 0
 * @param srcPitch       image pitch for level 0
 * @param  minEigThreshold	minimum threshold for termination
 * @param  criteria_epsilon	epsilon value
 * @param  maxIters		 maximum iterations for termination
 * @param  numPoints	 number of points to be tracked
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param numPryLevels	 number of pyramid layers
 * @param winWidth	 	 window width
 * @param winHeight	 	 window height
 * @param PyrTileWidth   Tile width
 * @param PyrTileWidth   Tile height
 * @param prev           array of pointers of previous image pyramid
 * @param next           array of pointers of next image pyramid
 * @param pointsToTrack  points to track
 * @param trackedPoint	 tracked points
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    float 		  minEigThreshold;
    float 		  criteria_epsilon;
    int32_t		  maxIters;
    int32_t       numPoints;
    int32_t       borderType;
    int32_t		  numPryLevels;
    int32_t		  winWidth;
    int32_t		  winHeight;
    int32_t		  PyrTileWidth;
    int32_t		  PyrTileHeight;
    int16_t *prev[MAX_PYRAMID];
    int16_t *next[MAX_PYRAMID];
    xi_point_f *pointsToTrack;
    xi_point_f *trackedPoint;
} xvfLKPyrDown_S16_API_T;

/**
 * Argument structure used for function xvfCensus_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfCensus_U8_API_T;

/**
 * Argument structure used for function xvfFlipHorizontal().
 * @param srcHeight      image height for @p src image
 * @param srcWidth       image width for @p src image
 * @param srcPitch       image pitch for @p src image
 * @param dstHeight      image height for @p dst image
 * @param dstWidth       image width for @p dst image
 * @param dstPitch       image pitch for @p dst image
 * @param bytesPerPel	 bytes per pixel, For variant U8 its 1 and for variant S16 its value is 2
 * @param borderType     indicates type of padding to be used for pixels outside frame.
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      srcHeight;
    uint32_t      srcWidth;
    uint32_t      srcPitch;
    uint32_t      dstHeight;
    uint32_t      dstWidth;
    uint32_t      dstPitch;
    uint32_t      bytesPerPel;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    void          *dst;
} xvfFlipHorizontal_API_T;

/**
 * Argument structure used for function xvfFlipVertical().
 * @param srcHeight      image height for @p src image
 * @param srcWidth       image width for @p src image
 * @param srcPitch       image pitch for @p src image
 * @param dstHeight      image height for @p dst image
 * @param dstWidth       image width for @p dst image
 * @param dstPitch       image pitch for @p dst image
 * @param bytesPerPel	 bytes per pixel, For variant U8 its 1 and for variant S16 its value is 2
 * @param borderType     indicates type of padding to be used for pixels outside frame.
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      srcHeight;
    uint32_t      srcWidth;
    uint32_t      srcPitch;
    uint32_t      dstHeight;
    uint32_t      dstWidth;
    uint32_t      dstPitch;
    uint32_t      bytesPerPel;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    void          *dst;
} xvfFlipVertical_API_T;

/**
 * Argument structure used for function xvfFilterFAST_U8 / S16.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param threshold      threshold value
 * @param tileWidth      tile width
 * @param tileHeight     tile height
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t 	  borderType;
    int32_t       threshold;
	int32_t		  bytesPerPel;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfFilterFAST_API_T;

/**
 * Argument structure used for function xvfNonMaximaSuppression.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelType     TYPE_U8/TYPE_U16/TYPE_S16
 * @param dim            dimension 2D/3D
 * @param type           0 - Symmetric, 1 - Asymmentric
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source current image pointer
 * @param src_p          source prev image pointer; unused when dim = 2
 * @param src_n          source next image pointer; unused when dim = 2
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    uint32_t      kernelType;
    uint32_t      dim;
    uint32_t      type;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    const void    *src_p;
    const void    *src_n;
    void          *dst;
} xvfNonMaximaSuppression_API_T;

/**
 * Argument structure used for function xvfNcc().
 * @param srcHeight       image height for src
 * @param srcWidth        image width for src
 * @param srcPitch        image pitch for src
 * @param tmplWidth       template width
 * @param tmplHeight      template height
 * @param tmplPitch       template pitch
 * @param dstWidth        width of destination image
 * @param dstHeight       height of destination image
 * @param dstPitch        pitch for destination image Y plane
 * @param tileWidth       width of tile for IVP processing
 * @param tileHeight      height of tile for IVP processing
 * @param src             source image pointer
 * @param tmpl            pointer to template image
 * @param dst             destination image plane pointer
 */
typedef struct {
    uint32_t      srcWidth;
    uint32_t      srcHeight;
    uint32_t      srcPitch;
    uint32_t      tmplWidth;
    uint32_t      tmplHeight;
    uint32_t      tmplPitch;
    uint32_t      dstWidth;
    uint32_t      dstHeight;
    uint32_t      dstPitch;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    const void    *tmpl;
    void          *dst;
} xvfNcc_API_T;

/**
 * Argument structure used for function xvfTemplateMatching().
 * @param srcHeight       image height for src
 * @param srcWidth        image width for src
 * @param srcPitch        image pitch for src
 * @param tmplWidth       template width
 * @param tmplHeight      template height
 * @param tmplPitch       template pitch
 * @param dstWidth        width of destination image
 * @param dstHeight       height of destination image
 * @param dstPitch        pitch for destination image Y plane
 * @param tileWidth       width of tile for IVP processing
 * @param tileHeight      height of tile for IVP processing
 * @param tmplMatchType   variant of template matching algorithm
 * @param src             source image pointer
 * @param tmpl            pointer to template image
 * @param dst             destination image plane pointer
 */
typedef struct {
    uint32_t      srcWidth;
    uint32_t      srcHeight;
    uint32_t      srcPitch;
    uint32_t      tmplWidth;
    uint32_t      tmplHeight;
    uint32_t      tmplPitch;
    uint32_t      dstWidth;
    uint32_t      dstHeight;
    uint32_t      dstPitch;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    uint32_t      tmplMatchType;
    const void    *src;
    const void    *tmpl;
    void          *dst;
} xvfTemplateMatch_API_T;

/**
 * Argument structure used for function xvfExtractPoints_U8.
 * @param height         image height for src
 * @param width          image width for src
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param threshold		 threshold value
 * @param bytesPerPelSrc src bytes per pixel
 * @param bytesPerPelDst dst bytes per pixel
 * @param tileWidth       width of tile for IVP processing
 * @param tileHeight      height of tile for IVP processing
 * @param src            source image pointer
 * @param dst_pts        destination image pointer for points
 * @param dst_wts        destination image pointer for wts
 * @param count			 extracted points count
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t 	  threshold;
    uint32_t	  bytesPerPelSrc;
    uint32_t	  bytesPerPelDst;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    xi_point       *dst_pts;
    uint8_t       *dst_wts;
    int32_t 	  *count;
} xvfExtractPoints_U8_API_T;

//Threshold
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t 	  threshold;
    uint32_t	  bytesPerPelSrc;
    uint32_t	  bytesPerPelDst;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;

} xvfThreshold_U8_API_T;

typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t 	  threshold;
    uint32_t	  bytesPerPelSrc;
    uint32_t	  bytesPerPelDst;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int16_t *src;
    xi_point       *dst_pts;
    int16_t       *dst_wts;
    int32_t 	  *count;
} xvfExtractPoints_S16_API_T;

typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t 	  threshold;
    uint32_t	  bytesPerPelSrc;
    uint32_t	  bytesPerPelDst;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int32_t *src;
    xi_point       *dst_pts;
    int32_t       *dst_wts;
    int32_t 	  *count;
} xvfExtractPoints_S32_API_T;
/**
 * Argument structure used for function xvfCornerHarrisNonMaxima().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param min_dist 		 minimum distance
 * @param count 		 output count after NonMaxima
 * @param src_pts        source points pointer
 * @param src_wts        source weights pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t 	  min_dist;
	int32_t       count;
	int16_t 	  *src_pts;
	int16_t       *src_wts;
} xvfCornerHarrisNonMaxima_API_T;

/**
 * Argument structure used for function xvfSort_S16.
 * @param order_flag     order ascending/descending flag
 * @param width          width of src array
 * @param srcPitch       Pitch of src array
 * @param src_keys        keys src pointer
 * @param src_values      values src pointer
 */
typedef struct {
    xi_bool      order_flag;
    uint32_t      width;
    uint32_t      srcPitch;
    const int16_t *src_keys;
    uint32_t       *src_values;

} xvfSort_S16_API_T;
/**
 * Argument structure used for function xvfExtractKeyPoints_U8.
 * @param height         image height for src
 * @param width          image width for src
 * @param srcPitch       image pitch for src
 * @param dstPitch       pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst_pts        destination keypoints pointer
 * @param count 		 count of extracted keypoints
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    xi_keypoint   *dst_pts;
    int32_t 	  *count;
} xvfExtractKeyPoints_U8_API_T;

/**
 * Argument structure used for function xvfEqualizeHist.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination pointer to store equalizeHist output
 * @param dst_acc        destination pointer to store accumulate output (histogram of the frame)
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    void          *dst;
    void          *dst_acc;
} xvfEqualizeHist_API_T;

/**
 * Argument structure used for function xvfPyrU8_U8().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfPyrUp_U8_API_T;

/**
 * Argument structure used for function xvfPyrUP_S16().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int16_t *src;
    int16_t       *dst;
} xvfPyrUp_S16_API_T;

/**
 * Argument structure used for function xvfSepfilter2d_R_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param bias           bias value
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param lshift		 left shift
 * @param rshift		 right shift
 * @param divisor		 divisor
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernelX        pointer to kernel in X direction
 * @param kernelY        pointer to kernel in Y direction
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t	 	 bias;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t       lshift;
    int32_t       rshift;
    int32_t       divisor;
    const uint8_t *src;
    uint8_t       *dst;
    XI_Q15 		*kernelX;
    XI_Q15 		*kernelY;
} xvfSepFilter2d_R_U8_API_T;

/**
 * Argument structure used for function xvfSepfilter2d_R_S16.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param bias           bias value
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param rshift		 right shift
 * @param divisor		 divisor
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernelX        pointer to kernel in X direction
 * @param kernelY        pointer to kernel in Y direction
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t       bias;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t       rshift;
    int32_t       divisor;
    const int16_t *src;
    int16_t       *dst;
    XI_Q15 *kernelX;
    XI_Q15 *kernelY;
} xvfSepFilter2d_R_S16_API_T;

/**
 * Argument structure used for function xvfSepfilter2d_D_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param bias           bias value
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param lshift		 left shift
 * @param divisor		 divisor
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernelX        pointer to kernel in X direction
 * @param kernelY        pointer to kernel in Y direction
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t bias;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t       lshift;
    int32_t       divisor;
    const uint8_t *src;
    uint8_t       *dst;
    XI_Q15 *kernelX;
    XI_Q15 *kernelY;
} xvfSepFilter2d_D_U8_API_T;

/**
 * Argument structure used for function xvfSepfilter2d_D_S16.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param bias           bias value
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param divisor		 divisor
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernelX        pointer to kernel in X direction
 * @param kernelY        pointer to kernel in Y direction
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t       bias;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t       divisor;
    const int16_t *src;
    int16_t       *dst;
    XI_Q15        *kernelX;
    XI_Q15        *kernelY;
} xvfSepFilter2d_D_S16_API_T;

/**
 * Argument structure used for function xvffilter2d_R_U8.

 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param lshift		 left shift
 * @param rshift		 right shift
 * @param bias 			 bias value
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernel        pointer to kernel
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t 	  lshift;
    int32_t 	  rshift;
    int32_t 	  bias;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    XI_Q15 		*kernel;
} xvfFilter2d_R_U8_API_T;

/**
 * Argument structure used for function xvffilter2d_R_S16.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param rshift		 right shift
 * @param bias 			 bias value
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernel        pointer to kernel
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t 		rshift;
    int32_t 		bias;
    const int16_t *src;
    int16_t       *dst;
    XI_Q15 			*kernel;
} xvfFilter2d_R_S16_API_T;

/**
 * Argument structure used for function xvffilter2d_D_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param lshift		 left shift
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param divisor		 divisor
 * @param bias 			 bias value
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernel        pointer to kernel
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t 	  lshift;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t 	  divisor;
    int32_t 	  bias;
    const uint8_t *src;
    uint8_t       *dst;
    XI_Q15 		  *kernel;
} xvfFilter2d_D_U8_API_T;

/**
 * Argument structure used for function xvffilter2d_D_S16.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING *
 * @param ksize          sepfilter2d dimension ksize x ksize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param divisor		 divisor
 * @param bias 			 bias value
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernel        pointer to kernel
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t 	  divisor;
    int32_t 	  bias;
    const int16_t *src;
    int16_t       *dst;
    XI_Q15 		  *kernel;
} xvfFilter2d_D_S16_API_T;

/**
 * Argument structure used for function xvfLaplacianPyrDown_U8.

 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param dstPitch_next  image pitch for dst next
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param dst_next       destination next image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    uint32_t      dstPitch_next;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    int16_t       *dst;
    uint8_t 	  *dst_next;
} xvfLaplacianPyrDown_U8_API_T;

/**
 * Argument structure used for function xvfLaplacianReconstruct.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param laplacian      laplacian  image pointer
 * @param dst            destination image pointer
 *
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int16_t *src;
    const int16_t *laplacian;
    int16_t       *dst;
} xvfLaplacianReconstruct_S16_API_T;

typedef struct {
    uint32_t      LapHeight;
    uint32_t      LapWidth;
    uint32_t      LapPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int16_t *src;
    const int16_t *laplacian;
    int16_t       *dst;
} xvfLaplacianReconstruct2_S16_API_T;

/**
 * Argument structure used for function xvfLBP_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelType	 KernelType
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       kernelType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} xvfLBP_U8_API_T;

/**
 * Argument structure used for function xvfMCT.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint16_t       *dst;
} xvfMCT_API_T;

typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const int16_t *src;
    uint16_t       *dst;
} xvfMCT_S16U16_API_T;

/**
 * Argument structure used for function xvfBoxFilter_S16.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          box filter dimension ksize x ksize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const int16_t *src;
    int16_t       *dst;
} xvfBoxFilter_S16_API_T;

/**
 * Argument structure used for function xvfConvolve_RS_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kwidth 		 width of kernel
 * @param kheight 		 height of kernel
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param shift 		 value of shift
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param kernel 		 Convolution kernel pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       kwidth;
    int32_t 	  kheight;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    int32_t       shift;
    const uint8_t *src;
    uint8_t       *dst;
    int16_t 	  *kernel;
} xvfConvolve_RS_U8_API_T;

/**
 * Argument structure used for function 	xvfUpsample2XNearest_I8_API_T.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
} 	xvfUpsample2XNearest_I8_API_T;

/**
 * Argument structure used for function xvfLaplacian3x3_U8S16_API_T.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param normalize		 normalize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    xi_bool       normalize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    int16_t       *dst;
} xvfLaplacian3x3_U8S16_API_T;

/**
 * Argument structure used for function xvfLaplacian7x7_U8S16_API_T.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param normalize		 normalize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    xi_bool       normalize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    int16_t       *dst;
} xvfLaplacian7x7_U8S16_API_T;
/**
 * Argument structure used for function xvfRemapNearest_I8_API_T
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param mapPitch		 pitch of map
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param map 			 map pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t	  dst_width;
    uint32_t	  dst_height;
    uint32_t      dstPitch;
    uint32_t      mapPitch;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    int16_t 	  *map;
} xvfRemapNearest_I8_API_T;

/**
 * Argument structure used for function xvfCornerShiTomasi().
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param kernelSize	 kernel size - 3, 5 etc
 * @param blockSize		 covariance block size
 * @param bytesPerPelSrc	number of bytes per pixel for src 1 for U8, 2 for S16
 * @param bytesPerPelDst	number of bytes per pixel for dst 2 for S16, 4 for S32
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    uint32_t      borderType;
    uint32_t      kernelSize;
    uint32_t      blockSize;
    uint32_t	  bytesPerPelSrc;
    uint32_t	  bytesPerPelDst;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const void    *src;
    void          *dst;
} xvfCornerShiTomasi_API_T;

/**
 * Argument structure used for function xvfOpticalFlowBM_U8().
 * @param blockSize	 	  size of matched blocks
 * @param shiftSize	 	  gap between two blocks of the image
 * @param maxRange	 	  maximum possible shift of each block in x and y directions
 * @param height          image height for src
 * @param width           image width for src
 * @param srcPitch        image pitch for src
 * @param dstPitch        pitch for dst
 * @param dstHeight		  height for dst
 * @param borderType      borderType = ZERO_PADDING / EDGE_PADDING
 * @param prev            source prev image pointer
 * @param next            source next image pointer
 * @param velx            dst velocity in x direction pointer
 * @param vely            dst velocity in y direction pointer
 */
typedef struct {
    xi_size 	blockSize;
    xi_size 	shiftSize;
    xi_size 	maxRange;
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    uint32_t 	  dstHeight;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *prev;
    const uint8_t *next;
    int16_t *velx;
    int16_t *vely;
} xvfOpticalFlowBM_U8_API_T;

/**
 * Argument structure used for function xvfHoughLines().
 * @param lut_height      lut height
 * @param lut_width       lut width
 * @param lut_pitch       lut pitch
 * @param img_size       image size
 * @param map_size       map size
 * @param lut_tileWidth       width of tile for IVP processing
 * @param lut_tileWidth      height of tile for IVP processing
 * @param dstLut          destination lut pointer
 */
typedef struct {
    uint32_t      lut_height;
    uint32_t      lut_width;
    uint32_t      lut_pitch;
    xi_size       img_size;
    xi_size       map_size;
    uint32_t      lut_tileWidth;
    uint32_t      lut_tileHeight;
    void         *dstLUT;
} xvfHoughLines_API_T;

/**
 * Argument structure used for function xvfGatherLocationsEq.
 * @param maxLocations   max locations
 * @param value          value
 * @param height         image height for src
 * @param width          image width for src
 * @param srcPitch       image pitch for src
 * @param dstWidth       width for dst
 * @param dstHeight      height for dst
 * @param dstPitch       pitch of dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param count          count
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param locations      locations pointer
 *
 */
typedef struct {
    uint32_t      maxLocations;
    int32_t       value;
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstWidth;
    uint32_t      dstHeight;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t 	  count;
    int32_t		  tileWidth;
    int32_t		  tileHeight;
    const void 	  *src;
    xi_point      *locations;
} xvfGatherLocationsEq_API_T;

/**
 * Argument structure used for function xvfHoughLinesTransform.
 * @param numLocations         number of elements in array locations
 * @param mapSize              Width and height of responseMap
 * @param tilewidth			   width of tile
 * @param imgsize			   size of img
 * @param src				   src pointer
 * @param locations            pointer to array of points
 * @param responseMap          pointer to response map
 * @param houghLutPtr          pointer to HoughLUT generated by function xiPrepareHoughLines()
 */
typedef struct {
	uint32_t   numLocations;
	xi_size    mapSize;
	uint32_t   tileWidth;
	xi_size    imgSize;
	const void *src;
	xi_point   *locations;
	uint16_t   *responseMap;
	uint32_t   *houghLutPtr;
}xvfHoughLinesTransform_API_T;

/**
 * Argument structure used for function xvfHoughLinesExtract.
 * @param threshold            min number of points required to select a line
 * @param cnt                  total number of lines extracted
 * @param maxLines             maximum number of lines
 * @param mapSize              dimensions of response map
 * @param imgSize              dimensions of input image
 * @param tileWidth            width of tile for IVP processing
 * @param tileHeight           height of tile for IVP processing
 * @param responseMap          pointer to response map
 * @param lines                pointer to buffer storing line params (rho, theta)
 * @param lut 				   pointer to lut
 *
 */
typedef struct {
	uint32_t   threshold;
	int32_t    cnt;
	int32_t    maxLines;
	xi_size    mapSize;
	xi_size    imgSize;
	uint32_t   tileWidth;
	uint32_t   tileHeight;
	uint16_t   *responseMap;
	void       *lines;
	void       *lut;
}xvfHoughLinesExtract_API_T;

/**
 * Argument structure used for function xvfCicleFilter_U8.
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param ksize          box filter dimension ksize x ksize
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param src            source image pointer
 * @param dst            destination image pointer
 * @param radius		 radius pointer
 */
typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *src;
    uint8_t       *dst;
    uint8_t       *radius;
} xvfCircleFilter_U8_API_T;

typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitch;
    int32_t       borderType;
    int32_t       ksize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint16_t *src;
    uint8_t       *dst;
    uint8_t       *radius;
    uint16_t *weight;
} xvfCircleFilter_U16_U8_API_T;

typedef struct {
    uint32_t       srcHeight;
    uint32_t       srcWidth;
    uint32_t       srcPitchY;
    uint32_t       srcPitchUV;
    uint32_t       dstPitchRGB;
    int32_t		   tileWidth;
    int32_t		   tileHeight;
    const uint8_t  *srcUV;
    const uint8_t  *srcY;
    const uint8_t  *dstRGB;
} xvfYUVToRGB_420_NV12_BT601_U8_API_T;

typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstPitchY;
    uint32_t      dstHeightUV;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    const uint8_t *srcRGB;
    uint8_t       *dstY;
    uint8_t       *dstUV;
    //uint8_t       *dstV;
} xvfRGBToYUV_NV21_BT601_U8_API_T;

typedef struct {
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    //uint32_t      dstPitch;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    int32_t 	  threshold;
    const void    *src;
    void          *hist;
    void          *dst;

} xvfThreshTriangle_API_T;

#endif
