/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __TEST_UTILS__
#define __TEST_UTILS__

#include "hb_vpm_data_info.h"
#include "hbn_vpf_data_info.h"
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef enum vio_test_log_level {
	VIO_TEST_NONE = 0,
	VIO_TEST_ERR,
	VIO_TEST_WARN,
	VIO_TEST_INFO,
	VIO_TEST_DEBUG,
	MAX_VIO_TEST_LOG_LEVEL
} vio_test_log_level_e;

#define vio_test_err(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_ERR, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_test_warn(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_WARN, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_test_dbg(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_DEBUG, vio_test_pr_fmt(fmt), ##__VA_ARGS__)
#define vio_test_info(fmt, ...) vio_test_utils_log_warpper(VIO_TEST_INFO, vio_test_pr_fmt(fmt), ##__VA_ARGS__)

#define android_printLog_dbg(fmt, ...) android_printLog(3, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_info(fmt, ...) android_printLog(4, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_warn(fmt, ...) android_printLog(5, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_err(fmt, ...) android_printLog(6, NULL, fmt, ##__VA_ARGS__)

int64_t time_cost_ms(struct timeval *start, struct timeval *end);
void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...);
int32_t load_file_2_buff(const char *path, char *filebuff, int32_t size);
int32_t alloc_graphic_buffer(hbn_vnode_image_t *img, uint32_t width, uint32_t height, uint32_t cached, int32_t format);
int32_t alloc_com_buffer(hb_mem_common_buf_t *buf, uint32_t size, uint32_t cached);
int dumpToFile(char *filename, char *srcBuf, unsigned int size);
int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1);
void dump_pym_buf(uint32_t pipe_id, uint32_t pym_id, pym_buffer_v3_t *pym_buf, int count);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
