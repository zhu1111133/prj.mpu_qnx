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
#ifndef _CORE_FRAME_STRUCTS_H_
#define _CORE_FRAME_STRUCTS_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * Argument structure used for function xvfFillTile.
 * @param dst            destination image pointer
 * @param height         image height for src and dst
 * @param width          image width for src and dst
 * @param dstPitch       image pitch for dst
 * @param fillEdge       boolean param to indicate writing in tile edge: 1 - fill edges
 * @param kernelType     TYPE_U8/TYPE_U16
 * @param edgeSize       edge size
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 */
typedef struct {
    void          *dst;
    uint32_t      height;
    uint32_t      width;
    uint32_t      dstPitch;
    int32_t       fillVal;
    bool          fillEdge;
    uint32_t      kernelType;
    uint32_t      edgeSize;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
} xvfFillTile_API_T;

#endif  // _CORE_FRAME_DTRUCTS_H_
