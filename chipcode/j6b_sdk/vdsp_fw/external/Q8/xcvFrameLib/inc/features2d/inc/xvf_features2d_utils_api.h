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

#ifndef FEATURES2D_UTILS_API_H__
#define FEATURES2D_UTILS_API_H__

XI_ERR_TYPE xiCornerHarris_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag, int edgeSize, int bytesPerPelSrc, int bytesPerPelDst);
XI_ERR_TYPE xiExtractPoints_SetupTiles(xi_pTile src, xi_pTile dst_pts,xi_pTile dst_wts, int updateOnlyFlag, int max_tile_size, int bytesPerPelSrc, int bytesPerPelDst);
XI_ERR_TYPE xiCornerHarrisNMS_SetupTiles(xi_pTile src_p, xi_pTile src_w,int updateOnlyFlag,uint32_t max_tile_size);
XI_ERR_TYPE xiExtractPoints_SetupTiles_S32(xi_pTile src, xi_pTile dst_pts,xi_pTile dst_wts, int updateOnlyFlag, int max_tile_size, int bytesPerPelSrc, int bytesPerPelDst);
XI_ERR_TYPE xiExtractKeyPoints_SetupTiles(xi_pTile src, xi_pTile dst_pts, int updateOnlyFlag, int max_tile_size);
XI_ERR_TYPE xiCornerShitomasi_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag, int edgeSize, int bytesPerPelSrc, int bytesPerPelDst);
XI_ERR_TYPE xiThreshold_SetupTiles(xi_pTile src, xi_pTile dst, int updateOnlyFlag, int bytesPerPelSrc, int bytesPerPelDst);
#endif //FEATURES2D_UTILS_API_H__
