// Copyright 2022, Inc.
// All rights reserved.

#ifndef __COMMMON_UTILS__
#define __COMMMON_UTILS__

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "vpm_test.h"
#include "log.h"
#include "logging.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define MAX_VIO_FILE_NAME 128
#define TEST_SLEEP_TIME 500 //us
#define PYM_FULL_DATA_WATER_LINE 8 //Full frame done mark info from kernel

#define J5_V_1_0 1
#define J5_V_2_0 2

#define MAX_VIO_TEST_PRINT_LENGTH 512
#define MAX_VIO_TEST_LARGE_PRINT_LENGTH 1024

#define VIO_TEST_TIME_CALCULATE_UNIT_1000 1000
#define VIO_TEST_TIME_CALCULATE_UNIT_1000000 1000000
#define VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f

typedef enum vio_test_log_level {
	VIO_TEST_NONE = 0,
	VIO_TEST_ERR,
	VIO_TEST_WARN,
	VIO_TEST_INFO,
	VIO_TEST_DEBUG,
	MAX_VIO_TEST_LOG_LEVEL
} vio_test_log_level_e;

#define vio_gtest_err(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_ERR, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_gtest_warn(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_WARN, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_gtest_dbg(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_DEBUG, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_gtest_info(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_INFO, vio_test_pr_fmt(fmt), ##__VA_ARGS__)

#if 0
#define android_printLog_dbg(fmt, ...) android_printLog(3, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_info(fmt, ...) android_printLog(4, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_warn(fmt, ...) android_printLog(5, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_err(fmt, ...) android_printLog(6, NULL, fmt, ##__VA_ARGS__)
#else
#define android_printLog_dbg(fmt, ...)  printf(fmt, ##__VA_ARGS__)
#define android_printLog_info(fmt, ...) printf(fmt, ##__VA_ARGS__)
#define android_printLog_warn(fmt, ...) printf(fmt, ##__VA_ARGS__)
#define android_printLog_err(fmt, ...)  printf(fmt, ##__VA_ARGS__)
#endif

void context_info_check(vpm_test_context *context);
void context_info_print(vpm_test_context *context);
int read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t size);
int64_t time_cost_ms(struct timeval *start, struct timeval *end);
int64_t time_cost_us(struct timeval *start, struct timeval *end);
void normal_buf_info_print(const hb_vio_buffer_t *buf);
void pym_buf_info_print(const pym_buffer_v3_t *buf);
void pym_common_buf_info_print(const pym_buffer_common_t *common_buf);
int dumpToFile(char *filename, char *srcBuf, unsigned int size);
int dumpToFileAppend(char *filename, char *srcBuf, unsigned int size);
int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1);
int PymDumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1, int width,
			int height, int stride);
void dump_pym_buf(uint32_t pipe_id, uint32_t pym_id, pym_buffer_v3_t *pym_buf, int count);
void dump_pym_common_buf(uint32_t pipe_id, pym_buffer_common_t *pym_common_buf, int count);
int32_t load_file_2_buff(const char *path, char *filebuff, int32_t size);
int32_t load_file_2_buff_nosize(const char *path, char *filebuff);

void vin_handle_loop_do(uint32_t vin_mask);
void vin_handle_init(uint32_t vin_mask);
void vin_handle_deinit(void);

void img_md5_sum(address_info_t *img, uint8_t *result);
void buf_md5_sum(void *buf, VIO_DATA_TYPE_E data_type, uint8_t *result);
void vnode_imge_md5_sum(hbn_vnode_image_t *frame, uint8_t *result);
void vpm_test_calculate_fps(int32_t startFlag, int32_t stopFlag, uint32_t pipe_id);
uint32_t soc_ver_check(void);
void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...);

int32_t vpm_hb_mem_init(void);
void vpm_hb_mem_deinit(void);
int32_t alloc_com_buffer(hb_mem_common_buf_t *buf, uint32_t size, uint32_t cached);
int32_t alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width, uint32_t height, uint32_t cached, int32_t format);
int read_raw_file(const char *filename, char *addr0, uint32_t size);
uint64_t vio_test_gettime_us(void);
int cam_diag_inject_start(void);
void cam_diag_inject_stop(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
