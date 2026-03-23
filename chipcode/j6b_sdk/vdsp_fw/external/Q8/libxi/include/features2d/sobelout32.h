/*
 * Copyright (c) 2018 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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

#ifndef SOBELOUT32_H__
#define SOBELOUT32_H__

#include "xi_core.h"

/*Sobel functions specific to corner harris module*/
void sobel_3x3_U8S32_dxx_dyy_dxy(int32_t sstride, int32_t width, int32_t height, int32_t tshift, uint8_t* src_ptr, int32_t* tmp_ptr);
void sobel_5x5_U8S32_dxx_dyy_dxy(int32_t sstride, int32_t width, int32_t height, int32_t tshift, uint8_t* src_ptr, int32_t* tmp_ptr);
void sobel_7x7_U8S32_dxx_dyy_dxy(int32_t sstride, int32_t width, int32_t height, int32_t tshift, uint8_t* src_ptr, int32_t* tmp_ptr);
void sobel_3x3_S16S32_dxx_dyy_dxy(int32_t sstride, int32_t tstride, int32_t width, int32_t height, int32_t tshift, int16_t* src_ptr, int32_t* tmp_ptr);
void sobel_5x5_S16S32_dxx_dyy_dxy(int32_t sstride, int32_t tstride, int32_t width, int32_t height, int32_t tshift, int16_t* src_ptr, int32_t* tmp_ptr);
void sobel_7x7_S16S32_dxx_dyy_dxy(int32_t sstride, int32_t tstride, int32_t width, int32_t height, int32_t tshift, int16_t* src_ptr, int32_t* tmp_ptr);

#endif  //SOBELOUT32_H__
