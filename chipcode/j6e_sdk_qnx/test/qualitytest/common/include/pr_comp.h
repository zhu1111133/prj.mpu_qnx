#ifndef __PR_COMP_H__
#define __PR_COMP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <time.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

typedef unsigned long long utils_timer;

inline utils_timer utils_timer_us()
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)((uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000);
}

/**
 * @brief The structural similarity of the two images was compared
 * y Data structure similarity
 * @param[in] width image width
 * @param[in] height image height
 * @param[in] stride image line span
 * @param[in] pic_1 y image data
 * @param[in] pic_2 y reference image data
 * @return Result error code
 */
double ssim_pic(uint32_t width, uint32_t height, uint32_t stride,
		uint8_t *pic_1, uint8_t *pic_2);

/**
 * @brief The structural similarity of the two images was compared
 * uv Data structure similarity
 * @param[in] width image width
 * @param[in] height image height
 * @param[in] stride image line span
 * @param[in] pic_1 uv image data
 * @param[in] pic_2 uv reference image data
 * @return Result error code
 */
double ssim_pic_rb(uint32_t width, uint32_t height, uint32_t stride,
		   uint8_t *pic_1, uint8_t *pic_2);

#ifdef __cplusplus
}
#endif // __cplusplus
#endif
