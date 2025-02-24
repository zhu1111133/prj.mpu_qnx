/*
 * Copyright 2008 Tungsten Graphics
 *   Jakob Bornecrantz <jakob@tungstengraphics.com>
 * Copyright 2008 Intel Corporation
 *   Jesse Barnes <jesse.barnes@intel.com>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#ifndef UTIL_PATTERN_H
#define UTIL_PATTERN_H

#include "hb_mem_mgr.h"
#include "drm_mode.h"
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

enum util_fill_pattern {
	UTIL_PATTERN_TILES,
	UTIL_PATTERN_PLAIN,
	UTIL_PATTERN_SMPTE,
	UTIL_PATTERN_GRADIENT,
	UTIL_PATTERN_IMAGE,
};

void util_fill_pattern(uint32_t format, enum util_fill_pattern pattern,
		       void *planes[3], unsigned int width,
		       unsigned int height, unsigned int stride);

void util_smpte_c8_gamma(unsigned size, struct drm_color_lut *lut);

enum util_fill_pattern util_pattern_enum(const char *name);
char* hbmem_format_to_file(uint32_t format);
int32_t config_to_file(char *filename, uint32_t format, int32_t w, int32_t h);
int32_t read_pattern_file(const char* filename, hb_mem_graphic_buf_t *buf);
int read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size);
int read_yuv422p_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint8_t *addr2, uint32_t y_size, uint32_t order);
int read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t order);
int read_yuv422sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size, uint32_t order);
int read_yuv420p_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint8_t *addr2, uint32_t y_size, uint32_t order);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* UTIL_PATTERN_H */
