#ifndef __DISP_COMMON_H__
#define __DISP_COMMON_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hbmem.h"

#include "log.h"
#include "common_log.h"

#define DISPLAY_TAG "DISPLAY"
#define MAX_IDU_NUM (2)
#define MAX_LAYER_NUM (6)
#define MAX_YUV_LAYER_NUM (4)
#define MAX_RGB_LAYER_NUM (2)
#define MAX_FILE_PATH (100)

#define RGB565_1920_1080 "rgb565_1920_1080.rgb"
#define ARGB_1920_1080 "argb_1920_1080.rgb"
#define RGBA_1920_1080 "rgba_1920_1080.rgb"
#define NV12_1920_1080 "nv12_1920_1080.yuv"
#define ARGB_800_640 "argb_800_640.rgb"
#define ARGB_480_320 "argb_480_320.rgb"


#define FAIL_IF(expression, format, ...)                      \
	if (expression) {                                     \
		test_err(DISPLAY_TAG, format, ##__VA_ARGS__); \
		return -1;                                    \
	}

int check_end(time_t end_time, time_t run_time);

void parse_input_str(char *cmd_str, char **dst_str);

void parse_input_num(char *cmd_str, uint32_t *dst_num);

int32_t get_yuv_frame_size(mem_pixel_format_t format, uint32_t w, uint32_t h);

int32_t get_rgb_frame_size(mem_pixel_format_t format, uint32_t w, uint32_t h);

int32_t read_image_file(char *path, char **buffer);

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
		     unsigned int size, unsigned int size1);

int32_t read_pattern_file(const char* filename, hb_mem_graphic_buf_t *buf, mem_pixel_format_t format);
#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __DISP_COMMON_H__