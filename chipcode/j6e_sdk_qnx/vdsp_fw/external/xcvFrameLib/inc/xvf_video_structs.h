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
#ifndef _VIDEO_FRAME_STRUCTS_H_
#define _VIDEO_FRAME_STRUCTS_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * Argument structure used for function xvfAccumulate.
 * @param src            source image pointer
 * @param dst            destination pointer to store output
 * @param height         image height for src
 * @param width          image width for src
 * @param srcPitch       image pitch for src
 * @param dstPitch       image pitch for dst
 * @param borderType     borderType = ZERO_PADDING / EDGE_PADDING
 * @param tileWidth      width of tile for IVP processing
 * @param tileHeight     height of tile for IVP processing
 * @param numTiles       total number of input tiles to be accumulated
 */
typedef struct {
    const void    *src;
    void          *dst;
    void          *mask;
    uint32_t      height;
    uint32_t      width;
    uint32_t      srcPitch;
    uint32_t      dstWidth;
    uint32_t      dstHeight;
    uint32_t      dstPitch;
    int32_t       borderType;
    uint32_t      tileWidth;
    uint32_t      tileHeight;
    //uint32_t      numTiles;
} xvfAccumulate_API_T;

#endif //_VIDEO_FRAME_STRUCTS_H_
