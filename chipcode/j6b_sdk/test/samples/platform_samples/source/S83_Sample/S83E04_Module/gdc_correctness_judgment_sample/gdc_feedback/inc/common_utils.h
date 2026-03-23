// Copyright 2022, Inc.
// All rights reserved.

#ifndef GDC_SAMPLE_INC_COMMON_UTILS_H_
#define GDC_SAMPLE_INC_COMMON_UTILS_H_

#include "./hb_vpm_common.h"
#include "./hb_vin_data_info.h"
// #include "vio_test.h"
#include "./log.h"
#include "./logging.h"

#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */

#define MAX_VIO_TEST_PRINT_LENGTH 512
#define MAX_VIO_TEST_LARGE_PRINT_LENGTH 1024

#define VIO_TEST_TIME_CALCULATE_UNIT_1000      1000
#define VIO_TEST_TIME_CALCULATE_UNIT_1000000   1000000
#define VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000   1000000.0f

#define vio_test_pr_fmt(fmt)    "[VIO TEST UIIL COMM]:[%s][%d]" fmt, __func__, __LINE__
#define vio_err(fmt, ...)		vio_test_utils_log_warpper(VIO_TEST_ERR, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_warn(fmt, ...)		vio_test_utils_log_warpper(VIO_TEST_WARN, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_dbg(fmt, ...)		vio_test_utils_log_warpper(VIO_TEST_DEBUG, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_info(fmt, ...)		vio_test_utils_log_warpper(VIO_TEST_INFO, vio_test_pr_fmt(fmt), ##__VA_ARGS__)

#define android_printLog_dbg(fmt, ...)    android_printLog(3, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_info(fmt, ...)    android_printLog(4, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_warn(fmt, ...)    android_printLog(5, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_err(fmt, ...)    android_printLog(6, NULL, fmt, ##__VA_ARGS__)

#define vmon_err(format, ...) printf("[%s]%s[%d] viomonitor E: "format"", __TIME__, __func__, __LINE__, ##__VA_ARGS__)
#define vmon_info(format, ...) printf("[%s]%s[%d] viomonitor L: "format"", __TIME__, __func__, __LINE__, ##__VA_ARGS__)
#define vmon_dbg(format, ...) printf("[%s]%s[%d] viomonitor D: "format"\n", __TIME__, __func__, __LINE__, ##__VA_ARGS__)

typedef enum vio_test_log_level {
		NONE = 0,
		VIO_TEST_ERR,
		VIO_TEST_WARN,
		VIO_TEST_INFO,
		VIO_TEST_DEBUG,
		MAX_VIO_TEST_LOG_LEVEL
} vio_test_log_level_e;

enum RAW_BIT {
	RAW_8 = 0,
	RAW_10 = 1,
	RAW_12 = 2,
	RAW_14 = 3,
	RAW_16 = 4,
	RAW_COMP_10 = 5,
	RAW_COMP_12 = 6,
	RAW_COMP_14 = 7,
};

enum YUV_TYEP {
	YUVNV12 = 0,
	YUV420 = 1,
	YUV422 = 2,
	YUV444 = 3,
	YUVI420 = 4,
	RGB888 = 5,
};

enum VIDEO_TYPE {
	H264 = 0,
	H265 = 1,
	PPS = 2,
};

enum DateType {
	RAW_DATA = 0,
	YUV_DATA = 1,
	JEPG_DATA = 2,
	VIDEO_DATA = 3,
	VIDEO_CFG = 4,
	STATS_AWB_DATA = 5,
	STATS_AEfull_DATA = 6,
	STATS_AE5bin_DATA = 6,
	STATS_LUMVAR_DATA = 7,
	STATS_AF_DATA = 8,
	RGB888_DATA = 9,
};

struct cmd_header {
	uint32_t length;
	uint8_t type;  // raw or yuv or jpg or video
	uint8_t format;  // raw: raw8 raw10 raw12 raw14 raw16 yuv:yuv420 yuv444
	uint32_t width;
	uint32_t height;
	uint32_t stride;
	uint32_t frame_id;
	uint32_t frame_plane;  // dol
	uint8_t code_type;  // compression mode h264,h265
};

enum HBPLAYER_PIPE {
	HBPLAYER_SRC_PIPE = 0,
	HBPLAYER_DST_PIPE,
};

int vio_montor_start_lite(const char *pathname);
int send_data(void *ptr, uint32_t len);
void err_handler(uint32_t err_flag);
void acquire_mutex(void);
void release_mutex(void);

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...);
void normal_buf_info_print(const hb_vio_buffer_t * buf);
int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t size);
int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1,
			unsigned int size, unsigned int size1);
int normal_img_hbplayer_show(const hb_vio_buffer_t *normal_buf, int pipeline);
int hbplayer_show_gdc_buf(hb_vio_buffer_t* src_buf, hb_vio_buffer_t* dst_buf);
int gdc_dst_show_and_save(hb_vio_buffer_t* src_buf, hb_vio_buffer_t* dst_buf);

#ifdef __cplusplus
	}
#endif	/* __cplusplus */

#endif  // GDC_SAMPLE_INC_COMMON_UTILS_H_

