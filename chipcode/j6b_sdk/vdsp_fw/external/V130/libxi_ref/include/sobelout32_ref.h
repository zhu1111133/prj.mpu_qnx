/*
 * Copyright (c) 2013-2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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

#ifndef __SOBELOUT32_REF_H__
#define __SOBELOUT32_REF_H__


#include "xi_core_api.h"
#include "xi_legacy_api.h"

void xiSobel_U8F32_ref(const xi_pTile src, xi_pArray dx, xi_pArray dy, int ksize, double scale);
void xiSobel_S16F32_ref(const xi_pTile src, xi_pArray dx, xi_pArray dy, int ksize, double scale);
XI_ERR_TYPE sobel_3x3_U8S32_dx_dy_ref(const xi_pTile src, xi_pArray dst_dx, xi_pArray dst_dy, xi_bool normalize);
void sobel_5x5_U8S32_dx_dy_ref(const xi_pTile src, xi_pTile x, xi_pTile y);
void sobel_7x7_U8S32_dx_dy_ref(const xi_pTile src, xi_pTile x, xi_pTile y);
XI_ERR_TYPE Sobel_3x3_S16S32_ref(const xi_pTile src, xi_pArray dst_dx, xi_pArray dst_dy);
XI_ERR_TYPE Sobel_5x5_S16S32_ref(const xi_pTile src, xi_pArray dst_dx, xi_pArray dst_dy);
void sobel_7x7_S16S32_dx_dy_ref(const xi_pTile src, xi_pTile x, xi_pTile y);
#endif
