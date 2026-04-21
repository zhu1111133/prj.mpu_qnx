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



#ifndef __XVFFRAMEDEFINES__
#define __XVFFRAMEDEFINES__

#if XCHAL_HAVE_NX
#define PTR_TYPE (uint64_t)(uint32_t)
#else
#define PTR_TYPE (void*)
#endif

#if defined __GNUC__ && __GNUC__ >= 4
#  define _XVF_EXPORTS_ __attribute__((visibility ("default")))
#elif defined(_MSC_VER)
#    define _XVF_EXPORTS_ __declspec(dllexport)
#else
#  define _XVF_EXPORTS_
#endif

#ifdef __cplusplus
#  define _XVF_EXTERN_C_ extern "C"
#else
#  define _XVF_EXTERN_C_ extern
#endif

#define _XVF_API_ _XVF_EXTERN_C_ _XVF_EXPORTS_

/*enum xvfErrorType {
    XVF_SUCCESS            = 0,
    XVF_ERROR_ALLOC_FAILED = 1,
    XVF_ERROR              = 2
};*/
#define XVF_SUCCESS XVTM_SUCCESS
#define XVF_ERROR XVTM_ERROR
#define XVF_ERROR_ALLOC_FAILED XVTM_ERROR_MEMALLOC

enum xvfKernelSize{
	KERNEL_TYPE_3x3=0,
	KERNEL_TYPE_5x5,
	KERNEL_TYPE_7x7,
	KERNEL_TYPE_9x9,
	KERNEL_TYPE_MAX
};

enum xvfNormType{
	NORM_L1 = 1,
	NORM_L2
};

enum xvfKernelType{
	TYPE_U8 = 0,
	TYPE_S16,
	TYPE_U16
};

enum xvfInterpolationType{
    XVF_INTERPOLATION_TYPE_NEAREST_NEIGHBOR = 0,
    XVF_INTERPOLATION_TYPE_BILINEAR,
	XVF_INTERPOLATION_TYPE_BICUBIC,
    XVF_INTERPOLATION_TYPE_AREA,
    XVF_INTERPOLATION_TYPE_LANCOZ
};

enum xvfConectivityType {
	XVF_4_CONNECTIVITY = 0,
	XVF_8_CONNECTIVITY
};

enum xvfTemplateType {
	XVF_TMPL_HAMMING = 0,
	XVF_TMPL_L1,
	XVF_TMPL_L2,
	XVF_TMPL_CCORR,
	XVF_TMPL_L2_NORM,
	XVF_TMPL_CCORR_NORM
};

typedef struct frameInfo {
    void     *pFrameData;
    int32_t  frameWidth;
    int32_t  frameHeight;
    int32_t  framePitch;
    uint32_t pixelRes;
} tFrameInfo;

typedef struct kernelParams {
    uint32_t borderType;
    uint32_t kernelType;
} tKernelParams;

typedef struct kernelParams2 {
    uint32_t borderType;
    uint32_t interpolationType;
} tKernelParams2;

#endif
