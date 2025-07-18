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

#ifndef XI_IMGPROC_H__
#define XI_IMGPROC_H__

#include "xi_imgproc_api.h"
#include "xi_core.h"


// affine transform decomposition flags
enum {  AFFINE_INVALID = 0,
        AFFINE_A,
        AFFINE_B,
        AFFINE_C,
        AFFINE_D,
        AFFINE_A_NEG,
        AFFINE_B_NEG,
        AFFINE_C_NEG,
        AFFINE_D_NEG,
        AFFINE_A_INV,
        AFFINE_B_INV,
        AFFINE_C_INV,
        AFFINE_D_INV,
        AFFINE_A_NEG_INV,
        AFFINE_B_NEG_INV,
        AFFINE_C_NEG_INV,
        AFFINE_D_NEG_INV,


        AFFINE_ENFORCE_A = 1 << 30,
        AFFINE_ENFORCE_B = 1 << 29,
        AFFINE_ENFORCE_C = 1 << 28,
        AFFINE_ENFORCE_D = 1 << 27,

        AFFINE_ENFROCE_ABC = AFFINE_ENFORCE_A | AFFINE_ENFORCE_B | AFFINE_ENFORCE_C,
        AFFINE_ENFROCE_ABD = AFFINE_ENFORCE_A | AFFINE_ENFORCE_B | AFFINE_ENFORCE_D,
        AFFINE_ENFROCE_ACD = AFFINE_ENFORCE_A | AFFINE_ENFORCE_C | AFFINE_ENFORCE_D,
        AFFINE_ENFROCE_BCD = AFFINE_ENFORCE_B | AFFINE_ENFORCE_C | AFFINE_ENFORCE_D
    };


// internal API

XI_EXTERN_C__ void xiFlipHorizontal_I8_unchecked(xi_array const* src, xi_array const* dst);
XI_EXTERN_C__ void xiFlipHorizontal_I8A_unchecked(xi_array const* src, xi_array const* dst);

XI_EXTERN_C__ void xiFlipHorizontal_I16_unchecked(xi_array const* src, xi_array const* dst);
XI_EXTERN_C__ void xiFlipHorizontal_I16A_unchecked(xi_array const* src, xi_array const* dst);
XI_EXTERN_C__ void xiFlipHorizontal_I16Oa_unchecked(xi_array const* src, xi_array const* dst);

XI_EXTERN_C__ void xiTranspose_I8_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiTranspose_I8A_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiTranspose_I8MSOa_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiTranspose_I8MSIa_unchecked(xi_array const *src, xi_array const *dst);

XI_EXTERN_C__ void xiTranspose_I16_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiTranspose_I16A_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiTranspose_I16MSOa_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiTranspose_I16MSIa_unchecked(xi_array const *src, xi_array const *dst);

XI_EXTERN_C__ void xiRotateClockwise_I8_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiRotateClockwise_I8A_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiRotateClockwise_I8MSIa_unchecked(xi_array const *src, xi_array *dst);
XI_EXTERN_C__ void xiRotateClockwise_I16_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiRotateClockwise_I16A_unchecked(xi_array const *src, xi_array const *dst);
XI_EXTERN_C__ void xiRotateClockwise_I16MSIa_unchecked(xi_array const *src, xi_array *dst);

#endif // XI_IMGPROC_H__
