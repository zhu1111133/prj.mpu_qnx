#ifndef __PR_COMP_H__
#define __PR_COMP_H__

#include <time.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __linux__
#include <sys/sysinfo.h>
#endif
#ifdef __QNX__
#include <hw/sysinfo.h>
#endif

#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum enum_yuv_type {
	YUV_NV12 = 0,
	YUV_NV21 = 1,
	YUV_BOUNDARY
} yuv_type_e;

typedef unsigned long long utils_timer;

inline utils_timer utils_timer_us()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)((uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000);
}

double ssim_pic(uint32_t width, uint32_t height, uint32_t stride, uint8_t *pic_1, uint8_t *pic_2);
double ssim_pic_rb(uint32_t width, uint32_t height, uint32_t stride, uint8_t *pic_1, uint8_t *pic_2);

int32_t yuv_pic_check(uint32_t yuv_type, uint32_t width, uint32_t height, uint32_t x_id, uint32_t y_id,
		uint8_t *src_y, uint32_t src_y_size, uint8_t *src_uv, uint32_t src_uv_size, uint32_t *g_mean,
		float *rg, float *bg);

#ifdef __cplusplus
    }
#endif

#endif
