/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "hb_mem_mgr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include "utils.h"
#include "hb_vpm_data_info.h"
#include "log.h"
#include "logging.h"

#define VIO_TEST_TIME_CALCULATE_UNIT_1000 1000
#define VIO_TEST_TIME_CALCULATE_UNIT_1000000 1000000
#define VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000 1000000.0f
#define MAX_VIO_TEST_PRINT_LENGTH 512
#define MAX_VIO_TEST_LARGE_PRINT_LENGTH 1024
#define MAX_VIO_FILE_NAME 256
#define HW_TIMER 24000
#define vio_test_pr_fmt(fmt) "[VIO TEST UIIL COMM]:[%s][%d]" fmt, __func__, __LINE__

uint64_t vio_test_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000000) +
		   ((uint64_t)tp.tv_nsec / (uint64_t)VIO_TEST_TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

static inline int32_t vio_test_get_loglevel(void)
{
	char *loglevel_env = NULL;
	int32_t loglevel_value = ALOG_INFO_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);

	if (loglevel_env != NULL) {
		loglevel_value = atoi(loglevel_env);
		/* loglevel value should in the configuration area */
		if (((loglevel_value >= ALOG_ERROR_LEVEL) && (loglevel_value <= ALOG_DEBUG_LEVEL)))
			return loglevel_value;
	}

	/* default log level */
	loglevel_value = ALOG_INFO_LEVEL;

	return loglevel_value;
}

static inline int32_t vio_test_loglevel_check(vio_test_log_level_e level)
{
	int32_t loglevel = vio_test_get_loglevel();

	//print only in alog rang
	if (((int32_t)level <= loglevel) && (loglevel >= VIO_TEST_ERR) && (loglevel <= VIO_TEST_DEBUG)) {
		return 0;
	} else {
		return -1;
	}
}

void vio_test_utils_log_warpper(vio_test_log_level_e level, const char *format, ...)
{
	va_list ptr;
	char logBuf[MAX_VIO_TEST_LARGE_PRINT_LENGTH] = { 0 };
	char secPrefix[MAX_VIO_TEST_PRINT_LENGTH] = { 0 };

	if (level >= MAX_VIO_TEST_LOG_LEVEL || (vio_test_loglevel_check(level) == -1))
		return;

	(void)snprintf(secPrefix, MAX_VIO_TEST_PRINT_LENGTH, "[%.6lf]",
		       (float)vio_test_gettime_us() / VIO_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000); /*PRQA S 5209*/

	va_start(ptr, format); /*PRQA S 0315*/
	(void)vsnprintf(logBuf, MAX_VIO_TEST_LARGE_PRINT_LENGTH, format, ptr);
	va_end(ptr);

	switch (level) {
	case VIO_TEST_INFO:
		(void)android_printLog_info("%s%s", secPrefix, logBuf);
		break;
	case VIO_TEST_ERR:
		(void)android_printLog_err("%s%s", secPrefix, logBuf);
		break;
	case VIO_TEST_DEBUG:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	case VIO_TEST_WARN:
		(void)android_printLog_warn("%s%s", secPrefix, logBuf);
		break;
	default:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	}
}



int64_t time_cost_ms(struct timeval *start, struct timeval *end)
{
	int64_t time_ms = -1;
	time_ms =
		(int64_t)((end->tv_sec * 1000 + end->tv_usec / 1000) - (start->tv_sec * 1000 + start->tv_usec / 1000));
	return time_ms;
}

int64_t time_cost_us(struct timeval *start, struct timeval *end)
{
	int64_t time_us = -1;
	time_us = (int64_t)((end->tv_sec * 1000000 + end->tv_usec) - (start->tv_sec * 1000000 + start->tv_usec));
	return time_us;
}

int32_t load_file_2_buff(const char *path, char *filebuff, int32_t size)
{
	FILE *file = NULL;
	struct stat statbuf;
	uint32_t size_read = 0;

	file = fopen(path, "r");
	if (NULL == file) {
		vio_test_dbg("file %s open failed\n", path);
		return -1;
	}
	(void)stat(path, &statbuf);
	if (0 == statbuf.st_size) {
		vio_test_dbg("read file size is zero:%s, %ld, %d\n", path, statbuf.st_size, size);
		fclose(file);
		return -1;
	}
	size_read = fread(filebuff, 1, size, file);
	fclose(file);
	vio_test_dbg("file %s read size %u\n", path, size_read);
	return size_read;
}


int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_test_dbg("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		vio_test_dbg(":malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	vio_test_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

int dumpToFileAppend(char *filename, char *srcBuf, unsigned int size)
{
	FILE *fp = NULL;
	size_t written;

	fp = fopen(filename, "ab");
	if (fp == NULL) {
		vio_test_err("open(%s) fail", filename);
		return -1;
	}

	written = fwrite(srcBuf, 1, size, fp);
	if (written != size) {
		vio_test_err("Failed to write srcBuf to file %s.", filename);
		fclose(fp);
		return -1;
	}

	fflush(fp);
	fclose(fp);
	vio_test_err("Filedump(%s, size(%d) is successed", filename, size);
	return 0;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		vio_test_dbg("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		vio_test_dbg("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);
	memcpy(buffer + size, srcBuf1, size1);

	fflush(stdout);

	fwrite(buffer, 1, size + size1, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	vio_test_dbg("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}

void dump_pym_buf(uint32_t pipe_id, uint32_t pym_id, pym_buffer_v3_t *pym_buf, int count)
{
	if (pym_buf == NULL) {
		vio_test_dbg("dump_pym_buf buf null.\n");
		return;
	}
	char file_name[MAX_VIO_FILE_NAME];
	int size;
	int32_t loop_count = count;

	for (int32_t i = 0; i < 6; i++) {
		snprintf(file_name, sizeof(file_name), "%dx%d_pipe%u_pym_ds%d_f%u_roi_%d.yuv",
			 pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height, pipe_id, i,
			 pym_buf->pym_img_info.frame_id, loop_count);
		size = pym_buf->ds_out[i].height * pym_buf->ds_out[i].stride_size;
		if (pym_buf->ds_out[i].addr[0] != NULL) {
			if (pym_buf->ds_out[i].addr[1] != NULL) {
				dumpToFile2plane(file_name, pym_buf->ds_out[i].addr[0], pym_buf->ds_out[i].addr[1],
						 size, size / 2);
			} else {
				dumpToFile(file_name, pym_buf->ds_out[i].addr[0], size);
			}
			vio_test_dbg("ds%d w%dxh%d %s\n", i, pym_buf->ds_out[i].stride_size, pym_buf->ds_out[i].height,
				      file_name);
		}
	}
}


