/*
 * Copyright (c) 2014 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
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


#ifndef XI_FEATURES2D_H__
#define XI_FEATURES2D_H__

#include "xi_features2d_api.h"
#include "xi_core.h"

#ifdef IVP_MULN_2X32
#define XI_IVP_MULN_2X32(c, a, b) \
{ \
	(c) = IVP_MULN_2X32((a), (b)); \
}
#else
#define XI_IVP_MULN_2X32(c, a, b) \
{ \
	(c) = IVP_MULUSN_2X16X32_0(IVP_MOVNX16_FROMN_2X32(a), (b)); \
	IVP_MULAHN_2X16X32_1((c), IVP_MOVNX16_FROMN_2X32(a), (b)); \
}
#endif
#ifdef IVP_MULSN_2X32
#define XI_IVP_MULSN_2X32(c, a, b) \
{ \
	IVP_MULSN_2X32((c), (a), (b)); \
}
#else
#define XI_IVP_MULSN_2X32(c, a, b) \
{ \
	IVP_MULUSSN_2X16X32_0((c), IVP_MOVNX16_FROMN_2X32(a), (b)); \
	IVP_MULSHN_2X16X32_1((c), IVP_MOVNX16_FROMN_2X32(a), (b)); \
}
#endif

#ifdef IVP_MULUSN_2X32

#define XI_IVP_MULPACKVRN_2X32(a, b, c, shift,tmp)\
{ \
	(tmp) = IVP_MULUSN_2X32((a), (b)); \
	(c) = IVP_PACKVRN_2X64W((tmp), (shift));\
}

#else
#define XI_IVP_MULPACKVRN_2X32(a, b, c, shift,tmp)\
{ \
	(tmp) = IVP_MULUSN_2X16X32_0(IVP_MOVNX16_FROMN_2X32(a), (b)); \
	IVP_MULAHN_2X16X32_1((tmp), IVP_MOVNX16_FROMN_2X32(a), (b)); \
	(c) = IVP_PACKVRN_2X64W((tmp), (shift));\
}
#endif

#endif
