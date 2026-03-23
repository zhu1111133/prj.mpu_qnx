#include <math.h>
#include <stdio.h>
#include "pr_comp.h"

#define PIC_ZONE_H 33
#define PIC_ZONE_W 33

typedef struct roi_s {
	uint32_t x;
	uint32_t y;
	uint32_t w;
	uint32_t h;
} roi_t;

#if 0
// only check y channel
static int32_t media_blur(uint32_t width, uint32_t height, uint8_t *src, uint32_t src_size, uint32_t ksize)
{
	uint32_t h = 0;
	uint32_t w = 0;
	// check size
	if ((src_size < (width * height)) || (ksize > 9) || (ksize % 2 == 1) ) {
		printf(" %s, input is err. pix[%dx%d], ksize %d.\n", __func__, width, height, ksize);
		return -1;
	}

	for (h = ksize; h < height - ksize; h++) {
		for (w = ksize; w < width - ksize; w++) {
		}
	}

	return 0;
}
#endif

// only check y channel
static int32_t mean_blur(uint32_t width, uint32_t height, uint32_t *src, uint32_t src_size, uint32_t ksize)
{
	int32_t ret = 0;
	uint32_t h = 0;
	uint32_t w = 0;
	uint32_t i = 0;
	uint32_t j = 0;
	uint32_t p = ksize / 2;
	uint32_t s = ksize * ksize;
	uint32_t l_sum = 0;

	if ((src_size < (width * height)) || (ksize > 9) || (ksize % 2 == 1) ) {
		printf(" %s, input is err. pix[%dx%d], ksize %d.\n", __func__, width, height, ksize);
		return -1;
	}

	for (h = ksize; h < height - ksize; h++) {
		for (w = ksize; w < width - ksize; w++) {
			l_sum = 0;
			for (i = h - p; i < h + p + 1; i++) {
				for (j = w - p; j < h + p + 1; j++) {
					l_sum += src[i * width + j];
				}
			}
			l_sum = l_sum / s;
			src[h * width + w] = l_sum;
		}
	}

	return ret;
}

// yuv to rgb
static inline uint32_t yuv2rgb_r(uint32_t y, uint32_t u, uint32_t v)
{
	// r = 1.164 * (y - 16) + 1.596*(v - 128)
	int32_t r = (int)(1.164 * 1024) * (int)(y - 16) + (int)(1.596 * 1024) * (int)(v - 128);
	if (r < 0) {
		r = 0;
	} else if (r > 255 * 1024) {
		r = 255 * 1024;
	}
	// printf("r %d, y %d, u %d, v %d \n", r/1024, y, u, v);
	return (uint32_t)r;
}

static inline uint32_t yuv2rgb_g(uint32_t y, uint32_t u, uint32_t v)
{
	// G = 1.164 * (Y - 16) - 0.392 * (U - 128) - 0.812 * (V - 128)
	int32_t g = (int)(1.164 * 1024) * (y - 16) - (int)(0.392 * 1024) * (int)(u - 128) - (int)(0.812 * 1024) * (int)(v - 128);
	if (g < 0) {
		g = 0;
	} else if (g > 255 * 1024) {
		g = 255 * 1024;
	}
	// printf("g %d, y %d, u %d, v %d \n", g/1024, y, u, v);
	return g;
}

static inline uint32_t yuv2rgb_b(uint32_t y, uint32_t u, uint32_t v)
{
	// B = 1.164 * (Y - 16) + 2.016 * (U - 128)
	int32_t b = (int)(1.164 * 1024) * (int)(y - 16)  + (int)(2.016 * 1024) * (int)(u - 128);
	if (b < 0) {
		b = 0;
	} else if (b > 255 * 1024) {
		b = 255 * 1024;
	}
	// printf("b %d, y %d, u %d, v %d \n", b/1024, y, u, v);
	return b;
}

// get mean & rg/bg
static int32_t nv12_yuv2rgb(uint32_t width, uint32_t height, roi_t roi, uint8_t *src_y, uint32_t src_y_size,
		uint8_t *src_uv, uint32_t src_uv_size, uint32_t *g_mean, float *rg, float *bg)
{
	uint64_t r_sum = 0;
	uint64_t g_sum = 0;
	uint64_t b_sum = 0;
	uint64_t y_sum = 0;
	uint64_t u_sum = 0;
	uint64_t v_sum = 0;
	uint32_t count = 0;
	uint32_t w = 0;
	uint32_t h = 0;
	uint32_t y = 0;
	uint32_t u = 0;
	uint32_t v = 0;

	// check size
	if ((src_y_size < (width * height)) || (src_uv_size < (width * height / 2))
			|| (roi.x + roi.w >= width) || (roi.y + roi.h >= height)) {
		printf(" %s, input is err. pix[%dx%d] roi(%d,%d,%d,%d).\n", __func__, width, height, roi.x, roi.y, roi.w, roi.y);
		return -1;
	}
	// printf(" %s, pix[%dx%d] roi(%d,%d,%d,%d).\n", __func__, width, height, roi.x, roi.y, roi.w, roi.h);

	for (h = roi.y; h < (roi.y + roi.h); h++) {
		for (w = roi.x; w < (roi.x + roi.w); w++) {
			y = src_y[h * width + w];
			u = src_uv[(h / 2) * width + (w / 2)];
			v = src_uv[(h / 2) * width + (w / 2) + 1];
			y_sum += y;
			u_sum += u;
			v_sum += v;
			r_sum += yuv2rgb_r(y, u, v);
			g_sum += yuv2rgb_g(y, u, v);
			b_sum += yuv2rgb_b(y, u, v);
			count++;
		}
	}
	
	// printf(" %s, r_sum %ld, g_sum %ld, b_sum %ld, y%ld, u%ld, v%ld, count %d.\n", __func__,
		//	r_sum, g_sum, b_sum, y_sum, u_sum, v_sum, count);

	if ((count) || (g_sum)) {
		*g_mean = ((g_sum / count) / 1024);
		*rg = (float)((double)r_sum / (double)g_sum);
		*bg = (float)((double)b_sum / (double)g_sum);
	} else {
		return -1;
	}

	return 0;
}

static int32_t nv21_yuv2rgb(uint32_t width, uint32_t height, roi_t roi, uint8_t *src_y, uint32_t src_y_size,
		uint8_t *src_uv, uint32_t src_uv_size, uint32_t *g_mean, float *rg, float *bg)
{
	uint64_t r_sum = 0;
	uint64_t g_sum = 0;
	uint64_t b_sum = 0;
	uint32_t count = 0;
	uint32_t w = 0;
	uint32_t h = 0;
	uint32_t y = 0;
	uint32_t u = 0;
	uint32_t v = 0;

	// check size
	if ((src_y_size < (width * height)) || (src_uv_size < (width * height / 2))
			|| (roi.x + roi.w >= width) || (roi.y + roi.h >= height)) {
		printf(" %s, input is err. pix[%dx%d] roi(%d,%d,%d,%d).\n", __func__, width, height, roi.x, roi.y, roi.w, roi.y);
		return -1;
	}

	for (h = roi.y; h < (roi.y + roi.h); h++) {
		for (w = roi.x; w < (roi.x + roi.w); w++) {
			y = src_y[h * width + w];
			u = src_uv[(h / 2) * width + (w / 2)];
			v = src_uv[(h / 2) * width + (w / 2) + 1];
			r_sum += yuv2rgb_r(y, u, v);
			g_sum += yuv2rgb_g(y, u, v);
			b_sum += yuv2rgb_b(y, u, v);
			count++;
		}
	}

	if ((count) || (g_sum)) {
		*g_mean = ((g_sum / count) / 1024);
		*rg = (float)((double)r_sum / (double)g_sum);
		*bg = (float)((double)b_sum / (double)g_sum);
	} else {
		return -1;
	}

	return 0;
}

int32_t yuv_pic_check(uint32_t yuv_type, uint32_t width, uint32_t height, uint32_t x_id, uint32_t y_id,
		uint8_t *src_y, uint32_t src_y_size, uint8_t *src_uv, uint32_t src_uv_size,
		uint32_t *g_mean, float *rg, float *bg)
{
	int32_t ret = 0;
	roi_t roi = {0};
	uint32_t x_size = width / PIC_ZONE_W;
	uint32_t y_size = height / PIC_ZONE_H;

	roi.x = x_id * x_size;
	roi.y = y_id * y_size;
	roi.w = x_size;
	roi.h = y_size;

	switch (yuv_type) {
		case YUV_NV12:
			ret = nv12_yuv2rgb(width, height, roi, src_y, src_y_size, src_uv, src_uv_size, g_mean, rg, bg);
			break;
		case YUV_NV21:
			ret = nv21_yuv2rgb(width, height, roi, src_y, src_y_size, src_uv, src_uv_size, g_mean, rg, bg);
			break;
		default:
			printf(" %s, input yuv type is err.\n", __func__);
			break;
	}
	return ret;
}

int32_t yuv_pic_roi_select(uint32_t width, uint32_t height, uint32_t *src_y, uint32_t src_y_size,
		uint8_t *src_uv, uint32_t src_uv_size, uint32_t *x_id, uint32_t *y_id)
{
	int32_t ret = 0;
	
	// mean
	ret = mean_blur(width, height, src_y, src_y_size, 5);

	return ret;
}
