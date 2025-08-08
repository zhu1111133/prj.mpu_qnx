/*
 * Copyright (c) 2015 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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


#ifndef XI_DRAWING_API_H__
#define XI_DRAWING_API_H__

#include "xi_core_api.h"

/* Circle drawing functions */
XI_API__ XI_ERR_TYPE xiCircle_I8  (xi_tile const* src /*inout*/, xi_point32 c, int32_t r, int32_t color, int32_t thickness);
XI_API__ XI_ERR_TYPE xiCircle_I8Sa(xi_tile const* src /*inout*/, xi_point32 c, int32_t r, int32_t color, int32_t thickness);

XI_API__ XI_ERR_TYPE xiCircle_I16  (xi_tile const* src /*inout*/, xi_point32 c, int32_t r, int32_t color, int32_t thickness);
XI_API__ XI_ERR_TYPE xiCircle_I16Sa(xi_tile const* src /*inout*/, xi_point32 c, int32_t r, int32_t color, int32_t thickness);


/* Line drawing functions */
XI_API__ XI_ERR_TYPE xiLine_I8 (xi_tile const* src /*inout*/, xi_point32 p1, xi_point32 p2, int32_t color, int32_t thickness);
XI_API__ XI_ERR_TYPE xiLine_I16(xi_tile const* src /*inout*/, xi_point32 p1, xi_point32 p2, int32_t color, int32_t thickness);


/* Rectangle */
XI_API__ XI_ERR_TYPE xiRectangle_I8 (xi_tile const* src /*inout*/, xi_point32 p0, xi_point32 p1, int32_t color, int32_t thickness);
XI_API__ XI_ERR_TYPE xiRectangle_I16(xi_tile const* src /*inout*/, xi_point32 p0, xi_point32 p1, int32_t color, int32_t thickness);


#endif
